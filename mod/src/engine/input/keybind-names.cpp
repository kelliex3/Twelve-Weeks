// Key display names and glyph paths (the pure half of keybind.c). Split from
// keybind.cpp so the binding / gate / tick owner stays short and this table
// module has no engine state at all.

#include "engine/input/keybind.hpp"

#include <windows.h>

#include <cstdio>
#include <cstddef>

namespace engine::keybind {

    namespace {

        struct KeyNameEntry {
            int         vk;
            const char* name;
        };

        constexpr KeyNameEntry kKeyNames[] = {
            { engine::window::kMButton,     "MOUSE 3"      },
            { engine::window::kXButton1,    "MOUSE 4"      },
            { engine::window::kXButton2,    "MOUSE 5"      },
            { engine::window::kRButton,     "MOUSE 2"      },
            { engine::window::kCapital,     "CAPS LOCK"    },
            { engine::window::kSpace,       "SPACE"        },
            { engine::window::kReturn,      "ENTER"        },
            { engine::window::kTab,         "TAB"          },
            { engine::window::kShift,       "SHIFT"        },
            { engine::window::kLShift,      "LEFT SHIFT"   },
            { engine::window::kRShift,      "RIGHT SHIFT"  },
            { engine::window::kControl,     "CTRL"         },
            { engine::window::kLControl,    "LEFT CTRL"    },
            { engine::window::kRControl,    "RIGHT CTRL"   },
            { engine::window::kMenu,        "ALT"          },
            { engine::window::kLMenu,       "LEFT ALT"     },
            { engine::window::kRMenu,       "RIGHT ALT"    },
            { engine::window::kUp,          "UP"           },
            { engine::window::kDown,        "DOWN"         },
            { engine::window::kLeft,        "LEFT"         },
            { engine::window::kRight,       "RIGHT"        },
            { engine::window::kInsert,      "INSERT"       },
            { engine::window::kHome,        "HOME"         },
            { engine::window::kEnd,         "END"          },
            { engine::window::kPrior,       "PAGE UP"      },
            { engine::window::kNext,        "PAGE DOWN"    },
            { engine::window::kNumpad0,     "NUM 0"        },
            { engine::window::kOem3,       "`"            },
            { engine::window::kOemMinus,   "-"            },
            { engine::window::kOemPlus,    "="            },
            { engine::window::kOem4,       "["            },
            { engine::window::kOem6,       "]"            },
            { engine::window::kOem5,       "\\"           },
            { engine::window::kOem1,       ";"            },
            { engine::window::kOem7,       "'"            },
            { engine::window::kOemComma,   ","            },
            { engine::window::kOemPeriod,  "."            },
            { engine::window::kOem2,       "/"            },
        };

        constexpr const char* kDigitNames[10] = {
            "zero", "one", "two", "three", "four",
            "five", "six", "seven", "eight", "nine"
        };

    } // namespace

    void KeyName(int vk, char* out, int n)
    {
        if (!out || n <= 0) return;

        for (const KeyNameEntry& e : kKeyNames) {
            if (e.vk == vk) {
                std::snprintf(out, static_cast<size_t>(n), "%s", e.name);
                return;
            }
        }

        if ((vk >= '0' && vk <= '9') || (vk >= 'A' && vk <= 'Z')) {
            std::snprintf(out, static_cast<size_t>(n), "%c", vk);
            return;
        }

        if (vk >= engine::window::kF1 && vk <= engine::window::kF24) {
            std::snprintf(out, static_cast<size_t>(n), "F%d", vk - engine::window::kF1 + 1);
            return;
        }

        if (vk > engine::window::kNumpad0 && vk <= engine::window::kNumpad9) {
            std::snprintf(out, static_cast<size_t>(n), "NUM %d", vk - engine::window::kNumpad0);
            return;
        }

        char text[48] = "";
        const UINT scan = ::MapVirtualKeyA(static_cast<UINT>(vk), 0 /* MAPVK_VK_TO_VSC */);
        if (scan && ::GetKeyNameTextA(static_cast<LONG>(scan << 16), text, sizeof text) > 0) {
            for (char* p = text; *p; ++p) {
                if (*p >= 'a' && *p <= 'z') *p = static_cast<char>(*p - 32);
            }
            std::snprintf(out, static_cast<size_t>(n), "%s", text);
            return;
        }

        std::snprintf(out, static_cast<size_t>(n), "KEY 0x%02X", vk);
    }

    bool KeyGlyph(int vk, char* out, int n)
    {
        if (!out || n <= 0) return false;

        const char* name = nullptr;
        char one[2] = { 0, 0 };

        // `kb_glyph`; arrows / END / F13+ have no glyph and fall back to key name.
        switch (vk) {
        case engine::window::kSpace:  name = "space";     break;
        case engine::window::kReturn: name = "enter";     break;
        case engine::window::kTab:    name = "tab";       break;
        case engine::window::kEscape: name = "esc";       break;
        case engine::window::kBack:   name = "backspace"; break;
        default:        break;
        }

        if (!name && vk >= 'A' && vk <= 'Z') {
            one[0] = static_cast<char>(vk - 'A' + 'a');
            name = one;
        }

        if (!name && vk >= '0' && vk <= '9') {
            name = kDigitNames[vk - '0'];
        }

        if (!name) return false;

        std::snprintf(out, static_cast<size_t>(n), "pc/html/pc/%s.svg", name);
        return true;
    }

} // namespace engine::keybind
