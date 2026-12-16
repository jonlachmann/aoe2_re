// C_tpnl_tim — in-game timer/clock panel (tpnl_tim). Idle tick at 0x5ACC70.
#include "Function.hpp"

#ifndef MATCHED_NATIVE
extern "C" __declspec(dllimport) unsigned long __stdcall timeGetTime(void);
#endif

#include "sim/C_tpnl_tim.hpp"
#include "sim/S5AGetBulk.hpp"

// Scalar deleting destructor wrappers.
extern void __cdecl sub_5F90B0(void* p);
// 0x4D6FC0 — choose the timer text color pair for a color selector value.
extern "C" void __cdecl sub_4D6FC0(int v, int* color, int* shade);
extern unsigned long (__stdcall *g_61C3C8)();

// Helpers for 0x5AC4A0 (same panel draw-device shapes as 0x4B6AA0).
struct S5AC4Area20 {
    int field_00;                  // +0x00
    char pad_04[0x14];
    int field_18;                  // +0x18 width
};
class S5AC4Draw {
public:
    void Destroy_45FA20();
};
class S5AC4Area208 {
public:
    S5AC4Area208(char* name, int a2);
    char pad_00[0x208];
};
class S5AC4Effect {
public:
    int M_45FB60(int a1, int a2, int a3, int a4, int a5);
};
struct S5AC4Rect {
    int x_0, y_4, w_8, h_c;
};
extern int (__stdcall *g_61C098)(void* a1);
extern int (__stdcall *g_61C088)(int a1, int a2, int a3, int a4);
extern void* __cdecl sub_5F8F60(int n);

#ifndef MATCHED_NATIVE
// 0x5AC2E0 — constructor: panel base (0x4A0270), vtable 0x62BEF0, font
// record 0xB, white text, timer state cleared, the three -1 sentinels, then
// the base setup 0x4A0460(a1, a2); a failed setup sets +0xDC.
#include "sim/C_vt62C1E0.hpp"
class C_tpnl_tim_Base {
public:
    C_tpnl_tim_Base();            // 0x4A0270
    ~C_tpnl_tim_Base();
    virtual void vslot_00();
    int M_4A0460(int a1, int a2, int a3, int a4, int a5, int a6, int a7);
    char pad_04[0x80 - 4];
    int field_80;                 // +0x80
    char pad_84[0xdc - 0x84];
    int field_dc;                 // +0xDC setup failed
    char pad_e0[0xf8 - 0xe0];
};
struct T5AC2E0Rect {
    int x, y, w, h;
};
class C_tpnl_tim_5AC2E0 : public C_tpnl_tim_Base {
public:
    C_tpnl_tim_5AC2E0(int a1, int a2);
    virtual void vslot_00();
    int field_f8;                 // +0xF8 font
    int field_fc;                 // +0xFC color
    int field_100;                // +0x100
    int field_104;                // +0x104
    int field_108;                // +0x108
    int field_10c;                // +0x10C
    int field_110;                // +0x110
    int field_114;                // +0x114
    int field_118;                // +0x118
    int field_11c;                // +0x11C
    int field_120;                // +0x120
    int field_124;                // +0x124
    int field_128;                // +0x128
    char pad_12c[4];
    int field_130;                // +0x130
    int field_134;                // +0x134
    int field_138;                // +0x138
    char pad_13c[0x15c - 0x13c];
    T5AC2E0Rect rect_15c;         // +0x15C
    int field_16c;                // +0x16C
    int field_170;                // +0x170
    int field_174;                // +0x174
};
#pragma intrinsic(memset)
MATCH_FUNC(0x5AC2E0)
C_tpnl_tim_5AC2E0::C_tpnl_tim_5AC2E0(int a1, int a2)
{
    field_80 = 0;
    field_f8 = *(int*)g_6645c4->Font_41F6A0(0xb);
    field_fc = 0xffffff;
    field_100 = 0;
    field_104 = 0;
    field_10c = 0;
    field_108 = 0;
    field_110 = 0;
    memset(&rect_15c, 0, sizeof(rect_15c));
    field_130 = -1;
    field_170 = -1;
    field_174 = -1;
    field_114 = 0;
    field_118 = 0;
    field_11c = 0;
    field_120 = 0;
    field_124 = 0;
    field_128 = 0;
    field_138 = 0;
    field_16c = 0;
    field_134 = 0;
    if (!M_4A0460(a1, a2, 0, 0, 0, 0, 0))
        field_dc = 1;
}
#pragma function(memset)
#endif

class Td5ac410 {
public:
    void Other_5ac410();
};
MATCH_FUNC(0x5AC3F0)
C_tpnl_tim* C_tpnl_tim::D_5AC3F0(int flags)
{
    ((Td5ac410*)this)->Other_5ac410();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

#ifndef MATCHED_NATIVE
// 0x5AC410 — destructor: release the old draw handle (0x61C098) and free the
// owned 0x208 draw area, then the panel-base dtor.
class C_tpnl_tim_5AC410 : public C_tpnl_tim_Base {
public:
    ~C_tpnl_tim_5AC410();
    virtual void vslot_00();
    char pad_f8[0x134 - 0xf8];
    int field_134;                // +0x134
    S5AC4Draw* field_138;         // +0x138
};
MATCH_FUNC(0x5AC410)
C_tpnl_tim_5AC410::~C_tpnl_tim_5AC410()
{
    if (field_134) {
        g_61C098((void*)field_134);
        field_134 = 0;
    }
    S5AC4Draw* d = field_138;
    if (d) {
        d->Destroy_45FA20();
        sub_5F90B0(d);
        field_138 = 0;
    }
}
#endif

// 0x5AC4A0 — vtable +0x0C: configure the timer panel's rect, cull the old draw
// area and create the 0x208 one, then copy the rect or clear the two sentinels
// and notify slot +0x20. Same panel body shape as 0x4B6AA0 on C_pnl_msg.
MATCH_FUNC(0x5AC4A0)
void C_tpnl_tim::SetPosSize_5AC4A0(int a1, int a2, int a3, int a4)
{
    SetPosSize_4A0630(a1, a2, a3, a4);
    int old;
    S5AC4Area208* p;
    if (width_14 <= edge_x_170 && height_18 <= edge_y_174 &&
        edge_x_170 + a1 < ((S5AC4Area20*)render_area_20)->field_18)
        goto tail;
    if (old_draw_134 != 0) {
        g_61C098((void*)old_draw_134);
        old_draw_134 = 0;
    }
    old = draw_area_138;
    if (old != 0) {
        ((S5AC4Draw*)old)->Destroy_45FA20();
        sub_5F90B0((void*)old);
        draw_area_138 = 0;
    }
    p = new S5AC4Area208((char*)0x65D2B0, 0);
    draw_area_138 = (int)p;
    ((S5AC4Effect*)p)->M_45FB60(((S5AC4Area20*)render_area_20)->field_00, width_14, height_18, 0, 0);
    edge_x_170 = width_14;
    edge_y_174 = height_18;
    rect_x_13c = 0;
    rect_y_140 = 0;
    rect_w_144 = width_14 - 1;
    rect_h_148 = height_18 - 1;
    old_draw_134 = g_61C088(0, 0, rect_w_144, rect_h_148);
tail:
    if (draw_area_138 != 0) {
        *(S5AC4Rect*)&rect_14c = *(S5AC4Rect*)&rect_x_13c;
    } else {
        edge_x_170 = -1;
        edge_y_174 = -1;
    }
    need_restore_f7 = 1;
    SetRedraw_20(1);
}

// 0x5AC630 — refresh the player array pointer and the start timestamp.
MATCH_FUNC(0x5AC630)
void C_tpnl_tim::Refresh_5AC630()
{
    clock_118 = (C_tpnl_tim_Clock*)(*(void**)((char*)g_tpnl_tim_6645C4 + 0x41c));
    start_time_120 = g_61C3C8();
}

// 0x5AC660 — select the display mode and player index: refresh +0x104/+0x11C,
// derive the color pair, set the icon state, notify slots and redraw.
MATCH_FUNC(0x5AC660)
void C_tpnl_tim::SetPlayer_5AC660(int mode, int index)
{
#ifndef MATCHED_NATIVE
    if (display_mode_104 == mode && (player_11c == 0 || player_11c->field_9c == index))
        return;
    display_mode_104 = mode;
    if (index > 0)
        player_11c = clock_118->field_4c[index];
    else
        player_11c = 0;
    if (player_11c != 0)
        sub_4D6FC0(player_11c->field_158->field_4, &color_fc, &shade_100);
    else
    {
        color_fc = 0xffffff;
        shade_100 = 0;
    }
    if (display_mode_104 == 1 || display_mode_104 == 2)
        icon_state_10c = 1;
    else
        icon_state_10c = 2;
    if (display_mode_104 == 0)
        SetActive_14(0);
    else
        SetActive_14(1);
    SetRedraw_20(1);
    parent_40->SetRedraw_20(1);
    slot_19();
#endif
}

MATCH_FUNC(0x5AC760)
int S5AGetBulk::Get_5AC760()
{
    return *(int*)((char*)this + 0x104);
}

#ifndef MATCHED_NATIVE
#include "gfx/TDrawArea.hpp"
#include "engine-late/C_vt62D238.hpp"
extern "C" __declspec(dllimport) int __stdcall SelectClipRgn(void* dc, void* rgn);
extern "C" __declspec(dllimport) void* __stdcall SelectObject(void* dc, void* obj);
extern "C" __declspec(dllimport) int __stdcall SetBkMode(void* dc, int mode);
extern "C" __declspec(dllimport) unsigned long __stdcall SetTextColor(void* dc, unsigned long c);
extern "C" __declspec(dllimport) int __stdcall SetRect(int* r, int l, int t, int rr, int b);
extern "C" __declspec(dllimport) int __stdcall DrawTextA(void* dc, const char* s, int n, int* r,
                                                       unsigned fmt);
extern int __cdecl sub_5FCE14(char* dst, const char* fmt, ...);   // sprintf

// 0x5AC770 — tpnl_tim::draw: re-render the text image when the value, mode
// or icon state changed, then blit the cached image (+0x138) or draw the text
// straight into the panel DC with a 4-way shadow.
// WIP (1168 vs 1158): only the shadow-rect setup differs: the original computes
// r = (width-2)+l and b = (height-2)+t as `sub reg,2; add reg,l` (width loaded
// straight into eax), ours folds both into `lea r,[w+l-2]` (2 bytes shorter;
// tried l/t/r/b spellings, named width locals, increments; same code), plus
// one lea/push order in the 2nd DrawTextA. `goto done` on both early exits
// fixed the Blt arg registers (round-robin). W8: `r = w - 2; r += l;`, b-first
// order, `w + l - 2`: VC6 still folds to lea.
WIP_FUNC(0x5AC770)
void C_tpnl_tim::Draw_5AC770()
{
    if (!render_area_20 || !visible_70 || !active_6c)
        return;
    field_e4++;
    slot_10(0);
    if (icon_state_10c == 1)
        draw_value_12c = cur_value_124;
    else
        draw_value_12c = (unsigned)(cur_value_124 + 4) / 5 * 5;
    if (draw_area_138 && (draw_value_12c != shown_draw_130 || display_mode_104 != shown_mode_108 ||
                          icon_state_10c != shown_icon_110 || need_restore_f7))
    {
        Render_5ACDD0();
        if (need_restore_f7)
        {
            need_restore_f7 = 0;
            goto done;
        }
    }
    if (cached_16c && draw_area_138)
    {
        ((TDrawArea*)draw_area_138)->SetMode_460EC0(1, 1);
        ((TDrawArea*)draw_area_138)->Blt_460880((TDrawArea*)render_area_20, rect_15c.x, rect_15c.y,
                                                rect_14c, 1);
        ((TDrawArea*)draw_area_138)->SetMode_460EC0(0, 1);
        goto done;
    }
    if (g_6645c4->world_41C->game_speed_24 == 1.5)
    {
        __asm nop
    }
    if (render_area_20->GetDC_45FE50("tpnl_tim::draw"))
    {
        char buf[256];
        unsigned fmt;
        SelectClipRgn(render_area_20->dc_38, (void*)clip_rgn_8c);
        void* oldFont = SelectObject(render_area_20->dc_38, (void*)font_f8);
        SetBkMode(render_area_20->dc_38, 1);
        if (icon_state_10c == 1)
        {
            int s = cur_value_124;
            int m = 0;
            int h = 0;
            if (s > 59)
            {
                m = s / 60;
                s -= m * 60;
                if (m > 59)
                {
                    h = m / 60;
                    m -= h * 60;
                }
            }
            sub_5FCE14(buf, "%02ld:%02ld:%02ld (%3.1f)", h, m, s,
                       (double)g_6645c4->world_41C->game_speed_24);
            fmt = 0x20;
        }
        else
        {
            int v = (unsigned)(cur_value_124 + 4) / 5 * 5;
            switch (display_mode_104)
            {
            default:
                sub_5FCE14(buf, GetString_4A2180(0x2c24), v / 10);
                break;
            case 6:
                sub_5FCE14(buf, GetString_4A2180(0x2c27), v / 10);
                break;
            case 5:
                sub_5FCE14(buf, GetString_4A2180(0x2c26), v / 10);
                break;
            case 4:
                sub_5FCE14(buf, GetString_4A2180(0x2c25), v / 10);
                break;
            }
            fmt = 0x22;
        }
        SetTextColor(render_area_20->dc_38, shade_100);
        int rc[4];
        int l = rect_l_90 + 1;
        int t = rect_t_94 + 1;
        int r = width_14 - 2 + l;
        int b = height_18 - 2 + t;
        SetRect(rc, l - 1, t - 1, r - 2, b - 2);
        DrawTextA(render_area_20->dc_38, buf, -1, rc, fmt);
        SetRect(rc, l - 1, t + 1, r - 2, b);
        DrawTextA(render_area_20->dc_38, buf, -1, rc, fmt);
        SetRect(rc, l + 1, t - 1, r, b - 2);
        DrawTextA(render_area_20->dc_38, buf, -1, rc, fmt);
        SetRect(rc, l + 1, t + 1, r, b);
        DrawTextA(render_area_20->dc_38, buf, -1, rc, fmt);
        SetTextColor(render_area_20->dc_38, color_fc);
        SetRect(rc, l, t, r - 1, b - 1);
        DrawTextA(render_area_20->dc_38, buf, -1, rc, fmt);
        SelectObject(render_area_20->dc_38, oldFont);
        SelectClipRgn(render_area_20->dc_38, 0);
        render_area_20->ReleaseDC_45FEA0("tpnl_tim::draw");
    }
done:
    slot_11();
}
#endif

// 0x5ACC00 — the panel's current rect: the copied timer rect (+0x15C) once
// its draw area exists and the panel is drawable, else the base rect (+0x90).
MATCH_FUNC(0x5ACC00)
void C_tpnl_tim::GetRect_5ACC00(C_tpnl_tim_Rect* out)
{
    if (draw_area_138 && render_area_20 && visible_70 && active_6c)
        *out = rect_15c;
    else
        *out = *(C_tpnl_tim_Rect*)&rect_l_90;
}

// 0x5ACC70 — tpnl_tim idle tick: base idle, compute the value for the mode
// (+0x104) into +0x124, and redraw self and +0x40 when it changed.
MATCH_FUNC(0x5ACC70)
int C_tpnl_tim::HandleIdle_5ACC70()
{
#ifdef MATCHED_NATIVE
    return 0;
#else
    M_4A1160();
    switch (display_mode_104)
    {
    case 0:
        return 0;
    case 1:
        cur_value_124 = (timeGetTime() - start_time_120) / 1000;
        break;
    case 2:
        cur_value_124 = clock_118->field_10 / 1000;
        break;
    case 3:
        cur_value_124 = (int)clock_118->field_210;
        break;
    case 4:
        if (player_11c)
        {
            int v;
            g_tpnl_tim_6645C4->GetBounds_422290(player_11c->field_9c, &v);
            cur_value_124 = v;
        }
        else
            cur_value_124 = 0;
        break;
    case 5:
        if (player_11c && player_11c->field_1670 != -1.0f)
            cur_value_124 = (int)player_11c->field_1670;
        else
            cur_value_124 = 0;
        break;
    case 6:
        if (player_11c && player_11c->field_166c != -1.0f)
            cur_value_124 = (int)player_11c->field_166c;
        else
            cur_value_124 = 0;
        break;
    }
    if (cur_value_124 != shown_value_128)
    {
        SetRedraw_20(1);
        parent_40->SetRedraw_20(1);
        shown_value_128 = cur_value_124;
    }
    return 0;
#endif
}

#ifndef MATCHED_NATIVE
// 0x5ACDD0 — tpnl_tim::render_to_image_buffer: draw the timer text (with
// the game speed name, or "%3.1f" above 2.0) into the owned image buffer
// (+0x138) with a 4-way shadow, then record the blit rects and the state
// that was rendered.
// WIP (183): the game-speed chain now lays out like the original (W9-3: a
// `num` flag set by the > 2.0 arm, then `if (!num) lookup; else sprintf;`;
// VC6 jump-threads the flag away). Left: r = (width-2)+1 is `sub 2; inc` in the
// original (ours folds to dec; `l + (w-2)`, `l + w - 2` same), ours CSEs r-2 /
// b-2 into stack temps across the SetRect calls (orig recomputes the leas),
// fmt/r swap edi/ebp, and the frame slots (orig id 0x10, rc 0x14, oldFont
// 0x24, speed 0x28; ours speed 0x14, rc 0x1c, oldFont 0x2c) differ.
// WIP: 139 instructions differ (was 146; permute: reordered rc/id declarations, if->ternary for Get9A9_4217B0, swapped rect_14c[3] store with rect_15c x/y stores; cleaned ternary parens). Left: register/scheduling differences.
WIP_FUNC(0x5ACDD0)
int C_tpnl_tim::Render_5ACDD0()
{
    int rc[4];
    int id;
    void* oldFont;
    double speed;
    char speedText[52];
    char buf[256];
    unsigned fmt;
    if (!draw_area_138)
        return 0;
    id = 0;
    ((TDrawArea*)draw_area_138)->Fill_460360(&rect_x_13c, 1);
    if (!((TDrawArea*)draw_area_138)->GetDC_45FE50((int)"tpnl_tim::render_to_image_buffer"))
        return 0;
    ((TDrawArea*)draw_area_138)->SetClipRect_460660(&rect_x_13c);
    SelectClipRgn((void*)((TDrawArea*)draw_area_138)->DC_38, (void*)old_draw_134);
    oldFont = SelectObject((void*)((TDrawArea*)draw_area_138)->DC_38, (void*)font_f8);
    SetBkMode((void*)((TDrawArea*)draw_area_138)->DC_38, 1);
    if (icon_state_10c == 1)
    {
        int s = cur_value_124;
        int m = 0;
        int h = 0;
        int num = 0;
        if (s > 59)
        {
            m = s / 60;
            s -= m * 60;
            if (m > 59)
            {
                h = m / 60;
                m -= h * 60;
            }
        }
        if (g_6645c4->world_41C->game_speed_24 == 1.0)
            id = 0x332d;
        else if (g_6645c4->world_41C->game_speed_24 == 1.5)
            id = 0x332e;
        else if (g_6645c4->world_41C->game_speed_24 == 2.0)
            id = 0x332f;
        else if ((speed = g_6645c4->world_41C->game_speed_24) > 2.0)
            num = 1;
        if (!num)
            Hook_4A2140(id, speedText, 0x32);
        else
            sub_5FCE14(speedText, "%3.1f", speed);
        g_6645c4->Get9A9_4217B0() ? sub_5FCE14(buf, "%02ld:%02ld:%02ld (%s) (%s)", h, m, s, speedText,
                       GetString_4A2180(g_6645c4->Get9BE_4219E0() + 0x2bd0)) : sub_5FCE14(buf, "%02ld:%02ld:%02ld (%s)", h, m, s, speedText);
        fmt = 0x20;
    }
    else
    {
        int v = (unsigned)(cur_value_124 + 4) / 5 * 5;
        switch (display_mode_104)
        {
        default:
            sub_5FCE14(buf, GetString_4A2180(0x2c24), v / 10);
            break;
        case 6:
            sub_5FCE14(buf, GetString_4A2180(0x2c27), v / 10);
            break;
        case 5:
            sub_5FCE14(buf, GetString_4A2180(0x2c26), v / 10);
            break;
        case 4:
            sub_5FCE14(buf, GetString_4A2180(0x2c25), v / 10);
            break;
        }
        fmt = 0x22;
    }
    SetTextColor((void*)((TDrawArea*)draw_area_138)->DC_38, shade_100);
    int l = 1;
    int t = 1;
    int r = width_14 - 2 + l;
    int b = height_18 - 2 + t;
    SetRect(rc, l - 1, t - 1, r - 2, b - 2);
    DrawTextA((void*)((TDrawArea*)draw_area_138)->DC_38, buf, -1, rc, fmt);
    SetRect(rc, l - 1, t + 1, r - 2, b);
    DrawTextA((void*)((TDrawArea*)draw_area_138)->DC_38, buf, -1, rc, fmt);
    SetRect(rc, l + 1, t - 1, r, b - 2);
    DrawTextA((void*)((TDrawArea*)draw_area_138)->DC_38, buf, -1, rc, fmt);
    SetRect(rc, l + 1, t + 1, r, b);
    DrawTextA((void*)((TDrawArea*)draw_area_138)->DC_38, buf, -1, rc, fmt);
    SetTextColor((void*)((TDrawArea*)draw_area_138)->DC_38, color_fc);
    SetRect(rc, l, t, r - 1, b - 1);
    DrawTextA((void*)((TDrawArea*)draw_area_138)->DC_38, buf, -1, rc, fmt);
    SelectObject((void*)((TDrawArea*)draw_area_138)->DC_38, oldFont);
    SelectClipRgn((void*)((TDrawArea*)draw_area_138)->DC_38, 0);
    ((TDrawArea*)draw_area_138)->ReleaseDC_45FEA0((int)"tpnl_tim::render_to_image_buffer");
    rect_14c[0] = 0;
    rect_14c[1] = 0;
    rect_14c[2] = width_14 - 1;
    rect_15c.x = rect_l_90;
    rect_15c.y = rect_t_94;
    rect_14c[3] = height_18 - 1;
    rect_15c.w = rect_l_90 + width_14 - 1;
    rect_15c.h = rect_t_94 + height_18 - 1;
    shown_draw_130 = draw_value_12c;
    shown_mode_108 = display_mode_104;
    shown_icon_110 = icon_state_10c;
    cached_16c = 1;
    return 1;
}
#endif
