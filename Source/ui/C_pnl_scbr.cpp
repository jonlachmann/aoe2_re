#include "C_pnl_scbr.hpp"
#include "ui/T51E7F0Entry.hpp"

extern int (__stdcall *g_61C3C8)();   // timeGetTime

// 0x4B8730 — scrollbar constructor: run the base 0x4A0270 init, clear the
// +0xF8..+0x15C state (intervals +0x160 = 100, +0x164 = 250 ms), set mode
// +0x1BC = 1, install vtable 0x622E60 with panel kind 5 at +0xF2, and empty the
// five rectangles at +0x168..+0x1A8 through SetRect.
extern "C" __declspec(dllimport) int __stdcall SetRect(void* rc, int l, int t, int r, int b);
MATCH_FUNC(0x4B8730)
TScrollBarPanel* TScrollBarPanel::Init_4B8730()
{
    this->Hook_4A0270();
    target_f8 = 0;
    range_fc = 0;
    lineStep_100 = 0;
    pageStep_104 = 0;
    position_108 = 0;
    shape_10c = 0;
    bgFrame_110 = 0;
    field_114 = 0;
    field_118 = 0;
    field_11c = 0;
    field_120 = 0;
    field_124 = 0;
    thumbY_128 = 0;
    thumbMinY_12c = 0;
    thumbMaxY_130 = 0;
    grabY_134 = 0;
    thumbX_138 = 0;
    thumbMinX_13c = 0;
    thumbMaxX_140 = 0;
    grabX_144 = 0;
    pressedPart_148 = 0;
    autoRepeat_14c = 0;
    lastX_150 = 0;
    lastY_154 = 0;
    tickMode_158 = 0;
    lastTick_15c = 0;
    firstDelay_160 = 100;
    repeatDelay_164 = 250;
    orientation_1b8 = 0;
    bevelStyle_1bc = 1;
    bevelColor0_1c0 = 0;
    bevelColor1_1c1 = 0;
    bevelColor2_1c2 = 0;
    bevelColor3_1c3 = 0;
    bevelColor4_1c4 = 0;
    bevelColor5_1c5 = 0;
    *(int*)this = 0x622E60;
    panel_type_f2 = 5;
    move_tolerance_c4 = 0;
    SetRect(upRect_168, 0, 0, 0, 0);
    SetRect(downRect_178, 0, 0, 0, 0);
    SetRect(thumbRect_188, 0, 0, 0, 0);
    SetRect(pageUpRect_198, 0, 0, 0, 0);
    SetRect(pageDownRect_1a8, 0, 0, 0, 0);
    return this;
}


// 0x49ADC0 — pass the dword at +0 to the CRT-backed helper.
extern void __cdecl sub_5F90B0(void* p);
#include "ui/T4A03B0.hpp"
#include "ui/S4B88A0.hpp"   // S4B88A0 / T4B88A0 / S4B9D70 / T4B9D70

class Td4b88a0 {
public:
    void Other_4b88a0();
};
MATCH_FUNC(0x4B8880)
TScrollBarPanel* TScrollBarPanel::D_4B8880(int flags)
{
    ((Td4b88a0*)this)->Other_4b88a0();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}
MATCH_FUNC(0x4B88A0)
void S4B88A0::M_4B88A0()
{
    *(void**)this = (void*)0x622E60;
    ((T4A03B0*)this)->Other_4A03B0();
}

// 0x4B8E20 — mouse down: capture, hit-test the up/down arrows (step 0/1),
// the thumb (remember the grab offset along the orientation axis) and the
// page areas before/after it (page 2/3); on a hit, focus the target panel,
// record the point and arm the auto-repeat.
MATCH_FUNC(0x4B8E20)
int TScrollBarPanel::MouseDown_4B8E20(int x, int y, int ctrl, int shift)
{
    CaptureMouse_4A1C70();
    if (M_4A1D50(x, y, upRect_168))
    {
        pressedPart_148 = 1;
        autoRepeat_14c = 1;
        Scroll_4B93B0(0, 0);
    }
    else if (M_4A1D50(x, y, downRect_178))
    {
        pressedPart_148 = 2;
        autoRepeat_14c = 1;
        Scroll_4B93B0(1, 0);
    }
    else if (M_4A1D50(x, y, thumbRect_188))
    {
        pressedPart_148 = 3;
        if (orientation_1b8 == 1)
            grabX_144 = x - thumbX_138;
        else
            grabY_134 = y - thumbY_128;
    }
    else if (M_4A1D50(x, y, pageUpRect_198))
    {
        pressedPart_148 = 4;
        autoRepeat_14c = 1;
        Scroll_4B93B0(2, 0);
    }
    else if (M_4A1D50(x, y, pageDownRect_1a8))
    {
        pressedPart_148 = 5;
        autoRepeat_14c = 1;
        Scroll_4B93B0(3, 0);
    }
    else
        pressedPart_148 = 0;
    if (pressedPart_148)
    {
        TPanel* target = (TPanel*)target_f8;
        if (target && target->tab_stop_74 && target->parent_40)
            target->parent_40->SetCurrChild_4A1DD0(target);
        lastX_150 = x;
        lastY_154 = y;
        tickMode_158 = 1;
        lastTick_15c = g_61C3C8();
        SetRedraw_20(1);
    }
    return 0;
}

// 0x4B8FA0 — mouse move: on a pressed arrow/page part (+0x148 1,2,4,5)
// re-arm the auto-repeat when the pointer is back over it (first step at
// once) or drop it when it left; on the thumb (3) drag it along the
// orientation axis, clamped to its track, map it to a position (0x4B93B0
// case 4) and keep the grab point; record the pointer while pressed.
#include "ui/C_pnl_pic.hpp"   // 0x4B8A80 (thumb placement, filed under TPicturePanel)
// WIP: x/y register swap only: the original keeps x in ebp and y in ebx (ours
// the reverse; ralog: y's tie 333 > x's 332 at equal prio -21, so y is coloured
// first and takes ebp). The original also has a dead `if (d > 0) mov ecx,[+0x13C]`
// (resp. +0x12C) before the thumb tests; a plain C form is optimised away, so the
// volatile read stands in for it (natural form: 111 diff lines, this: 47).
// Tried: condition order/nesting, ternary/unused locals, end-store order,
// if (orientation != 1) arm order, compare spelling, permute.py (10 rounds).
// 2026-12-17 prio hits: y vs x tie only (-21, tie 333/332 from the right-to-left pushes of M_4A1D50(x, y));
// end store order and guided_search --prio (29 compiles) move neither. Note the volatile dead load above.
// wave 3 2026-12-21 (blk 35 -> 8): without the x arm's volatile read (y arm keeps it) x/y get the
// original's ebp/ebx; volatile in both arms 35, in neither 50, plain `if (d > 0) thumbMinX_13c;`,
// `lim = thumbMinX_13c` forms are all dropped by C2 (8). Left: only the x arm's dead `mov ecx,[+0x13C]`.
WIP_FUNC(0x4B8FA0)
int TScrollBarPanel::MouseMove_4B8FA0(int x, int y, int ctrl, int shift)
{
    switch (pressedPart_148)
    {
    case 1:
        if (M_4A1D50(x, y, upRect_168))
        {
            if (!autoRepeat_14c)
            {
                autoRepeat_14c = 1;
                tickMode_158 = 2;
                lastTick_15c = g_61C3C8();
                Scroll_4B93B0(0, 0);
                SetRedraw_20(1);
            }
        }
        else if (autoRepeat_14c)
        {
            autoRepeat_14c = 0;
            tickMode_158 = 0;
            SetRedraw_20(1);
        }
        break;
    case 2:
        if (M_4A1D50(x, y, downRect_178))
        {
            if (!autoRepeat_14c)
            {
                autoRepeat_14c = 1;
                tickMode_158 = 2;
                lastTick_15c = g_61C3C8();
                Scroll_4B93B0(1, 0);
                SetRedraw_20(1);
            }
        }
        else if (autoRepeat_14c)
        {
            autoRepeat_14c = 0;
            tickMode_158 = 0;
            SetRedraw_20(1);
        }
        break;
    case 4:
        if (M_4A1D50(x, y, pageUpRect_198))
        {
            if (!autoRepeat_14c)
            {
                autoRepeat_14c = 1;
                tickMode_158 = 2;
                lastTick_15c = g_61C3C8();
                Scroll_4B93B0(2, 0);
                SetRedraw_20(1);
            }
        }
        else if (autoRepeat_14c)
        {
            autoRepeat_14c = 0;
            tickMode_158 = 0;
            SetRedraw_20(1);
        }
        break;
    case 5:
        if (M_4A1D50(x, y, pageDownRect_1a8))
        {
            if (!autoRepeat_14c)
            {
                autoRepeat_14c = 1;
                tickMode_158 = 2;
                lastTick_15c = g_61C3C8();
                Scroll_4B93B0(3, 0);
                SetRedraw_20(1);
            }
        }
        else if (autoRepeat_14c)
        {
            autoRepeat_14c = 0;
            tickMode_158 = 0;
            SetRedraw_20(1);
        }
        break;
    case 3:
        if (orientation_1b8 == 1)
        {
            int d = x - lastX_150;
            if (thumbX_138 == thumbMinX_13c && d > 0 && x < grabX_144 + thumbX_138)
                break;
            if (thumbX_138 == thumbMaxX_140 && d < 0 && x >= grabX_144 + thumbX_138)
                break;
            if (d == 0)
                break;
            thumbX_138 = d + thumbX_138;
            if (thumbX_138 < thumbMinX_13c)
                thumbX_138 = thumbMinX_13c;
            else if (thumbX_138 > thumbMaxX_140)
                thumbX_138 = thumbMaxX_140;
            ((TPicturePanel*)this)->UpdateGeometry_4B8A80();
            SetRedraw_20(1);
            int v;
            if (thumbMinX_13c == thumbMaxX_140)
                v = 0;
            else
            {
                v = (thumbX_138 - thumbMinX_13c) * range_fc / (thumbMaxX_140 - thumbMinX_13c);
                if (v < 0)
                    v = 0;
                else if (v > range_fc - 1)
                    v = range_fc - 1;
            }
            int before = thumbX_138;
            Scroll_4B93B0(4, v);
            x += thumbX_138 - before;
        }
        else
        {
            int d = y - lastY_154;
            if (d > 0)
                *(volatile int*)&thumbMinY_12c;
            if (thumbY_128 == thumbMinY_12c && d > 0 && y < grabY_134 + thumbY_128)
                break;
            if (thumbY_128 == thumbMaxY_130 && d < 0 && y >= grabY_134 + thumbY_128)
                break;
            if (d == 0)
                break;
            thumbY_128 = d + thumbY_128;
            if (thumbY_128 < thumbMinY_12c)
                thumbY_128 = thumbMinY_12c;
            else if (thumbY_128 > thumbMaxY_130)
                thumbY_128 = thumbMaxY_130;
            ((TPicturePanel*)this)->UpdateGeometry_4B8A80();
            SetRedraw_20(1);
            int v;
            if (thumbMinY_12c == thumbMaxY_130)
                v = 0;
            else
            {
                v = (thumbY_128 - thumbMinY_12c) * range_fc / (thumbMaxY_130 - thumbMinY_12c);
                if (v < 0)
                    v = 0;
                else if (v > range_fc - 1)
                    v = range_fc - 1;
            }
            int before = thumbY_128;
            Scroll_4B93B0(4, v);
            y += thumbY_128 - before;
        }
        break;
    }
    if (pressedPart_148)
    {
        lastX_150 = x;
        lastY_154 = y;
    }
    return 0;
}

// 0x4B8CC0 — slot +0x4C scrollbar tick dispatcher. Read the +0x158 mode:
// mode 1 jumps to the one-shot handler at the end; any other mode but 2
// returns 0. In mode 2, bail when +0x14C is clear, then compare the tick delta
// since +0x15C against +0x160 (unsigned) and store the new tick. Switch on
// (+0x148 - 1): case 0 and 1 run the 0x4B93B0 service with (0,0)/(1,0); case 3
// maps the +0x198 rectangle (M_4A1D50(+0x150,+0x154,&+0x198)) and runs
// 0x4B93B0(2,0) on success, else clears +0x14C/+0x158 and dispatches slot 8;
// case 4 does the same for +0x1A8 with 0x4B93B0(3,0). All cases return 0; the
// mode-1 handler compares the delta since +0x15C against +0x164, sets mode 2
// and +0x15C = tick - +0x160, then falls into the shared return.
MATCH_FUNC(0x4B8CC0)
int TScrollBarPanel::Tick_4B8CC0()
{
    int state = tickMode_158;
    switch (state)
    {
    case 2:
        {
            int z = 0;
            if (autoRepeat_14c == 0)
                break;
            int t = g_61C3C8();
            if ((unsigned int)(t - lastTick_15c) < (unsigned int)firstDelay_160)
                break;
            lastTick_15c = t;
            switch (pressedPart_148 - 1)
            {
            case 0:
                Scroll_4B93B0(z, z);
                return 0;
            case 1:
                Scroll_4B93B0(1, z);
                return 0;
            case 3:
                if (M_4A1D50(lastX_150, lastY_154, pageUpRect_198) == 0)
                {
                    autoRepeat_14c = z;
                    tickMode_158 = (unsigned char)z;
                    SetRedraw_20(1);
                }
                else
                    Scroll_4B93B0(2, z);
                return 0;
            case 4:
                if (M_4A1D50(lastX_150, lastY_154, pageDownRect_1a8) == 0)
                {
                    autoRepeat_14c = z;
                    tickMode_158 = (unsigned char)z;
                    SetRedraw_20(1);
                }
                else
                    Scroll_4B93B0(3, z);
                return 0;
            }
        }
        break;
    case 1:
        {
            int t = g_61C3C8();
            if ((unsigned int)(t - lastTick_15c) < (unsigned int)repeatDelay_164)
                break;
            int span = firstDelay_160;
            tickMode_158 = 2;
            lastTick_15c = t - span;
        }
        break;
    }
    return 0;
}

#define R168 ((int*)upRect_168)
#define R178 ((int*)downRect_178)
#define R188 ((int*)thumbRect_188)
// 0x4B9470 — draw the scrollbar: clear +0x38; when it has a draw area and is
// visible and active, pre-draw (slot +0x28), lock the area, draw the
// background frame (0x4B99C0) and the +0x90 bevel, then the two arrow
// rectangles (+0x168 / +0x178, pressed when +0x148 names them and +0x14C is
// set) and the thumb (+0x188) with their frames +0x114/+0x118/+0x11C and
// bevels (0x4B9780); unlock and post-draw (slot +0x2C).
MATCH_FUNC(0x4B9470)
void TScrollBarPanel::Draw_4B9470()
{
    need_redraw_38 = 0;
    if (render_area_20 && visible_70 && active_6c)
    {
        BeginDraw_28(0);
        if (render_area_20->Lock_45FD90(0x6537d0, 1))
        {
            DrawFrame_4B99C0();
            BevelRect_4B9780(0, 1, &rect_l_90);
            if (R168[1] != R168[3] && R168[0] != R168[2])
            {
                DrawArrow_4B9A20(field_114, (pressedPart_148 == 1 && autoRepeat_14c) ? 1 : 0, R168);
                BevelRect_4B9780(1, (pressedPart_148 == 1 && autoRepeat_14c) ? 1 : 0, R168);
            }
            if (R178[1] != R178[3] && R178[0] != R178[2])
            {
                DrawArrow_4B9A20(field_118, (pressedPart_148 == 2 && autoRepeat_14c) ? 1 : 0, R178);
                BevelRect_4B9780(1, (pressedPart_148 == 2 && autoRepeat_14c) ? 1 : 0, R178);
            }
            DrawArrow_4B9A20(field_11c, 0, R188);
            BevelRect_4B9780(1, 0, R188);
            render_area_20->Unlock_45FE10(0x6537d0);
        }
        EndDraw_2C();
    }
}

// 0x4B9360 — mouse up: tell the parent the final position (code 5), drop
// capture, clear the pressed part and auto-repeat, redraw.
MATCH_FUNC(0x4B9360)
int TScrollBarPanel::MouseUp_4B9360(int x, int y, int ctrl, int shift)
{
    if (parent_40)
        parent_40->Notify_C4(this, 5, position_108, 0);
    Hook_4A1CD0();
    pressedPart_148 = 0;
    tickMode_158 = 0;
    autoRepeat_14c = 0;
    SetRedraw_20(1);
    return 0;
}

// 0x4B93B0 — scroll: forward to the target panel (+0xF8) when there is one;
// else step (0/1 by +0x100, 2/3 by the page +0x104) or jump (4) the position,
// clamp it to 0..+0xFC-1 and on change move the thumb (0x4B8B20) and notify
// the parent (code 4).
MATCH_FUNC(0x4B93B0)
void TScrollBarPanel::Scroll_4B93B0(int a1, int a2)
{
    if (target_f8)
    {
        ((TPanel*)target_f8)->Notify_C4(this, a1, a2, 0);
        return;
    }
    int v = position_108;
    switch (a1)
    {
    case 0:
        v -= lineStep_100;
        break;
    case 1:
        v += lineStep_100;
        break;
    case 2:
        v -= pageStep_104;
        break;
    case 3:
        v += pageStep_104;
        break;
    case 4:
        v = a2;
        break;
    default:
        return;
    }
    if (v < 0)
        v = 0;
    else if (v > range_fc - 1)
        v = range_fc - 1;
    if (v != position_108)
    {
        SetPos_4B8B20(v);
        if (parent_40)
            parent_40->Notify_C4(this, 4, v, 0);
    }
}

// 0x4B9600 — the unconditional draw: let the parent repaint the panel rect,
// then the same frame/arrow/thumb passes as 0x4B9470.
MATCH_FUNC(0x4B9600)
void TScrollBarPanel::DrawAll_4B9600()
{
    if (parent_40)
        parent_40->DrawBackground_3C(clip_rect_24);
    BeginDraw_28(0);
    if (render_area_20->Lock_45FD90(0x6537d0, 1))
    {
        DrawFrame_4B99C0();
        BevelRect_4B9780(0, 1, &rect_l_90);
        if (R168[1] != R168[3] && R168[0] != R168[2])
        {
            DrawArrow_4B9A20(field_114, (pressedPart_148 == 1 && autoRepeat_14c) ? 1 : 0, R168);
            BevelRect_4B9780(1, (pressedPart_148 == 1 && autoRepeat_14c) ? 1 : 0, R168);
        }
        if (R178[1] != R178[3] && R178[0] != R178[2])
        {
            DrawArrow_4B9A20(field_118, (pressedPart_148 == 2 && autoRepeat_14c) ? 1 : 0, R178);
            BevelRect_4B9780(1, (pressedPart_148 == 2 && autoRepeat_14c) ? 1 : 0, R178);
        }
        DrawArrow_4B9A20(field_11c, 0, R188);
        BevelRect_4B9780(1, 0, R188);
        render_area_20->Unlock_45FE10(0x6537d0);
    }
    EndDraw_2C();
}

// 0x4B9780 — bevel a rect: 0x4B97B0 with its four corners.
MATCH_FUNC(0x4B9780)
void TScrollBarPanel::BevelRect_4B9780(int a, int b, int* rect)
{
    Bevel_4B97B0(a, b, rect[0], rect[1], rect[2], rect[3]);
}

// 0x4B97B0 — bevel (x0,y0)-(x1,y1) in the +0x1BC style: 1 = plain frame
// (inner/outer when a), 2..4 = two/three/six-colour bevels from the
// +0x1C0..+0x1C5 colours, reversed when pressed.
MATCH_FUNC(0x4B97B0)
void TScrollBarPanel::Bevel_4B97B0(int a, int pressed, int x0, int y0, int x1, int y1)
{
    if (x0 == x1 || y0 == y1)
        return;
    if (pressed)
    {
        switch (bevelStyle_1bc)
        {
        case 1:
            if (a)
                render_area_20->FrameRect_461130(x0 + 1, y0 + 1, x1, y1, 0xff);
            else
                render_area_20->FrameRect_461130(x0, y0, x1 - 1, y1, 0xff);
            return;
        case 2:
            render_area_20->Bevel2_461590(x0, y0, x1, y1, bevelColor5_1c5, bevelColor0_1c0);
            return;
        case 3:
            render_area_20->Bevel4_461640(x0, y0, x1, y1, bevelColor5_1c5, bevelColor4_1c4, bevelColor1_1c1, bevelColor0_1c0);
            return;
        case 4:
            render_area_20->Bevel6_461760(x0, y0, x1, y1, bevelColor5_1c5, bevelColor4_1c4, bevelColor3_1c3,
                                    bevelColor2_1c2, bevelColor1_1c1, bevelColor0_1c0);
            return;
        }
        return;
    }
    switch (bevelStyle_1bc)
    {
    case 1:
        if (a)
        {
            render_area_20->VLine_461400(x1, y0 + 1, y1 - y0, 0);
            render_area_20->HLine_461370(x0 + 1, y0, x1 - x0, 0);
            render_area_20->FrameRect_461130(x0, y0, x1 - 1, y0 - 1, 0xff);
        }
        else
            render_area_20->FrameRect_461130(x0, y0, x1 - 1, y1, 0);
        return;
    case 2:
        render_area_20->Bevel2_461590(x0, y0, x1, y1, bevelColor0_1c0, bevelColor5_1c5);
        return;
    case 3:
        render_area_20->Bevel4_461640(x0, y0, x1, y1, bevelColor0_1c0, bevelColor1_1c1, bevelColor4_1c4, bevelColor5_1c5);
        return;
    case 4:
        render_area_20->Bevel6_461760(x0, y0, x1, y1, bevelColor0_1c0, bevelColor1_1c1, bevelColor2_1c2,
                                bevelColor3_1c3, bevelColor4_1c4, bevelColor5_1c5);
        return;
    }
}

// 0x4B99C0 — draw frame +0x110 of the +0x10C shape at the panel origin.
#undef R168
#undef R178
#undef R188

MATCH_FUNC(0x4B99C0)
void TScrollBarPanel::DrawFrame_4B99C0()
{
    int x0, y0, x1, y1;
    if (shape_10c && bgFrame_110 != -1)
    {
        shape_10c->FrameRect_51EB90(&x0, &y0, &x1, &y1, bgFrame_110);
        shape_10c->Draw_51EFF0(render_area_20, x_0c, y_10, bgFrame_110, 0);
    }
}

// 0x4B9A20 — draw frame id (id + 1 when pressed, nudged one pixel right/up)
// of the +0x10C shape centred in rect; with no shape or id -1 let the parent
// redraw the background of rect (slot +0x3C).
MATCH_FUNC(0x4B9A20)
void TScrollBarPanel::DrawArrow_4B9A20(int id, int pressed, int* rect)
{
    int x0, y0, x1, y1;
    if (shape_10c == 0 || id == -1)
    {
        parent_40->DrawBackground_3C(rect);
        return;
    }
    render_area_20->SetClipRect_460660(rect);
    shape_10c->FrameRect_51EB90(&x0, &y0, &x1, &y1, id);
    int x = (rect[2] - rect[0] + 1) / 2 - (x1 - x0 + 1) / 2 - x0 + rect[0];
    int y = (rect[3] - rect[1] + 1) / 2 - (y1 - y0 + 1) / 2 - y0 + rect[1];
    if (pressed)
    {
        x++;
        y--;
    }
    shape_10c->Draw_51EFF0(render_area_20, x, y, id + (pressed != 0), 0);
}
