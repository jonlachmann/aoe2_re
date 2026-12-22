// CfgApp.hpp: TU-local records the files app/basegame.cpp, engine-late/rge_game_world.cpp, gfx/rge_game_info.cpp defined identically (structure pass 5:
// one definition, included where each file had its first copy).
#pragma once

#ifndef MATCHED_NATIVE
struct CfgApp {
    char pad0[0x410]; int hInstance_410;
    char pad1[0x878 - 0x414]; char opt_878; char pad1b[3]; int f87c;
    char pad2[0x88c - 0x880]; int f88c;
    char pad3[0x8a8 - 0x890]; int f8a8;
    char pad4[0x8cc - 0x8ac]; int scroll_8cc; int maxStep_8d0; int stepDiv_8d4;
    char pad5[0x8e0 - 0x8d8]; short mode_8e0;
    char pad6[0x8f4 - 0x8e2]; int width_8f4; short w8f8; short w8fa; int height_8fc;
    Rect16_425750 r900;
    char pad7[0xd44 - 0x910]; char path_d44[0xf4e - 0xd44];
    char name_f4e[0x105]; char name_1053[0x105]; char name_1158[0x20a];
    char name_1362[4];
};
#endif
