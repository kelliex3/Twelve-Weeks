#include "net/match/flow/dedicated.hpp"

#include <winsock2.h>
#include <windows.h>

#include "net/match/flow/dedicated-core.hpp"
#include "engine/core/math.hpp"
#include "engine/script/world/raycast.hpp"
#include "loader/boot.hpp"
#include "engine/core/config/exe_side.hpp"
#include "engine/core/config/flag.hpp"
#include "engine/core/time/frame.hpp"
#include "log.hpp"
#include "net/base/net-account.hpp"
#include "net/match/flow/match.hpp"
#include "net/match/flow/match-liveness.hpp"
#include "net/match/player/net-player.hpp"
#include "gameplay/perks/skill-sync.hpp"
#include "gameplay/perks/skill-sync-core.hpp"
#include "engine/script/script.hpp"
#include "net/online/daemon/daemon-rpc.hpp"
#include "net/online/session/net-session.hpp"
#include "net/online/session/net-transport.hpp"
#include "net/protocol/net-protocol.hpp"

#include <atomic>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <mutex>

// netdirect still reads these two by their ext names (the voice-only dedicated path).
int g_ded = 0;          // this session is a dedicated match
int g_ded_latched = 0;  // decided for the current session

namespace net::match::dedicated {
namespace {

    namespace core = net::match::dedicated::core;

    constexpr int      kTokenLen        = 64;
    constexpr uint64_t kRegionCadenceMs = 15000;    // every 15 s while regions are listed
    constexpr uint64_t kNoRegionCadence = 300000;   // only the preference travels: every 5 min
    constexpr uint64_t kPingTimeoutMs   = 700;
    constexpr int      kPingTries       = 3;
    constexpr int      kCapsFailLimit   = 3;        // an older daemon: stop asking this session
    constexpr uint64_t kSpawnTableMs    = 30000;    // resend the table every 30 s

    constexpr const char* kOffFile   = "t2r-no-dedicated.txt";
    constexpr const char* kPrefFile  = "t2r-dedicated.txt";

    struct Runtime {
        int off = -1;                       // t2r-no-dedicated.txt cached answer
        core::CarrierGate gate;

        std::mutex      regionLock;
        core::Region    regions[core::kMaxRegions]{};
        int             nreg = 0;

        std::atomic<int> busy{0};           // 0xC4 report in flight
        std::atomic<int> fail{0};           // failed 0xC4 requests in a row
        std::atomic<int> noRegion{0};       // the last 0xC5 listed none (or we are off)

        uint64_t nextRegionMs = 0;
        int      seenPref = -1;

        char token[kTokenLen + 1]{};
        bool tokenReady = false;

        // Optional native spawner table (documented residual: no native producer yet).
        core::SpawnRow spawnRows[core::kSpawnWire]{};
        int            spawnN = 0;
        int            spawnMap = -1;
        uint64_t       spawnSentMs = 0;
        int            spawnSentN = -1;
        int            spawnSentMap = -1;
        bool           spawnGapLogged = false;
        uint64_t       spawnEnumMs = 0;      // last world-spawner enumeration

        // op 2 visibility report state.
        uint8_t        spawnBad[core::kSpawnWire]{};   // bad geometry per spawner
        uint64_t       visJobs[core::kSpawnWire]{};    // pending raycast job IDs
        uint8_t        visResult[core::kSpawnWire]{};  // 0=pending,1=seen,2=blocked,3=failed
        int            visPending = 0;                // jobs in flight
        int            visDone = 0;                   // jobs finished this cycle
        uint64_t       spawnVisSentMs = 0;            // last op 2 send time
        int            spawnVisSentN = -1;            // last sent spawner count
        int            spawnVisSentMap = -1;          // last sent map
    } g;

    bool Off()
    {
        if (g.off < 0) {
            g.off = engine::exe_side::Exists(kOffFile) ? 1 : 0;
            if (g.off)
                TO1_LOG("dedicated: off (%s)\n", kOffFile);
        }
        return g.off != 0;
    }

    // t2r-dedicated.txt `pref=0..3` (REGION PREFERENCE when the ext settings row is absent).
    int ReadPref()
    {
        int pref = static_cast<int>(core::Pref::Any);
        if (FILE* f = engine::exe_side::Open(kPrefFile, "r")) {
            char ln[128];
            while (std::fgets(ln, sizeof ln, f)) {
                ln[std::strcspn(ln, "\r\n")] = 0;
                char* v = std::strchr(ln, '=');
                if (v) *v++ = 0;
                if (std::strcmp(ln, "pref") == 0 && v) {
                    const int p = std::atoi(v);
                    if (p >= 0 && p <= static_cast<int>(core::Pref::AsiaPacific))
                        pref = p;
                }
            }
            std::fclose(f);
        }
        return pref;
    }

    bool TokenReady()
    {
        if (g.tokenReady) return true;
        const char* tok = net::account::Token();
        if (!tok || std::strlen(tok) < kTokenLen) return false;
        std::memcpy(g.token, tok, kTokenLen);
        g.token[kTokenLen] = 0;
        g.tokenReady = true;
        return true;
    }

    // ---- region pings -------------------------------------------------------
    void PingRegions(core::Region* regs, int n)
    {
        if (!regs || n <= 0) return;
        net::EnsureWinsock();
        SOCKET s = ::socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
        if (s == INVALID_SOCKET) return;
        DWORD tmo = static_cast<DWORD>(kPingTimeoutMs);
        ::setsockopt(s, SOL_SOCKET, SO_RCVTIMEO, reinterpret_cast<const char*>(&tmo), sizeof tmo);

        for (int r = 0; r < n && r < core::kMaxRegions; ++r) {
            int ms[kPingTries];
            int k = 0;
            for (int i = 0; i < kPingTries; ++i) {
                sockaddr_in a{};
                a.sin_family = AF_INET;
                a.sin_port = ::htons(regs[r].port);
                a.sin_addr.s_addr = regs[r].ip;
                const uint32_t nonce = static_cast<uint32_t>(::engine::frame::Ms())
                    ^ (static_cast<uint32_t>(r) << 24) ^ (static_cast<uint32_t>(i) << 16);
                uint8_t out[5] = {3};
                std::memcpy(out + 1, &nonce, 4);
                const uint64_t t0 = ::engine::frame::Ms();
                if (::sendto(s, reinterpret_cast<const char*>(out), 5, 0,
                        reinterpret_cast<const sockaddr*>(&a), sizeof a) != 5)
                    continue;
                for (;;) {
                    uint8_t in[16];
                    sockaddr_in from{};
                    int fl = sizeof from;
                    const int got = ::recvfrom(s, reinterpret_cast<char*>(in), sizeof in, 0,
                        reinterpret_cast<sockaddr*>(&from), &fl);
                    if (got < 0) break;                    // timeout
                    if (got >= 5 && in[0] == 4 && !std::memcmp(in + 1, &nonce, 4)) {
                        ms[k++] = static_cast<int>(::engine::frame::Ms() - t0);
                        break;
                    }
                    if (::engine::frame::Ms() - t0 > kPingTimeoutMs) break;
                }
            }
            regs[r].ms = core::MedianMs(ms, k);
        }
        ::closesocket(s);
    }

    // One 0xC4 request. Returns >= 0 (region count), -1 (sent, bad/no reply),
    // or -2 (no daemon / no token / short frame).
    int CapsOnce(const core::Region* regs, int n, core::Region* out, int cap,
                 bool canPlay, int pref)
    {
        uint8_t frame[70 + 3 * core::kMaxRegions];
        const int total = core::BuildCapsFrame(g.token, canPlay, regs, n, pref, frame, sizeof frame);
        if (total <= 0) return -2;

        sockaddr_in addr{};
        if (!net::daemon::Addr(&addr)) return -2;

        char rep[3 + 1 + core::kMaxRegions * 19];
        int sent = 0;
        const int got = net::daemon::Rpc(addr, frame, total, rep, static_cast<int>(sizeof rep),
            2500, 2500, 2500, &sent);
        if (!sent) return -2;
        if (got <= 0) return -1;

        const int nr = core::ParseCapsReply(reinterpret_cast<const uint8_t*>(rep), got, out, cap, regs, n);
        if (nr < 0) return -1;
        net::daemon::MarkAlive();
        return nr;
    }

    DWORD WINAPI CapsWorker(LPVOID)
    {
        core::Region current[core::kMaxRegions];
        int cn = 0;
        {
            std::lock_guard<std::mutex> lk(g.regionLock);
            cn = g.nreg;
            std::memcpy(current, g.regions, sizeof current);
        }

        const bool off = Off();
        const bool canPlay = !off;
        const int pref = ReadPref();

        core::Region fresh[core::kMaxRegions];
        int r = CapsOnce(current, cn, fresh, core::kMaxRegions, canPlay, pref);

        if (r == -1 && net::daemon::AliveWithin(30000)) {
            if (g.fail.fetch_add(1) + 1 == kCapsFailLimit)
                TO1_LOG("dedicated: the server does not answer op 0x%02X (older daemon) - not asking again this session\n",
                    static_cast<unsigned>(NetDaemonOp::kDedicatedCaps));
        }
        else if (r >= 0) {
            g.fail.store(0);
            g.noRegion.store(r == 0 || off ? 1 : 0);
            if (r > 0 && !off) {
                PingRegions(fresh, r);
                core::Region merged[core::kMaxRegions];
                const int r2 = CapsOnce(fresh, r, merged, core::kMaxRegions, canPlay, pref);
                if (r2 >= 0) {
                    r = r2;
                    std::memcpy(fresh, merged, sizeof fresh);
                    g.noRegion.store(r == 0 ? 1 : 0);
                }
            }
            {
                std::lock_guard<std::mutex> lk(g.regionLock);
                std::memcpy(g.regions, fresh, sizeof fresh);
                g.nreg = r;
            }
            char where[160] = "";
            size_t o = 0;
            for (int i = 0; i < r; ++i) {
                const core::Region& e = fresh[i];
                o += static_cast<size_t>(std::snprintf(where + o, sizeof where - o,
                    " %u.%u.%u.%u:%u=%ums",
                    core::FirstOctet(e.ip), (e.ip >> 8) & 255u,
                    (e.ip >> 16) & 255u, (e.ip >> 24) & 255u,
                    static_cast<unsigned>(e.port), static_cast<unsigned>(e.ms)));
                if (o + 24 >= sizeof where) break;
            }
            TO1_LOG("dedicated: %d match server region(s)%s\n", r, where);
        }

        g.busy.store(0);
        return 0;
    }

    void RegionTick(uint64_t now)
    {
        if (g.fail.load() >= kCapsFailLimit) return;
        if (net::session::Role() != NetRole::None) return;   // menu only
        if (net::match::Get().InLiveMatch()) return;
        if (!TokenReady()) return;                            // token = the ext's clan_token

        const int pref = ReadPref();
        if (g.seenPref < 0) g.seenPref = pref;
        else if (pref != g.seenPref) {
            g.seenPref = pref;
            g.nextRegionMs = 0;                              // the row changed: report now
        }
        if (now < g.nextRegionMs) return;

        g.nextRegionMs = now + (g.noRegion.load() ? kNoRegionCadence : kRegionCadenceMs);
        int expected = 0;
        if (!g.busy.compare_exchange_strong(expected, 1)) {
            g.nextRegionMs = now + 500;                      // a report is in flight: retry soon
            return;
        }
        HANDLE h = ::CreateThread(nullptr, 0, CapsWorker, nullptr, 0, nullptr);
        if (!h) {
            g.busy.store(0);
            return;
        }
        ::CloseHandle(h);
    }

    // ---- latch --------------------------------------------------------------
    void Latch()
    {
        const NetRole role = net::session::Role();
        if (role == NetRole::None) {
            if (g_ded_latched) {
                if (g_ded)
                    TO1_LOG("dedicated: session over (%d marker / %d repeated carrier States dropped)\n",
                        g.gate.MarkerDrops(), g.gate.RepeatDrops());
                g.gate.Reset();
                g_ded = 0;
                g_ded_latched = 0;
            }
            return;
        }
        if (g_ded_latched) return;

        g_ded_latched = 1;
        g_ded = 0;
        g.gate.Reset();
        if (Off()) return;

        const net::match::MatchInfo& info = net::match::Get().info;
        core::Region snapshot[core::kMaxRegions];
        int nr = 0;
        {
            std::lock_guard<std::mutex> lk(g.regionLock);
            nr = g.nreg;
            std::memcpy(snapshot, g.regions, sizeof snapshot);
        }
        const int r = core::RegionIndex(info.relayIp, info.relayPort, snapshot, nr);
        if (r < 0) {
            TO1_LOG("dedicated: player-hosted session (relay %.15s:%u, %d region(s) known)\n",
                info.relayIp, static_cast<unsigned>(info.relayPort), nr);
            return;
        }

        g_ded = 1;
        if (role == NetRole::Host) {
            // The 0x04 record gave us slot 0, so the game made us host. Join the match
            // server as slot 0 instead (the ext's JoinGameRelay call). Our own copy of the
            // relay ip: JoinGameRelay resets the session first.
            TO1_LOG("dedicated: match server session, region %d (%.15s:%u), record slot %u: "
                "game made us host - joining the match server as slot 0\n",
                r, info.relayIp, static_cast<unsigned>(info.relayPort),
                static_cast<unsigned>(info.yourSlot));
            net::session::JoinGameRelay(info.relayIp, info.relayPort, info.sessionId, 0);
            if (net::session::Role() != NetRole::Client)
                TO1_LOG("dedicated: JoinGameRelay left role %u (relay unreachable?)\n",
                    static_cast<unsigned>(net::session::Role()));
            return;
        }
        TO1_LOG("dedicated: match server session, region %d (%.15s:%u), record slot %u\n",
            r, info.relayIp, static_cast<unsigned>(info.relayPort),
            static_cast<unsigned>(info.yourSlot));
    }

    // ---- spawn reports ------------------------------------------------------
    // The world spawner enumeration (ext SpawnersRefresh): locate
    // to1-spawn-point-1..N through the native spawner-locator seam and read
    // each one's position + facing. Rows stay indexed by spawner number (the
    // op 2 bitmap uses c = 1..n); three misses in a row end the scan.
    void RefreshSpawners(uint64_t now)
    {
        if (now - g.spawnEnumMs < 2000) return;
        g.spawnEnumMs = now;
        const int n = net::match::Get().SpawnCount();
        if (n <= 0) return;
        core::SpawnRow rows[core::kSpawnWire]{};
        int last = 0, miss = 0;
        for (int i = 1; i <= n && i <= core::kSpawnWire && miss < 3; ++i) {
            char nm[32];
            std::snprintf(nm, sizeof nm, "to1-spawn-point-%d", i);
            const uintptr_t loc = LOCATOR::GET_SPAWNER_LOCATOR(SID(nm));
            if (!loc) { ++miss; continue; }
            const Vector3 p = LOCATOR::GET_LOCATOR_POSITION(loc);
            if (!(p.x == p.x) || (p.x == 0.0f && p.y == 0.0f && p.z == 0.0f)) { ++miss; continue; }
            const Quaternion q = LOCATOR::GET_LOCATOR_ROTATION(loc);
            // +z rotated by xyzw (ext: 2(xz + wy), 1 - 2(x^2 + y^2)).
            float fx = 2.0f * (q.x * q.z + q.w * q.y);
            float fz = 1.0f - 2.0f * (q.x * q.x + q.y * q.y);
            const float fl = std::sqrt(fx * fx + fz * fz);
            if (fl > 0.1f && fl == fl) { fx /= fl; fz /= fl; } else { fx = fz = 0.0f; }
            rows[i - 1].pos[0] = p.x; rows[i - 1].pos[1] = p.y; rows[i - 1].pos[2] = p.z;
            rows[i - 1].fwd[0] = fx; rows[i - 1].fwd[1] = fz;
            last = i;
            miss = 0;
        }
        if (last >= 2)
            SetSpawnerTable(rows, last, net::match::Get().MapIndex());
    }

    // op 2 visibility report: kick rays from the local player to each spawner,
    // read results asynchronously, build and send the op 2 frame when complete.
    void RefreshSpawnVis(uint64_t now)
    {
        if (!IsDedicated() || net::session::Role() != NetRole::Client) return;
        if (!net::match::Get().InLiveMatch()) return;
        if (g.spawnN < 2 || g.spawnMap < 0) return;

        const NetPlayer* me = NetPlayers::Local();
        if (!me || !me->hasState) return;

        // Kick rays: one batch per spawner cycle.
        if (g.visPending == 0) {
            const Vector3 from = { me->State().posX, me->State().posY, me->State().posZ };
            int started = 0;
            for (int c = 1; c <= g.spawnN && c <= core::kSpawnWire; ++c) {
                int idx = c - 1;
                if (g.visJobs[idx] != 0 || g.visResult[idx] != 0) continue; // in flight or resolved
                const core::SpawnRow& r = g.spawnRows[idx];
                uint64_t j = engine::raycast::KickWorldRay(from, { r.pos[0], r.pos[1], r.pos[2] });
                if (j) {
                    g.visJobs[idx] = j;
                    ++started;
                } else {
                    g.visResult[idx] = 3; // failed to kick
                }
            }
            g.visPending = started;
            g.visDone = 0;
            if (started == 0) g.visDone = 1;   // all kicks refused: still close the cycle
        }

        // Read pending results.
        int done = 0;
        for (int c = 1; c <= g.spawnN && c <= core::kSpawnWire; ++c) {
            int idx = c - 1;
            if (!g.visJobs[idx]) continue; // no job in flight
            uint64_t j = g.visJobs[idx];
            float t = engine::raycast::RayT(j);
            if (t < 0.0f) continue; // still pending
            if (t >= 0.95f || t == -1.0f)
                g.visResult[idx] = 1; // seen
            else
                g.visResult[idx] = 2; // blocked
            g.visJobs[idx] = 0;
            ++done;
        }
        g.visDone += done;
        g.visPending -= done;

        // All done: build and send op 2.
        if (g.visPending == 0 && g.visDone > 0) {
            uint8_t seen[core::kSpawnBits]{}, pred[core::kSpawnBits]{};
            uint8_t blocked[core::kSpawnBits]{}, bad[core::kSpawnBits]{};
            for (int c = 1; c <= g.spawnN && c <= core::kSpawnWire; ++c) {
                int idx = c - 1;
                int r = g.visResult[idx];
                if (r == 1) { core::SetSpawnBit(seen, c); core::SetSpawnBit(pred, c); }
                else if (r == 2) core::SetSpawnBit(blocked, c);
                else if (r == 3) core::SetSpawnBit(blocked, c); // failed to kick -> treat as blocked
                if (g.spawnBad[idx]) core::SetSpawnBit(bad, c);
            }
            uint8_t out[3 + 4 * core::kSpawnBits];
            const int strat = gameplay::perks::skill_sync::LocalEffectiveLevel(
                gameplay::perks::skill_sync::core::kStrat);
            int len = core::BuildVisibilityReport(static_cast<uint8_t>(g.spawnN),
                static_cast<uint8_t>(strat > 0 ? (strat > 255 ? 255 : strat) : 0),
                seen, pred, blocked, bad, out, static_cast<int>(sizeof out));
            if (len > 0)
                net::session::SendEventRaw(core::kMsgSrvspn, out, static_cast<uint8_t>(len), /*targetSlot=*/0);
            g.spawnVisSentN = g.spawnN;
            g.spawnVisSentMap = g.spawnMap;
            g.spawnVisSentMs = now;
            // Reset for next cycle.
            for (int i = 0; i < g.spawnN && i < core::kSpawnWire; ++i) {
                g.visResult[i] = 0;
                g.visJobs[i] = 0;
            }
            g.visPending = 0;
            g.visDone = 0;
        }
    }

    void SpawnTick(uint64_t now)
    {
        if (!IsDedicated() || net::session::Role() != NetRole::Client) return;
        if (!net::match::Get().InLiveMatch()) return;
        RefreshSpawners(now);
        RefreshSpawnVis(now);
        if (g.spawnN < 2 || g.spawnMap < 0) {
            if (!g.spawnGapLogged) {
                g.spawnGapLogged = true;
                TO1_LOG("dedicated: spawn reports idle - fewer than 2 spawners resolved\n");
            }
            return;
        }
        if (g.spawnN == g.spawnSentN && g.spawnMap == g.spawnSentMap
            && now - g.spawnSentMs < kSpawnTableMs)
            return;

        uint8_t chunk[5 + 9 * 20];
        for (int first = 1; first <= g.spawnN; first += 9) {
            const int len = core::BuildSpawnTableChunk(static_cast<uint8_t>(g.spawnMap),
                g.spawnRows, g.spawnN, first, chunk, sizeof chunk);
            if (len > 0)
                net::session::SendEventRaw(core::kMsgSrvspn, chunk,
                    static_cast<uint8_t>(len), /*targetSlot=*/0);
        }
        g.spawnSentN = g.spawnN;
        g.spawnSentMap = g.spawnMap;
        g.spawnSentMs = now;
    }

} // namespace

    bool CarrierSkip(uint8_t slot, float x, float y, float z, uint32_t seq)
    {
        if (!IsDedicated()) return false;
        return g.gate.ShouldDrop(slot, x, y, z, seq);
    }

    void NoteAccepted(uint8_t slot, uint32_t seq)
    {
        if (IsDedicated()) g.gate.NoteAccepted(slot, seq);
    }

    bool IsDedicated()
    {
        return g_ded != 0 && g_ded_latched != 0;
    }

    constexpr float kDedHostDC = 10.0f;
    constexpr float kDedModTimeout = 5.0f;
    constexpr float kDedHoldFrom = 3.0f;
    constexpr float kDedHoldLogAt = 4.0f;
    static int g_ded_hold_off = -1;
    static void HostHold(void) {
        // The ext holds winmm's short host timeout while the match server is merely quiet
        // by re-stamping the host peer's last-receive field in winmm's peer record. This
        // checkout has no native peer-record writer, so the hold itself cannot run - but
        // the host's silence IS visible natively (the replicated State's packet age), and
        // the same facts are logged here.
        static int on = 0, held = 0, gaveUp = 0, nlog = 0;
        static float maxSil = 0.0f;
        if (g_ded_hold_off < 0) {
            g_ded_hold_off = engine::flag::Present("t2r-no-ded-hold.txt") ? 1 : 0;
            if (g_ded_hold_off) TO1_LOG("dedicated: host hold off (t2r-no-ded-hold.txt)");
        }
        if (g_ded_hold_off || !g_ded || net::session::Role() != NetRole::Client ||
            !net::match::liveness::Live()) { on = 0; return; }
        const float now = static_cast<float>(engine::frame::Ms() / 1000.0);
        float sil = 1e9f;
        for (int s = 0; s < kMaxNetPlayers; ++s) {
            const NetPlayer& p = NetPlayers::BySlot(s);
            if (!p.Exists()) continue;
            const float q = p.SecondsSinceLastPacket(now);
            if (q < sil) sil = q;
        }
        if (sil > 1e8f) { on = 0; return; }
        if (!on) { on = 1; held = gaveUp = 0; maxSil = 0.0f; }
        if (sil < kDedHoldLogAt) {
            if (held && LOGCAP(nlog, 40)) TO1_LOG("dedicated: match server heard again after %.1f s of silence - the match goes on", static_cast<double>(maxSil));
            held = gaveUp = 0; maxSil = 0.0f;
        } else {
            if (sil > maxSil) maxSil = sil;
            if (!held && !gaveUp) {
                held = 1;
                if (LOGCAP(nlog, 40)) TO1_LOG("dedicated: match server quiet %.1f s - winmm's %.0f s host timeout applies natively (no peer-record writer to hold it)", static_cast<double>(sil), static_cast<double>(kDedModTimeout));
            }
        }
    }


    void Tick()
    {
           // the legacy ext owns the dedicated client
        const uint64_t now = ::engine::frame::Ms();
        Latch();
        HostHold();
        SpawnTick(now);
        RegionTick(now);
    }

    void Reset()
    {
        g.gate.Reset();
        g_ded = 0;
        g_ded_latched = 0;
        g.spawnN = 0;
        g.spawnMap = -1;
        g.spawnSentN = -1;
        g.spawnSentMap = -1;
        g.spawnSentMs = 0;
        g.spawnGapLogged = false;
        {
            std::lock_guard<std::mutex> lk(g.regionLock);
            g.nreg = 0;
            std::memset(g.regions, 0, sizeof g.regions);
        }
        g.fail.store(0);
        g.noRegion.store(0);
        g.nextRegionMs = 0;
        g.seenPref = -1;
    }

    void SetSpawnerTable(const core::SpawnRow* rows, int n, int map)
    {
        if (!rows || n <= 0 || map < 0) {
            g.spawnN = 0;
            g.spawnMap = -1;
            return;
        }
        if (n > core::kSpawnWire) n = core::kSpawnWire;
        std::memcpy(g.spawnRows, rows, sizeof(core::SpawnRow) * static_cast<size_t>(n));
        g.spawnN = n;
        g.spawnMap = map;
    }

} // namespace net::match::dedicated
