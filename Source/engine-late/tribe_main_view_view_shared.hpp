// tribe_main_view_view_shared.hpp: TU-local records the files engine-late/tribe_main_view.cpp, engine-late/view.cpp defined identically (structure pass 5:
// one definition, included where each file had its first copy).
#pragma once

struct ViewSurfaceVt {            // IDirectDrawSurface
    void* s00[7];
    long(__stdcall* BltFast)(ViewSurface* self, int x, int y, ViewSurface* src, TRect* rc,
                             int flags);   // +0x1C
    void* s20[5];
    long(__stdcall* GetBltStatus)(ViewSurface* self, int flags);   // +0x34
};

struct ViewSurface {
    ViewSurfaceVt* vt;
};

// 0x5D8B30 — draw one terrain tile: blends the neighbouring higher-priority
// terrains into a cached tile image (+0x10), builds the elevation shape list
// (switch on tile height, mode g_terrain_draw_mode_65e3c0), grid overlay, then blits (0x5D9410).
struct ViewNb { int dx, dy, bit; };

struct ViewHOff { int a, b; };
