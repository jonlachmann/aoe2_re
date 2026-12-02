// C_mouseptr — the mouse-pointer object (engine name from the scoped assert
// string "mouseptr::LoadCursors", 0x65320C). Layout evidence from
// LoadCursors 0x48A8C0 and the matched row selectors 0x48B3C0/0x48B420
// (free_ui.cpp, S48B3C0 view of the same object).
#pragma once

#include "Function.hpp"

// Draw-surface methods (bodies in Source/gfx/draw_area.cpp where defined;
// same signatures so the symbols resolve to those definitions).
struct TMPSurf;
class TDrawArea {
public:
    char pad_000[0x3c];           // 0x208-byte surface object
    TMPSurf* dds_3c;              // +0x3C DirectDraw surface
    char pad_040[0x208 - 0x40];
    TDrawArea(char* name, int a2);  // 0x45F8E0
    ~TDrawArea();                 // 0x45FA20
    int M_45FB60(int a1, int a2, int a3, int a4, int a5);
    void M_460180(void* rect, int color);
    void SetMode_460EC0(int mode, unsigned char flag);
    int Lock_45FD90(int unused, int flags);
    void Unlock_45FE10(int unused);
    void FillRect_461490(int x0, int y0, int x1, int y1, int color);
};

// IDirectDrawSurface-shaped view used by the mouseptr blits.
struct TMousePtrRect {
    int left, top, right, bottom;
};
struct TMousePtrPoint {
    long x, y;
};
struct TMPSurfVtbl {
    void* slot_00[5];
    long (__stdcall *Blt)(TMPSurf* self, TMousePtrRect* dst, TMPSurf* src, TMousePtrRect* srcr, int flags, void* fx); // +0x14
    void* slot_18;
    long (__stdcall *BltFast)(TMPSurf* self, int x, int y, TMPSurf* src, TMousePtrRect* srcr, int flags); // +0x1C
    void* slot_20[7];
    long (__stdcall *GetClipper)(TMPSurf* self, void** out);  // +0x3C
    void* slot_40[12];
    long (__stdcall *SetClipper)(TMPSurf* self, void* clip);  // +0x70
};
struct TMPSurf { TMPSurfVtbl* lpVtbl; };

// One 0x20-byte shape frame row of the 0x51E7F0 entry's +0x10 table.
struct TShapeRow {
    int field_00;
    int field_04;
    int field_08;
    int field_0c;
    int width_10;                 // +0x10
    int height_14;                // +0x14
    int hotspot_x_18;             // +0x18
    int hotspot_y_1c;             // +0x1C
};

// The 0x1C-byte SLP shape entry built by 0x51E7F0 (dtor 0x51EAE0).
class T51E7F0Entry {
public:
    int field_0;
    int field_4;
    void* field_8;
    void* field_c;
    TShapeRow* rows_10;           // +0x10
    unsigned char valid_14;       // +0x14
    char pad_15[0x18 - 0x15];
    int count_18;                 // +0x18 frame count
    T51E7F0Entry(char* a1, int a2);
    ~T51E7F0Entry();
    int Draw_51EFF0(TDrawArea* area, int x, int y, int frame, int color);
    int Draw_51F1A0(TDrawArea* area, int x, int y, int frame, int color);  // mirrored variant
};

// The +0x04 owner passed to Setup 0x48A6F0: first word is the draw system
// (its +0x3C byte gates the cursor, +0x1C/+0x10 are copied), +0x3C a word.
struct TMousePtrSysInner {
    char pad_00[0x10];
    TDrawArea* field_10;          // +0x10 primary draw area
    char pad_14[0x1c - 0x14];
    TMPSurf* field_1c;            // +0x1C primary surface
    char pad_20[0x3c - 0x20];
    unsigned char field_3c;       // +0x3C
    unsigned char field_3d;       // +0x3D windowed: map cursor to client
};
struct TMousePtrSys {
    TMousePtrSysInner* inner_0;   // +0x00
    void* hwnd_4;                 // +0x04
    char pad_08[0x18 - 0x08];
    int width_18;                 // +0x18
    int height_1c;                // +0x1C
    char pad_20[0x3c - 0x20];
    TMPSurf* field_3c;            // +0x3C
};

class C_mouseptr {
public:
    int field_0;                  // +0x00
    TMousePtrSys* sys_4;          // +0x04
    TDrawArea* surf_8;            // +0x08 primary surface (built by 0x48AB80)
    TDrawArea* field_c;           // +0x0C primary draw area
    int count_10;                 // +0x10 cursor frame count
    int count_14;                 // +0x14 surface count
    TDrawArea* surf_18[19];       // +0x18 per-frame draw surfaces
    T51E7F0Entry* entry_64;       // +0x64 cursor shape
    int field_68;                 // +0x68 skip pre-render
    int width_6c;                 // +0x6C
    int height_70;                // +0x70
    int field_74, field_78, field_7c, field_80, field_84, field_88;  // +0x74..+0x88
    int field_8c, field_90;       // +0x8C/+0x90 (-32767 at init)
    int field_94;                 // +0x94 selected row
    int field_98;                 // +0x98 selected row (alternate)
    int field_9c, field_a0, field_a4, field_a8, field_ac, field_b0;  // +0x9C..+0xB0
    int field_b4, field_b8, field_bc, field_c0, field_c4;  // +0xB4..+0xC4
    TMousePtrRect rect_c8;        // +0xC8 (zeroed, copied to the four below)
    TMousePtrRect rect_d8;        // +0xD8
    TMousePtrRect rect_e8;        // +0xE8
    TMousePtrRect rect_f8;        // +0xF8
    TMousePtrRect rect_108;       // +0x108
    TMousePtrRect rect_118;       // +0x118 alternate-row hot rect
    TMPSurf* field_128;           // +0x128 surface the saved rects belong to
    TMPSurf* field_12c;           // +0x12C owner surface (back buffer)
    TMPSurf* field_130;           // +0x130 primary surface
    int field_134;                // +0x134
    int field_138, field_13c, field_140, field_144;  // +0x138..+0x144
    int field_148, field_14c;     // +0x148/+0x14C
    int field_150;                // +0x150 timeGetTime() - 36 at init
    int field_154;                // +0x154
    char name_158[0x104];         // +0x158 shape file name
    int id_25c;                   // +0x25C shape resource id
    int field_260;                // +0x260
    int field_264;                // +0x264

    C_mouseptr* Init_48A410(int skip_prerender);
    int Setup_48A6F0(int enable, TMousePtrSys* sys, char* name, int id, int count);

    void Shutdown_48A5D0();
    int LoadCursors_48A8C0(char* name, int id, int keep);
    void FreeSurfaces_48AB10();
    int M_48AB80();
    int Track_48ACF0();
    void Draw_48B000(int force);
    void Erase_48B300();
    void DrawPrimary_48B5B0();
    int MapError_48B8D0(long hr);
};
