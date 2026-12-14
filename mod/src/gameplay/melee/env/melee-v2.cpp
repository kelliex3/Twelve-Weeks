// melee v2 single switch (tools/ext/melee_v2.c transcribed).

#include "gameplay/melee/env/melee-v2.hpp"

#include "engine/core/config/flag.hpp"

namespace gameplay::melee_v2 {

    bool On()
    {
        // `t2r-melee-v1.txt` = old layers back; v2 on when absent.
        return !engine::flag::Present("t2r-melee-v1.txt");
    }

    bool& OnRef()
    {
        static bool s_on = On();
        return s_on;
    }

} // namespace gameplay::melee_v2
