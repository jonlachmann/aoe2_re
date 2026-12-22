// basegame_shared2.hpp: TU-local records the files app/basegame.cpp, engine-late/rge_game_world.cpp, gfx/rge_game_info.cpp defined identically (structure pass 5:
// one definition, included where each file had its first copy).
#pragma once

#ifndef MATCHED_NATIVE
// ---- 0x41DE50 / 0x41E070 / 0x41BC80 support (VC6 match path only) ---------
// Layout view of RGE_Base_Game for the three bring-up slots: typed fields at the
// original offsets plus the full 87-slot vtable shape (slot 3 takes an int,
// slot 86 = +0x158), so the bodies read this->field directly and call the
// virtual slots by offset without changing the shared class declaration.
struct Rect16_425750 { int a, b, c, d; };
#endif

#ifndef MATCHED_NATIVE
struct TGuid465 { unsigned long d1; unsigned short d2; unsigned short d3; unsigned char d4[8]; };
#endif
