#include "C_mouseptr.hpp"
#include "globals.hpp"   // structure pass 2: named guest data
#include "matched_mem.h"

// Row selectors 0x48B3C0/0x48B420 (bodies below on this S48B3C0 view of
// the object).
#include "ui/S48B3C0.hpp"   // T48B3C0Source / S48B3C0

// 0x48B530 reset helper (body below on this TMousePointer view).

extern int g_mouse_pointer_66db7c;

// 0x433320 — game-clock tick on the 0x664520 world object.
#include "game/C_global_66451C.hpp"

extern int __cdecl sub_5FCE14(char* dst, char* fmt, ...);

extern "C" __declspec(dllimport) unsigned long __stdcall timeGetTime(void);
extern "C" __declspec(dllimport) void* __stdcall SetCursor(void* cursor);

// 0x48A410 — mouseptr constructor (`new` from 0x41DAA0 with one argument,
// stored at +0x68: skip the per-frame pre-render). Zeroes the state, seeds
// the four rects from the zeroed +0xC8 rect, -32767 sentinels at +0x8C/+0x90,
// id -1, and +0x150 = timeGetTime() - 36. Store order is load-bearing for
// VC6's scheduler (rect block after the +0xC0 run).
MATCH_FUNC(0x48A410)
TMousePointer* TMousePointer::Init_48A410(int skip_prerender)
{
    initialised_0 = 0;
    sys_4 = 0;
    surf_8 = 0;
    primaryArea_c = 0;
    entry_64 = 0;
    width_6c = 0;
    height_70 = 0;
    field_74 = 0;
    field_78 = 0;
    field_7c = 0;
    field_80 = 0;
    field_84 = 0;
    field_88 = 0;
    row_94 = 0;
    altRow_98 = 0;
    field_9c = 0;
    field_a0 = 0;
    field_a4 = 0;
    field_a8 = 0;
    field_ac = 0;
    field_b0 = 0;
    field_b4 = 0;
    field_b8 = 0;
    field_bc = 0;
    field_c0 = 0;
    rect_c8.left = 0;
    rect_c8.top = 0;
    rect_c8.right = 0;
    rect_c8.bottom = 0;
    rect_d8 = rect_c8;
    rect_e8 = rect_c8;
    rect_f8 = rect_c8;
    rect_108 = rect_c8;
    enabled_134 = 0;
    field_138 = 0;
    detached_13c = 0;
    field_140 = 0;
    lastX_8c = -32767;
    lastY_90 = -32767;
    skipPrerender_68 = skip_prerender;
    savedSurf_128 = 0;
    backBuffer_12c = 0;
    hotRectOn_144 = 0;
    hotRectActive_148 = 0;
    field_14c = 0;
    count_10 = 0;
    count_14 = 0;
    id_25c = -1;
    name_158[0] = 0;
    for (int i = 0; i < 19; i++)
        surf_18[i] = 0;
    lastDraw_150 = timeGetTime() - 0x24;
    drawn_c4 = 0;
    field_154 = 0;
    field_264 = 1;
    field_260 = 0;
    return this;
}

// 0x48A5D0 — release the cursor shape entry and every surface, then clear the
// 0x66DB7C global.
MATCH_FUNC(0x48A5D0)
void TMousePointer::Shutdown_48A5D0()
{
    if (entry_64 != 0) {
        delete entry_64;
        entry_64 = 0;
    }
    FreeSurfaces_48AB10();
    g_mouse_pointer_66db7c = 0;
}

// 0x48A610 — detach from the draw system: refused while already detached
// (+0x13C) or when the cursor is drawn without +0x140; otherwise reset
// (0x48B530), drop the owner and surface pointers and mark detached.
MATCH_FUNC(0x48A610)
int TMousePointer::Detach_48A610()
{
    if (detached_13c)
        return 0;
    if (!initialised_0)
        return 1;
    if (!field_140)
        return 0;
    this->Reset_48B530();
    sys_4 = 0;
    savedSurf_128 = 0;
    backBuffer_12c = 0;
    primary_130 = 0;
    primaryArea_c = 0;
    enabled_134 = 0;
    detached_13c = 1;
    return 1;
}

// 0x48A670 — re-attach after 0x48A610: refused unless detached; when enabled
// (and set up) take the new owner's surfaces and reload the cursors.
MATCH_FUNC(0x48A670)
int TMousePointer::Reattach_48A670(TMousePtrSys* sys)
{
    if (!detached_13c)
        return 0;
    if (initialised_0) {
        if (!field_140)
            return 0;
        sys_4 = sys;
        backBuffer_12c = sys->field_3c;
        primary_130 = sys->inner_0->field_1c;
        primaryArea_c = sys->inner_0->field_10;
        if (!LoadCursors_48A8C0(0, -1, 1))
            return 0;
        detached_13c = 0;
    }
    return 1;
}

// 0x48A6F0 — mouseptr setup: publish this as 0x66DB7C, store enable/owner;
// disabled -> 1. Fails when the owner's draw system byte +0x3C is 1, hides
// the Win32 cursor, builds the "%s.slp" shape entry, checks 1..19 surfaces
// cover the frame count, loads the cursors (0x48A8C0) and selects row 0.
MATCH_FUNC(0x48A6F0)
int TMousePointer::Setup_48A6F0(int enable, TMousePtrSys* sys, char* name, int id, int count)
{
    char buf[260];
    g_mouse_pointer_66db7c = (int)this;
    initialised_0 = enable;
    sys_4 = sys;
    if (enable == 0)
        return 1;
    if (sys->inner_0->field_3c == 1)
        return 0;
    backBuffer_12c = sys->field_3c;
    primary_130 = sys->inner_0->field_1c;
    primaryArea_c = sys->inner_0->field_10;
    SetCursor(0);
    sub_5FCE14(buf, g_str_s_slp_653204, name);
    entry_64 = new TShape(buf, id);
    if (entry_64 == 0 || entry_64->valid_14 == 0)
        return 0;
    count_14 = count;
    if (count < 1 || count > 19)
        return 0;
    count_10 = entry_64->count_18;
    if (count_10 > count_14)
        return 0;
    if (LoadCursors_48A8C0(name, id, 0) == 0)
        return 0;
    ((S48B3C0*)this)->M_48B3C0(0);
    ((S48B3C0*)this)->M_48B420(0);
    field_140 = 1;
    return 1;
}

// 0x48A840/0x48A850/0x48A860/0x48A890 — +0x144/+0x148 setters and getter,
// +0x118 hot-rect store (local accessor views of this object).
// S48SetBulk: ui/C_mouseptr.hpp

MATCH_FUNC(0x48A840)
void S48SetBulk::SetHotRectOn_48A840(int v)
{
    *(int*)((char*)this + 0x144) = v;
}

MATCH_FUNC(0x48A850)
void S48SetBulk::SetHotRectActive_48A850(int v)
{
    *(int*)((char*)this + 0x148) = v;
}


MATCH_FUNC(0x48A860)
int TMousePointer::GetHotRect_48A860()
{
    return this->hotRectActive_148;
}

// 0x48A870 — both +0x144 and +0x148 set.
MATCH_FUNC(0x48A870)
int TMousePointer::Both_48A870()
{
    if (hotRectOn_144 && hotRectActive_148)
        return 1;
    return 0;
}

MATCH_FUNC(0x48A890)
void TMousePointer::SetHotRect_48A890(int a, int b, int c, int d)
{
    this->rect_118.left = a;
    this->rect_118.top = b;
    this->rect_118.right = c;
    this->rect_118.bottom = d;
}

// 0x48A8C0 — mouseptr::LoadCursors. Unless `keep` is set and the shape id is
// unchanged, (re)build the "%s.slp" cursor shape entry at +0x64, take the
// frame count and maximum frame size, force the cursor cell to 64x64, make
// sure the surfaces exist (0x48AB80), select the current rows, then (unless
// +0x68) pre-render every frame into its own +0x18 surface.
MATCH_FUNC(0x48A8C0)
int TMousePointer::LoadCursors_48A8C0(char* name, int id, int keep)
{
    int result = 1;
    if (keep == 0 && entry_64 != 0 && id != -1 && id == id_25c)
        return 1;
    if (entry_64 != 0)
        delete entry_64;
    if (keep == 0) {
        id_25c = id;
        sub_5FCE14(name_158, g_str_s_slp_653204, name);
    }
    entry_64 = new TShape(name_158, id_25c);
    if (entry_64 == 0 || entry_64->valid_14 == 0)
        return 0;
    count_10 = entry_64->count_18;
    width_6c = 0;
    height_70 = 0;
    int i;
    for (i = 0; i < count_10; i++) {
        TShapeRow* r = &entry_64->rows_10[i];
        if (r->width_10 > width_6c)
            width_6c = r->width_10;
        if (r->height_14 > height_70)
            height_70 = r->height_14;
    }
    if (width_6c == 0 || height_70 == 0)
        return 0;
    width_6c = 0x40;
    height_70 = 0x40;
    if (surf_8 == 0 && CreateSurfaces_48AB80() == 0)
        return 0;
    ((S48B3C0*)this)->M_48B3C0(row_94);
    ((S48B3C0*)this)->M_48B420(altRow_98);
    if (skipPrerender_68 == 0) {
        if (count_10 > count_14)
            return 0;
        for (i = 0; i < count_10; i++) {
            if (entry_64->rows_10[i].width_10 > width_6c ||
                entry_64->rows_10[i].height_14 > height_70)
                return 0;
        }
        for (i = 0; i < count_14; i++) {
            surf_18[i]->Fill_460180(0, 0);
            surf_18[i]->SetMode_460EC0(1, 0);
            if (i < count_10) {
                if (surf_18[i]->Lock_45FD90((int)g_str_mouseptr_loadcursors_65320C, 1)) {
                    surf_18[i]->FillRect_461490(0, 0, width_6c, height_70, 0);
                    entry_64->Draw_51EFF0(surf_18[i], entry_64->rows_10[i].hotspot_x_18,
                                          entry_64->rows_10[i].hotspot_y_1c, i, 0);
                    surf_18[i]->Unlock_45FE10((int)g_str_mouseptr_loadcursors_65320C);
                } else {
                    result = 0;
                }
            }
        }
    }
    return result;
}

// 0x48AB10 — when initialised (+0x00), delete the primary +0x08 surface and
// the +0x14 per-frame +0x18 surfaces, clear the frame count and reset the
// 0x48B530 state.
MATCH_FUNC(0x48AB10)
void TMousePointer::FreeSurfaces_48AB10()
{
    if (initialised_0 == 0)
        return;
    if (surf_8 != 0) {
        delete surf_8;
        surf_8 = 0;
    }
    for (int i = 0; i < count_14; i++) {
        if (surf_18[i] != 0) {
            delete surf_18[i];
            surf_18[i] = 0;
        }
    }
    count_10 = 0;
    this->Reset_48B530();
}

// 0x48AB80 — create the surfaces when enabled: the primary +0x08 surface
// (width x height on the owner's draw system), then unless +0x68 one
// per-frame +0x18 surface per +0x14 slot, named by the 0x653224 format.
MATCH_FUNC(0x48AB80)
int TMousePointer::CreateSurfaces_48AB80()
{
    char buf[32];
    if (initialised_0 == 0)
        return 1;
    if (surf_8 == 0 && width_6c > 0 && height_70 > 0) {
        surf_8 = new TDrawArea(g_str_mouse_save_area_653238, 0);
        if (surf_8 == 0)
            return 0;
        if (surf_8->Attach_45FB60(*(int*)sys_4, width_6c, height_70, 0, 0) == 0)
            return 0;
    }
    if (skipPrerender_68 == 0) {
        for (int i = 0; i < count_14; i++) {
            if (surf_18[i] == 0) {
                sub_5FCE14(buf, g_str_mouse_cursor_d_653224, i);
                surf_18[i] = new TDrawArea(buf, 0);
                if (surf_18[i] == 0)
                    return 0;
                if (surf_18[i]->Attach_45FB60(*(int*)sys_4, width_6c, height_70, 0, 0) == 0)
                    return 0;
            }
        }
    }
    return 1;
}

extern "C" __declspec(dllimport) int __stdcall GetCursorPos(TMousePtrPoint* pt);
extern "C" __declspec(dllimport) int __stdcall ScreenToClient(void* hwnd, TMousePtrPoint* pt);
extern "C" __declspec(dllimport) int __stdcall InvalidateRect(void* hwnd, TRect* rect, int erase);

// 0x48ACF0 — poll the cursor: GetCursorPos (client-mapped and sign-wrapped
// when the draw system is windowed), pick the alternate row while the
// +0x144/+0x148 hot rect +0x118 contains it, return 0 when nothing moved;
// else rebuild the screen rect +0xD8 and the source rects +0xF8/+0xE8 for
// the active row, clip against the owner area and set +0x14C visible.
MATCH_FUNC(0x48ACF0)
int TMousePointer::Track_48ACF0()
{
    TMousePtrPoint pt;
    if (initialised_0 == 0)
        return 0;
    GetCursorPos(&pt);
    if (sys_4->inner_0->field_3d == 1) {
        ScreenToClient(sys_4->hwnd_4, &pt);
        if (pt.x > 0x8000)
            pt.x -= 0x10000;
        if (pt.y > 0x8000)
            pt.y -= 0x10000;
    }
    field_84 = pt.x;
    field_88 = pt.y;
    int alt;
    if (hotRectOn_144 != 0 && hotRectActive_148 != 0
        && field_84 >= rect_118.left && field_84 < rect_118.right
        && field_88 >= rect_118.top && field_88 < rect_118.bottom) {
        field_9c = altRow_98;
        alt = 1;
    } else {
        field_9c = row_94;
        alt = 0;
    }
    if (drawn_c4 != 0 && pt.x == lastX_8c && pt.y == lastY_90 && field_9c == field_a0)
        return 0;
    lastX_8c = pt.x;
    lastY_90 = pt.y;
    rect_f8.left = 0;
    rect_f8.top = 0;
    if (alt != 0) {
        rect_f8.right = field_7c;
        rect_f8.bottom = field_80;
        rect_d8.left = field_84 - field_b8;
        rect_d8.top = field_88 - field_b4;
        rect_d8.right = field_c0 + field_84;
        rect_d8.bottom = field_bc + field_88;
    } else {
        rect_f8.right = field_74;
        rect_f8.bottom = field_78;
        rect_d8.left = field_84 - field_a8;
        rect_d8.top = field_88 - field_a4;
        rect_d8.right = field_b0 + field_84;
        rect_d8.bottom = field_ac + field_88;
    }
    rect_e8 = rect_f8;
    if (rect_d8.right < 0 || rect_d8.bottom < 0
        || rect_d8.left > sys_4->width_18 || rect_d8.top > sys_4->height_1c) {
        field_14c = 0;
        return 1;
    }
    if (rect_d8.left < 0) {
        int t = -rect_d8.left;
        rect_e8.left = t;
        rect_d8.left = 0;
        rect_f8.right -= t;
    }
    if (rect_d8.right > sys_4->width_18) {
        int d = rect_d8.right - sys_4->width_18;
        rect_e8.right -= d;
        rect_f8.right -= d;
        rect_d8.right = sys_4->width_18;
    }
    if (rect_d8.top < 0) {
        int t = -rect_d8.top;
        rect_d8.top = 0;
        rect_f8.bottom -= t;
        rect_e8.top = t;
    }
    if (rect_d8.bottom > sys_4->height_1c) {
        int d = rect_d8.bottom - sys_4->height_1c;
        rect_e8.bottom -= d;
        rect_f8.bottom -= d;
        rect_d8.bottom = sys_4->height_1c;
    }
    field_14c = 1;
    return 1;
}

// 0x48B000 — draw the cursor into the owner's back buffer (+0x12C): every
// 34 ms (or when forced) once 0x48ACF0 reports movement; restore the saved
// background, save the new one into the +0x08 surface, then draw the frame
// (Lock/0x51EFF0 when +0x68, else BltFast from the pre-rendered +0x18
// surface) with the back buffer's clipper detached; invalidate the screen
// rect unless the hot rect is active. DirectDraw errors land in +0x154.
MATCH_FUNC(0x48B000)
void TMousePointer::Draw_48B000(int force)
{
    void* clip = 0;
    long hr;
    if (enabled_134 == 0 || initialised_0 == 0)
        return;
    unsigned long now = timeGetTime();
    if (hotRectOn_144 != 0 && hotRectActive_148 != 0 && force == 0 && now - lastDraw_150 < 0x22)
        return;
    if (Track_48ACF0() == 0 && force == 0)
        return;
    lastDraw_150 = now;
    if (drawn_c4 != 0 && savedSurf_128 != primary_130) {
        hr = savedSurf_128->lpVtbl->Blt(savedSurf_128, &rect_108, (TMPSurf*)surf_8->Surface_3C, &rect_c8, 0x1000000, 0);
        if (hr != 0) {
            field_154 = hr;
            return;
        }
    }
    if (field_14c != 0) {
        hr = ((TMPSurf*)surf_8->Surface_3C)->lpVtbl->Blt((TMPSurf*)surf_8->Surface_3C, &rect_f8, backBuffer_12c, &rect_d8, 0x1000000, 0);
        if (hr != 0) {
            field_154 = hr;
            return;
        }
        savedSurf_128 = backBuffer_12c;
        rect_108 = rect_d8;
        rect_c8 = rect_f8;
        drawn_c4 = 1;
        if (skipPrerender_68 == 0) {
            hr = backBuffer_12c->lpVtbl->GetClipper(backBuffer_12c, &clip);
            if (hr == (long)0x88760238) {
                clip = 0;
            } else if (hr != 0) {
                field_154 = hr;
                return;
            } else if (clip != 0) {
                hr = backBuffer_12c->lpVtbl->SetClipper(backBuffer_12c, 0);
                if (hr != 0) {
                    field_154 = hr;
                    return;
                }
            }
        }
        if (skipPrerender_68 == 1 && ((TDrawArea*)sys_4)->Lock_45FD90((int)g_str_mouseptr_draw_653248, 1) != 0) {
            TShapeRow* row = &entry_64->rows_10[field_9c];
            entry_64->Draw_51EFF0((TDrawArea*)sys_4, row->hotspot_x_18 + rect_d8.left,
                                  row->hotspot_y_1c + rect_d8.top, field_9c, 0);
            ((TDrawArea*)sys_4)->Unlock_45FE10((int)g_str_mouseptr_draw_653248);
        }
        if (skipPrerender_68 == 0) {
            surf_18[field_9c]->SetMode_460EC0(1, 0);
            hr = backBuffer_12c->lpVtbl->BltFast(backBuffer_12c, rect_d8.left, rect_d8.top,
                                            (TMPSurf*)surf_18[field_9c]->Surface_3C, &rect_e8, 0x11);
            if (hr != 0) {
                field_154 = hr;
                return;
            }
        }
        field_a0 = field_9c;
        if (skipPrerender_68 == 0 && clip != 0) {
            hr = backBuffer_12c->lpVtbl->SetClipper(backBuffer_12c, clip);
            if (hr != 0) {
                field_154 = hr;
                return;
            }
        }
    } else {
        drawn_c4 = 0;
    }
    if (hotRectOn_144 == 0 || hotRectActive_148 == 0)
        InvalidateRect(sys_4->hwnd_4, &rect_d8, 0);
    field_138 = 1;
}

// 0x48B300 — erase the cursor: blit the saved background (+0x08 surface,
// rect +0xC8) back to the surface it came from (+0x128, rect +0x108). In
// hot-rect mode the saved copy now belongs to the primary; otherwise
// invalidate the rect and drop the saved state.
MATCH_FUNC(0x48B300)
void TMousePointer::Erase_48B300()
{
    long hr;
    if (enabled_134 == 0 || initialised_0 == 0 || field_138 == 0 || drawn_c4 == 0
        || savedSurf_128 == primary_130)
        return;
    hr = savedSurf_128->lpVtbl->Blt(savedSurf_128, &rect_108, (TMPSurf*)surf_8->Surface_3C, &rect_c8, 0x1000000, 0);
    if (hr != 0) {
        field_154 = hr;
        return;
    }
    if (hotRectOn_144 != 0 && hotRectActive_148 != 0) {
        drawn_c4 = 1;
        savedSurf_128 = primary_130;
        return;
    }
    InvalidateRect(sys_4->hwnd_4, &rect_108, 0);
    drawn_c4 = 0;
}

// 0x48B3C0 — select row a1 from the +0x64 source table's +0x10 stride-0x20
// rows; copy four row values and the two differences into the +0x74..+0xB0
// display fields.
MATCH_FUNC(0x48B3C0)
void S48B3C0::M_48B3C0(int a1)
{
    if (a1 < 0 || a1 >= count_10)
        return;
    field_94 = a1;
    int* row = (int*)((char*)source_64->rows_10 + (a1 << 5));
    field_74 = row[4];
    field_78 = row[5];
    field_a4 = row[7];
    field_a8 = row[6];
    field_b0 = field_74 - row[6];
    field_ac = field_78 - row[7];
}

// 0x48B420 — same row selection as 48B3C0 but writes the alternate +0x7C/+0x80
// and +0xB4/+0xB8 value pair plus the two differences at +0xC0/+0xBC.
MATCH_FUNC(0x48B420)
void S48B3C0::M_48B420(int a1)
{
    if (a1 < 0 || a1 >= count_10)
        return;
    field_98 = a1;
    int* row = (int*)((char*)source_64->rows_10 + (a1 << 5));
    field_7c = row[4];
    field_80 = row[5];
    field_b4 = row[7];
    field_b8 = row[6];
    field_c0 = field_7c - row[6];
    field_bc = field_80 - row[7];
}

// 0x48B490 — disable the pointer (unless +0x13C holds it): erase it and
// present the dirty rect through the draw system, hide the Win32 cursor,
// clear +0x134 and reset the state (0x48B530).
class T48B490Draw {
public:
    void Present_45EF10(TRect* r);
};
MATCH_FUNC(0x48B490)
void TMousePointer::Disable_48B490()
{
    if (detached_13c == 0) {
        if (initialised_0 && field_138 && drawn_c4) {
            Erase_48B300();
            ((T48B490Draw*)sys_4->inner_0)->Present_45EF10(&rect_108);
        }
        SetCursor(0);
        enabled_134 = 0;
        this->Reset_48B530();
    }
}

// 0x48B4F0 — enable the pointer; without a custom cursor (+0x00) fall back to
// the arrow, unless +0x13C holds it off.
extern "C" __declspec(dllimport) void* __stdcall LoadCursorA(void* inst, const char* name);
MATCH_FUNC(0x48B4F0)
void TMousePointer::Enable_48B4F0()
{
    if (detached_13c == 0) {
        if (initialised_0 == 0)
            SetCursor(LoadCursorA(0, (const char*)0x7f00));
        enabled_134 = 1;
    }
}

MATCH_FUNC(0x48B530)
void TMousePointer::Reset_48B530()
{
    int zero = 0;
    this->drawn_c4 = zero;
    this->field_138 = zero;
}

// 0x48B540 — centre the system cursor on the window (windowed) or screen.
extern "C" __declspec(dllimport) int __stdcall GetWindowRect(void* hwnd, TRect* r);
extern "C" __declspec(dllimport) int __stdcall SetCursorPos(int x, int y);
MATCH_FUNC(0x48B540)
void TMousePointer::Center_48B540()
{
    TMousePtrSysInner* in = sys_4->inner_0;
    int x;
    int y;
    if (in->field_3d == 1) {
        TRect r;
        GetWindowRect(in->hwnd_4, &r);
        x = (r.right - r.left) / 2 + r.left;
        y = (r.bottom - r.top) / 2 + r.top;
    } else {
        x = in->width_2c / 2;
        y = in->height_30 / 2;
    }
    SetCursorPos(x, y);
}

// 0x48B5B0 — draw the cursor straight onto the primary surface (+0x130) in
// hot-rect mode: every 50 ms poke the game clock (0x433320 on 0x664520);
// every 34 ms with movement, detach the primary clipper, restore the saved
// background (and on the primary too when it was saved elsewhere), save the
// new one (errors mapped through 0x48B8D0), draw the frame and reattach.
MATCH_FUNC(0x48B5B0)
void TMousePointer::Poll_48B5B0()
{
    void* clip = 0;
    long hr;
    unsigned long now = timeGetTime();
    if (field_264 != 0 && now - field_260 > 0x32) {
        field_260 = now;
        g_comm_handler_664520->M_433320();
    }
    if (enabled_134 == 0 || initialised_0 == 0 || hotRectOn_144 == 0 || hotRectActive_148 == 0
        || now - lastDraw_150 < 0x22)
        return;
    if (Track_48ACF0() == 0)
        return;
    lastDraw_150 = now;
    if (skipPrerender_68 == 0) {
        hr = primary_130->lpVtbl->GetClipper(primary_130, &clip);
        if (hr == (long)0x88760238) {
            clip = 0;
        } else if (hr != 0) {
            field_154 = hr;
            return;
        } else if (clip != 0) {
            hr = primary_130->lpVtbl->SetClipper(primary_130, 0);
            if (hr != 0) {
                field_154 = hr;
                return;
            }
        }
    }
    if (drawn_c4 != 0) {
        hr = savedSurf_128->lpVtbl->Blt(savedSurf_128, &rect_108, (TMPSurf*)surf_8->Surface_3C, &rect_c8, 0x1000000, 0);
        if (hr != 0) {
            field_154 = hr;
            return;
        }
        if (savedSurf_128 != primary_130) {
            hr = primary_130->lpVtbl->Blt(primary_130, &rect_108, (TMPSurf*)surf_8->Surface_3C, &rect_c8, 0x1000000, 0);
            if (hr != 0) {
                field_154 = hr;
                return;
            }
        }
    }
    if (field_14c != 0) {
        hr = ((TMPSurf*)surf_8->Surface_3C)->lpVtbl->Blt((TMPSurf*)surf_8->Surface_3C, &rect_f8, primary_130, &rect_d8, 0x1000000, 0);
        if (hr != 0) {
            field_154 = hr;
            field_154 = MapError_48B8D0(hr);
            return;
        }
        savedSurf_128 = primary_130;
        rect_108 = rect_d8;
        rect_c8 = rect_f8;
        drawn_c4 = 1;
        if (skipPrerender_68 == 0) {
            surf_18[field_9c]->SetMode_460EC0(1, 0);
            hr = primary_130->lpVtbl->BltFast(primary_130, rect_d8.left, rect_d8.top,
                                            (TMPSurf*)surf_18[field_9c]->Surface_3C, &rect_e8, 0x11);
            if (hr != 0) {
                field_154 = hr;
                return;
            }
        }
        if (skipPrerender_68 == 1 && primaryArea_c->Lock_45FD90((int)g_str_mouseptr_poll_653258, 1) != 0) {
            TShapeRow* row = &entry_64->rows_10[field_9c];
            entry_64->Draw_51EFF0(primaryArea_c, row->hotspot_x_18 + rect_d8.left,
                                  row->hotspot_y_1c + rect_d8.top, field_9c, 0);
            primaryArea_c->Unlock_45FE10((int)g_str_mouseptr_poll_653258);
        }
        field_a0 = field_9c;
    } else {
        drawn_c4 = 0;
    }
    if (skipPrerender_68 == 0 && clip != 0) {
        hr = primary_130->lpVtbl->SetClipper(primary_130, clip);
        if (hr != 0) {
            field_154 = hr;
            return;
        }
    }
    field_138 = 1;
}

// 0x48B8D0 — map a DirectDraw HRESULT to the engine's small error code
// (0 for DD_OK, -1 for anything unknown).
MATCH_FUNC(0x48B8D0)
int TMousePointer::MapError_48B8D0(long hr)
{
    switch (hr) {
    case (long)0x80004005: return 1;
    case (long)0x80004001: return 0x11;
    case (long)0x80070057: return 4;
    case (long)0x88760037: return 0x12;
    case (long)0x8876006E: return 2;
    case (long)0x88760082: return 3;
    case (long)0x88760096: return 5;
    case (long)0x887600B4: return 6;
    case (long)0x887600CD: return 8;
    case (long)0x887600FA: return 0xa;
    case (long)0x88760118: return 0xb;
    case (long)0x88760122: return 0xc;
    case (long)0x88760136: return 0xd;
    case (long)0x88760154: return 0xe;
    case (long)0x887601AE: return 0xf;
    case (long)0x8876023F: return 7;
    case (long)0x887601C2: return 0x10;
    case (long)0x88760240: return 9;
    case 0: return 0;
    default: return -1;
    }
}
