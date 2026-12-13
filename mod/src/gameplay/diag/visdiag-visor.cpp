// visdiag-visor.cpp - the broken-helmet visor hide (port of the vz_* half of
// tools/ext/visdiag.c).
//
// When a producer marks a body's visor broken (SetVisorBroken), scan the helmet
// draw's render-mesh entries for the visor material and zero its index count so
// nothing is drawn; restore when whole again. Off by default:
// t2r-visor-hide.txt next to the exe turns it on. Log "visor draw:".

#include "visdiag-internal.hpp"

#include "log.hpp"
#include "engine/types/draw-control.hpp"
#include "engine/core/config/flag.hpp"
#include "engine/script/entity/object.hpp"
#include "engine/core/memory/ptr.hpp"
#include "net/match/match-liveness.hpp"

#include <cstdio>
#include <cstring>

namespace gameplay::visdiag {

    namespace {

        using engine::types::DrawEntry;
        using engine::types::MeshInstance;
        using engine::types::RenderMesh;
        using engine::types::SubMesh;

        // Engine table caps (the ext's fixed arrays).
        constexpr int      kMaxLodEntries = 8;    // LOD sub-meshes / draw entries per render mesh
        constexpr int      kSavedDraws    = 24;   // saved index counts per body
        constexpr int      kClassSlots    = 48;   // material classification cache
        constexpr unsigned kLogMax        = 40;   // visor log lines per session


        int g_visorBroken[detail::kBodies];
        bool g_visorApplied[detail::kBodies];
        uint64_t g_sidm = 0, g_sidf = 0;
        unsigned g_visorLines = 0;

        struct VisorSaved { DrawEntry* entry = nullptr; void* material = nullptr; uint32_t original = 0; };
        VisorSaved g_visorSaved[detail::kBodies][kSavedDraws];

        struct VisorClass { DrawEntry* entry = nullptr; void* material = nullptr; int visor = 0; char why[40] = {}; };
        VisorClass g_visorClass[kClassSlots];
        int g_visorClassN = 0;

        // ---- material name scan -------------------------------------------------
        // The material object is opaque: the only way to tell a visor material
        // is its name. Every 8-byte word in the first kMaterialScanBytes is
        // tried as a name pointer, and (one level deep) as a pointer to one.
        constexpr std::size_t kMaterialScanBytes = 0x200;   // bytes scanned per material
        constexpr std::size_t kNameProbeBytes    = 168;     // bytes read to validate a candidate name
        constexpr uintptr_t   kMinUserPtr        = 0x10000;        // lowest plausible user-mode pointer
        constexpr uintptr_t   kMaxUserPtr        = 0x7fffffffffffull;  // highest (48-bit user space)

        int VisorStr(const char* s)
        {
            if (!s) return 0;
            size_t n = 0;
            while (n < 160 && s[n] >= 0x20 && s[n] < 0x7f) ++n;
            if (n < 5 || n >= 160) return 0;
            char t[161];
            for (size_t i = 0; i < n; ++i)
                t[i] = static_cast<char>((s[i] >= 'A' && s[i] <= 'Z') ? static_cast<char>(s[i] + 32) : s[i]);
            t[n] = 0;
            return std::strstr(t, "visor") != nullptr ? 1 : 0;
        }

        int VisorMat(const void* matRaw, char* why, size_t wn)
        {
            const auto* mat = static_cast<const uint8_t*>(matRaw);
            if (!mat || !engine::ptr::Readable(reinterpret_cast<uintptr_t>(mat), kMaterialScanBytes))
                return 0;
            for (std::size_t off = 0; off < kMaterialScanBytes; off += sizeof(uintptr_t)) {
                const uintptr_t q = *reinterpret_cast<const uintptr_t*>(mat + off);
                if (q < kMinUserPtr || q > kMaxUserPtr) continue;
                if (!engine::ptr::Readable(q, kNameProbeBytes)) continue;
                if (VisorStr(reinterpret_cast<const char*>(q))) {
                    std::snprintf(why, wn, "name at material+0x%x", static_cast<unsigned>(off));
                    return 1;
                }
                const uintptr_t q2 = *reinterpret_cast<const uintptr_t*>(q);
                if (q2 >= kMinUserPtr && q2 <= kMaxUserPtr && engine::ptr::Readable(q2, kNameProbeBytes)
                    && VisorStr(reinterpret_cast<const char*>(q2))) {
                    std::snprintf(why, wn, "name at material+0x%x->0", static_cast<unsigned>(off));
                    return 1;
                }
            }
            return 0;
        }

        void VisorBody(int who, uint8_t* proc)
        {
            if (!g_sidm) { g_sidm = SID("slaver-male-helmet-02"); g_sidf = SID("slaver-fhelm1-rattler-helmet-02"); }
            const int idx = detail::BodyIndex(who);
            const int want = g_visorBroken[idx] != 0;
            if (!want && !g_visorApplied[idx]) return;
            const auto view = engine::draw_control::Open(reinterpret_cast<uintptr_t>(proc));
            if (!view) return;
            const char* wl = detail::WhoLabel(who);
            const int wi = detail::WhoNumber(who);
            int found = 0, nhid = 0, nback = 0, nbad = 0;
            for (uint32_t i = 0; i < view.count; ++i) {
                const MeshInstance& in = view.instances[i];
                if (in.sid != g_sidm && in.sid != g_sidf) continue;
                const int nsub = in.subMeshCount;
                if (nsub < 1 || nsub > kMaxLodEntries) continue;
                char desc[240] = "";
                int dl = 0;
                for (int j = 0; j < nsub; ++j) {
                    SubMesh* so = in.subMeshes[j];
                    if (!so || !engine::ptr::Readable(reinterpret_cast<uintptr_t>(so), sizeof(SubMesh))) continue;
                    RenderMesh* R = so->renderMesh;
                    if (!R || !engine::ptr::Readable(reinterpret_cast<uintptr_t>(R), sizeof(RenderMesh))) continue;
                    const int ne = R->EntryCount();
                    if (ne < 1 || ne > kMaxLodEntries) continue;
                    if (!R->entries || !engine::ptr::Readable(reinterpret_cast<uintptr_t>(R->entries),
                            static_cast<size_t>(ne) * sizeof(DrawEntry))) continue;
                    found = 1;
                    int vis[kMaxLodEntries] = {};
                    const char* how[kMaxLodEntries] = {};
                    for (int k = 0; k < ne; ++k) {
                        DrawEntry* e = R->Entry(k);
                        void* mat = reinterpret_cast<void*>(e->material);
                        int hit = -1;
                        for (int c = 0; c < g_visorClassN; ++c)
                            if (g_visorClass[c].entry == e && g_visorClass[c].material == mat) { hit = c; break; }
                        if (hit < 0) {
                            // evict by a middle pointer bit: objects are 8-aligned, so the low bits are 0
                            const int c = g_visorClassN < kClassSlots ? g_visorClassN++
                                : static_cast<int>((reinterpret_cast<uintptr_t>(e) >> 9) % kClassSlots);
                            g_visorClass[c].entry = e;
                            g_visorClass[c].material = mat;
                            g_visorClass[c].why[0] = 0;
                            g_visorClass[c].visor = VisorMat(mat, g_visorClass[c].why, sizeof g_visorClass[c].why);
                            hit = c;
                        }
                        vis[k] = g_visorClass[hit].visor;
                        how[k] = g_visorClass[hit].why;
                    }
                    int anyvis = 0;
                    for (int k = 0; k < ne; ++k) anyvis |= vis[k];
                    if (!anyvis && ne == 2) {   // no name found: the clearly smaller draw of two different materials
                        uint32_t c0 = R->Entry(0)->IndexCount();
                        uint32_t c1 = R->Entry(1)->IndexCount();
                        void* m0 = reinterpret_cast<void*>(R->Entry(0)->material);
                        void* m1 = reinterpret_cast<void*>(R->Entry(1)->material);
                        // a draw we zeroed earlier reads 0: use its saved count
                        for (int s = 0; s < kSavedDraws; ++s) {
                            if (g_visorSaved[idx][s].entry == R->Entry(0)) c0 = g_visorSaved[idx][s].original;
                            if (g_visorSaved[idx][s].entry == R->Entry(1)) c1 = g_visorSaved[idx][s].original;
                        }
                        if (m0 != m1 && c0 && c1) {
                            if (c1 * 2 <= c0) { vis[1] = 1; how[1] = "smaller of 2 draws"; }
                            else if (c0 * 2 <= c1) { vis[0] = 1; how[0] = "smaller of 2 draws"; }
                        }
                    }
                    for (int k = 0; k < ne; ++k) {
                        DrawEntry* e = R->Entry(k);
                        int s = -1, fr = -1;
                        for (int q = 0; q < kSavedDraws; ++q) {
                            if (g_visorSaved[idx][q].entry == e) { s = q; break; }
                            if (fr < 0 && !g_visorSaved[idx][q].entry) fr = q;
                        }
                        if (dl < static_cast<int>(sizeof desc) - 60)
                            dl += std::snprintf(desc + dl, sizeof desc - static_cast<size_t>(dl),
                                " [lod%d R=%p draw%d %s idx %u%s%s]", j, static_cast<void*>(R), k,
                                vis[k] ? "VISOR" : "shell", e->IndexCount(), vis[k] ? " by " : "",
                                vis[k] ? how[k] : "");
                        if (!vis[k]) continue;
                        if (want) {
                            if (s < 0) {
                                if (fr < 0 || e->IndexCount() == 0) { ++nbad; continue; }
                                s = fr;
                                g_visorSaved[idx][s].entry = e;
                                g_visorSaved[idx][s].material = e->material;
                                g_visorSaved[idx][s].original = e->IndexCount();
                            }
                            if (e->IndexCount()) { e->SetIndexCount(0); ++nhid; }
                        } else if (s >= 0) {
                            if (g_visorSaved[idx][s].material == e->material && e->IndexCount() == 0) {
                                e->SetIndexCount(g_visorSaved[idx][s].original);
                                ++nback;
                            }
                            g_visorSaved[idx][s].entry = nullptr;
                        }
                    }
                }
                if (want && !g_visorApplied[idx] && g_visorLines < kLogMax) {
                    ++g_visorLines;
                    TO1_LOG("visor draw: %s%d helmet %s (nsub %d LOD objects, render-mesh draws before):%s",
                        wl, wi, in.sid == g_sidm ? "slaver-male-helmet-02" : "slaver-fhelm1-rattler-helmet-02",
                        nsub, desc);
                }
            }
            if (want && found) {
                if (!g_visorApplied[idx] && g_visorLines < kLogMax) {
                    ++g_visorLines;
                    TO1_LOG("visor draw: %s%d face shield draws -> index count 0 (%d zeroed now, %d unusable)",
                        wl, wi, nhid, nbad);
                }
                g_visorApplied[idx] = true;
            } else if (!want && g_visorApplied[idx]) {
                g_visorApplied[idx] = false;
                for (int q = 0; q < kSavedDraws; ++q) g_visorSaved[idx][q].entry = nullptr;
                if (g_visorLines < kLogMax) {
                    ++g_visorLines;
                    TO1_LOG("visor draw: %s%d face shield whole again - %d draws restored", wl, wi, nback);
                }
            }
        }

    } // namespace

    void SetVisorBroken(int who, bool on) noexcept
    {
        if (who < -1 || who >= detail::kSlots) return;
        g_visorBroken[detail::BodyIndex(who)] = on ? 1 : 0;
    }

    namespace detail {

        void VisorTick()
        {
            static int off = -1;
            if (off < 0) off = engine::flag::Present("t2r-visor-hide.txt") ? 0 : 1;
            if (off || !net::match::liveness::Live()) return;
            int any = 0;
            for (int i = 0; i < kBodies; ++i) any |= g_visorBroken[i];
            static int wasAny = 0;
            if (!any && !wasAny) return;
            wasAny = any;
            for (int who = -1; who < kSlots; ++who) {
                const uint64_t h = WhoHandle(who);
                if (!h) continue;
                uint8_t* proc = reinterpret_cast<uint8_t*>(
                    engine::object::ProcessOf(static_cast<StringId64>(h)));
                VisorBody(who, proc);
            }
        }

        void ResetVisor()
        {
            g_visorLines = 0;
            g_visorClassN = 0;
            std::memset(g_visorBroken, 0, sizeof g_visorBroken);
            std::memset(g_visorApplied, 0, sizeof g_visorApplied);
            std::memset(g_visorSaved, 0, sizeof g_visorSaved);
            std::memset(g_visorClass, 0, sizeof g_visorClass);
        }

    } // namespace detail

} // namespace gameplay::visdiag
