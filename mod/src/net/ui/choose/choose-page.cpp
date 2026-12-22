#include "engine/core/math.hpp"
#include "net/ui/choose/choose-internal.hpp"

namespace net::ui::choose {


    uint64_t SidePage() { return engine::widget::PageId("clan-side"); }

    uint64_t SideRoot() { return engine::widget::Page("anim-group.side"); }

    bool SidePageUpInternal()
    {
        return engine::widget::TopPage() == SidePage() && SideRoot() != 0;
    }


    uint64_t W(const char* rel) { return engine::widget::Page(rel); }


    void Vis(const char* rel, bool on)
    {
        const uint64_t w = W(rel);
        if (w) engine::widget::Visible(w, on);
    }

    void Alpha(const char* rel, float a)
    {
        const uint64_t w = W(rel);
        if (w) engine::widget::Alpha(w, ClampA(a));
    }

    void ChA(const char* rel, float a)
    {
        const uint64_t w = W(rel);
        if (w) engine::widget::Alpha(w, std::max(0.003f, ClampA(a)));
    }

    void Piv(const char* rel, float x, float y)
    {
        const uint64_t w = W(rel);
        if (w) engine::widget::Pivot(w, x, y);
    }

    void Scale(const char* rel, float s)
    {
        const uint64_t w = W(rel);
        if (w) engine::widget::Scale(w, s, s);
    }

    void TextRaw(const char* rel, const char* s)
    {
        const uint64_t w = W(rel);
        if (w && s) engine::widget::SetText(w, s);
    }

    void Text(const char* rel, const char* en)
    {
        TextRaw(rel, engine::locale::Tr(en));
    }

    void Image(const char* rel, const char* path)
    {
        const uint64_t w = W(rel);
        if (w && path) engine::widget::SetImage(w, path);
    }

    bool Over(const char* rel, bool arm)
    {
        return engine::widget::MouseOver(W(rel), arm);
    }

    void Sfx(const char* name) { AUDIO::PLAY_SOUND(SID(name)); }


    void PadHint(const char* key, const char* pad, int& dev)
    {
        const int mode = engine::menu_input::PadMode() ? 1 : 0;
        if (dev == mode) return;
        dev = mode;
        Vis(key, mode == 0);
        Vis(pad, mode == 1);
    }


    void SideImages()
    {
        for (int k = 0; k < 2; ++k) {
            char p[96], img[64];
            std::snprintf(img, sizeof img, "streaming/t2r/clan/fig-%s.png", N[k]);
            std::snprintf(p, sizeof p, "anim-group.side.fig%s.fig%sBody", K[k], K[k]);
            Image(p, img);
            std::snprintf(p, sizeof p, "anim-group.side.fig%s.fig%sDim", K[k], K[k]);
            Image(p, img);
            std::snprintf(p, sizeof p, "anim-group.intro.intro%s", K[k]);
            Image(p, img);
            std::snprintf(img, sizeof img, "streaming/t2r/clan/glow-%s.png", N[k]);
            std::snprintf(p, sizeof p, "anim-group.side.fig%s.fig%sGlow", K[k], K[k]);
            Image(p, img);
        }
    }


    void OldFocus(int f)
    {
        for (int k = 0; k < 2; ++k) {
            const bool on = k == f;
            char p[96];
            for (const char* part : { "Glow", "Body" }) {
                std::snprintf(p, sizeof p, "anim-group.side.fig%s.fig%s%s", K[k], K[k], part);
                Vis(p, on);
            }
            std::snprintf(p, sizeof p, "anim-group.side.fig%s.fig%sDim", K[k], K[k]);
            Vis(p, !on);
            std::snprintf(p, sizeof p, "anim-group.side.frame%s", K[k]);
            Vis(p, on);
            std::snprintf(p, sizeof p, "anim-group.side.frameBg%s", K[k]);
            Vis(p, on);
        }
        const int i = std::max(0, f + 1);
        Text("anim-group.side.sideName", SIDE_NAME[i]);
        Text("anim-group.side.sideDesc", SIDE_DESC[i]);
        Text("anim-group.side.sideWarn", g.rc ? kRcNote : kChWarn);
    }

    void ChShow(uint64_t now)
    {
        const bool art = !ArtDisabled();
        Show(g.art, art, now);
        g.payoff = Payoff{};
        g.intro = Intro{};
        Vis("anim-group.side.chIntro", false);
        Vis("anim-group.side.chIntroFade", false);
        Vis("anim-group.side.chArt.chLayers.chDeck", false);
        Vis("anim-group.side.chUi.chChalk", false);
        Vis("anim-group.side.chArt", art);
        Vis("anim-group.side.chUi", art);
        ChiArt(art);
        for (const char* rel : kOld) {
            char p[96];
            std::snprintf(p, sizeof p, "anim-group.side.%s", rel);
            const bool special = !std::strncmp(rel, "glow", 4)
                             || !std::strncmp(rel, "fig", 3)
                             || !std::strncmp(rel, "frame", 5)
                             || !std::strcmp(rel, "sideHintPad");
            Vis(p, art ? false : !special);
        }
        PadHint("anim-group.side.chHint", "anim-group.side.chHintPad", g.hintArt);
        PadHint("anim-group.side.sideHint", "anim-group.side.sideHintPad", g.hintOld);
        if (!art) {
            OldFocus(-1);
            return;
        }
        const char* tm = ArtTest();
        for (int i = 0; i < 5; ++i) {
            char p[64], img[96];
            std::snprintf(p, sizeof p, "anim-group.side.chArt.chLayers.chL%d", i);
            if (!std::strcmp(tm, "ce"))
                std::snprintf(img, sizeof img, "streaming/t2r/clanend/ce-lost-ser-L%d.png", i);
            else if (!std::strcmp(tm, "1080"))
                std::snprintf(img, sizeof img, "streaming/t2r/choose/ce-choose-L%d_1080p.png", i);
            else
                std::snprintf(img, sizeof img, "streaming/t2r/choose/ce-choose-L%d.png", i);
            Image(p, img);
        }
        Image("anim-group.side.chArt.chShade", "streaming/t2r/choose/ch-shade.png");
        Image("anim-group.side.chUi.chLogoW", "streaming/photo-mode/logos/wlf-wolf-logo.png");
        Image("anim-group.side.chUi.chLogoS", "streaming/photo-mode/logos/scar-logo.png");
        Image("anim-group.side.chUi.chTitleLogo", "streaming/t2r/load/tw-title.png");
        Text("anim-group.side.chUi.chWarn", kChWarn);
        char b[128];
        std::snprintf(b, sizeof b, "<font color=\"#9CC4E8\">%s</font>", engine::locale::Tr("WLF"));
        TextRaw("anim-group.side.chUi.chNameW", b);
        std::snprintf(b, sizeof b, "<font color=\"#E8905A\">%s</font>", engine::locale::Tr("SERAPHITES"));
        TextRaw("anim-group.side.chUi.chNameS", b);
        Alpha("anim-group.side.chUi.chTitleLogo", 1.0f);
        g.art.twa = 1.0f;
        g.art.twt = 0;
    }

    void ChiArt(bool on)
    {
        g.intro.artOn = on;
        for (int i = 0; i < 5; ++i) {
            char p[64];
            std::snprintf(p, sizeof p, "anim-group.side.chArt.chLayers.chL%d", i);
            Vis(p, on);
        }
        Vis("anim-group.side.chArt.chShade", on);
        Vis("anim-group.side.chUi", on);
    }

    void FillIntroLines()
    {
        char p[96], c[128];
        for (int k = 0; k < kIN; ++k) {
            std::snprintf(p, sizeof p, "anim-group.side.chIntro.chIntroL%d", k);
            Vis(p, true);
            Piv(p, 1920.0f, static_cast<float>(kLines[k].cy));
            ChA(p, 0.003f);

            std::snprintf(c, sizeof c, "%s.tx", p);
            Vis(c, !kLines[k].logo);
            if (!kLines[k].logo) Text(c, kLines[k].text);
            for (int j = 0; j < kBeatCount; ++j) {
                std::snprintf(c, sizeof c, "%s.b%d", p, j);
                Vis(c, kLines[k].logo);
                if (kLines[k].logo) Text(c, kBeats[j]);
            }
            std::snprintf(c, sizeof c, "%s.lg", p);
            Vis(c, kLines[k].logo);
            if (kLines[k].logo) Image(c, "streaming/t2r/load/tw-title.png");
            std::snprintf(c, sizeof c, "%s.tl", p);
            Vis(c, kLines[k].logo);
            if (kLines[k].logo) Text(c, ".");
        }
    }

    void IntroBegin(uint64_t now, bool allowSkip)
    {
        Intro& i = g.intro;
        i = Intro{};
        i.on = g.art.on && !IntroDisabled();
        if (!i.on) return;
        i.seen = IntroSeen();
        i.skippable = allowSkip && i.seen;
        if (allowSkip && !i.seen)
            TO1_LOG("choose intro: SKIP held back - not watched through on this install (%s)\n", kSeenFile);
        i.t0 = now;
        const char* tm = ArtTest();
        Image("anim-group.side.chArt.chLayers.chDeck",
             !std::strcmp(tm, "1080")
                 ? "streaming/t2r/choose/ce-choose-deck_1080p.png"
                 : !std::strcmp(tm, "ce")
                     ? "streaming/t2r/clanend/ce-lost-ser-L0.png"
                     : "streaming/t2r/choose/ce-choose-deck.png");
        Vis("anim-group.side.chArt.chLayers.chDeck", true);
        Vis("anim-group.side.chIntro", true);
        ChA("anim-group.side.chUi", 0.003f);
        ChA("anim-group.side.chIntro.chIntroSkip", 0.003f);
        Vis("anim-group.side.chIntro.chIntroSkip", i.skippable);
        Text("anim-group.side.chIntro.chIntroSkip.chSkipText", "SKIP");
        Vis("anim-group.side.chIntroFade", false);
        ChiArt(false);
        FillIntroLines();
        // chi_play(CHI_LORE) / chi_play(CHI_TAG) and the per-frame mixer
        // overrides are private-PCM / mixer seams: no native voice here.
    }

    void ChiSkip(uint64_t now)
    {
        Intro& i = g.intro;
        if (!i.on || i.skipping || i.jumped || !i.skippable) return;
        if (IntroElapsed(i, now) >= IntroDropMs()) return;
        i.skipping = true;
        i.skipAt = now;
        Vis("anim-group.side.chIntroFade", true);
        ChA("anim-group.side.chIntroFade", 0.003f);
    }

    void IntroTick(uint64_t now)
    {
        Intro& i = g.intro;
        if (!i.on) return;
        // chi_hold_wanted(): the entry hand-off / TWELVE WEEKS hand-off has
        // no native producer, so the clock starts at once (the ext's cap is
        // 9 s; this owner never holds the tarp).
        int64_t el = IntroElapsed(i, now);
        if (!i.artOn && (el >= kIntroArtMs || i.skipping || i.jumped)) ChiArt(true);

        if (i.skipping && !i.jumped) {
            const float d = static_cast<float>(now - i.skipAt) / kSkipDownMs;
            ChA("anim-group.side.chIntroFade",
                SkipDownAlpha(static_cast<int64_t>(now - i.skipAt)));
            if (d >= 1.0f) {
                i.jumped = true;
                i.t0 = now - static_cast<uint64_t>(IntroUiMs());
                i.skipAt = now;
                el = IntroUiMs();
                Vis("anim-group.side.chIntro", false);
                Vis("anim-group.side.chArt.chLayers.chDeck", false);
            }
        } else if (i.jumped) {
            const float d = static_cast<float>(now - i.skipAt) / kSkipUpMs;
            ChA("anim-group.side.chIntroFade", SkipUpAlpha(static_cast<int64_t>(now - i.skipAt)));
            if (d >= 1.0f) Vis("anim-group.side.chIntroFade", false);
        }
        if (!i.jumped) {
            for (int k = 0; k < kIN && !i.linesOff; ++k) {
                char p[96], c[128];
                std::snprintf(p, sizeof p, "anim-group.side.chIntro.chIntroL%d", k);
                ChA(p, IntroLineAlpha(el, k));
                if (!kLines[k].logo) continue;
                // The logo line's words, logo and tail have their own beats.
                for (int j = 0; j < kBeatCount; ++j) {
                    std::snprintf(c, sizeof c, "%s.b%d", p, j);
                    ChA(c, IntroBeatAlpha(el, j));
                }
                std::snprintf(c, sizeof c, "%s.lg", p);
                ChA(c, IntroLogoAlpha(el));
                std::snprintf(c, sizeof c, "%s.tl", p);
                ChA(c, IntroLogoAlpha(el));
            }
            if (el >= kTextOut + kOutMs2 && !i.linesOff) {
                i.linesOff = true;
                for (int k = 0; k < kIN; ++k) {
                    char p[64];
                    std::snprintf(p, sizeof p, "anim-group.side.chIntro.chIntroL%d", k);
                    Vis(p, false);
                }
            }
            ChA("anim-group.side.chIntro.chIntroSkip",
                IntroSkipAlpha(el, i.skippable));
        }
        if (!i.uiOn && el >= IntroUiMs()) {
            i.uiOn = true;
            if (!i.jumped && !i.seen) {
                SaveIntroSeen();
                i.seen = true;
            }
        }
        ChA("anim-group.side.chUi", IntroUiAlpha(el));
        // chi_audio(), ch_music_hold(), ce_menu_music_hold(): mixer / PCM
        // seams (choose_intro.pcm and choose_music.pcm are private assets).
        const bool done = el >= static_cast<int64_t>(IntroUiMs()) + kUiInMs + 100
                        && IntroCameraYAt(el) <= 0.0f
                        && (!i.jumped || now - i.skipAt >= static_cast<uint64_t>(kSkipUpMs));
        if (done) {
            i.on = false;
            Vis("anim-group.side.chIntro", false);
            Vis("anim-group.side.chArt.chLayers.chDeck", false);
            Vis("anim-group.side.chIntroFade", false);
            Alpha("anim-group.side.chUi", 1.0f);
        }
    }


    void ChalkStart(int side)
    {
        const int other = side ^ 1;
        Vis("anim-group.side.chUi.chChalk", true);
        Piv("anim-group.side.chUi.chChalk", kLogoCX[other], kChalkCy);
        for (int k = 0; k < kChalkN; ++k) {
            char p[64], img[96];
            std::snprintf(p, sizeof p, "anim-group.side.chUi.chChalk.chg%d", k);
            std::snprintf(img, sizeof img, "streaming/t2r/choose/ch-chalkg-%02d.png", k);
            ChA(p, 0.003f);
            Image(p, img);
        }
    }


    void PayoffTick(uint64_t now)
    {
        if (!g.payoff.on) return;
        for (int k = 0; k < kChalkN; ++k) {
            char p[64];
            std::snprintf(p, sizeof p, "anim-group.side.chUi.chChalk.chg%d", k);
            ChA(p, ChalkAlpha(g.payoff, k, now));
        }
        if (PayoffSoundDue(g.payoff, now))
            // The NR wave is a private PCM in the ext; the engine's own SFX
            // approximation is the closest native event.
            Sfx("sfx-rl-hub-interact-map-select");
    }


    void ApplyRamps(uint64_t now)
    {
        const Page& p = g.page;
        const bool fading = p.stage == kFadeOut;
        if (!fading && now - p.enterAt >= kInMs + kStaggerMs + 60) return;
        const float eo = fading ? ExitAmount(p, now) : 1.0f;
        const float bg = fading ? BackgroundOut(p, now) : BackgroundIn(p, now);
        const float ct = ContentIn(p, now) * eo;
        ChA("anim-group.bgDark", bg);
        if (p.stage == kIntro)
            ChA("anim-group.intro", ct);
        else if (fading) {
            ChA("anim-group.side", ct);
            ChA("anim-group.intro", 0.003f);
        }
    }


    void DrawArt(uint64_t now, bool introActive)
    {
        if (!g.art.on || !g.art.shown) return;
        Art& a = g.art;
        const float zt = a.zoom.Val(now);
        const float pan = a.pan.Val(now);
        const float seconds = static_cast<float>(now - a.t0) / 1000.0f;
        const float camY = g.intro.on && !g.intro.jumped
                         ? IntroCameraY(now, g.intro.t0) : 0.0f;

        // The final render-camera track has no native installer. The same
        // authored camera is applied to the five parallax layers instead.
        for (int i = 0; i < 5; ++i) {
            const LayerPose q = LayerAt(i, zt, pan, seconds, camY);
            char p[64];
            std::snprintf(p, sizeof p, "anim-group.side.chArt.chLayers.chL%d", i);
            Scale(p, q.scale);
            Piv(p, q.x, q.y);
        }
        if (g.intro.on && !g.intro.jumped) {
            const LayerPose d = DeckAt(zt, pan, seconds, camY);
            Scale("anim-group.side.chArt.chLayers.chDeck", d.scale);
            Piv("anim-group.side.chArt.chLayers.chDeck", d.x, d.y);
        }
        if (now - g.grainAt >= static_cast<uint64_t>(kGrainMs)) {
            g.grainAt = now;
            g.grain = g.grain * 1664525u + 1013904223u;
            Piv("anim-group.side.chArt.chGrain",
                -512.0f + static_cast<float>((g.grain >> 8) & 511),
                -512.0f + static_cast<float>((g.grain >> 20) & 511));
        }
        const float pa = PayoffTextAlpha(g.payoff, now);
        const LogoPose logoPay = PayoffLogo(g.payoff, now);

        // Camp names: small under the logo -> the big title, dipping in the
        // middle of a switch so the two never touch.
        const float p0 = a.name[0].Val(now), p1 = a.name[1].Val(now);
        const bool both = p0 > 0.02f && p0 < 0.98f && p1 > 0.02f && p1 < 0.98f;
        for (int k = 0; k < 2; ++k) {
            const float t = a.name[k].Val(now);
            const float x = kLogoCX[k] + (kBigX - kLogoCX[k]) * t;
            const float y = kTabY + (kBigY - kTabY) * t;
            const float sc = kTabK + (1.0f - kTabK) * t;
            char p[64];
            std::snprintf(p, sizeof p, "anim-group.side.chUi.chName%d", k);
            Piv(p, x, y);
            Scale(p, sc);
            const float dip = both ? ::engine::math::Abs(2.0f * t - 1.0f) : 1.0f;
            ChA(p, dip * ((g.payoff.on && k == g.payoff.side) ? pa : 1.0f));
        }
        // Description + warning: out fast, text swapped, in once the name
        // has arrived. The overview hover uses the same path.
        const int tg = a.focus >= 0 ? a.focus
                     : (!g.payoff.on && a.hov >= 0 ? a.hov : -1);
        if (tg != g.descTgt) {
            g.descTgt = tg;
            g.descTAt = now;
        }
        float u = static_cast<float>(now - g.descTAt);
        float da = 0.0f;
        if (tg >= 0) {
            if (a.descFor != tg) {
                if (a.descFor >= 0 && u < kFadeOutMs)
                    da = 1.0f - u / kFadeOutMs;
                else {
                    Text("anim-group.side.chUi.chDesc", SIDE_DESC[tg + 1]);
                    a.descFor = tg;
                }
            }
            if (a.descFor == tg) {
                // A hovered camp's text is already up when it becomes the
                // focus: do not restart the name + fade-in deadline.
                if (g.wasTg == tg && g.wasFocus < 0 && a.focus == tg) {
                    const uint64_t lead = static_cast<uint64_t>(kNameMs + kFadeInMs);
                    g.descTAt = now > lead ? now - lead : 0;
                    u = static_cast<float>(now - g.descTAt);
                }
                g.wasTg = tg;
                g.wasFocus = a.focus;
                da = u < kNameMs ? 0.0f : Ease((u - kNameMs) / kFadeInMs);
            }
        } else if (a.descFor >= 0) {
            da = u < kFadeOutMs ? 1.0f - u / kFadeOutMs : 0.0f;
            if (da <= 0.0f) a.descFor = -1;
        }
        ChA("anim-group.side.chUi.chDesc", da * pa);
        ChA("anim-group.side.chUi.chWarn", da * pa);
        if (g.payoff.on) {
            ChA("anim-group.side.chUi.chHint", pa);
            ChA("anim-group.side.chUi.chHintPad", pa);
            ChA("anim-group.side.chUi.chSelIcon", pa);
            ChA("anim-group.side.chUi.chSelText", pa);
        }
        const float twa = TitleAmount(a, now, a.descFor, introActive);
        Alpha("anim-group.side.chUi.chTitleLogo", Ease(twa));

        for (int k = 0; k < 2; ++k) {
            const float h = a.hl[k ^ 1].Val(now) * (a.focus < 0 && !g.payoff.on ? 1.0f : 0.0f);
            char p[64];
            std::snprintf(p, sizeof p, "anim-group.side.chArt.chDim%d", k);
            ChA(p, h * kHlDim);
        }
        if (!g.payoff.on) {
            const float sa = a.focus < 0 ? 0.35f : (a.selHov ? 1.0f : 0.85f);
            ChA("anim-group.side.chUi.chSelIcon", sa);
            ChA("anim-group.side.chUi.chSelText", sa);
            Text("anim-group.side.chUi.chHint", a.focus < 0 ? kHintOver : kHintFocus);
        }
        for (int k = 0; k < 2; ++k) {
            float l = a.logo[k].Val(now) * (1.0f + kHlLogo * a.hl[k].Val(now));
            char p[64];
            std::snprintf(p, sizeof p, "anim-group.side.chUi.chLogo%d", k);
            if (g.payoff.on && k == g.payoff.side) {
                l *= logoPay.scale;
                Piv(p, kLogoCX[k], kLogoY - logoPay.rise);
            }
            Scale(p, l);
            const float la = a.focus >= 0 && a.focus != k
                            ? 0.6f + 0.35f * a.hl[k].Val(now) : 1.0f;
            ChA(p, la);
        }
        const int64_t el = g.intro.on ? IntroElapsed(g.intro, now) : INT64_MAX;
        float brand = 0.0f;
        if (g.intro.on && !g.intro.jumped)
            brand = el < IntroDropMs() ? 1.0f
                 : 1.0f - static_cast<float>(el - IntroDropMs()) / kBrandOutMs;
        ChA("anim-group.side.sideBrand", brand);

        PadHint("anim-group.side.chHint", "anim-group.side.chHintPad", g.hintArt);
        // ch_vox_tick(), ch_music_hold(), ch_amb_tick(), ce_img_tick():
        // private PCM / mixer / deferred-image seams. No native producer;
        // sfx-cycle on a focus switch is the engine-SFX approximation.
    }


    void GlowTick(uint64_t now)
    {
        const float dt = g.glAt && now - g.glAt < 200
                        ? static_cast<float>(now - g.glAt) / 1000.0f : 0.016f;
        const float step = dt / 0.3f;
        g.glAt = now;
        for (int k = 0; k < 2; ++k) {
            const float target = (g.page.stage == kPick || g.page.stage == kCrossfade)
                                && k == (g.art.on ? g.art.focus : g.page.focus) ? 1.0f : 0.0f;
            const float d = target - g.gl[k];
            g.gl[k] += d > step ? step : (d < -step ? -step : d);
            char p[64];
            std::snprintf(p, sizeof p, "anim-group.side.glow%d", k ? 'S' : 'W');
            ChA(p, SideEase(g.gl[k]));
        }
    }


    void FillIntroCard(const net::clan::State& c)
    {
        const int st = (c.st == 2 || c.st == 3) ? c.st : 0;
        Text("anim-group.intro.introText", INTRO_TEXT[st]);
        if (st) {
            char b[200];
            const int days = std::min(c.day, 83);
            std::snprintf(b, sizeof b,
                "DAYS SURVIVED: %d (WEEK %d)\nMOST SURVIVORS: %d\nCLANS SURVIVED: %d  CLANS LOST: %d",
                days, st == 3 ? 12 : days / 7, c.mx, c.rw, c.rl);
            TextRaw("anim-group.intro.introTitle", st == 3
                ? "<font color=\"#5dc0dc\">YOUR CLAN SURVIVED</font>"
                : "<font color=\"#e04848\">YOUR CLAN IS GONE</font>");
            TextRaw("anim-group.intro.introStats", engine::locale::Tr(b));
            Text("anim-group.intro.introNextText", "START A NEW CLAN");
        } else {
            TextRaw("anim-group.intro.introTitle", "");
            TextRaw("anim-group.intro.introStats", "");
            Text("anim-group.intro.introNextText", "NEXT");
        }
    }


    void RcNote()
    {
        if (!g.rc) return;
        Text("anim-group.side.chUi.chWarn", kRcNote);
        Text("anim-group.side.sideWarn", kRcNote);
    }


    void ConfirmSelect(uint64_t now)
    {
        const int side = g.art.on ? g.art.focus : g.page.focus;
        if (side < 0) return;
        if (g.page.ceTest && g.art.on && g.page.stage == kPick) {
            // A demo over a living clan plays the payoff but sends no side.
            Confirm(g.page, side, g.art.on, true, now);
            StartPayoff(g.payoff, side, g.art.on, now);
            ChalkStart(side);
            return;
        }
        if (!SendSide(side)) {
            TO1_LOG("choose: 0xE4 side=%d failed (no daemon reply)\n", side + 1);
            return;
        }
        Sfx("sfx-select");
        g.sideWaitUntil = now + 8000;  // no re-push while the reply is in flight
        Confirm(g.page, side, g.art.on, false, now);
        if (g.art.on) {
            StartPayoff(g.payoff, side, true, now);
            ChalkStart(side);
        }
        TO1_LOG("choose: side %s chosen%s\n", SIDE_NAME[side + 1],
                g.rc ? " (one-time re-choice: the clan keeps its progress)" : "");
    }



    bool ArtDisabled()  { return engine::flag::Present("t2r-no-choose-art.txt"); }

    bool IntroDisabled() { return engine::flag::Present("t2r-no-choose-intro.txt"); }

    const char* ArtTest()
    {
        static char tm[16];
        static uint64_t chk = 0;
        const uint64_t now = engine::frame::T60();
        if (!chk || now - chk > 180) {  // 3 s of wall time, as ch_art_test()
            chk = now;
            tm[0] = 0;
            if (FILE* f = engine::exe_side::Open("t2r-choose-art-test.txt", "r")) {
                if (std::fscanf(f, "%15s", tm) != 1) tm[0] = 0;
                std::fclose(f);
            }
        }
        return tm;
    }
} // namespace net::ui::choose
