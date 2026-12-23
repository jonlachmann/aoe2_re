// scr_cred.cpp: TU164 of the original link order (0x4D6930-0x4D70C0), medium confidence; name: stem.
// Classes: vt:0x624770; debug name "scr_cred" (credits list)
// Assembled by Scripts/tu_move.py from Source/ui/C_pnl_lst.cpp, Source/ui/C_scr_cred.cpp, Source/ui/free_ui.cpp; functions in address order (docs/source_layout.md).

// ---- from Source/ui/C_scr_cred.cpp
#include "ptrint.h"
#include "C_scr_cred.hpp"
#include "crt/crt_callees.hpp"
#include <string.h>

#include "crt/win32_imports.hpp"
extern "C" __declspec(dllimport) unsigned long __stdcall SetTextColor(void* dc, unsigned long color);
extern "C" __declspec(dllimport) int __stdcall SelectClipRgn(void* dc, void* rgn);
extern "C" __declspec(dllimport) void* __stdcall SelectObject(void* dc, void* obj);
extern "C" __declspec(dllimport) int __stdcall SetBkMode(void* dc, int mode);

// 0x4D6930 — constructor (vtable 0x624770): pnl_txt base ctor 0x4B9F70, scroll
// delay/step from a7/a8, clear the scroll state, set up the list (0x4BA310)
// and, on success, its mode, the credits text (0x4D6A50) and colours.
class SdBase4D6930 {             // local view kept: real base ctor/dtor (0x4B9F70/0x4BA100) for the EH frame
public:
    SdBase4D6930();
    ~SdBase4D6930();
    virtual void Vt_00();
};
class C_scr_cred_4D6930 : public SdBase4D6930 {
public:
    char pad_04[0x138 - 4];
    int field_138;                // +0x138 text colour
    int field_13c;                // +0x13C shadow colour
    char pad_140[0x1a8 - 0x140];
    int timerGate_1a8;                // +0x1A8 finished
    int lastTick_1ac;                // +0x1AC scroll offset
    int tickInterval_1b0;                // +0x1B0 last tick
    int field_1b4;                // +0x1B4 tick delay
    int field_1b8;                // +0x1B8 scroll step
    int drawHighlight_1bc;                // +0x1BC end timer armed
    C_scr_cred_4D6930(PTRINT parent, int area, int x, int y, int w, int h, int delay, int step,
                      int f0, int f4, int f8, char* text);
    virtual void Vt_00();
    int M_4BA310(PTRINT a1, PTRINT a2, int a3, int a4, int a5, int a6, int a7, int a8, int a9,
                 PTRINT a10, int a11, int a12, int a13, int a14, int a15, PTRINT a16);
    void SetAlign_4BB9E0(int a1, int a2);
    void M_4BBA20(int a1);
    int SetTextResetTimer_4D6A50(char* text);
    void SetTextColors_4BBA80(int a1, int a2);
};

#include "ui/C_scr_cred.hpp"

// 0x4D6A40 — install the vtable at 0x624770 then forward.
extern char g_vt_624770;
class TD6A40 {
public:
    void Other_4BA100();
};

// ---- from Source/ui/C_pnl_lst.cpp
#include "C_pnl_lst.hpp"
#include "ui/C_pnl_txt.hpp"
#include "C_cluster_4BAE20.hpp"
#include "C_cluster_4AF360.hpp"
#include "ui/C_cluster_49F630.hpp"

// TDropDownPanel — the 0x622744 panel object whose rows are rewritten by the
// 0x4F4Dxx loader. It shares the row geometry offsets with TListPanel but keeps
// a different +0x100/+0x168 layout (pointer and dword).
#include "ui/C_pnl_txt.hpp"
#include "ui/C_cluster_4B8B20.hpp"
#include "ui/S4BD5A0.hpp"
#include "ui/S4BD5E0.hpp"
// TDropDownPanel authoritative class lives in ui/C_vt6258F8.hpp now: its row
// bodies here use the class's fields and matched method signatures.
#include "ui/C_vt6258F8.hpp"
#include "ui/C_pnl_scbr.hpp"

#include "ui/C_cluster_4BD5A0.hpp"

#include "ui/S4BD400.hpp"   // S4BD400 / Tc4BD400

// S4BSetBulk: ui/C_pnl_lst.hpp

// S4BGetBulk: ui/C_pnl_lst.hpp

// S4BCE50: ui/C_pnl_lst.hpp

#include "ui/C_pnl_lst.hpp"

// 0x51E7F0's 0x1C entry object: the ctor (0x51E7F0) takes (char*, int), the
// accessor (matched 0x51EB90) fills four outputs from the +0x10 entry array at
// index 0, and the destructor (matched 0x51EAE0) releases the +0x0C/+0x08
// buffers.
#include "ui/T51E7F0Entry.hpp"

#include "ui/C_cluster_4B8B20.hpp"

#undef S16
#undef I32

// 0x4B60B0 — move the selected row (+0x104) by the low byte of a1: 1 = set to
// a2 (clamped to 0..+0xFC-1, scrolling the +0x100/+0x102 window into view),
// 2/3 = next/previous row, 4/5 = page down/up, 6/7 = home/end. The scroll
// itself goes through 0x4BBF20 with the same codes; then slot +0x20(1) and,
// when the row changed and is valid, the +0x40 owner's slot +0xC4, whose eax is
// returned on that path; otherwise the new row (`ret 0xc`). Matched with the
// 4/5 store duplicated in both arms and +0x40 read in the condition, not hoisted.
#define Owner40() (((T4B60B0Owner *)this->parent_40))
#undef Owner40

#include "ui/Tc4BD7A0.hpp"

// sub_4BD400 (VA 0x4BD400) - member: index of the +0xf8 list node whose +8
// dword equals the arg (following +0x24), or -1.

#undef Owner40

// ---- from Source/ui/free_ui.cpp
// free_ui — ui-region free functions migrated from Source/simple.
// Sections keep per-file order; preambles are carried only when the file's
// first marker lives in another module.
#include "Function.hpp"
#include "globals.hpp"
#include "matched_mem.h"
#include "ui/C_vt622060.hpp"   // panel base TPanel + panel_ez TEasy_Panel
#include "ui/C_pnl_lst.hpp"
#include "ui/S4ACB60.hpp"      // authoritative player owner-link view (4ACB60)
#include "ui/S497D80.hpp"      // authoritative 0xC helper record (497D80/497D90)
#include "ui/Obs_496480.hpp"   // authoritative obstacle-polygon class

// 0x49F240 — obstruction manager (RGE_Object_Manager): clear +0x68 counter
// [index] (gfx/C_vt620A64.cpp calls it on g_object_manager_66db74).
#include "ui/C_cluster_49B030.hpp"

// Batch 20: verified leaf helpers written manually as class methods.
// Direct translations of Source/autopilot/auto_*.c with `self[N]` replaced by
// declared fields at the same byte offsets; arithmetic order preserved.

// 0x4A9F20 — round a byte field up to a multiple of four.
#include "ui/S4A9F20.hpp"

#include "ui/S488310.hpp"

#include "ui/C_cluster_49F630.hpp"

#include "ui/S4ACC84.hpp"
#include "ui/C_pnl_btn.hpp"

#ifndef MATCHED_NATIVE
#include "sim/C_vt62C1E0.hpp"   // game object g_game_6645c4 (was carried by the RMS section)
#endif

// Tail-jump forwarders (address order), unclassed ui-region starts.

#include "ui/T49AD80List.hpp"

// 0x49AEB0 — 0x49AC80 over this list's entries (unit pointers).
#include "ui/C_cluster_49A240.hpp"   // TCollectMaster

// 0x48F980 (tail-call forwarder to 0x48F990) is RGE_Action_Object::Follow_48F980
// in app/C_vt61CE24.cpp.

// 0x497D90 — call the helper on the nonzero field at +0.
// 0x4B27DF is not a function: the catalog entry is the `if (f8) f8->V53(0,0)`
// tail of the matched 0x4B27C0 (C_pnl_lst.cpp), so it has no entry here.

#include "ui/S498DC0.hpp"

// 0x49F730 / 0x49F960 (TPanelSystem) live in ui/C_cluster_49F630.cpp.

#include "sim/C_vt62C1E0.hpp"   // game object g_game_6645c4

#include "sim/C_cluster_520CE0.hpp"

#include "sim/C_vt62C1E0.hpp"
#include "ui/C_pnl_pic.hpp"

// 0x4D6D40 / 0x4D6E50 — the incremental form of the timed palette fade
// 0x422FF0: 0x4D6D40 latches the arguments in globals and snapshots the start
// palette, 0x4D6E50 blends one frame (returns 1 once it clamped to 100 / 0).
#include "game/PalEntry422FF0.hpp"
#ifndef MATCHED_NATIVE
#include "app/rge_moving_object_shared.hpp"   // S4D6D40Area
extern void __cdecl Blend_422E20(PaletteEntry* from, PaletteEntry* out, int target,
                                 int percent, int a5, int a6);
extern PaletteEntry g_fade_start_palette_740260[256];  // start palette
extern PaletteEntry g_fade_palette_73fe60[256];  // blended palette
extern char g_fade_in_740660;                 // fade in
extern int g_fade_target_740664;                  // target colour
extern float g_fade_duration_73fe58;                // duration (s)
extern int g_fade_arg5_73fe4c;                  // kept entry 1
extern int g_fade_arg6_73fe48;                  // kept entry 2
extern S4D6D40Area* g_fade_area_740668;         // draw area
extern int g_fade_start_73fe5c;                  // start time
extern float g_fade_duration_sq_73fe54;                // duration squared
extern int g_fade_percent_73fe50;                  // percent

#endif

MATCH_FUNC(0x4D6930)
C_scr_cred_4D6930::C_scr_cred_4D6930(PTRINT parent, int area, int x, int y, int w, int h, int delay,
                                     int step, int f0, int f4, int f8, char* text)
    : field_1b4(delay), field_1b8(step)
{
    lastTick_1ac = 0;
    tickInterval_1b0 = 0;
    timerGate_1a8 = 0;
    drawHighlight_1bc = 0;
    if (M_4BA310(area, parent, x, y, w, h, f0, f4, f8, 0, 0, 0, 0, 0, 0, 0)) {
        SetAlign_4BB9E0(3, 0);
        M_4BBA20(1);
        SetTextResetTimer_4D6A50(text);
        SetTextColors_4BBA80(field_138, field_13c);
    }
}

MATCH_FUNC(0x4D6A20)
TRIBE_Panel_Credits* TRIBE_Panel_Credits::D_4D6A20(int flags)
{
    (this)->Dtor_4D6A40();
    if (flags & 1)
        free_5F90B0(this);
    return this;
}

MATCH_FUNC(0x4D6A40)
void TRIBE_Panel_Credits::Dtor_4D6A40()
{
    *(void**)this = &g_vt_624770;
    ((TD6A40*)this)->Other_4BA100();
}

#pragma function(strcmp)
// 0x4D6A50 — text setter: run 0x4BA5C0 with the incoming string and a zero
// index, then clear the +0x1B0 interval, +0x1AC stamp and +0x1A8 gate in that
// descending order and return 0x4BA5C0's result. One stack argument (`ret 4`).
MATCH_FUNC(0x4D6A50)
int TListPanel::SetTextResetTimer_4D6A50(PTRINT a1)
{
    int result = SetTextLines_4BA5C0(a1, 0);
    tickInterval_1b0 = 0;
    lastTick_1ac = 0;
    timerGate_1a8 = 0;
    return result;
}

#pragma intrinsic(strcmp)
// 0x4D6A90 — slot +0x4C idle: every +0x1B4 ms advance the scroll offset by
// +0x1B8 and redraw; once the end timer expired tell the parent (code 1).
MATCH_FUNC(0x4D6A90)
int TRIBE_Panel_Credits::Idle_4D6A90()
{
    if (!tickInterval_1b0)
        tickInterval_1b0 = timeGetTime();
    else
    {
        unsigned long now = timeGetTime();
        if (now - tickInterval_1b0 < (unsigned long)autoScrollUp_1b4)
            return 0;
        lastTick_1ac += autoScrollDown_1b8;
        SetRedraw_20(1);
        tickInterval_1b0 = now;
    }
    if (timerGate_1a8 && parent_40)
        parent_40->Notify_C4(this, 1, 0, 0);
    return Idle_4A1160();
}

// 0x4D6B20 — slot +0x30 draw: parent background, then every line with its
// shadow in the list font, clipped to the panel.
MATCH_FUNC(0x4D6B20)
void TRIBE_Panel_Credits::Draw_4D6B20()
{
    void* dc;
    void* old;
    short i;

    need_redraw_38 = 0;
    if (render_area_20 && visible_70 && active_6c)
    {
        parent_40->DrawBackground_34(clip_rect_24);
        BeginDraw_28(0);
        dc = (void*)render_area_20->GetDC_45FE50("scr_cred::draw");
        if (dc)
        {
            SelectClipRgn(dc, (void*)clip_rgn_8c);
            old = SelectObject(dc, (void*)font_108);
            SetBkMode(dc, 1);
            for (i = 0; i < lineCount_fc; i++)
                DrawLine_4D6C00((PTRINT)dc, i, i, textColor_138, shadowColor_13c);
            SelectObject(dc, old);
            SelectClipRgn(dc, 0);
            render_area_20->ReleaseDC_45FEA0("scr_cred::draw");
        }
        EndDraw_2C();
    }
}

// 0x4D6C00 — draw one credits line: lay it out through the pnl_lst line
// helper, latch the 12 s end timer once the last line is on screen (and flag
// +0x1A8 when it expires), then draw the text with a (-1, +1) shadow.
MATCH_FUNC(0x4D6C00)
void TRIBE_Panel_Credits::DrawLine_4D6C00(PTRINT dc, short line, short row, int color, int shadow)
{
    int rect[4];
    int len;
    int x;
    int y;
    int r;
    char* text;

    MeasureRow_4BCBC0(dc, line, row, rect, 0, 0);
    x = rect[0];
    y = height_18 - lastTick_1ac + rect[1];
    if (drawHighlight_1bc && timeGetTime() - time_1c0 > 12000)
        timerGate_1a8 = 1;
    if (y + lineHeight_11c > height_18 + y_10 - 1 || y < y_10)
        return;
    r = row;
    text = (char*)GetLineText_11C(r);
    if (!text)
        return;
    len = strlen(text);
    if (r == lineCount_fc - 1 && drawHighlight_1bc == 0)
    {
        drawHighlight_1bc = 1;
        time_1c0 = timeGetTime();
    }
    SetTextColor((void*)dc, shadow);
    TextOutA((void*)dc, x - 1, y + 1, text, (short)len);
    SetTextColor((void*)dc, color);
    TextOutA((void*)dc, x, y, text, (short)len);
}

#pragma function(memcpy)
#pragma function(strlen)
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x4D6D40)
void __cdecl FadeStart_4D6D40(S4D6D40Area* area, int target, float duration, char fade_in,
                              PaletteEntry* src, int a5, int a6)
{
    int i;

    g_fade_area_740668 = area;
    g_fade_target_740664 = target;
    g_fade_duration_73fe58 = duration;
    g_fade_in_740660 = fade_in;
    g_fade_arg5_73fe4c = a5;
    g_fade_arg6_73fe48 = a6;
    for (i = 0; i < 256; i++)
    {
        g_fade_start_palette_740260[i].peRed = 0;
        g_fade_palette_73fe60[i].peRed = 0;
        g_fade_start_palette_740260[i].peBlue = 0;
        g_fade_palette_73fe60[i].peBlue = 0;
        g_fade_start_palette_740260[i].peGreen = 0;
        g_fade_palette_73fe60[i].peGreen = 0;
        g_fade_start_palette_740260[i].peFlags = 0;
        g_fade_palette_73fe60[i].peFlags = 0;
    }
    if (src == 0)
    {
        area->CopyPalette_461C70(g_fade_start_palette_740260);
    }
    else
    {
        for (i = 0; i < 256; i++)
        {
            g_fade_start_palette_740260[i].peRed = src[i].peRed;
            g_fade_start_palette_740260[i].peBlue = src[i].peBlue;
            g_fade_start_palette_740260[i].peGreen = src[i].peGreen;
            g_fade_start_palette_740260[i].peFlags = src[i].peFlags;
        }
    }
    g_fade_start_73fe5c = timeGetTime();
    g_fade_duration_sq_73fe54 = g_fade_duration_73fe58 * g_fade_duration_73fe58;
    g_fade_percent_73fe50 = g_fade_in_740660 == 1 ? 0 : 100;
}
#endif

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x4D6E50)
int __cdecl FadeStep_4D6E50()
{
    unsigned char done = 0;
    float t;

    if (g_fade_in_740660 == 1)
    {
        t = (float)(int)(timeGetTime() - g_fade_start_73fe5c) * 0.001f;
        if (g_fade_duration_73fe58 <= 0.0 || t > g_fade_duration_73fe58 || t < 0.0f ||
            (g_fade_percent_73fe50 = (int)(t * t / g_fade_duration_sq_73fe54 * 100.0f)) >= 100)
        {
            g_fade_percent_73fe50 = 100;
            done = 1;
        }
    }
    else
    {
        t = g_fade_duration_73fe58 - (float)(int)(timeGetTime() - g_fade_start_73fe5c) * 0.001f;
        if (g_fade_duration_73fe58 <= 0.0 || t > g_fade_duration_73fe58 || t < 0.0f ||
            (g_fade_percent_73fe50 = (int)(t * t / g_fade_duration_sq_73fe54 * 100.0f)) <= 0)
        {
            g_fade_percent_73fe50 = 0;
            done = 1;
        }
    }
    Blend_422E20(g_fade_start_palette_740260, g_fade_palette_73fe60, g_fade_target_740664, g_fade_percent_73fe50, g_fade_arg5_73fe4c, g_fade_arg6_73fe48);
    g_fade_area_740668->SetPalette_461CA0(g_fade_palette_73fe60);
    return done;
}
#endif

// 0x4D6FC0 — the text / shadow colour pair of colour selector `v` (white
// otherwise).
MATCH_FUNC(0x4D6FC0)
extern "C" void __cdecl sub_4D6FC0(int v, int* color, int* shade)
{
    switch (v)
    {
    case 0:
        *color = 0xff0000;
        *shade = 0;
        return;
    case 1:
        *color = 0xff;
        *shade = 0;
        return;
    case 2:
        *color = 0xff00;
        *shade = 0;
        return;
    case 3:
        *color = 0xffff;
        *shade = 0;
        return;
    case 4:
        *color = 0xffff00;
        *shade = 0;
        return;
    case 5:
        *color = 0xff00ff;
        *shade = 0;
        return;
    case 6:
        *color = 0xdfdfdf;
        *shade = 0;
        return;
    case 7:
        *color = 0x182ff;
        *shade = 0;
        return;
    }
    *color = 0xffffff;
    *shade = 0;
}
