// C_cluster_4B7720 — cluster anchored at 0x4B7720 (ui region).
// This TU carries the single byte-verified pointer-deref getter at +0x38C.
#pragma once

#include "Function.hpp"

class C_cluster_4B7720 {
public:
    char pad_000[0x6c];
    int field_6c;
    char pad_070[0xf8 - 0x70];
    int field_f8;                  // +0xF8 message state (1..5)
    char text_fc[0x200];           // +0xFC message text
    int field_2fc;                 // +0x2FC shown
    int field_300;                 // +0x300 timer start (timeGetTime)
    int field_304;                 // +0x304 timer period
    int field_308;                 // +0x308 font
    int field_30c;                 // +0x30C
    int field_310;                 // +0x310
    char pad_314[0x318 - 0x314];
    int field_318;                 // +0x318 colours from the player palette
    int field_31c;                 // +0x31C text colour
    int field_320;                 // +0x320 shadow colour
    char pad_324[0x334 - 0x324];
    int field_334;                 // +0x334 draw area (redraw through 0x4B7850)
    char pad_338[0x370 - 0x338];
    int field_370;                 // +0x370 (cleared by 0x4B70F0)
    int field_374;                 // +0x374
    int field_378;                 // +0x378
    int field_37c;                 // +0x37C
    int field_380;                 // +0x380
    int field_384;                 // +0x384 pending id, -1 = none
    unsigned long field_388;       // +0x388 last 1 s poll time
    void Set_4B6F80(int state, char* text, int color, int shadow, int font,
                    int a6, int a7, int a8, int a9, int a10, int a11);
    int Draw_4B7850();
    int M_4B7650();
    int M_4B7720();
    void M_4B70F0();
    void M_4B7730();
};
