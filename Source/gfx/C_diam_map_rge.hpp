// C_diam_map_rge — class; layout promoted from the TU-local view C_diam_map_rge
// (gfx/C_diam_map_rge.cpp) by the S6 structure pass.
#pragma once

#include "Function.hpp"
#include "ui/C_vt621F6C.hpp"

class DiamMapSel;   // gfx/C_diam_map_rge.cpp
class TField20Obj;
struct DiamMapGameWorld;   // gfx/C_diam_map_rge.cpp
struct DiamMapLine;   // gfx/C_diam_map_rge.cpp
struct DiamMapPlayer;   // gfx/C_diam_map_rge.cpp
struct DiamMapSpan;   // gfx/C_diam_map_rge.cpp
struct DiamMapTile;   // gfx/C_diam_map_rge.cpp
struct DiamMapWorld;   // gfx/C_diam_map_rge.cpp
class DiamMapObj;   // gfx/C_diam_map_rge.cpp

class C_diam_map_rge : public C_vt621F6C {
public:
    virtual void DrawTile_f4(short x, short y, int direct, unsigned char color); // +0xF4 draw tile (0x4447D0)
    virtual void DrawSelectedArea_f8();       // +0xF8 draw_selected_area (0x444C90)
    virtual void DrawObjects_fc();       // +0xFC draw_objects (0x444D30)
    virtual void DrawObject_100(DiamMapObj* obj, unsigned char c1, unsigned char c2); // +0x100 draw object (0x444F40)
    virtual void Mark_104(short x, short y, unsigned char color, short shape, void* obj); // +0x104 (0x4450E0)
    virtual void DrawView_108();       // +0x108 (0x445270)

    DiamMapGameWorld* world_f8;   // +0xF8
    DiamMapPlayer* player_fc;     // +0xFC
    DiamMapWorld* map_100;        // +0x100
    int pad_104;
    int full_108;                 // +0x108 full redraw pending
    int press_x_10c;              // +0x10C last clicked point
    int press_y_110;              // +0x110
    int f_114;                    // +0x114
    int view_x0_118;              // +0x118 view rectangle in screen pixels
    int view_y0_11c;              // +0x11C
    int view_x1_120;              // +0x120
    int view_y1_124;              // +0x124
    int f_128;                    // +0x128
    DiamMapSpan* spans_12c;       // +0x12C
    DiamMapLine* lines_130;       // +0x130
    short width_134;              // +0x134
    short height_136;             // +0x136
    short y0_138;                 // +0x138 first diamond row
    short max_w_13a;              // +0x13A widest row
    short h_13c;                  // +0x13C diamond height
    short diag_13e;               // +0x13E diagonals (width + height - 1)
    float step_140;               // +0x140 diagonals per screen row
    float tile_w_144;             // +0x144 pixels per view tile (x)
    float tile_h_148;             // +0x148
    short n_14c;                  // +0x14C ceil(screen rows per diagonal)
    short n_14e;                  // +0x14E mean pixels per tile
    short last_x_150;             // +0x150 last drawn view tile
    short last_y_152;             // +0x152
    DiamMapSel* sel_154;          // +0x154
    int f_158;                    // +0x158
    unsigned char b_15c;          // +0x15C
    char pad_15d[3];
    int f_160;                    // +0x160
    int mask_164;                 // +0x164 1 << current player
    int restored_168;             // +0x168 image created (resize it on layout)
    TField20Obj* area_16c;        // +0x16C offscreen image

    C_diam_map_rge* Init_443970();
    C_diam_map_rge* Delete_443A50(int flags);
    void Dtor_443A70();
    int LoadMask_443B50(char* name, int id);
    void SetWorld_443D90(DiamMapGameWorld* world);
    void SetPlayer_4441C0(DiamMapPlayer* p);
    void SetRedraw_4441E0(int v);
    void ReleaseArea_444210();
    int CreateImage_444260();
    void Draw_444370();
    void ClearImage_444540();
    void BlitImage_444690();
    void DrawAllTiles_4446D0();
    void DrawExploredTiles_444740();
    void DrawTile_4447D0(short x, short y, int direct, unsigned char color);   // slot 61
    void DrawSelectedArea_444C90();
    void DrawObjects_444D30();    // slot 63 draw_objects
    void DrawObject_444F40(class DiamMapObj* obj, unsigned char c1, unsigned char c2); // slot 64
    void Mark_4450E0(short x, short y, unsigned char color, short shape, void* obj);
    void DrawView_445270();
    int Pick_445560(int x, int y, short* col, short* row, DiamMapTile** tile);
    int Resize_445660(int w, int h);
    void Press_4456A0(int x, int y);
    void Drag_445750(int x, int y);
    void Release_4457F0();
    int HitTest_445800(int x, int y);   // slot 51 override
};
