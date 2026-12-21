#pragma once

#include "engine/core/math.hpp"
#include "sid/sid.hpp"
#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstring>

// Pure layout / tuning / timing rules for tools/ext/customize_stage.c (build
// 191). The native owner in customize-stage.cpp owns the engine effects; every
// decision that can be checked without an engine stays here and is tested by
// mod/tests/customize_stage_core_test.cpp.

#include "customize-stage-core-types.hpp"
#include "customize-stage-core-rules.hpp"
#include "customize-stage-core-parse.hpp"
