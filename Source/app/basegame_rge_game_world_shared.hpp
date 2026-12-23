// basegame_rge_game_world_shared.hpp: TU-local records the files app/basegame.cpp, engine-late/rge_game_world.cpp defined identically (structure pass 5:
// one definition, included where each file had its first copy).
#pragma once
#include "ptrint.h"

class T48A410 {
public:
    char pad_00[0x268];
    T48A410(int a1);
    int M_48A6F0(int a1, PTRINT a2, PTRINT a3, int a4, int a5);
};

// 0x41DBA0 — UI theme/text init. WIP success contract.
// 0x422980 — constructor-like method of the 0x12C menu screen object that
// 0x41DBA0 allocates; it zeroes +0x04/+0x2C blocks, builds the 0x198 child at
// +0x128 and seeds the 0x54 block. Still a minimal stub body here (the real
// construction is lifted), but the call shape below is the original ctor call.
class T422980 {
public:
    char pad_00[0x12c];
    T422980(PTRINT a1);
    ~T422980();
};

class T51E7F0 {
public:
    char pad_00[0x1c];
    T51E7F0(char* a1, int a2);
};

class T41E5D0Entry {
public:
    char pad_00[0x20];
    T41E5D0Entry(PTRINT a1, char* a2, int a3);
};

class T41EA60Dialog {
public:
    char pad_00[0x7e4];
    T41EA60Dialog(char* a1);
    int Setup_4B9B60(PTRINT a1, PTRINT a2, int a3, int a4);
};

#ifndef MATCHED_NATIVE
struct TTextMetric41E {
    int height, ascent, descent, intLeading, extLeading, aveWidth, maxWidth,
        weight, overhang, aspX, aspY;
    char first, last, def, brk, italic, under, strike, pitch, charset;
};
#endif

class T422340Screen {
public:
    char pad_00[0x208];
    T422340Screen(char* a1, int a2);
    int M_45FB60(PTRINT a1, int a2, int a3, int a4, int a5);
    void M_45FA20();
};
