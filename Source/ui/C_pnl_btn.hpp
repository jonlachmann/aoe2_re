// C_pnl_btn — pnl_btn, 63-slot vtable 0x6224E4 (0x622838 for the 0x4B2C00
// subclass), 0x2D4 bytes. The ctor 0x4AF0E0 calls the panel-base ctor
// 0x4A0270: derives from C_vt621F6C (slots 0..60, fields to +0xF8); slots 61/62
// and the fields from +0xF8 are pnl_btn's own. Overrides of base slots are
// plain address-named members (slot 3: 0x4AF9D0, slot 12: 0x4AFAC0).
#pragma once

#include "Function.hpp"
#include "ui/C_vt621F6C.hpp"
#include "ui/T51E7F0Entry.hpp"

class C_pnl_btn : public C_vt621F6C {
public:
    virtual void SetState_F4(short v);        // +0xF4 (slot 61)
    virtual int HitTest_F8(int x, int y);     // +0xF8 (slot 62)

    int field_f8[9];              // +0xF8 per-state notify id 1
    int field_11c[9];             // +0x11C per-state notify id 2
    int field_140;                // +0x140 override notify id 1
    int field_144;                // +0x144 override notify id 2
    int field_148;                // +0x148 state
    int field_14c;                // +0x14C display mode
    int field_150;                // +0x150
    int field_154;                // +0x154
    T51E7F0Entry* field_158[9];   // +0x158 per-state shapes
    short field_17c[9];           // +0x17C per-state shape frame
    char pad_18e[0x190 - 0x18e];
    int field_190;                // +0x190 centre the shape
    int field_194;                // +0x194 shape x offset
    int field_198;                // +0x198 shape y offset
    char pad_19c[0x1a0 - 0x19c];
    int field_1a0;                // +0x1A0
    char* field_1a4[9];           // +0x1A4 per-state text line 1
    char* field_1c8[9];           // +0x1C8 per-state text line 2
    int field_1ec;                // +0x1EC text centre x (-1 = width/2)
    int field_1f0;                // +0x1F0 text centre y (-1 = height/2)
    int field_1f4;                // +0x1F4 font
    char pad_1f8[0x1fc - 0x1f8];
    int field_1fc;                // +0x1FC text height
    short field_200;              // +0x200 state count
    short field_202;              // +0x202
    int field_204;                // +0x204
    void* field_208;              // +0x208 owned block released by 0x4AF270
    char pad_20c[0x210 - 0x20c];
    int field_210;                // +0x210 press time
    int field_214[9];             // +0x214 text colour
    int field_238[9];             // +0x238 shadow colour
    int field_25c[9];             // +0x25C highlight text colour
    int field_280[9];             // +0x280 highlight shadow colour
    int field_2a4;                // +0x2A4
    int field_2a8;                // +0x2A8
    int field_2ac;                // +0x2AC hotkey modifier (shift)
    int field_2b0;                // +0x2B0 hotkey modifier (ctrl)
    int field_2b4;                // +0x2B4 hotkey modifier (alt)
    int field_2b8;                // +0x2B8 bevel style 1..4
    unsigned char field_2bc[6];   // +0x2BC bevel colours
    char pad_2c2[0x2c4 - 0x2c2];
    int field_2c4;                // +0x2C4 active message object
    int field_2c8;                // +0x2C8
    int field_2cc;                // +0x2CC sound id (-1 = none)
    unsigned char field_2d0;      // +0x2D0 keyboard-press enable

    void slot03_4AF9D0(int a, int b, int c, int d); // slot 3 override
    void M_4AF7D0(int a1, int a2, int a3);
    int M_4AF720(short state, int stringId);   // 0x4AF720 (body named C_pnl_pic::M_4AF720)
    void M_4AF490(short n);       // entry count
    void M_4AF4B0(short index, int a2, int a3);
    int M_4AF510(short index, char* text);
    void M_4AF800(int index, int color, int shadow);   // text colours of state index
    void M_4AF830(int index, int color, int shadow);   // highlight colours of state index
    void draw_4AFAC0();           // slot 12 override (pnl_btn::draw)
    void M_4AFAA0();
    void M_4AF620(short index, char* a2, char* a3);
    void M_4AF760(int a1, int a2, int a3);
    void Hook_4B0C30(int a1);     // 0x4B0C30 notify parent / post WM_COMMAND
    void M_4AF870();
    int M_4B0390(int a1, int a2, int a3, int a4, int a5);
    int M_4B0430(int a1, int a2, int a3, int a4);
    int M_4B0590(int a1, int a2, int a3, int a4);
    void M_4B0E30();
    int M_4B03F0(int a1, int a2, int a3, int a4);
    int M_4B04D0(int x, int y, int a3, int a4);
    int M_4B0620(int a1, int a2, int a3, int a4);
    int M_4B06D0(int x, int y, int a3, int a4);
    int M_4B0790(int a1, int a2, int a3, int a4);
    int M_4B0820(int a1, int a2, int a3, int a4, int a5);
    int Key_4B0970(unsigned key, int a2, int alt, int ctrl, int shift);
    void Hook_4B0D30(int a1);
    int M_4B0F00();
    void M_4B0E70();

    void SetInt_4AF350(int v);    // bevel style (+0x2B8)
    void SetInt_4AF860(int v);    // +0x154
    void M_4AF8D0(short v);
    void M_4AF270();              // 0x4AF270 release per-state text lines and +0x208
    int M_4AF8F0(int v);
    int Get_4AF9F0();
    void GetColors_4AFA60(short index, int* color, int* shadow);
    int GetText_4AFA20(short index, char** line1, char** line2);
    void M_4AF980(int disabled);
    void M_4AF400(C_pnl_btn** group, short n);  // 0x4AF400 radio group
    void M_5AED50(int v);         // 0x5AED50 (ret 4)
    void M_4AF4D0(short index, T51E7F0Entry* shape, short frame);   // 0x4AF4D0 state shape
    void M_4B0EE0();
    int M_5C6880(int a, int b, int c, int d);
    int M_4B0AE0(int a1, int a2, int a3, int a4);
    int M_4B0BA0(int x, int y);   // 0x4B0BA0 hit test (body named C_pnl_inp::M_4B0BA0)
    C_pnl_btn* D_4AF250(int flags);   // 0x4AF250 scalar deleting dtor
    C_pnl_btn* D_4B2C20(int flags);   // 0x4B2C20 scalar deleting dtor
    void Set_4AF930(int a, unsigned char b, unsigned char c, unsigned char d, unsigned char e, unsigned char f, unsigned char g);
    int Get_4AFA00();
    int Get_4AFA10();
};
