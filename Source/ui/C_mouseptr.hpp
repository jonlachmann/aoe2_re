// TMousePointer — the mouse-pointer object (engine name from the scoped assert
// string "mouseptr::LoadCursors", 0x65320C). Layout evidence from
// LoadCursors 0x48A8C0 and the matched row selectors 0x48B3C0/0x48B420
// (ui/mouseptr.cpp, folded from the S48B3C0 view in structure pass 4).
#pragma once

#include "Function.hpp"
#include "ptrint.h"

#include "gfx/TDrawArea.hpp"  // draw surfaces (field_3C is the DD surface)
struct TMPSurf;

// IDirectDrawSurface-shaped view used by the mouseptr blits.
#include "gfx/TRect.hpp"   // folded: DARect460180, DARect460880, E5E0_Rect, R446EA0Rect, R6251Rect, Rect445E70, S4B6AARect, S4B75E0Rect, S59A0Rect, S5AC4Rect, SGOvRect_4DA4B0, T45DFRect, T4B3950Rect, T4B4030Rect, T5AC2E0Rect, T5B4590Rect, TMousePtrRect, TObRect, TPanelRect, TRect41D6A0, V5D_Rect, ViewRect, tagRECT_
struct TMousePtrPoint {
    int x, y;
};
struct TMPSurfVtbl {
    void* slot_00[5];
    long (__stdcall *Blt)(TMPSurf* self, TRect* dst, TMPSurf* src, TRect* srcr, int flags, void* fx); // +0x14
    void* slot_18;
    long (__stdcall *BltFast)(TMPSurf* self, int x, int y, TMPSurf* src, TRect* srcr, int flags); // +0x1C
    void* slot_20[7];
    long (__stdcall *GetClipper)(TMPSurf* self, void** out);  // +0x3C
    void* slot_40[12];
    long (__stdcall *SetClipper)(TMPSurf* self, void* clip);  // +0x70
};
struct TMPSurf { TMPSurfVtbl* lpVtbl; };

#include "ui/T51E7F0Entry.hpp"  // the .shp/.slp shape object (TShapeRow, TShape)

// The +0x04 owner passed to Setup 0x48A6F0: first word is the draw system
// (its +0x3C byte gates the cursor, +0x1C/+0x10 are copied), +0x3C a word.
struct TMousePtrSysInner {
    void* hinst_00;
    void* hwnd_4;                 // +0x04 main window
    void* pad_08[2];
    TDrawArea* draw_area_10;          // +0x10 primary draw area
    void* pad_14[2];
    TMPSurf* surface_1c;            // +0x1C primary surface
    void* pad_20[2];
    int pad_28;
    int width_2c;                 // +0x2C screen width
    int height_30;                // +0x30 screen height
    char pad_34[0x3c - 0x34];
    unsigned char field_3c;       // +0x3C
    unsigned char map_to_client_3d;       // +0x3D windowed: map cursor to client
};
struct TMousePtrSys {
    TMousePtrSysInner* inner_0;   // +0x00
    void* hwnd_4;                 // +0x04
    char pad_08[PAD(0x18 - 0x08, 32)];
    int width_18;                 // +0x18
    int height_1c;                // +0x1C
    char pad_20[PAD(0x3c - 0x20, 48)];
    TMPSurf* field_3c;            // +0x3C
};

// was C_mouseptr
class TMousePointer {
public:
    int initialised_0;                  // +0x00
    TMousePtrSys* sys_4;          // +0x04
    TDrawArea* surf_8;            // +0x08 primary surface (built by 0x48AB80)
    TDrawArea* primaryArea_c;           // +0x0C primary draw area
    int count_10;                 // +0x10 cursor frame count
    int count_14;                 // +0x14 surface count
    TDrawArea* surf_18[19];       // +0x18 per-frame draw surfaces
    TShape* entry_64;       // +0x64 cursor shape
    int skipPrerender_68;                 // +0x68 skip pre-render
    int width_6c;                 // +0x6C
    int height_70;                // +0x70
    int field_74, field_78, field_7c, field_80, field_84, field_88;  // +0x74..+0x88
    int lastX_8c, lastY_90;       // +0x8C/+0x90 (-32767 at init)
    int row_94;                 // +0x94 selected row
    int altRow_98;                 // +0x98 selected row (alternate)
    int field_9c, field_a0, field_a4, field_a8, field_ac, field_b0;  // +0x9C..+0xB0
    int field_b4, field_b8, field_bc, field_c0, drawn_c4;  // +0xB4..+0xC4
    TRect rect_c8;        // +0xC8 (zeroed, copied to the four below)
    TRect rect_d8;        // +0xD8
    TRect rect_e8;        // +0xE8
    TRect rect_f8;        // +0xF8
    TRect rect_108;       // +0x108
    TRect rect_118;       // +0x118 alternate-row hot rect
    TMPSurf* savedSurf_128;           // +0x128 surface the saved rects belong to
    TMPSurf* backBuffer_12c;           // +0x12C owner surface (back buffer)
    TMPSurf* primary_130;           // +0x130 primary surface
    int enabled_134;                // +0x134
    int field_138, detached_13c, field_140, hotRectOn_144;  // +0x138..+0x144
    int hotRectActive_148, field_14c;     // +0x148/+0x14C
    int lastDraw_150;                // +0x150 timeGetTime() - 36 at init
    int field_154;                // +0x154
    char name_158[0x104];         // +0x158 shape file name
    int id_25c;                   // +0x25C shape resource id
    int field_260;                // +0x260
    int field_264;                // +0x264

    TMousePointer* Init_48A410(int skip_prerender);
    int Setup_48A6F0(int enable, TMousePtrSys* sys, char* name, int id, int count);

    void Shutdown_48A5D0();
    int Detach_48A610();
    int Reattach_48A670(TMousePtrSys* sys);
    int LoadCursors_48A8C0(char* name, int id, int keep);
    void FreeSurfaces_48AB10();
    int CreateSurfaces_48AB80();
    int Track_48ACF0();
    void Draw_48B000(int force);
    void Erase_48B300();
    void Disable_48B490();
    void Enable_48B4F0();
    void Center_48B540();
    void SelectRow_48B3C0(int row);       // 0x48B3C0 cursor frame `row` into +0x74/+0x78, +0xA4..+0xB0
    void SelectAltRow_48B420(int row);    // 0x48B420 same into +0x7C/+0x80, +0xB4..+0xC0
    void Poll_48B5B0();
    int MapError_48B8D0(long hr);
    int GetHotRect_48A860();
    int Both_48A870();
    void SetHotRect_48A890(int a, int b, int c, int d);
    void Reset_48B530();
    void SetHotRectOn_48A840(int v);      // 0x48A840 +0x144 (linker-folded setter; matched as S48SetBulk)
    void SetHotRectActive_48A850(int v);  // 0x48A850 +0x148 (likewise)
};

// 0x48A840/0x48A850/0x48E330 setter views (bodies in ui/C_mouseptr.cpp).
class S48SetBulk {
public:
    void SetHotRectOn_48A840(int v);
    void SetHotRectActive_48A850(int v);
    void SetByte_48E330(unsigned char v);
};
