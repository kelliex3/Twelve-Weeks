#pragma once

#include <algorithm>
#include <cmath>
#include <cstdarg>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <limits>
#include <string_view>

// Pure rules of tools/ext/gearup13.c and the loadout/name helpers it calls in
// tools/ext/t2r-ext.c. The native owner supplies the page stack, widgets,
// clock, locale, the live skill/weapon records and the lobby object; nothing
// here reads the engine, the OS or a file. Tests: mod/tests/gearup13_core_test.cpp.
//
// The pin set is the 2013 one from the ext: seven slots, nine option rows,
// 13 LP, six shipped customs plus at most six created ones, and a 20-letter /
// 38-byte loadout name.

#include "gearup13-core-skills.hpp"
#include "gearup13-core-launcher.hpp"
#include "gearup13-core-loadout.hpp"
#include "gearup13-core-name.hpp"
#include "gearup13-core-view.hpp"
