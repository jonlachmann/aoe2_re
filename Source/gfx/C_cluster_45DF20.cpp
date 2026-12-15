#include "C_cluster_45DF20.hpp"

extern void (*g_pfn_61c014)();
extern "C" __declspec(dllimport) void* __stdcall CreateICA(const char* driver, const char* device, const char* output, const void* mode);
extern "C" __declspec(dllimport) int __stdcall GetDeviceCaps(void* dc, int index);
extern "C" __declspec(dllimport) int __stdcall DeleteDC(void* dc);
extern int __stdcall Hook_5ECE5C(int a1, int a2, int a3);


// S45EDE0 (with gfx/T45EDE0Sub.hpp): gfx/C_cluster_45DF20.hpp
extern void (__stdcall *g_61C2C4)(void* a1, int* a2);

MATCH_FUNC(0x45EA60)
void C_cluster_45DF20::Clear_45EA60()
{
    T45DFNode* n = areas_14;
    field_4c = 0;
    while (n != 0) {
        n->area->Restored_F4 = 0;
        n = n->next;
    }
}

MATCH_FUNC(0x45EDE0)
void S45EDE0::Resize_45EDE0(int a1, int a2, int a3, int a4)
{
    if (back_area_0c == 0)
        return;
    if (draw_type_3c == 1 || screen_mode_3d == 1)
    {
        int data[4];
        g_61C2C4(hwnd_04, data);
        width_2c = data[2];
        height_30 = data[3];
    }
    if (primary_area_10 != 0)
        primary_area_10->SetSize_45FED0(width_2c, height_30, 0);
    back_area_0c->SetSize_45FED0(width_2c, height_30, 0);
}

MATCH_FUNC(0x5ECE5C)
void C_cluster_45DF20::M_5ECE5C()
{
    g_pfn_61c014();
}

// 0x45DE90 — shut down: clear a windowed (mode 2) primary to black, release
// the draw areas (0x45EA80), the palette and clipper, restore the display
// mode when it was changed, and release the DirectDraw object.
MATCH_FUNC(0x45DE90)
void C_cluster_45DF20::Shutdown_45DE90()
{
    if (screen_mode_3d == 2 && primary_1c != 0) {
        T45DFBltFx fx;
        fx.dwSize = 0x64;
        fx.dwFillColor = 0;
        primary_1c->lpVtbl->Blt(primary_1c, 0, 0, 0, 0x1000400, &fx);
    }
    Release_45EA80();
    if (ddraw_18 != 0) {
        if (palette_24 != 0) {
            palette_24->lpVtbl->Release(palette_24);
            palette_24 = 0;
        }
        if (clipper_20 != 0) {
            clipper_20->lpVtbl->Release(clipper_20);
            clipper_20 = 0;
        }
        if (mode_set_40 != 0) {
            ddraw_18->lpVtbl->RestoreDisplayMode(ddraw_18);
            mode_set_40 = 0;
        }
        ddraw_18->lpVtbl->Release(ddraw_18);
        ddraw_18 = 0;
    }
}

// 0x45DF20 — with a zero argument, set +0x54 = 1, open a "DISPLAY" info
// context (CreateICA, IAT 0x61C050), read HORZRES/VERTRES via GetDeviceCaps
// (only the width is used), DeleteDC, and latch +0x58/+0x5C/+0x60/+0x64 for
// widths >= 800/1024/1280. With a nonzero argument, ensure the +0x18 COM object
// exists through the 0x5ECE5C thunk, call its EnumDisplayModes slot (+0x20)
// with callback 0x45DFE0, and Release/clear it if it was created here.
// Matched once the GDI calls were dllimport (VC6 caches the IAT slot in ebx)
// and the +0x18 object was a COM interface reloaded through the field.
MATCH_FUNC(0x45DF20)
void C_cluster_45DF20::EnumModes_45DF20(int a1)
{
    if (a1 == 0)
    {
        has_640x480x8_54 = 1;
        void* p = CreateICA((const char*)0x64DAA0, 0, 0, 0);
        if (p == 0)
            return;
        int w = GetDeviceCaps(p, 8);
        GetDeviceCaps(p, 0xA);
        DeleteDC(p);
        if (w >= 0x320)
            has_800x600x8_58 = 1;
        if (w >= 0x400)
            has_1024x768x8_5c = 1;
        if (w >= 0x500)
        {
            has_1280x1024x8_60 = 1;
            has_1600x1200x8_64 = 1;
        }
        return;
    }
    int existed;
    if (ddraw_18 == 0)
    {
        if (Hook_5ECE5C(0, (int)&ddraw_18, 0) != 0)
            return;
        existed = 0;
    }
    else
        existed = 1;
    ddraw_18->lpVtbl->EnumDisplayModes(ddraw_18, 0, 0, this, 0x45DFE0);
    if (existed == 0)
    {
        ddraw_18->lpVtbl->Release(ddraw_18);
        ddraw_18 = 0;
    }
}

// 0x45DDB0 — initialize the draw object: zero every scalar field in the
// binary's store order (the +0x3C/+0x3D mode bytes as bytes), set +0x34 to 8,
// then publish the default colors through sub_619780(0xFF00FF, 0,
// 0xFF00FF00, 0). Returns this.
void __cdecl sub_619780(int a1, int a2, int a3, int a4);

MATCH_FUNC(0x45DDB0)
C_cluster_45DF20* C_cluster_45DF20::Init_45DDB0()
{
    hinst_00 = 0;
    hwnd_04 = 0;
    gdi_pal_08 = 0;
    back_area_0c = 0;
    primary_area_10 = 0;
    ddraw_18 = 0;
    primary_1c = 0;
    clipper_20 = 0;
    palette_24 = 0;
    mode_set_40 = 0;
    draw_type_3c = 0;
    screen_mode_3d = 0;
    width_2c = 0;
    height_30 = 0;
    bpp_34 = 8;
    sysmem_28 = 0;
    field_44 = 0;
    field_48 = 0;
    areas_14 = 0;
    field_4c = 0;
    has_640x480x8_54 = 0;
    has_800x600x8_58 = 0;
    has_1024x768x8_5c = 0;
    has_1280x1024x8_60 = 0;
    has_1600x1200x8_64 = 0;
    has_320x200x8_68 = 0;
    has_320x240x8_6c = 0;
    has_320x200x16_70 = 0;
    has_320x240x16_74 = 0;
    has_640x480x16_78 = 0;
    has_800x600x16_7c = 0;
    has_1024x768x16_80 = 0;
    field_84 = 0;
    has_320x200x24_88 = 0;
    has_320x240x24_8c = 0;
    has_640x480x24_90 = 0;
    has_800x600x24_94 = 0;
    has_1024x768x24_98 = 0;
    field_9c = 0;
    has_320x200x32_a0 = 0;
    has_320x240x32_a4 = 0;
    has_640x480x32_a8 = 0;
    has_800x600x32_ac = 0;
    has_1024x768x32_b0 = 0;
    field_b4 = 0;
    error_38 = 0;
    field_50 = 0;
    sub_619780(0xFF00FF, 0, 0xFF00FF00, 0);
    return this;
}

// 0x45DFE0 — EnumDisplayModes callback (stdcall, ctx = the draw system): for
// each enumerated 8/16/24/32-bpp mode, latch the matching width x height flag
// (+0x54..+0xB0); always returns DDENUMRET_OK.
MATCH_FUNC(0x45DFE0)
int __stdcall C_cluster_45DF20::EnumModesCb_45DFE0(T45DFSurfDesc* sd, C_cluster_45DF20* ctx)
{
    if (sd->ddpfPixelFormat.dwRGBBitCount == 8)
    {
        if (sd->dwWidth == 0x280 && sd->dwHeight == 0x1e0)
            ctx->has_640x480x8_54 = 1;
        else if (sd->dwWidth == 0x320 && sd->dwHeight == 0x258)
            ctx->has_800x600x8_58 = 1;
        else if (sd->dwWidth == 0x400 && sd->dwHeight == 0x300)
            ctx->has_1024x768x8_5c = 1;
        else if (sd->dwWidth == 0x500 && sd->dwHeight == 0x400)
            ctx->has_1280x1024x8_60 = 1;
        else if (sd->dwWidth == 0x640 && sd->dwHeight == 0x4b0)
            ctx->has_1600x1200x8_64 = 1;
        else if (sd->dwWidth == 0x140 && sd->dwHeight == 0xc8)
            ctx->has_320x200x8_68 = 1;
        else if (sd->dwWidth == 0x140 && sd->dwHeight == 0xf0)
            ctx->has_320x240x8_6c = 1;
    }
    else if (sd->ddpfPixelFormat.dwRGBBitCount == 0x10)
    {
        if (sd->dwWidth == 0x280 && sd->dwHeight == 0x1e0)
            ctx->has_640x480x16_78 = 1;
        else if (sd->dwWidth == 0x320 && sd->dwHeight == 0x258)
            ctx->has_800x600x16_7c = 1;
        else if (sd->dwWidth == 0x400 && sd->dwHeight == 0x300)
            ctx->has_1024x768x16_80 = 1;
        else if (sd->dwWidth == 0x140 && sd->dwHeight == 0xc8)
            ctx->has_320x200x16_70 = 1;
        else if (sd->dwWidth == 0x140 && sd->dwHeight == 0xf0)
            ctx->has_320x240x16_74 = 1;
    }
    else if (sd->ddpfPixelFormat.dwRGBBitCount == 0x18)
    {
        if (sd->dwWidth == 0x280 && sd->dwHeight == 0x1e0)
            ctx->has_640x480x24_90 = 1;
        else if (sd->dwWidth == 0x320 && sd->dwHeight == 0x258)
            ctx->has_800x600x24_94 = 1;
        else if (sd->dwWidth == 0x400 && sd->dwHeight == 0x300)
            ctx->has_1024x768x24_98 = 1;
        else if (sd->dwWidth == 0x140 && sd->dwHeight == 0xc8)
            ctx->has_320x200x24_88 = 1;
        else if (sd->dwWidth == 0x140 && sd->dwHeight == 0xf0)
            ctx->has_320x240x24_8c = 1;
    }
    else if (sd->ddpfPixelFormat.dwRGBBitCount == 0x20)
    {
        if (sd->dwWidth == 0x280 && sd->dwHeight == 0x1e0)
            ctx->has_640x480x32_a8 = 1;
        else if (sd->dwWidth == 0x320 && sd->dwHeight == 0x258)
            ctx->has_800x600x32_ac = 1;
        else if (sd->dwWidth == 0x400 && sd->dwHeight == 0x300)
            ctx->has_1024x768x32_b0 = 1;
        else if (sd->dwWidth == 0x140 && sd->dwHeight == 0xc8)
            ctx->has_320x200x32_a0 = 1;
        else if (sd->dwWidth == 0x140 && sd->dwHeight == 0xf0)
            ctx->has_320x240x32_a4 = 1;
    }
    return 1;
}

// 0x45E2C0 — mode-supported query: the enumerated flag (+0x54..+0xB4) for
// w x h at bpp 8/16/24/32 (320 wide also needs h 200 or 240); 0 otherwise.
MATCH_FUNC(0x45E2C0)
int C_cluster_45DF20::HasMode_45E2C0(int w, int h, int bpp)
{
    if (bpp == 8)
    {
        switch (w)
        {
        case 0x280: return has_640x480x8_54;
        case 0x320: return has_800x600x8_58;
        case 0x400: return has_1024x768x8_5c;
        case 0x500: return has_1280x1024x8_60;
        case 0x640: return has_1600x1200x8_64;
        case 0x140:
            if (h == 0xc8) return has_320x200x8_68;
            if (h == 0xf0) return has_320x240x8_6c;
            break;
        }
    }
    else if (bpp == 0x10)
    {
        switch (w)
        {
        case 0x280: return has_640x480x16_78;
        case 0x320: return has_800x600x16_7c;
        case 0x400: return has_1024x768x16_80;
        case 0x640: return field_84;
        case 0x140:
            if (h == 0xc8) return has_320x200x16_70;
            if (h == 0xf0) return has_320x240x16_74;
            break;
        }
    }
    else if (bpp == 0x18)
    {
        switch (w)
        {
        case 0x280: return has_640x480x24_90;
        case 0x320: return has_800x600x24_94;
        case 0x400: return has_1024x768x24_98;
        case 0x640: return field_9c;
        case 0x140:
            if (h == 0xc8) return has_320x200x24_88;
            if (h == 0xf0) return has_320x240x24_8c;
            break;
        }
    }
    else if (bpp == 0x20)
    {
        switch (w)
        {
        case 0x280: return has_640x480x32_a8;
        case 0x320: return has_800x600x32_ac;
        case 0x400: return has_1024x768x32_b0;
        case 0x640: return field_b4;
        case 0x140:
            if (h == 0xc8) return has_320x200x32_a0;
            if (h == 0xf0) return has_320x240x32_a4;
            break;
        }
    }
    return 0;
}

extern "C" __declspec(dllimport) unsigned int __stdcall GetPaletteEntries(void* pal, unsigned int start, unsigned int n, T45DFPalEntry* pe);
extern "C" __declspec(dllimport) int __stdcall GetClientRect(void* hwnd, T45DFRect* r);
extern "C" __declspec(dllimport) int __stdcall ClientToScreen(void* hwnd, int* pt);

// 0x45E4C0 — open the DirectDraw device: store the arguments, refuse
// fullscreen==1, create IDirectDraw (+0x18) through the 0x5ECE5C thunk, enumerate
// modes (EnumModes_45DF20(1)), set the cooperative level (windowed: NORMAL and require
// an 8-bpp desktop; else EXCLUSIVE|FULLSCREEN|ALLOWREBOOT + SetDisplayMode
// w x h x 8), build a 256-entry palette (from the GDI palette or black) into
// +0x24, then zero +0xB8 and load it into the palette (SetEntries, +0x18), create/attach the clipper (+0x20), build the
// surfaces (0x45EAE0), probe caps into +0x44/+0x48 and clear the primary in
// mode 2. Failures store an error code in +0x38 and return 0.
MATCH_FUNC(0x45E4C0)
int C_cluster_45DF20::Open_45E4C0(void* inst, void* hwnd, void* pal, char fullscreen, char mode,
                               int w, int h, int flag)
{
    T45DFSurfDesc sd;
    T45DFBltFx fx;
    T45DFCaps caps;
    T45DFPalEntry pe[256];
    hinst_00 = inst;
    hwnd_04 = hwnd;
    gdi_pal_08 = pal;
    draw_type_3c = fullscreen;
    screen_mode_3d = mode;
    width_2c = w;
    height_30 = h;
    sysmem_28 = flag;
    if (draw_type_3c == 1)
        return 0;
    if (Hook_5ECE5C(0, (int)&ddraw_18, 0) != 0)
    {
        error_38 = 1;
        return 0;
    }
    EnumModes_45DF20(1);
    if (screen_mode_3d == 1)
    {
        if (ddraw_18->lpVtbl->SetCooperativeLevel(ddraw_18, hwnd_04, 8) != 0)
        {
            error_38 = 1;
            return 0;
        }
        memset(&sd, 0, sizeof(sd));
        sd.dwSize = sizeof(sd);
        if (ddraw_18->lpVtbl->GetDisplayMode(ddraw_18, &sd) != 0)
        {
            error_38 = 1;
            return 0;
        }
        if (sd.ddpfPixelFormat.dwRGBBitCount != 8)
        {
            error_38 = 2;
            return 0;
        }
    }
    else
    {
        if (ddraw_18->lpVtbl->SetCooperativeLevel(ddraw_18, hwnd_04, 0x13) != 0)
        {
            error_38 = 1;
            return 0;
        }
        bpp_34 = 8;
        if (ddraw_18->lpVtbl->SetDisplayMode(ddraw_18, width_2c, height_30, 8) != 0)
        {
            error_38 = 1;
            return 0;
        }
        mode_set_40 = 1;
    }
    int i;
    if (gdi_pal_08 != 0)
        GetPaletteEntries(gdi_pal_08, 0, 0x100, pe);
    else
    {
        for (i = 0; i < 0x100; i++)
        {
            pe[i].peRed = 0;
            pe[i].peGreen = 0;
            pe[i].peBlue = 0;
            pe[i].peFlags = 0;
        }
    }
    for (i = 0; i < 0x100; i++)
    {
        pal_entries_b8[i].peRed = 0;
        pal_entries_b8[i].peBlue = 0;
        pal_entries_b8[i].peGreen = 0;
        pal_entries_b8[i].peFlags = 0;
    }
    if (ddraw_18->lpVtbl->CreatePalette(ddraw_18, 0x44, pe, &palette_24, 0) != 0)
    {
        error_38 = 1;
        return 0;
    }
    palette_24->lpVtbl->SetEntries(palette_24, 0, 0, 0x100, pal_entries_b8);
    if (ddraw_18->lpVtbl->CreateClipper(ddraw_18, 0, &clipper_20, 0) != 0)
    {
        error_38 = 1;
        return 0;
    }
    if (clipper_20->lpVtbl->SetHWnd(clipper_20, 0, hwnd_04) != 0)
    {
        error_38 = 1;
        return 0;
    }
    if (CreateSurfaces_45EAE0() == 0)
    {
        error_38 = 1;
        return 0;
    }
    field_44 = 0;
    caps.dwSize = sizeof(caps);
    if (ddraw_18->lpVtbl->GetCaps(ddraw_18, &caps, 0) == 0)
    {
        if (caps.dwCaps & 0x8000000)
            field_44 = 1;
        if ((caps.dwCaps & 0x400000) && (caps.dwCKeyCaps & 0x200))
            field_48 = 1;
    }
    if (screen_mode_3d == 2)
    {
        fx.dwSize = sizeof(fx);
        fx.dwFillColor = 0;
        primary_1c->lpVtbl->Blt(primary_1c, 0, 0, 0, 0x1000400, &fx);
    }
    return 1;
}

extern "C" __declspec(dllimport) int __stdcall SendMessageA(void* hwnd, unsigned int msg, unsigned int wp, int lp);

// 0x45E7E0 — fullscreen mode 2 only: clear the primary, switch the display
// mode to w x h x bpp (restoring +0x2C/+0x30 on failure), drop the primary
// surface, rebuild the surfaces (0x45EAE0), resize the primary draw area and
// send WM_SIZE to the window.
MATCH_FUNC(0x45E7E0)
int C_cluster_45DF20::SetMode_45E7E0(int w, int h, int bpp)
{
    int oldW;
    int oldH;
    T45DFBltFx fx;
    if (draw_type_3c != 2 || screen_mode_3d != 2)
        return 0;
    field_50 = 1;
    fx.dwSize = sizeof(fx);
    fx.dwFillColor = 0;
    primary_1c->lpVtbl->Blt(primary_1c, 0, 0, 0, 0x1000400, &fx);
    oldW = width_2c;
    oldH = height_30;
    width_2c = w;
    height_30 = h;
    int hr = ddraw_18->lpVtbl->SetDisplayMode(ddraw_18, w, h, bpp);
    field_50 = 0;
    if (hr != 0)
    {
        width_2c = oldW;
        height_30 = oldH;
        return 0;
    }
    bpp_34 = bpp;
    mode_set_40 = 1;
    if (primary_1c != 0)
    {
        primary_1c->lpVtbl->Release(primary_1c);
        primary_1c = 0;
    }
    CreateSurfaces_45EAE0();
    if (back_area_0c != 0)
        back_area_0c->SetSize_45FED0(width_2c, height_30, 0);
    SendMessageA(hwnd_04, 5, 0, (int)((unsigned short)w | ((unsigned int)(unsigned short)h << 16)));
    return 1;
}

// 0x45E8F0 — in mode 2 with a primary surface, color-fill it black.
MATCH_FUNC(0x45E8F0)
void C_cluster_45DF20::Clear_45E8F0()
{
    T45DFBltFx fx;
    if (screen_mode_3d == 2 && primary_1c != 0)
    {
        fx.dwSize = sizeof(fx);
        fx.dwFillColor = 0;
        primary_1c->lpVtbl->Blt(primary_1c, 0, 0, 0, 0x1000400, &fx);
    }
}

// 0x45E930 — fullscreen (mode 2) lost-surface check: 3 without a primary or
// back buffer; when the primary is lost report it (0x45F0A0), return 1 if the
// display mode changed, else Restore it (failure -> 0x45F0F0, 3), latch +0x4C
// and clear it (2). Then restore every other draw area in the +0x14 list
// (0x45FC30; 3 aborts). Returns 0 when nothing was lost.
MATCH_FUNC(0x45E930)
char C_cluster_45DF20::Restore_45E930()
{
    T45DFSurfDesc sd;
    T45DFBltFx fx;
    if (draw_type_3c != 2)
        return 0;
    if (primary_1c == 0 || back_area_0c == 0 || back_area_0c->Surface_3C == 0)
        return 3;
    char r = 0;
    int hr = primary_1c->lpVtbl->IsLost(primary_1c);
    if (hr != 0)
    {
        Lost_45F0A0(hr);
        memset(&sd, 0, sizeof(sd));
        sd.dwSize = sizeof(sd);
        if (ddraw_18->lpVtbl->GetDisplayMode(ddraw_18, &sd) == 0)
        {
            if (sd.dwWidth != width_2c || sd.dwHeight != height_30 ||
                sd.ddpfPixelFormat.dwRGBBitCount != 8)
                return 1;
        }
        hr = primary_1c->lpVtbl->Restore(primary_1c);
        if (hr != 0)
        {
            Fail_45F0F0(hr);
            return 3;
        }
        field_4c = 1;
        fx.dwSize = sizeof(fx);
        fx.dwFillColor = 0;
        r = 2;
        primary_1c->lpVtbl->Blt(primary_1c, 0, 0, 0, 0x1000400, &fx);
    }
    for (T45DFNode* n = areas_14; n != 0; n = n->next)
    {
        if (n->area != primary_area_10)
        {
            if (n->area->Restore_45FC30() == 3)
                return 3;
        }
    }
    return r;
}

// 0x45EA80 — delete the primary draw area (+0x0C); with a primary surface
// also delete the secondary draw area (+0x10) and Release the surface.
MATCH_FUNC(0x45EA80)
void C_cluster_45DF20::Release_45EA80()
{
    if (back_area_0c != 0)
    {
        delete back_area_0c;
        back_area_0c = 0;
    }
    if (primary_1c != 0)
    {
        if (primary_area_10 != 0)
            delete primary_area_10;
        primary_area_10 = 0;
        primary_1c->lpVtbl->Release(primary_1c);
        primary_1c = 0;
    }
}

// 0x45EAE0 — in fullscreen mode 2, create the primary surface (+0x1C) if
// missing (clear it in mode 2, attach the palette at 8 bpp and the clipper),
// then build the two 0x208 screen objects (+0x10 name 0x6529AC with a final 1,
// +0x0C name 0x6529A0 with a final 0) sized to the client rect (mode 1) or
// +0x2C/+0x30. Returns 0 on any failure, 1 otherwise.
MATCH_FUNC(0x45EAE0)
int C_cluster_45DF20::CreateSurfaces_45EAE0()
{
    T45DFRect r;
    T45DFSurfDesc sd;
    T45DFBltFx fx;
    if (draw_type_3c == 2)
    {
        if (primary_1c == 0)
        {
            memset(&sd, 0, sizeof(sd));
            sd.dwSize = sizeof(sd);
            sd.dwFlags = 1;
            sd.ddsCaps = 0x200;
            if (ddraw_18->lpVtbl->CreateSurface(ddraw_18, &sd, &primary_1c, 0) != 0)
                return 0;
            if (screen_mode_3d == 2)
            {
                fx.dwSize = sizeof(fx);
                fx.dwFillColor = 0;
                primary_1c->lpVtbl->Blt(primary_1c, 0, 0, 0, 0x1000400, &fx);
            }
            if (bpp_34 == 8)
            {
                if (primary_1c->lpVtbl->SetPalette(primary_1c, palette_24) != 0)
                    return 0;
            }
            if (primary_1c->lpVtbl->SetClipper(primary_1c, clipper_20) != 0)
                return 0;
        }
        if (primary_area_10 == 0)
        {
            primary_area_10 = new S_45FB60((char*)0x6529ac, 0);
            if (primary_area_10 == 0)
                return 0;
            if (screen_mode_3d == 1)
            {
                GetClientRect(hwnd_04, &r);
                if (!primary_area_10->M_45FB60((int)this, r.right, r.bottom, 0, 1))
                    return 0;
            }
            else if (!primary_area_10->M_45FB60((int)this, width_2c, height_30, 0, 1))
                return 0;
        }
    }
    if (back_area_0c == 0)
    {
        back_area_0c = new S_45FB60((char*)0x6529a0, 0);
        if (back_area_0c == 0)
            return 0;
        if (screen_mode_3d == 1)
        {
            GetClientRect(hwnd_04, &r);
            if (!back_area_0c->M_45FB60((int)this, r.right, r.bottom, 0, 0))
                return 0;
        }
        else if (!back_area_0c->M_45FB60((int)this, width_2c, height_30, 0, 0))
            return 0;
    }
    return 1;
}

extern "C" __declspec(dllimport) void* __stdcall GetDC(void* hwnd);
extern "C" __declspec(dllimport) int __stdcall ReleaseDC(void* hwnd, void* dc);
extern "C" __declspec(dllimport) void* __stdcall SelectPalette(void* dc, void* pal, int bg);
extern "C" __declspec(dllimport) unsigned int __stdcall RealizePalette(void* dc);
extern "C" __declspec(dllimport) int __stdcall InvalidateRect(void* hwnd, const T45DFRect* r, int erase);

// 0x45EE50 — WM_PALETTECHANGED: realize unless the change came from our window.
MATCH_FUNC(0x45EE50)
void C_cluster_45DF20::PaletteChanged_45EE50(void* a1, int a2, int a3, int a4)
{
    if (a1 != hwnd_04)
        Realize_45EE80(a1, a2, a3, a4);
}

// 0x45EE80 — windowed (or GDI) mode with a GDI palette: select and realize it
// into the window DC; if any entry changed invalidate the window and return 1.
// Otherwise re-push the current entries (0x45F6F0) and return 0.
MATCH_FUNC(0x45EE80)
int C_cluster_45DF20::Realize_45EE80(void* a1, int a2, int a3, int a4)
{
    if (gdi_pal_08 != 0 && (draw_type_3c == 1 || screen_mode_3d == 1))
    {
        void* dc = GetDC(hwnd_04);
        if (gdi_pal_08 != 0)
            SelectPalette(dc, gdi_pal_08, 0);
        char changed = (char)RealizePalette(dc);
        ReleaseDC(hwnd_04, dc);
        if (changed)
        {
            InvalidateRect(hwnd_04, 0, 0);
            return 1;
        }
    }
    Hook_45F6F0(0, 0x100, pal_entries_b8);
    return 0;
}

// 0x45EF10 — present: blit the primary draw area's back buffer onto the
// primary surface (windowed: client rect mapped to screen), optionally only
// the inclusive rect rc clipped to the display size.
// MATCHED with a whole-struct copy `src = *rc` and clamping src fields in place.
MATCH_FUNC(0x45EF10)
void C_cluster_45DF20::Present_45EF10(T45DFRect* rc)
{
    T45DFRect src;
    T45DFRect dst;
    if (draw_type_3c == 1 || primary_1c == 0 || back_area_0c == 0 || back_area_0c->Surface_3C == 0)
        return;
    if (screen_mode_3d == 1)
    {
        GetClientRect(hwnd_04, &src);
        dst = src;
        ClientToScreen(hwnd_04, &dst.left);
        ClientToScreen(hwnd_04, &dst.right);
    }
    else
    {
        src.left = 0;
        src.top = 0;
        src.right = width_2c;
        src.bottom = height_30;
        dst = src;
    }
    if (rc == 0)
    {
        primary_1c->lpVtbl->Blt(primary_1c, &dst, (T45DFSurf*)back_area_0c->Surface_3C, &src, 0x1000000, 0);
        return;
    }
    src = *rc;
    if (src.left < 0)
        src.left = 0;
    if (src.top < 0)
        src.top = 0;
    if (src.right >= width_2c)
        src.right = width_2c - 1;
    if (src.bottom >= height_30)
        src.bottom = height_30 - 1;
    dst.left += src.left;
    dst.top += src.top;
    dst.right = dst.left - src.left + src.right;
    dst.bottom = dst.top - src.top + src.bottom;
    src.right++;
    src.bottom++;
    dst.right++;
    dst.bottom++;
    primary_1c->lpVtbl->Blt(primary_1c, &dst, (T45DFSurf*)back_area_0c->Surface_3C, &src, 0x1000000, 0);
}

// 0x45F0A0 — map a DirectDraw HRESULT from IsLost to a message id.
MATCH_FUNC(0x45F0A0)
int C_cluster_45DF20::Lost_45F0A0(int hr)
{
    switch (hr)
    {
    case 0x88760082: return 0x6a4;
    case 0x80070057: return 0x6a5;
    case 0x887601c2: return 0x6a6;
    default: return 0x707;
    case 0: return 0;
    }
}

// 0x45F0F0 — map a DirectDraw HRESULT from Restore to a message id.
MATCH_FUNC(0x45F0F0)
int C_cluster_45DF20::Fail_45F0F0(int hr)
{
    switch (hr)
    {
    case 0x80004005: return 0x708;
    case 0x80004001: return 0x70f;
    case 0x8007000e: return 0x70e;
    case 0x8876005f: return 0x70a;
    case 0x80070057: return 0x70c;
    case 0x88760082: return 0x70b;
    case 0x8876024b: return 0x710;
    case 0x887600e1: return 0x70d;
    case 0x8876024c: return 0x709;
    default: return 0x76b;
    case 0: return 0;
    }
}

// 0x45F1A0 — map a DirectDraw HRESULT to a message id (0x898 range).
MATCH_FUNC(0x45F1A0)
int C_cluster_45DF20::Err_45F1A0(int hr)
{
    switch (hr)
    {
    case 0x80004005: return 0x898;
    case 0x80004001: return 0x8a3;
    case 0x80070057: return 0x89a;
    case 0x8876006e: return 0x89c;
    case 0x88760082: return 0x899;
    case 0x88760096: return 0x89d;
    case 0x887600b4: return 0x89e;
    case 0x887600cd: return 0x8a0;
    case 0x887600fa: return 0x8a4;
    case 0x88760118: return 0x8a5;
    case 0x88760154: return 0x89b;
    case 0x88760122: return 0x8a6;
    case 0x88760136: return 0x8a7;
    case 0x887601ae: return 0x8a8;
    case 0x887601c2: return 0x8a2;
    default: return 0x8fb;
    case 0: return 0;
    case 0x88760240: return 0x8a1;
    case 0x8876023f: return 0x89f;
    }
}

// 0x45F3F0 — map a DirectDraw HRESULT to a message id (0x8FC range).
MATCH_FUNC(0x45F3F0)
int C_cluster_45DF20::Err_45F3F0(int hr)
{
    switch (hr)
    {
    case 0x8007000e: return 0x908;
    case 0x80004005: return 0x8fc;
    case 0x80070057: return 0x8fe;
    case 0x8876005f: return 0x90b;
    case 0x88760064: return 0x902;
    case 0x887600b4: return 0x904;
    case 0x88760091: return 0x903;
    case 0x88760082: return 0x8fd;
    case 0x887600d4: return 0x901;
    case 0x8876017c: return 0x8ff;
    case 0x887600e6: return 0x905;
    case 0x88760154: return 0x906;
    case 0x887600e1: return 0x907;
    case 0x88760233: return 0x900;
    default: return 0x95f;
    case 0: return 0;
    case 0x88760235: return 0x90a;
    case 0x88760234: return 0x909;
    }
}

// 0x45F650 — nearest palette index (squared RGB distance) to r,g,b among the
// non-reserved entries (0, 255 and 10..246).
MATCH_FUNC(0x45F650)
int C_cluster_45DF20::Nearest_45F650(int r, int g, int b)
{
    int best = 0x7fffffff;
    int bi = -1;
    for (int i = 0; i < 0x100; i++)
    {
        if (i == 0 || i == 0xff || (i >= 10 && i <= 0xf6))
        {
            int db = pal_entries_b8[i].peBlue - b;
            if (db < 0)
                db = -db;
            int dr = pal_entries_b8[i].peRed - r;
            if (dr < 0)
                dr = -dr;
            int dg = pal_entries_b8[i].peGreen - g;
            if (dg < 0)
                dg = -dg;
            int d = dr * dr + dg * dg + db * db;
            if (d < best)
            {
                best = d;
                bi = i;
            }
        }
    }
    return bi;
}

// 0x45F8A0 — when both +0x3C/+0x3D mode bytes are 2 and the +0x1C/+0x24
// objects are present, load all 256 entries of +0xB8 into the DirectDraw
// palette through its SetEntries slot (+0x18; IDirectDrawPalette::GetEntries is +0x10).
MATCH_FUNC(0x45F8A0)
void C_cluster_45DF20::SetPaletteEntries_45F8A0()
{
    if (draw_type_3c == 2 && screen_mode_3d == 2 && primary_1c != 0 && palette_24 != 0)
        palette_24->lpVtbl->SetEntries(palette_24, 0, 0, 0x100, pal_entries_b8);
}
