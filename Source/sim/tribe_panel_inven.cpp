// TRIBE_Panel_Inven — in-game inventory/resource panel (tpnl_inv). Idle tick at 0x5A6F90.
#include "ptrint.h"
#include "Function.hpp"
#include "crt/crt_callees.hpp"
#include "crt/win32_imports.hpp"
#include "C_tpnl_inv.hpp"
#include "ui/C_vt621F6C.hpp"    // TField20Obj draw area, TPanel parent panel

struct C_tpnl_inv_Res {
    float field_00;                // +0x00
    float field_04;                // +0x04
    float field_08;                // +0x08
    float field_0c;                // +0x0C
    float y_10;                // +0x10
    char pad_14[0x2c - 0x14];
    float field_2c;                // +0x2C
    char pad_30[0x80 - 0x30];
    float field_80;                // +0x80 (0x5A6B60)
    char pad_84[0xe0 - 0x84];
    float field_e0;                // +0xE0
};

struct C_tpnl_inv_Player {
    char pad_00[0xa8];
    C_tpnl_inv_Res* field_a8;      // +0xA8 resource array
};

#include "sim/C_vt62C1E0.hpp"   // folded: G402EC0, PGame_4A7720, C_tpnl_inv_App, T5AB8B0Game, TApp6299, G403490, O5AADG, T498700App

class T5A6B60Obj190 {
public:
    void Draw_51EFF0(TDrawArea* draw, int y, PTRINT x, int a4, int a5);
};

extern int __cdecl sub_5FCE14(char* dst, const char* fmt, ...);   // sprintf
#ifndef MATCHED_NATIVE
extern int (__stdcall *g_iat_SetRect_61C384)(int* rect, int left, int top, int right, int bottom); // SetRect
extern int (__stdcall *g_iat_SetTextAlign_61C090)(void* dc, int align);             // SetTextAlign
#endif

#ifndef MATCHED_NATIVE
// 0x5A68A0 — constructor: panel base (0x4A0270), vtable 0x62BAEC, publish
// itself in g_inventory_panel_75fc5c, clear the cached resources (poll every 500 ms, font
// a3, white text), five empty row rects, base setup 0x4A0460(a1, a2) (failure
// sets +0xDC), track player a4 and load "resico.shp" / "pocap.shp" (each
// dropped again when it did not load).
#include "ui/T51E7F0Entry.hpp"
class C_tpnl_inv_Base {
public:
    C_tpnl_inv_Base();            // 0x4A0270
    ~C_tpnl_inv_Base();
    virtual void Delete_00();
    int M_4A0460(PTRINT a1, PTRINT a2, int a3, int a4, int a5, int a6, int a7);
    char pad_04[0xdc - 4];
    int error_dc;                 // +0xDC setup failed
    char pad_e0[0xf8 - 0xe0];
};
class C_tpnl_inv_5A68A0 : public C_tpnl_inv_Base {
public:
    C_tpnl_inv_5A68A0(PTRINT a1, PTRINT a2, int font, void* player);
    virtual void Delete_00();
    void SetPlayer_5A70E0(void* p);
    TShape* field_f8;       // +0xF8 "resico.shp"
    int player_fc;                 // +0xFC player
    int res_cache_100[7];             // +0x100 cached resources
    unsigned long last_poll_11c;      // +0x11C
    unsigned long poll_interval_120;      // +0x120 poll interval
    int font_124;                // +0x124 font
    int text_color_128;                // +0x128 text colour
    int shadow_color_12c;                // +0x12C shadow colour
    unsigned char row_on_130[7];  // +0x130
    char pad_137;
    unsigned long last_blink_138;      // +0x138
    char blink_13c;               // +0x13C
    char blink_phase_13d;               // +0x13D
    char pad_13e[2];
    int rect_140[5][4];           // +0x140 row rects
    TShape* row_draw_190;      // +0x190 "pocap.shp"
};
extern C_tpnl_inv_5A68A0* g_inventory_panel_75fc5c;

// 0x5A6AC0 — destructor: unpublish g_inventory_panel_75fc5c, free the two shapes, run the
// panel teardown 0x4A03B0, then the panel-base dtor.
#include "ui/T4A03B0.hpp"
class C_tpnl_inv_5A6AC0 : public C_tpnl_inv_Base {
public:
    ~C_tpnl_inv_5A6AC0();
    virtual void Delete_00();
    TShape* field_f8;       // +0xF8
    char pad_fc[0x190 - 0xfc];
    TShape* row_draw_190;      // +0x190
};
#endif

// Scalar deleting destructor wrappers.

class Td5a6ac0 {
public:
    void Other_5a6ac0();
};

// 0x5A6AA0 — store two arguments then vtable call with constant one.
struct VT5A6AA0 {
    char pad_00[0x20];
    void (__stdcall *slot_20)(int a1);
};

// 0x5A73C0 — hit-test the five 0x10-byte row rects at +0x140 (0..4) with the
// rect test helper 0x4A1D50(x,y,rect); return i+0xA8C1 when a3 is set, i+0xA4D9
// otherwise, and 0 when no row is hit.
#include "ui/C_pnl_lst.hpp"   // folded: S4A1D50Fwd


#ifndef MATCHED_NATIVE
MATCH_FUNC(0x5A68A0)
C_tpnl_inv_5A68A0::C_tpnl_inv_5A68A0(PTRINT a1, PTRINT a2, int font, void* player)
{
    g_inventory_panel_75fc5c = this;
    field_f8 = 0;
    last_poll_11c = 0;
    poll_interval_120 = 500;
    player_fc = 0;
    res_cache_100[0] = 0;
    res_cache_100[1] = 0;
    res_cache_100[2] = 0;
    res_cache_100[3] = 0;
    res_cache_100[4] = 0;
    res_cache_100[5] = 0;
    res_cache_100[6] = 0;
    font_124 = font;
    text_color_128 = 0xffffff;
    shadow_color_12c = 0;
    for (int j = 0; j < 7; j++)
        row_on_130[j] = 0;
    last_blink_138 = 0;
    blink_13c = 0;
    blink_phase_13d = 0;
    row_draw_190 = 0;
    for (int i = 0; i < 5; i++)
        g_iat_SetRect_61C384(rect_140[i], 0, 0, 0, 0);
    if (!M_4A0460(a1, a2, 0, 0, 0, 0, 0)) {
        error_dc = 1;
        return;
    }
    SetPlayer_5A70E0(player);
    field_f8 = new TShape("resico.shp", 0xc648);
    if (field_f8 && !field_f8->valid_14) {
        delete field_f8;
        field_f8 = 0;
    }
    row_draw_190 = new TShape("pocap.shp", 0xcf0a);
    if (row_draw_190 && !row_draw_190->valid_14) {
        delete row_draw_190;
        row_draw_190 = 0;
    }
}
#endif

MATCH_FUNC(0x5A6A80)
TRIBE_Panel_Inven* TRIBE_Panel_Inven::D_5A6A80(int flags)
{
    ((Td5a6ac0*)this)->Other_5a6ac0();
    if (flags & 1)
        free_5F90B0(this);
    return this;
}

MATCH_FUNC(0x5A6AA0)
void TRIBE_Panel_Inven::M_5A6AA0(int a1, int a2)
{
    this->text_color_128 = a1;
    this->shadow_color_12c = a2;
    ((TPanel*)this)->SetRedraw_20(1);
}

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x5A6AC0)
C_tpnl_inv_5A6AC0::~C_tpnl_inv_5A6AC0()
{
    g_inventory_panel_75fc5c = 0;
    if (field_f8) {
        delete field_f8;
        field_f8 = 0;
    }
    if (row_draw_190) {
        delete row_draw_190;
        row_draw_190 = 0;
    }
    ((T4A03B0*)this)->Init_4A03B0();
}
#endif

// 0x5A6B60 — tpnl_inv slot +0x30 draw: bail when the draw area, visible or
// active state is missing; draw the parent background rect, pre-hook, then
// with a dc draw the "draw" pass rows (five resource rows at x = xoff+0x4b /
// +0x98 / +0xe5 / +0x132 / +0x17f, y = idx+4, with the +0xF8/0x500 mode
// shifting idx to 6 and xoff to -2). Restore font/align/mode, release the dc,
// then lock "draw2", walk the seven +0x130 row flags through the +0x190 object
// drawing each active row at the shifted x, unlock and post-draw.
// WIP (816 vs 763): logic/offsets/callees decode; only allocation differs - original
// zero=ebx / xoff=ebp (ours zero=ebp / xoff=ebx), idx frame E0 vs E4 and temp E4 vs E0,
// loop i=ebx not eax and switch arms follow that rotation. Tried decl orders/zero local.
// W11: fixed the first/last dc call (0x61C06C SelectClipRgn, was SetBkMode). Root of the
// loop diff: C2 strength-reduces `xoff - 0x4d` into a second IV (ebp) next to xoff (ebx),
// the original keeps one ebp IV with lea per case; that costs i its register. ralog: the
// f10/f2c/f80 pointer temp (prio 114) beats xoff (110) for ebp. Tried a named r pointer,
// `xoff + (-0x4d)`, `continue` per case: no change (160).
// WIP: blk 59 -> 57 via guided_search swap of idx/xoff declaration order;
// blk-near removing xoff_s1 split regressed to 106; guided on blk 57 no gain.
// WIP: 64 instructions differ (blk 57; was blk 59; permute: split reassigned xoff into xoff_s1 in loop, comm swaps additions/!=, duplicated merged case 0 body; cleaned tmp1). Left: register/scheduling differences.
// logic-check 2026-12-16: fields 0/2 = codegen: ours walks two pointers (base and base+0xE7, hence -0x134/-0x9A), the original one (ebp +0xE7/0/-0x4D/+0x9A/+0x4D); same five row offsets per case
// 2026-12-20: the original's loop is `xoff += 0x98` once, then `xoff -= 0x43` per drawn row
// with case 0/1 sharing one body (jump table 0,0,1,2,3,4); written that way (no xoff_s1, fall-
// through case 0) it is 105-113: C2 still strength-reduces xoff+0xE7 into a second IV.
// 2026-12-21 (wave 2): the cap is computed the original's way, `t = (int)(f10 + f2c); a = (int)f80;
// if (a >= t) a = t;` (orig: ftol f80 into eax, cmp with the spilled sum, jl, mov eax,ecx): 57 -> 30.
// Left: only the blink loop (ours a second SR temp for xoff_s1+0xE7, i in ebp; orig i ebx, xoff ebp);
// merged case 0/1, xoff in place, a fresh x local: 40-76.
// 2026-12-21 (wave 5), retested on the 30 base: xoff in place 76 (+ merged 0/1: 73), merged 0/1 only 40,
// continue guards / `xoff = xoff - 0x43` / `+= -0x43` / unsigned i / do-while: 73..74. C2 still
// strength-reduces xoff + K into a second IV in every form.
// 2026-12-22 (wave 7, 30 -> MATCH): the x positions are the DrawRow columns minus 0x43 per drawn
// row, `xoff + K - n * 0x43` with a drawn-row counter n (case 0 falls into case 1). The
// original's `sub ebp,0x43` is C2's strength reduction of `n * 0x43`; an SR temp is not reduced
// again, so the per-case `lea [ebp+K]` stays (a hand-decremented xoff got a second SR IV).
MATCH_FUNC(0x5A6B60)
void TRIBE_Panel_Inven::Draw_5A6B60()
{
#ifndef MATCHED_NATIVE
    if (render_area_20 == 0 || visible_70 == 0 || active_6c == 0)
    {
        need_redraw_38 = 0;
        return;
    }
    if (parent_40 != 0)
        parent_40->DrawBackground_34(rect_24);
    if (player_fc == 0)
    {
        need_redraw_38 = 0;
        return;
    }
    v_028(0);
    int xoff = 0;
    int idx = 0;
    int a;
    int oldFont;
    int oldAlign;
    if (field_f8 != 0 && parent_40->GetWidth_5C07A0() == 0x500)
    {
        idx = 6;
        xoff = -2;
    }
    if (render_area_20->GetDC_45FE50("tpnl_inv::draw") != 0)
    {
        g_iat_SelectClipRgn_61C06C((PTRINT)render_area_20->DC_38, background_mode_8c);
        oldFont = g_iat_SelectObject_61C038(render_area_20->DC_38, font_124);
        oldAlign = g_iat_SetTextAlign_61C090(render_area_20->DC_38, 2);
        g_iat_SetBkMode_61C074((PTRINT)render_area_20->DC_38, 1);
        DrawRow_5A6E80(1, 0x4b + xoff, idx + 4, 1,
                 (int)player_fc->field_a8->field_04, 0);
        DrawRow_5A6E80(0, xoff + 0x98, idx + 4, 1,
                 (int)player_fc->field_a8->field_00, 0);
        DrawRow_5A6E80(2, xoff + 0xe5, idx + 4, 1,
                 (int)player_fc->field_a8->field_0c, 0);
        DrawRow_5A6E80(3, xoff + 0x132, idx + 4, 1,
                 (int)player_fc->field_a8->field_08, 0);
        int t = (int)(player_fc->field_a8->y_10 + player_fc->field_a8->field_2c);
        a = (int)player_fc->field_a8->field_80;
        if (a >= t)
            a = t;
        DrawRow_5A6E80(4, xoff + 0x17f, idx + 4, 2,
                 (int)player_fc->field_a8->field_2c, a);
        g_iat_SelectObject_61C038(render_area_20->DC_38, oldFont);
        g_iat_SetTextAlign_61C090(render_area_20->DC_38, oldAlign);
        g_iat_SelectClipRgn_61C06C((PTRINT)render_area_20->DC_38, 0);
        render_area_20->ReleaseDC_45FEA0("tpnl_inv::draw");
    }
    if (render_area_20->Lock_45FD90("tpnl_inv::draw2", 1) != 0)
    {
        if (blink_13c != 0 && 0 != blink_phase_13d)
        {
            int n = 0;
            for (int i = 0; i < 7; i++)
            {
                if (row_on_130[i] != 0)
                {
                    T5A6B60Obj190* o = (T5A6B60Obj190*)row_draw_190;
                    if (o != 0)
                    {
                        n++;
                        switch (i)
                        {
                        case 0:
                        case 1:
                            o->Draw_51EFF0(render_area_20, xoff + 0x17f - n * 0x43, idx + 4, 0, 0);
                            break;
                        case 2:
                            o->Draw_51EFF0(render_area_20, xoff + 0x98 - n * 0x43, idx + 4, 0, 0);
                            break;
                        case 3:
                            o->Draw_51EFF0(render_area_20, xoff + 0x4b - n * 0x43, idx + 4, 0, 0);
                            break;
                        case 4:
                            o->Draw_51EFF0(render_area_20, xoff + 0x132 - n * 0x43, idx + 4, 0, 0);
                            break;
                        case 5:
                            o->Draw_51EFF0(render_area_20, xoff + 0xe5 - n * 0x43, idx + 4, 0, 0);
                            break;
                        }
                    }
                }
            }
        }
        render_area_20->Unlock_45FE10("tpnl_inv::draw2");
    }
    v_02c();
#endif
}

// 0x5A6E80 — inventory-panel row text (5 resource rows at +0x140, 0x10 bytes
// each): format a4 0 -> " ", 1 -> "%ld"(a5), else "%ld/%d"(a5,a6); draw the
// shadow text at +0x12C then the main text at +0x128, then SetRect the row's
// 16-byte rect at +0x140 + a1*4.
MATCH_FUNC(0x5A6E80)
void TRIBE_Panel_Inven::DrawRow_5A6E80(int a1, int a2, int a3, char a4, int a5, int a6)
{
#ifndef MATCHED_NATIVE
    char buf[0x14];
    a2 += x_0c;
    a3 += y_10;
    if (a4 == 0)
        sub_5FCE14(buf, " ");
    else if (a4 == 1)
        sub_5FCE14(buf, "%ld", a5);
    else
        sub_5FCE14(buf, "%ld/%d", a5, a6);
    g_iat_SetTextColor_61C07C((PTRINT)render_area_20->DC_38, shadow_color_12c);
    g_iat_TextOutA_61C078((PTRINT)render_area_20->DC_38, a2 - 1, a3 + 1, buf, strlen(buf));
    g_iat_SetTextColor_61C07C((PTRINT)render_area_20->DC_38, text_color_128);
    g_iat_TextOutA_61C078((PTRINT)render_area_20->DC_38, a2, a3, buf, strlen(buf));
    g_iat_SetRect_61C384((int*)((char*)this + OFF(TRIBE_Panel_Inven, 0x140, 372)) + a1 * 4, a2 - 0x43, a3, a2 + 2, a3 + 0xf);
#endif
}

// 0x5A6F90 — tpnl_inv idle tick: base idle; while the game runs (state
// 4..7) with a player, toggle the blink phase every 750 ms and, every +0x120
// ms, re-read the player's resources and redraw when any changed.
MATCH_FUNC(0x5A6F90)
int TRIBE_Panel_Inven::HandleIdle_5A6F90()
{
#ifdef MATCHED_NATIVE
    return 0;
#else
    Base_4A1160();
    int s = g_game_6645c4->gameMode_1D8;
    if ((s == 4 || s == 6 || s == 7 || s == 5) && player_fc)
    {
        unsigned long now = timeGetTime();
        if (blink_13c)
        {
            if (blink_phase_13d)
            {
                if (now - last_blink_138 >= 750)
                {
                    blink_phase_13d = 0;
                    last_blink_138 = now;
                    SetRedraw_20(1);
                }
            }
            else if (now - last_blink_138 >= 750)
            {
                blink_phase_13d = 1;
                last_blink_138 = now;
                SetRedraw_20(1);
            }
        }
        if (now - last_poll_11c >= poll_interval_120)
        {
            C_tpnl_inv_Res* r = player_fc->field_a8;
            if (res_cache_100 != r->field_00 || res_cache_104 != r->field_04 ||
                res_cache_108 != r->field_08 || res_cache_10c != r->field_0c ||
                res_cache_110 != r->field_e0 || res_cache_114 != r->field_2c ||
                res_cache_118 != r->y_10)
            {
                Refresh_5A7100();
                SetRedraw_20(1);
            }
            last_poll_11c = now;
        }
    }
    return 0;
#endif
}

// 0x5A70E0 — set the tracked player at +0xFC, refresh the cached resource
// values, then ask the base panel to redraw through v_020 (+0x20 vtable).
MATCH_FUNC(0x5A70E0)
void TRIBE_Panel_Inven::SetPlayer_5A70E0(void* p)
{
    player_fc = (C_tpnl_inv_Player*)p;
    Refresh_5A7100();
    SetRedraw_20(1);
}

// 0x5A7100 — refresh the cached resource values: re-read the player's +0xA8
// resource record seven times (the binary keeps each reload, no cached base)
// into +0x100..+0x118; no player clears the path.
MATCH_FUNC(0x5A7100)
void TRIBE_Panel_Inven::Refresh_5A7100()
{
    if (player_fc == 0)
        return;
    res_cache_100 = player_fc->field_a8->field_00;
    res_cache_104 = player_fc->field_a8->field_04;
    res_cache_108 = player_fc->field_a8->field_08;
    res_cache_10c = player_fc->field_a8->field_0c;
    res_cache_110 = player_fc->field_a8->field_e0;
    res_cache_114 = player_fc->field_a8->field_2c;
    res_cache_118 = player_fc->field_a8->y_10;
}

// 0x5A7180 — vtable slot +0xDC help/tooltip formatter: bail when inactive
// (field_6c) or the point misses the panel (v_0cc(x,y)); x picks one of four
// 55-px columns around field_0c, and each formats that resource amount (the
// player's +0xA8 float record) into *text via the localized 0x1d4ee.. ids,
// then sets *flag = -1 and returns 1.
MATCH_FUNC(0x5A7180)
char TRIBE_Panel_Inven::HelpAt_5A7180(char** text, int* flag, int x, int y)
{
    if (active_6c == 0)
        return 0;
    if (!Contains_CC(x, y))
        return 0;
    if (x < x_0c + 0x37) {
        sub_5FCE14(*text, GetString_4A2180(0x1d4ee), (int)player_fc->field_a8->field_04);
        *flag = -1;
        return 1;
    }
    if (x < x_0c + 0x6e) {
        sub_5FCE14(*text, GetString_4A2180(0x1d4ed), (int)player_fc->field_a8->field_00);
        *flag = -1;
        return 1;
    }
    if (x < x_0c + 0xa5) {
        sub_5FCE14(*text, GetString_4A2180(0x1d4ef), (int)player_fc->field_a8->field_0c);
        *flag = -1;
        return 1;
    }
    sub_5FCE14(*text, GetString_4A2180(0x1d4f0), (int)player_fc->field_a8->field_08);
    *flag = -1;
    return 1;
}

// 0x5A72E0 — toggle one of the seven +0x130 row flags: no-op when the byte
// already matches; otherwise set the flag, recompute blink_13c (1 when the new
// value is on or any other row is on, else 0) and ask redraw through v_020.
// Matched (wave 11): plain if/else with `blink_13c = 1; break;` in the loop and one
// trailing SetRedraw_20(1); the two byte uses of 1 put the constant in edx.
MATCH_FUNC(0x5A72E0)
void TRIBE_Panel_Inven::SetRowFlag_5A72E0(unsigned int a1, char a2)
{
    unsigned char* p = &row_on_130[a1 & 0xff];
    unsigned char v0 = *p;
    if (v0 == (unsigned char)a2)
        return;
    *p = (unsigned char)a2;
    if (a2 == 0) {
        blink_13c = a2;
        for (int i = 0; i < 7; i++) {
            v0 = row_on_130[i];
            if (v0 != 0) {
                blink_13c = 1;
                break;
            }
        }
    } else {
        blink_13c = 1;
    }
    SetRedraw_20(1);
}

// 0x5A7340 — help lookup at (x, y): when the panel is hit (slot +0xCC), the
// row under the point (0x5A73C0 with the game's +0xB48 mode) gives the help
// id (0 when none); the page is the mode, the rest is cleared. Returns 1.
MATCH_FUNC(0x5A7340)
int TRIBE_Panel_Inven::GetHelp_5A7340(int x, int y, int* help, int* a4, int* page, int* id, char* flag, int a8)
{
#ifdef MATCHED_NATIVE
    return 0;
#else
    if (!Contains_CC(x, y))
        return 0;
    int mode = g_game_6645c4->helpMode_B48;
    *page = mode;
    int r = RowAt_5A73C0(x, y, mode);
    *id = r;
    *help = r != -1 ? r : 0;
    *a4 = 0;
    if (flag)
        *flag = 0;
    return 1;
#endif
}

MATCH_FUNC(0x5A73C0)
int TRIBE_Panel_Inven::RowAt_5A73C0(int x, int y, int a3)
{
    int i = 0;
    int* rect = (int*)((char*)this + OFF(TRIBE_Panel_Inven, 0x140, 372));
    for (; i < 5; i++, rect += 4) {
        if (((TListPanel*)this)->M_4A1D50(x, y, rect)) {
            if (a3)
                return i + 0xa8c1;
            return i + 0xa4d9;
        }
    }
    return 0;
}
