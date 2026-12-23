// TMessagePanel — pnl_msg panel (vtable 0x622C74, 62 slots): the panel base
// TPanel plus its own fields from +0xF8. Ctor 0x4B6890 and dtor body
// 0x4B69C0 stay on address-named ctor/dtor classes in ui/C_pnl_msg.cpp.
#pragma once
#include "ptrint.h"

#include "Function.hpp"
#include "ui/C_vt621F6C.hpp"

// vtable 0x622C74 (was C_pnl_msg)
class TMessagePanel : public TPanel {
public:
    int field_f8;                 // +0xF8
    unsigned char field_fc;       // +0xFC
    char pad_fd[0x2fc - 0xfd];
    int hasText_2fc;                // +0x2FC has text
    int field_300;                // +0x300
    int field_304;                // +0x304 default 10000
    int msgId_308;                // +0x308 message id
    int msgParam1_30c;                // +0x30C message parameter 1
    int msgParam2_310;                // +0x310 message parameter 2
    unsigned char field_314;      // +0x314
    unsigned char field_315;      // +0x315
    char pad_316[0x324 - 0x316];
    int field_324;                // +0x324 default 2
    int field_328;                // +0x328
    int field_32c;                // +0x32C
    PTRINT gdiObject_330;                // +0x330 GDI object
    PTRINT drawArea_334;                // +0x334 0x208 draw area
    int rect_338;                // +0x338 rect (l, t, r, b)
    int field_33c;                // +0x33C
    int field_340;                // +0x340
    int field_344;                // +0x344
    int savedRect_348[4];             // +0x348 copied rect
    char pad_358[0x368 - 0x358];
    int areaWidth_368;                // +0x368 draw-area width (-1 none)
    int areaHeight_36c;                // +0x36C draw-area height (-1 none)
    int field_370;                // +0x370
    int field_374;                // +0x374
    int field_378;                // +0x378
    int field_37c;                // +0x37C
    int field_380;                // +0x380
    int soundId_384;                // +0x384 sound id (-1 = none)
    char pad_388[4];
    int chainHead_38c;                // +0x38C chain head
    int field_390;                // +0x390
    int field_394;                // +0x394

    TMessagePanel* D_4B69A0(int flags);
    void SetPosition_4B6AA0(int a1, int a2, int a3, int a4);   // slot +0x0C set position/size
    void M_4B6C30(int a, int b, int c);              // +0x324/+0x328/+0x32C
    void GetRect_4B75E0(int* out);
    void SetText_4B7EE0(int a1, int a2, int a3);
    int Get_4B7830();             // +0x300
    void SetInt_4B7840(int v);
};
