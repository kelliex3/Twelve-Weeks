#pragma once

#ifdef TO1_DEBUG
    #include <cstdio>
    namespace to1log {
        void Init();
        void Printf(const char* fmt, ...);
    }
    #define TO1_LOG(...) ::to1log::Printf(__VA_ARGS__)
#else
    #define TO1_LOG(...) ((void)0)
#endif

// The ext's log cap (t2r-ext.c): count `c` and answer whether this call is within
// the first `n`. The ext also logs past the cap under g_debug_mode; this tree has
// no such global, so the cap always applies (a TO1_DEBUG build logs up to `n`).
#define LOGCAP(c, n) ((c)++ < (n))
