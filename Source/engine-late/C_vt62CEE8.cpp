// C_vt62CEE8 — the diam_map-derived minimap with vtable 0x62CEE8 (between the
// RGE diam_map 0x61E9CC and the game minimap 0x62C634, sim/C_diam_map.cpp,
// whose ctor 0x5C3170 calls 0x5DE810 as its base init). Ctor body 0x5DE810,
// deleting dtor 0x5DE830, slot 12 draw 0x5DED00 (inherited by 0x62C634).
// Bodies moved out of free_engine-late.cpp under their raw views.
#include "Function.hpp"
#ifndef MATCHED_NATIVE
extern "C" __declspec(dllimport) unsigned long __stdcall timeGetTime(void);
#endif
#include "sim/C_vt62C1E0.hpp"   // game object g_6645c4

// 0x5DE810 — constructor body of the 0x62CEE8 minimap (between the RGE
// diam_map 0x61E9CC and the game minimap 0x62C634): RGE init 0x443970,
// install vtable 0x62CEE8, clear +0xC4.
class S5DE810 {
public:
    int vtbl_00;                  // +0x00
    char pad_04[0xc4 - 4];
    int field_c4;                 // +0xC4
    void Init_443970();
    S5DE810* Init_5DE810();
};
MATCH_FUNC(0x5DE810)
S5DE810* S5DE810::Init_5DE810()
{
    Init_443970();
    vtbl_00 = 0x62cee8;
    field_c4 = 0;
    return this;
}

// 0x5DE830 — scalar deleting destructor: dtor body 0x5C3200, then free.
extern int __cdecl sub_5F90B0(int a1);
extern void __cdecl sub_5F90B0(void* p);   // overload: pointer callers

class Td5c3200 {
public:
    void Other_5c3200();
};
class Sd5DE830 {
public:
    Sd5DE830* D_5DE830(int flags);
};
MATCH_FUNC(0x5DE830)
Sd5DE830* Sd5DE830::D_5DE830(int flags)
{
    ((Td5c3200*)this)->Other_5c3200();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

// 0x62CEE8 minimap input slots 28..45 (mouse down/move/up over the diamond).
// One local view: panel base slots 0..60, RGE diam_map 61..66, own 67..69.
#ifndef MATCHED_NATIVE
struct V62CEE8_Cfg {
    char pad_00[0x8e0];
    short mode_8e0;               // +0x8E0 (2 selects the alternate paths below)
};
struct V62CEE8_Tile;
class V62CEE8_Player {
public:
#define V4(n) virtual void v##n##_0(); virtual void v##n##_1(); virtual void v##n##_2(); virtual void v##n##_3();
    V4(0) V4(1) V4(2) V4(3) V4(4) V4(5) V4(6) V4(7) V4(8) V4(9) V4(10)
    virtual void v44();
    virtual unsigned char Cmd_B4(int a, float x, float y);        // +0xB4
    virtual unsigned char Cmd_B8(int a, float x, float y);        // +0xB8
    virtual unsigned char Cmd_BC(int a, float x, float y);        // +0xBC
    V4(12) virtual void v52(); virtual void v53(); virtual void v54();
    virtual void Goto_DC(float x, float y, float z);              // +0xDC
    void M_4AD800();
};
class V62CEE8 {
public:
    V4(0) V4(1) V4(2) V4(3) V4(4) V4(5) V4(6) V4(7) V4(8) V4(9) V4(10) V4(11) V4(12)
    V4(13) V4(14) V4(15)
#undef V4
    virtual void v64(); virtual void v65(); virtual void v66();
    virtual int Slot67(int x, int y);                             // +0x10C
    virtual void Slot68(int x, int y);                            // +0x110
    virtual void Slot69(int x, int y);                            // +0x114
    char pad_04[0xf0 - 4];
    unsigned char b_f0;           // +0xF0
    char pad_f1[0xfc - 0xf1];
    V62CEE8_Player* player_fc;    // +0xFC
    char pad_100[0x158 - 0x100];
    int f_158;                    // +0x158 drag in progress
    int MouseDown_4A16C0(int button, int x, int y, int ctrl, int shift);
    void CaptureMouse_4A1C70();
    void Hook_4A1CD0();
    int Pick_445560(int x, int y, short* col, short* row, V62CEE8_Tile** tile);
    void M_4456A0(int x, int y);
    void M_445750(int x, int y);
    void Release_4457F0();
    int Slot28_5DE850(int button, int x, int y, int ctrl, int shift);
    int Slot37_5DE8A0(int x, int y, int c, int d);
    int Slot39_5DE970(int x, int y, int c, int d);
    int Slot40_5DE9E0(int x, int y, int c, int d);
    int Slot42_5DEB00(int x, int y, int c, int d);
    int Slot45_5DEB80(int x, int y, int c, int d);
    int Slot67_5DED30(int x, int y);
    int Slot68_5DEDC0(int x, int y);
    int Slot69_5DEE60(int x, int y);
};
static inline V62CEE8_Cfg* Cfg62CEE8() { return (V62CEE8_Cfg*)g_6645c4->field_24; }

// 0x5DE850 — slot 28 mouse down: only over a map tile, then the panel base.
MATCH_FUNC(0x5DE850)
int V62CEE8::Slot28_5DE850(int button, int x, int y, int ctrl, int shift)
{
    short col, row;
    V62CEE8_Tile* tile;
    if (!Pick_445560(x, y, &col, &row, &tile))
        return 0;
    return MouseDown_4A16C0(button, x, y, ctrl, shift);
}

// 0x5DE8A0 — slot 37: in game modes 4..7, 0x4456A0 at the point when cfg
// +0x8E0 == 2 outside the 0x6D/0x6F/0x82..0x88 screens, else capture the mouse.
MATCH_FUNC(0x5DE8A0)
int V62CEE8::Slot37_5DE8A0(int x, int y, int c, int d)
{
    if (!g_6645c4->Hook_41F660(0)) {
        int mode = g_6645c4->field_1D8;
        if (mode == 4 || mode == 6 || mode == 7 || mode == 5) {
            int st = g_6645c4->field_1DC;
            if (st != 0x6f && st != 0x6d && st != 0x82 && st != 0x83 && st != 0x84
                && st != 0x85 && st != 0x86 && st != 0x87 && st != 0x88
                && Cfg62CEE8()->mode_8e0 == 2) {
                M_4456A0(x, y);
                return 1;
            }
            if (mode == 4 || mode == 6 || mode == 7)
                CaptureMouse_4A1C70();
            return 1;
        }
    }
    return 0;
}

// 0x5DE970 — slots 39/44: release a held drag when blocked, else drag (0x445750).
MATCH_FUNC(0x5DE970)
int V62CEE8::Slot39_5DE970(int x, int y, int c, int d)
{
    int mode = g_6645c4->field_1D8;
    if (mode == 4 || mode == 6 || mode == 7 || mode == 5) {
        if (g_6645c4->Hook_41F660(0)) {
            if (f_158)
                Release_4457F0();
            else
                Hook_4A1CD0();
            return 0;
        }
        if (f_158) {
            M_445750(x, y);
            return 1;
        }
    }
    return 0;
}

// 0x5DE9E0 — slot 40: end a drag, else act on the picked tile by game
// screen (0: slot 67 unless cfg +0x8E0 == 2, 4: slot 68, 5: slot 69).
MATCH_FUNC(0x5DE9E0)
int V62CEE8::Slot40_5DE9E0(int x, int y, int c, int d)
{
    int mode = g_6645c4->field_1D8;
    if (mode == 4 || mode == 6 || mode == 7 || mode == 5) {
        if (f_158) {
            Release_4457F0();
            return 1;
        }
        Hook_4A1CD0();
        short col, row;
        V62CEE8_Tile* tile;
        if (!g_6645c4->Hook_41F660(0) && g_6645c4->field_1D8 != 5
            && Pick_445560(x, y, &col, &row, &tile)) {
            switch (g_6645c4->field_1DC) {
            case 5:
                Slot69(x, y);
                return 1;
            case 4:
                Slot68(x, y);
                return 1;
            case 0:
                if (Cfg62CEE8()->mode_8e0 != 2 && Slot67(x, y))
                    return 1;
                break;
            }
        }
    }
    return 0;
}

// 0x5DEB00 — slot 42: 0x4456A0 at the point unless cfg +0x8E0 == 2, where
// game modes 4/6/7 capture the mouse instead.
MATCH_FUNC(0x5DEB00)
int V62CEE8::Slot42_5DEB00(int x, int y, int c, int d)
{
    if (!g_6645c4->Hook_41F660(0)) {
        int mode = g_6645c4->field_1D8;
        if (mode == 4 || mode == 6 || mode == 7 || mode == 5) {
            if (Cfg62CEE8()->mode_8e0 == 2) {
                if (mode == 4 || mode == 6 || mode == 7)
                    CaptureMouse_4A1C70();
            } else {
                M_4456A0(x, y);
            }
            return 1;
        }
    }
    return 0;
}

// 0x5DEB80 — slot 45: end a drag; with +0xF0 in 1..2 and cfg +0x8E0 == 2 on
// screen 0 either slot 67 (d == 0) or player +0xDC at the picked tile centre;
// otherwise game slot 4 (screen != 0) or player 0x4AD800.
MATCH_FUNC(0x5DEB80)
int V62CEE8::Slot45_5DEB80(int x, int y, int c, int d)
{
    int mode = g_6645c4->field_1D8;
    if (mode == 4 || mode == 6 || mode == 7 || mode == 5) {
        if (f_158) {
            Release_4457F0();
            return 1;
        }
        Hook_4A1CD0();
        if (g_6645c4->Hook_41F660(0))
            return 0;
        if (b_f0 == 1 || b_f0 == 2) {
            if (Cfg62CEE8()->mode_8e0 == 2) {
                if (!g_6645c4->field_1DC && g_6645c4->field_1D8 != 5) {
                    if (!d) {
                        if (Slot67(x, y))
                            return 1;
                    } else {
                        short col, row;
                        V62CEE8_Tile* tile;
                        if (Pick_445560(x, y, &col, &row, &tile))
                            player_fc->Goto_DC((float)col + 0.5f, (float)row + 0.5f, 1.0f);
                        return 1;
                    }
                }
            } else if (g_6645c4->field_1D8 != 7) {
                if (g_6645c4->field_1DC) {
                    g_6645c4->slot_004(0, 0);
                    return 0;
                }
                player_fc->M_4AD800();
            }
        }
    }
    return 0;
}
#endif

// 0x5DED00 — game minimap (vtable 0x62C634) slot 12: diam_map::draw 0x444370
// timed into app stat 7.
class Sd5DED00 {
public:
    void Draw_444370();
    void Draw_5DED00();
};
MATCH_FUNC(0x5DED00)
void Sd5DED00::Draw_5DED00()
{
#ifndef MATCHED_NATIVE
    unsigned long t0 = timeGetTime();
    Draw_444370();
    g_6645c4->Add_41C800(7, timeGetTime() - t0);
#endif
}

#ifndef MATCHED_NATIVE
extern int g_6542c0;

// 0x5DED30 — slot 67: player command +0xBC at the centre of the picked tile.
MATCH_FUNC(0x5DED30)
int V62CEE8::Slot67_5DED30(int x, int y)
{
    if (!g_6542c0)
        return 0;
    int r = 0;
    short col, row;
    V62CEE8_Tile* tile;
    if (Pick_445560(x, y, &col, &row, &tile))
        r = player_fc->Cmd_BC(r, (float)col + 0.5f, (float)row + 0.5f);
    return r;
}

// 0x5DEDC0 — slot 68: player command +0xB4 at the picked tile, then game slot 4.
MATCH_FUNC(0x5DEDC0)
int V62CEE8::Slot68_5DEDC0(int x, int y)
{
    if (!g_6542c0)
        return 0;
    int r = 0;
    short col, row;
    V62CEE8_Tile* tile;
    if (Pick_445560(x, y, &col, &row, &tile))
        r = player_fc->Cmd_B4(r, (float)col + 0.5f, (float)row + 0.5f);
    g_6645c4->slot_004(0, 0);
    return r;
}

// 0x5DEE60 — slot 69: player command +0xB8 at the picked tile, then game slot 4.
MATCH_FUNC(0x5DEE60)
int V62CEE8::Slot69_5DEE60(int x, int y)
{
    if (!g_6542c0)
        return 0;
    int r = 0;
    short col, row;
    V62CEE8_Tile* tile;
    if (Pick_445560(x, y, &col, &row, &tile))
        r = player_fc->Cmd_B8(r, (float)col + 0.5f, (float)row + 0.5f);
    g_6645c4->slot_004(0, 0);
    return r;
}
#endif
