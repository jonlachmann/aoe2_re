// C_cluster_45DF20 — cluster anchored at 0x45DF20 (gfx region).
// This TU carries the 6-byte global function-pointer thunk at 0x5ECE5C. The
// target pointer lives in runtime data at 0x61C014.
#pragma once

#include "Function.hpp"

// Object at +0x18 is a COM interface (IDirectDraw-shaped): slots are
// __stdcall with an explicit this, called through lpVtbl.
struct T45DFObj;
struct T45DFSurf;
struct T45DFPal;
struct T45DFClip;
#include "gfx/TRect.hpp"   // folded: DARect460180, DARect460880, E5E0_Rect, R446EA0Rect, R6251Rect, Rect445E70, S4B6AARect, S4B75E0Rect, S59A0Rect, S5AC4Rect, SGOvRect_4DA4B0, T45DFRect, T4B3950Rect, T4B4030Rect, T5AC2E0Rect, T5B4590Rect, TMousePtrRect, TObRect, TPanelRect, TRect41D6A0, V5D_Rect, ViewRect, tagRECT_
#include "gfx/PaletteEntry.hpp"
// DDPIXELFORMAT (0x20 bytes).
struct T45DFPixFmt {
    int dwSize, dwFlags, dwFourCC, dwRGBBitCount;
    int dwRBitMask, dwGBitMask, dwBBitMask, dwAlphaMask;
};
// DDSURFACEDESC (0x6C bytes).
struct T45DFSurfDesc {
    int dwSize;                   // +0x00
    int dwFlags;                  // +0x04
    int dwHeight;                 // +0x08
    int dwWidth;                  // +0x0C
    int lPitch;                   // +0x10
    int dwBackBufferCount;        // +0x14
    int dwRefreshRate;            // +0x18
    int dwAlphaBitDepth;          // +0x1C
    int dwReserved;               // +0x20
    void* lpSurface;              // +0x24
    int ckeys[8];                 // +0x28
    T45DFPixFmt ddpfPixelFormat;  // +0x48
    int ddsCaps;                  // +0x68
};
// DDBLTFX (0x64 bytes).
struct T45DFBltFx {
    int dwSize;                   // +0x00
    int pad_04[0x13];
    int dwFillColor;              // +0x50
    int pad_54[4];
};
// DDCAPS (0x17C bytes).
struct T45DFCaps {
    int dwSize;                   // +0x00
    int dwCaps;                   // +0x04
    int dwCaps2;                  // +0x08
    int dwCKeyCaps;               // +0x0C
    int pad_10[0x5b];
};
struct T45DFObjVtbl {
    void* QueryInterface;         // +0x00
    void* AddRef;                 // +0x04
    int (__stdcall *Release)(T45DFObj* self);                      // +0x08
    void* Compact;                // +0x0C
    int (__stdcall *CreateClipper)(T45DFObj* self, int flags, T45DFClip** out, void* outer); // +0x10
    int (__stdcall *CreatePalette)(T45DFObj* self, int flags, PaletteEntry* pe, T45DFPal** out, void* outer); // +0x14
    int (__stdcall *CreateSurface)(T45DFObj* self, T45DFSurfDesc* sd, T45DFSurf** out, void* outer); // +0x18
    void* DuplicateSurface;       // +0x1C
    int (__stdcall *EnumDisplayModes)(T45DFObj* self, int a1, int a2, void* ctx, int cb); // +0x20
    void* EnumSurfaces;           // +0x24
    void* FlipToGDISurface;       // +0x28
    int (__stdcall *GetCaps)(T45DFObj* self, T45DFCaps* hw, T45DFCaps* hel); // +0x2C
    int (__stdcall *GetDisplayMode)(T45DFObj* self, T45DFSurfDesc* sd); // +0x30
    void* slot_34[6];
    int (__stdcall *RestoreDisplayMode)(T45DFObj* self);           // +0x4C
    int (__stdcall *SetCooperativeLevel)(T45DFObj* self, void* hwnd, int flags); // +0x50
    int (__stdcall *SetDisplayMode)(T45DFObj* self, int w, int h, int bpp); // +0x54
};
struct T45DFObj {
    T45DFObjVtbl* lpVtbl;
};
// IDirectDrawSurface-shaped.
struct T45DFSurfVtbl {
    void* slot_00[2];
    int (__stdcall *Release)(T45DFSurf* self);                  // +0x08
    void* slot_0c[2];
    int (__stdcall *Blt)(T45DFSurf* self, TRect* dst, T45DFSurf* src, TRect* srcr, int flags, T45DFBltFx* fx); // +0x14
    void* slot_18[0x12];
    int (__stdcall *IsLost)(T45DFSurf* self);                   // +0x60
    void* slot_64[2];
    int (__stdcall *Restore)(T45DFSurf* self);                  // +0x6C
    int (__stdcall *SetClipper)(T45DFSurf* self, T45DFClip* c); // +0x70
    void* slot_74[2];
    int (__stdcall *SetPalette)(T45DFSurf* self, T45DFPal* p); // +0x7C
};
struct T45DFSurf { T45DFSurfVtbl* lpVtbl; };
// IDirectDrawPalette-shaped.
struct T45DFPalVtbl {
    void* slot_00[2];
    int (__stdcall *Release)(T45DFPal* self);                   // +0x08
    void* slot_0c[3];
    int (__stdcall *SetEntries)(T45DFPal* self, int flags, int base, int n, PaletteEntry* pe); // +0x18 (IDirectDrawPalette::SetEntries; +0x10 is GetEntries)
};
struct T45DFPal { T45DFPalVtbl* lpVtbl; };
// IDirectDrawClipper-shaped.
struct T45DFClipVtbl {
    void* slot_00[2];
    int (__stdcall *Release)(T45DFClip* self);                  // +0x08
    void* slot_0c[5];
    int (__stdcall *SetHWnd)(T45DFClip* self, int flags, void* hwnd); // +0x20
};
struct T45DFClip { T45DFClipVtbl* lpVtbl; };

// The 0x208 screen/state object built by 0x45EAE0 (ctor 0x45F8E0; the
// five-argument mode call 0x45FB60 is matched in free_gfx.cpp).
class S_45FB60 {
public:
    char pad_00[0x3c];
    void* Surface_3C;               // +0x3C back-buffer surface
    char pad_40[0xf4 - 0x40];
    int Restored_F4;                 // +0xF4 draw-area active flag (cleared by Clear_45EA60)
    char pad_f8[0x208 - 0xf8];
    S_45FB60(char* name, int a2);
    char Restore_45FC30();
    int M_45FB60(int a1, int a2, int a3, int a4, int a5);
    void SetSize_45FED0(int w, int h, int extra);   // 0x45FED0 (TDrawArea::SetSize)
    ~S_45FB60();                              // 0x45FA20
};

// +0x14 list node of draw areas: {area, ?, next}.
struct T45DFNode {
    S_45FB60* area;               // +0x00
    int field_04;                 // +0x04
    T45DFNode* next;              // +0x08
};

// was C_cluster_45DF20
class TDrawSystem {
public:
    void* hinst_00;               // +0x00 hinstance
    void* hwnd_04;               // +0x04 hwnd
    void* gdi_pal_08;               // +0x08 GDI palette (or 0)
    S_45FB60* back_area_0c;       // +0x0C "Back Buffer" draw area (0x45EAE0)
    S_45FB60* primary_area_10;    // +0x10 "Primary Surface" draw area (DirectDraw only)
    T45DFNode* areas_14;          // +0x14 draw-area list
    T45DFObj* ddraw_18;           // +0x18 IDirectDraw
    T45DFSurf* primary_1c;          // +0x1C primary surface
    T45DFClip* clipper_20;          // +0x20 clipper
    T45DFPal* palette_24;           // +0x24 palette
    int sysmem_28;                 // +0x28
    int width_2c;                 // +0x2C width
    int height_30;                 // +0x30 height
    int bpp_34;                 // +0x34 bpp
    int error_38;                 // +0x38 error code
    char draw_type_3c;                // +0x3C fullscreen (1/2)
    char screen_mode_3d;                // +0x3D mode (1/2)
    char pad_3e[2];
    int mode_set_40;                 // +0x40 display mode set
    int field_44;                 // +0x44
    int field_48;                 // +0x48
    int field_4c;                 // +0x4C
    int field_50;                 // +0x50
    int has_640x480x8_54;                 // +0x54 640x480x8 (also: GDI probe flag)
    int has_800x600x8_58;                 // +0x58 800x600x8
    int has_1024x768x8_5c;                 // +0x5C 1024x768x8
    int has_1280x1024x8_60;                 // +0x60 1280x1024x8
    int has_1600x1200x8_64;                 // +0x64 1600x1200x8
    int has_320x200x8_68;                 // +0x68 320x200x8
    int has_320x240x8_6c;                 // +0x6C 320x240x8
    int has_320x200x16_70;                 // +0x70 320x200x16
    int has_320x240x16_74;                 // +0x74 320x240x16
    int has_640x480x16_78;                 // +0x78 640x480x16
    int has_800x600x16_7c;                 // +0x7C 800x600x16
    int has_1024x768x16_80;                 // +0x80 1024x768x16
    int field_84;                 // +0x84
    int has_320x200x24_88;                 // +0x88 320x200x24
    int has_320x240x24_8c;                 // +0x8C 320x240x24
    int has_640x480x24_90;                 // +0x90 640x480x24
    int has_800x600x24_94;                 // +0x94 800x600x24
    int has_1024x768x24_98;                 // +0x98 1024x768x24
    int field_9c;                 // +0x9C
    int has_320x200x32_a0;                 // +0xA0 320x200x32
    int has_320x240x32_a4;                 // +0xA4 320x240x32
    int has_640x480x32_a8;                 // +0xA8 640x480x32
    int has_800x600x32_ac;                 // +0xAC 800x600x32
    int has_1024x768x32_b0;                 // +0xB0 1024x768x32
    int field_b4;                 // +0xB4
    PaletteEntry pal_entries_b8[256];  // +0xB8 palette entries (to 0x4B8)

    void M_5ECE5C();
    void EnumModes_45DF20(int a1);
    static int __stdcall EnumModesCb_45DFE0(T45DFSurfDesc* sd, TDrawSystem* ctx);
    int HasMode_45E2C0(int w, int h, int bpp);
    int Open_45E4C0(void* inst, void* hwnd, void* pal, char fullscreen, char mode,
                 int w, int h, int flag);
    int CreateSurfaces_45EAE0();
    void Clear_45EA60();
    char Restore_45E930();
    void Present_45EF10(TRect* r);
    int SetMode_45E7E0(int w, int h, int bpp);
    void Clear_45E8F0();
    void Release_45EA80();
    void Shutdown_45DE90();
    void PaletteChanged_45EE50(void* a1, int a2, int a3, int a4);
    int Realize_45EE80(void* a1, int a2, int a3, int a4);
    int Lost_45F0A0(int hr);
    int Fail_45F0F0(int hr);
    int Err_45F1A0(int hr);
    int Err_45F3F0(int hr);
    int Nearest_45F650(int r, int g, int b);
    void Hook_45F6F0(int start, int count, PaletteEntry* pal);
    TDrawSystem* Init_45DDB0();  // 0x45DDB0
    void SetPaletteEntries_45F8A0();            // 0x45F8A0 push +0xB8 into the DirectDraw palette
    void SetPalette_45F5C0(void* a1);   // moved from C_cluster_45F5C0 (rename.py)
};

// 0x45EDE0 view of the display device (same object as C_cluster_45DF20: +0x2C width, +0x30 height, +0x3C/+0x3D modes).
#include "gfx/T45EDE0Sub.hpp"
class S45EDE0 {
public:
    char pad_00[4];
    void* hwnd_04;                 // +0x04 pair source
    char pad_08[0x0c - 0x08];
    TDrawArea* back_area_0c;           // +0x0C receiver
    TDrawArea* primary_area_10;           // +0x10 optional receiver
    char pad_14[0x2c - 0x14];
    int width_2c;                   // +0x2C pair A
    int height_30;                   // +0x30 pair B
    char pad_34[0x3c - 0x34];       // +0x34..+0x3C
    unsigned char draw_type_3c;         // +0x3C mode
    unsigned char screen_mode_3d;         // +0x3D mode
    void Resize_45EDE0(int a1, int a2, int a3, int a4);
};
