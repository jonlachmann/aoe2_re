// PalEntry422FF0 — shared declaration (identical copies were in game/C_vt61E15C.cpp, game/free_game.cpp)
#pragma once

// 0x422FF0 — timed palette fade (cdecl; callers in 0x4B9Cxx). Start from
// `src` (or the draw area's current palette via 0x461C70), then loop on
// timeGetTime: percent = elapsed^2 / duration^2 * 100, ramping up when
// fade_in == 1 and down from `duration` otherwise; 0x422E20 blends the
// 256-entry palette toward `target` and 0x461CA0 applies it. Stops after
// the frame that clamps to 100 / 0 (or a non-positive / overrun duration).
#include "gfx/PaletteEntry.hpp"   // folded: T45F5C0Entry, TPalEntry446840, DAPalEntry, PalEntry422FF0, T4B9BB0Rgb, TPalEntry44, TPalEntry49
