namespace ui {

        float TextWidth(const char *, float);
        uint64_t W(const char *);
        void Alpha(const char *, float);
        void Bar(const char *, float, float, float, float);
        void Fit(const char *, const char *, float, float);
        void Image(const char *, const char *);
        void Pivot(const char *, float, float);
        void RawText(const char *, const char *);
        void Rule(const char *, float, float, float, float);
        void Scale(const char *, float, float);
        void Sfx(const char *);
        void Text(const char *, const char *);
        void Vis(const char *, bool);

} // namespace ui

namespace detail {

    using namespace net::ui::customize::core;

        struct Runtime {
            Profile p{};
            // the small bool sets as bitfields
            struct Flags {
                uint32_t loaded : 1, on : 1, closing : 1, quiet : 1, tipUp : 1,
                         zoom : 1, netDirty : 1, cineWas : 1;
                uint32_t hvBack : 1, hvSel : 1, hvSw : 1, hvF : 1, hvB : 1,
                         hvQ : 1, hvE : 1, hvCh : 1, hvZm : 1, hvTip : 1, hvUo : 1;
            } bits{};
            // the held-key latches stay plain bools: the engine input helpers
            // take them by reference (a bitfield cannot bind)
            struct Held {
                bool up = true, down = true, left = true, right = true,
                     sel = true, back = true, esc = true, prev = true,
                     next = true, act = true, q = true, e = true, f = true,
                     c = true, ins = true, z = true, r3 = true, u = true,
                     l3 = true, way = true;
            } held{};
            uint64_t enterMs = 0, showAt = 0, openAt = 0, lastWayIn = 0;
            uint64_t msgUntil = 0, denyUntil = 0, lastTop = 0;
            uint64_t backFrame = 0, matchPopAt = 0;
            uint64_t matchPoppedTop = 0;
            uint64_t key = 0;
            uint32_t gen = 0;       // bumped on progress changes (ext g_cz_gen)
            uint64_t tUp = ~uint64_t{ 0 }, tDown = ~uint64_t{ 0 };
            uint64_t tLeft = ~uint64_t{ 0 }, tRight = ~uint64_t{ 0 };
            int fac = 0, cat = CZ_TORSO;
            int foc[CZ_NCAT]{}, off[CZ_NCAT]{};
            int hvCard = -1, hvTab = -1;
            float zoomU = 1.0f;
            uint8_t counter = 0;
            uint64_t lightRepAt = 0;
            char msg[128]{};
        };
        static_assert(sizeof(Runtime::Flags) <= 4, "flags bits");
        inline Runtime g;
        constexpr uint64_t kDenyMs = 480, kNoteMs = 2500;

        bool Disabled();
        bool MenuIdle(uint64_t);
        int CurrentFaction();
        void ApplyChange();
        void Deny(uint64_t);
        void LoadOnce();
        void Note(const char *, uint64_t);
        void ResetHeld();
        void SaveImpl();
        void SendIfDirty(uint64_t);

} // namespace detail
