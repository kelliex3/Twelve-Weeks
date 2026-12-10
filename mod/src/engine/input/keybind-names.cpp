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
            { VK_MBUTTON,     "MOUSE 3"      },
            { VK_XBUTTON1,    "MOUSE 4"      },
            { VK_XBUTTON2,    "MOUSE 5"      },
            { VK_RBUTTON,     "MOUSE 2"      },
            { VK_CAPITAL,     "CAPS LOCK"    },
            { VK_SPACE,       "SPACE"        },
            { VK_RETURN,      "ENTER"        },
            { VK_TAB,         "TAB"          },
            { VK_SHIFT,       "SHIFT"        },
            { VK_LSHIFT,      "LEFT SHIFT"   },
            { VK_RSHIFT,      "RIGHT SHIFT"  },
            { VK_CONTROL,     "CTRL"         },
            { VK_LCONTROL,    "LEFT CTRL"    },
            { VK_RCONTROL,    "RIGHT CTRL"   },
            { VK_MENU,        "ALT"          },
            { VK_LMENU,       "LEFT ALT"     },
            { VK_RMENU,       "RIGHT ALT"    },
            { VK_UP,          "UP"           },
            { VK_DOWN,        "DOWN"         },
            { VK_LEFT,        "LEFT"         },
            { VK_RIGHT,       "RIGHT"        },
            { VK_INSERT,      "INSERT"       },
            { VK_HOME,        "HOME"         },
            { VK_END,         "END"          },
            { VK_PRIOR,       "PAGE UP"      },
            { VK_NEXT,        "PAGE DOWN"    },
            { VK_NUMPAD0,     "NUM 0"        },
            { VK_OEM_3,       "`"            },
            { VK_OEM_MINUS,   "-"            },
            { VK_OEM_PLUS,    "="            },
            { VK_OEM_4,       "["            },
            { VK_OEM_6,       "]"            },
            { VK_OEM_5,       "\\"           },
            { VK_OEM_1,       ";"            },
            { VK_OEM_7,       "'"            },
            { VK_OEM_COMMA,   ","            },
            { VK_OEM_PERIOD,  "."            },
            { VK_OEM_2,       "/"            },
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

        if (vk >= VK_F1 && vk <= VK_F24) {
            std::snprintf(out, static_cast<size_t>(n), "F%d", vk - VK_F1 + 1);
            return;
        }

        if (vk > VK_NUMPAD0 && vk <= VK_NUMPAD9) {
            std::snprintf(out, static_cast<size_t>(n), "NUM %d", vk - VK_NUMPAD0);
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
        case VK_SPACE:  name = "space";     break;
        case VK_RETURN: name = "enter";     break;
        case VK_TAB:    name = "tab";       break;
        case VK_ESCAPE: name = "esc";       break;
        case VK_BACK:   name = "backspace"; break;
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
