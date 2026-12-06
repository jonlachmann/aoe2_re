// C_tpnl_inv — in-game inventory/resource panel (tpnl_inv). Idle tick at 0x5A6F90.
#include "Function.hpp"

#ifndef MATCHED_NATIVE
extern "C" __declspec(dllimport) unsigned long __stdcall timeGetTime(void);
#endif

struct C_tpnl_inv_Res {
    float field_00;                // +0x00
    float field_04;                // +0x04
    float field_08;                // +0x08
    float field_0c;                // +0x0C
    float field_10;                // +0x10
    char pad_14[0x2c - 0x14];
    float field_2c;                // +0x2C
    char pad_30[0xe0 - 0x30];
    float field_e0;                // +0xE0
};

struct C_tpnl_inv_Player {
    char pad_00[0xa8];
    C_tpnl_inv_Res* field_a8;      // +0xA8 resource array
};

struct C_tpnl_inv_App {
    char pad_00[0x1d8];
    int field_1d8;                 // +0x1D8 game state
};
extern C_tpnl_inv_App* g_tpnl_inv_6645C4;

struct C_tpnl_inv_Draw {
    char pad_00[0x38];
    void* hdc_38;                  // +0x38 cached DC
};

class C_tpnl_inv {
public:
    virtual void v_000();
    virtual void v_004();
    virtual void v_008();
    virtual void v_00c();
    virtual void v_010();
    virtual void v_014();
    virtual void v_018();
    virtual void v_01c();
    virtual void v_020(int a);
    char pad_04[0x0c - 0x04];
    int field_0c;                  // +0x0C x
    int field_10;                  // +0x10 y
    char pad_14[0x20 - 0x14];
    C_tpnl_inv_Draw* field_20;     // +0x20 draw area
    char pad_24[0xfc - 0x24];
    C_tpnl_inv_Player* field_fc;   // +0xFC
    float field_100;               // +0x100 cached resources
    float field_104;               // +0x104
    float field_108;               // +0x108
    float field_10c;               // +0x10C
    float field_110;               // +0x110
    float field_114;               // +0x114
    float field_118;               // +0x118
    unsigned long field_11c;       // +0x11C last poll time
    unsigned long field_120;       // +0x120 poll interval
    int field_124;                 // +0x124
    int field_128;                 // +0x128 text colour (0x5A6E80)
    int field_12c;                 // +0x12C shadow colour (0x5A6E80)
    char pad_130[0x138 - 0x130];
    unsigned long field_138;       // +0x138 last blink time
    char field_13c;                // +0x13C blink enabled
    char field_13d;                // +0x13D blink phase
    void Base_4A1160();
    void Refresh_5A7100();
    void M_5A6E80(int a1, int a2, int a3, char a4, int a5, int a6);
    int HandleIdle_5A6F90();
};

#ifndef MATCHED_NATIVE
extern int __cdecl sub_5FCE14(char* dst, const char* fmt, ...);   // sprintf
extern void (__stdcall *g_61C07C)(void* dc, int color);            // SetTextColor
extern void (__stdcall *g_61C078)(void* dc, int x, int y, const char* text, int len); // TextOutA
extern int (__stdcall *g_61C384)(int* rect, int left, int top, int right, int bottom); // SetRect
#endif

// 0x5A6E80 — inventory-panel row text (5 resource rows at +0x140, 0x10 bytes
// each): format a4 0 -> " ", 1 -> "%ld"(a5), else "%ld/%d"(a5,a6); draw the
// shadow text at +0x12C then the main text at +0x128, then SetRect the row's
// 16-byte rect at +0x140 + a1*4.
MATCH_FUNC(0x5A6E80)
void C_tpnl_inv::M_5A6E80(int a1, int a2, int a3, char a4, int a5, int a6)
{
#ifndef MATCHED_NATIVE
    char buf[0x14];
    a2 += field_0c;
    a3 += field_10;
    if (a4 == 0)
        sub_5FCE14(buf, " ");
    else if (a4 == 1)
        sub_5FCE14(buf, "%ld", a5);
    else
        sub_5FCE14(buf, "%ld/%d", a5, a6);
    g_61C07C(field_20->hdc_38, field_12c);
    g_61C078(field_20->hdc_38, a2 - 1, a3 + 1, buf, strlen(buf));
    g_61C07C(field_20->hdc_38, field_128);
    g_61C078(field_20->hdc_38, a2, a3, buf, strlen(buf));
    g_61C384((int*)((char*)this + 0x140) + a1 * 4, a2 - 0x43, a3, a2 + 2, a3 + 0xf);
#endif
}


// Scalar deleting destructor wrappers.
extern void __cdecl sub_5F90B0(void* p);

class Td5a6ac0 {
public:
    void Other_5a6ac0();
};
class Sd5A6A80 {
public:
    Sd5A6A80* D_5A6A80(int flags);
};

// 0x5A6AA0 — store two arguments then vtable call with constant one.
struct VT5A6AA0 {
    char pad_00[0x20];
    void (__stdcall *slot_20)(int a1);
};
class S5A6AA0 {
public:
    char pad_00[0x128];
    int field_128;                // +0x128
    int field_12c;                // +0x12c
    void M_5A6AA0(int a1, int a2);
};
MATCH_FUNC(0x5A6A80)
Sd5A6A80* Sd5A6A80::D_5A6A80(int flags)
{
    ((Td5a6ac0*)this)->Other_5a6ac0();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}
MATCH_FUNC(0x5A6AA0)
void S5A6AA0::M_5A6AA0(int a1, int a2)
{
    this->field_128 = a1;
    this->field_12c = a2;
    ((VT5A6AA0*)*(void**)this)->slot_20(1);
}

// 0x5A6F90 — tpnl_inv idle tick: base idle; while the game runs (state
// 4..7) with a player, toggle the blink phase every 750 ms and, every +0x120
// ms, re-read the player's resources and redraw when any changed.
MATCH_FUNC(0x5A6F90)
int C_tpnl_inv::HandleIdle_5A6F90()
{
#ifdef MATCHED_NATIVE
    return 0;
#else
    Base_4A1160();
    int s = g_tpnl_inv_6645C4->field_1d8;
    if ((s == 4 || s == 6 || s == 7 || s == 5) && field_fc)
    {
        unsigned long now = timeGetTime();
        if (field_13c)
        {
            if (field_13d)
            {
                if (now - field_138 >= 750)
                {
                    field_13d = 0;
                    field_138 = now;
                    v_020(1);
                }
            }
            else if (now - field_138 >= 750)
            {
                field_13d = 1;
                field_138 = now;
                v_020(1);
            }
        }
        if (now - field_11c >= field_120)
        {
            C_tpnl_inv_Res* r = field_fc->field_a8;
            if (field_100 != r->field_00 || field_104 != r->field_04 ||
                field_108 != r->field_08 || field_10c != r->field_0c ||
                field_110 != r->field_e0 || field_114 != r->field_2c ||
                field_118 != r->field_10)
            {
                Refresh_5A7100();
                v_020(1);
            }
            field_11c = now;
        }
    }
    return 0;
#endif
}

// 0x5A7100 — refresh the cached resource values: re-read the player's +0xA8
// resource record seven times (the binary keeps each reload, no cached base)
// into +0x100..+0x118; no player clears the path.
MATCH_FUNC(0x5A7100)
void C_tpnl_inv::Refresh_5A7100()
{
    if (field_fc == 0)
        return;
    field_100 = field_fc->field_a8->field_00;
    field_104 = field_fc->field_a8->field_04;
    field_108 = field_fc->field_a8->field_08;
    field_10c = field_fc->field_a8->field_0c;
    field_110 = field_fc->field_a8->field_e0;
    field_114 = field_fc->field_a8->field_2c;
    field_118 = field_fc->field_a8->field_10;
}
