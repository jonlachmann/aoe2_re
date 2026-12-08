// C_diam_map_rge — RGE base of the isometric diamond minimap (vtable 0x61E9CC,
// 67 slots; diam_map::draw* at 0x444370..0x444D30, see docs/symbol_map.md).
// Derives from the panel base C_vt621F6C; slots 61..66 and fields from +0xF8
// are its own. The diamond is described by a per-screen-row span table
// (+0x12c) and per-diagonal line parameters (+0x130).
#include "Function.hpp"
#include "ui/C_vt621F6C.hpp"
#include "sim/C_vt62C1E0.hpp"   // game object g_6645c4
#include "gfx/TDrawArea.hpp"

struct DiamMapTile { char b[28]; };
struct DiamMapWorld {
    char pad_00[8];
    int width_08;                 // +0x08 tiles
    int height_0c;                // +0x0C
    char pad_10[0x8e8c - 0x10];
    DiamMapTile** rows_8e8c;      // +0x8E8C tile rows [row][col]
};
struct DiamMapSpan {              // 6 bytes, one per screen row
    short line;                   // index into lines_130
    short x0;                     // first pixel of the row
    short width;                  // pixels in the row
};
struct DiamMapLine {              // 0x24 bytes, one per diagonal
    short span_00;                // +0x00 screen row (index into spans_12c)
    unsigned char used_02;        // +0x02 laid out by a screen row
    char pad_03;
    short len_04;                 // +0x04 tiles on the diagonal
    short pad_06;
    float scale;                  // +0x08 pixel -> tile step
    float offset;                 // +0x0C
    short col0;                   // +0x10
    short row0;                   // +0x12
    short n_14;                   // +0x14 ceil(pixels per tile)
    short pad_16;
    float step_18;                // +0x18 tile -> pixel step (>= 1)
    short n_1c;                   // +0x1C
    short pad_1e;
    float step_20;                // +0x20 tile -> pixel step (< 1)
};
struct DiamMapWorld;
struct DiamMapGameWorld {
    char pad_00[0x34];
    DiamMapWorld* map_34;         // +0x34
    char pad_38[0x94 - 0x38];
    short cur_player_94;          // +0x94
};
struct DiamMapCell {               // 8 bytes, explored-tile list entry
    int x;
    int y;
};
class DiamMapVisible {            // player +0xC0
public:
    void M_4AF020();
    void Get_4AF0B0(DiamMapCell** list, int* count);
};
struct DiamMapPlayer {
    char pad_00[0xc0];
    DiamMapVisible vis_c0;        // +0xC0
    char pad_c1[0x168 - 0xc1];
    float view_x_168;             // +0x168
    float view_y_16c;             // +0x16C
};
class DiamMapSel {                // +0x154
public:
    int M_5D4190(int* x0, int* y0, int* x1, int* y1, int a5);
    void M_5D6120(short* w, short* h);
};

// 0x24-byte bitmap (ctor 0x4A9AE0, dtor 0x4A9CA0) the diamond mask loads from.
class DiamMapBmp {
public:
    int valid_00;                 // +0x00
    int pad_04;
    unsigned char* bits_08;       // +0x08
    int pad_0c[2];
    int width_14;                 // +0x14
    int height_18;                // +0x18
    short top_down_1c;            // +0x1C 1 = rows top-down
    short pad_1e;
    int pad_20;
    DiamMapBmp(char* name, int id, int a3, int a4, int a5);
    ~DiamMapBmp();
    int Pitch_4A9F20();
};
extern void __cdecl free_5F90B0(void* p);
extern void* __cdecl calloc_5F8FF0(int n, int size);

class C_diam_map_rge : public C_vt621F6C {
public:
    virtual void slot_61(short x, short y, int direct, unsigned char color); // +0xF4 draw tile (0x4447D0)
    virtual void slot_62();       // +0xF8 draw_selected_area (0x444C90)
    virtual void slot_63();       // +0xFC draw_objects (0x444D30)
    virtual void slot_64();
    virtual void slot_65(short x, short y, unsigned char color, short shape, void* obj); // +0x104 (0x4450E0)
    virtual void slot_66();       // +0x108 (0x445270)

    DiamMapGameWorld* world_f8;   // +0xF8
    DiamMapPlayer* player_fc;     // +0xFC
    DiamMapWorld* map_100;        // +0x100
    int pad_104;
    int full_108;                 // +0x108 full redraw pending
    char pad_10c[0x114 - 0x10c];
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
    int M_444260();
    void Draw_444370();
    void M_444540();
    void M_444690();
    void M_4446D0();
    void M_444740();
    void DrawSelectedArea_444C90();
    void Mark_4450E0(short x, short y, unsigned char color, short shape, void* obj);
    void DrawView_445270();
    int Pick_445560(int x, int y, short* col, short* row, DiamMapTile** tile);
    int Resize_445660(int w, int h);
    void Release_4457F0();
};

// 0x443970 — constructor body: panel-base init 0x4A0270, clear the map state,
// vtable 0x61E9CC, last view tile -1/-1, full redraw pending, +0x15C = 0xFF.
// Store order found with Scripts/hc_order.py (mask_164 between the -1 stores).
MATCH_FUNC(0x443970)
C_diam_map_rge* C_diam_map_rge::Init_443970()
{
    this->Hook_4A0270();
    world_f8 = 0;
    player_fc = 0;
    map_100 = 0;
    f_114 = 0;
    f_128 = 0;
    y0_138 = 0;
    spans_12c = 0;
    lines_130 = 0;
    max_w_13a = 0;
    h_13c = 0;
    diag_13e = 0;
    step_140 = 0;
    n_14c = 0;
    n_14e = 0;
    tile_w_144 = 0;
    tile_h_148 = 0;
    area_16c = 0;
    restored_168 = 0;
    view_x0_118 = 0;
    view_y0_11c = 0;
    view_x1_120 = 0;
    view_y1_124 = 0;
    sel_154 = 0;
    f_158 = 0;
    f_160 = 0;
#ifndef MATCHED_NATIVE
    *(int*)this = 0x61e9cc;
#endif
    last_x_150 = -1;
    mask_164 = 0;
    last_y_152 = -1;
    full_108 = 1;
    b_15c = 0xff;
    return this;
}

// 0x443A50 — scalar deleting destructor: dtor body 0x443A70, then free.
MATCH_FUNC(0x443A50)
C_diam_map_rge* C_diam_map_rge::Delete_443A50(int flags)
{
    Dtor_443A70();
    if (flags & 1)
        free_5F90B0(this);
    return this;
}

// 0x443B50 — build the per-row span table from the diamond mask bitmap
// (each row's first run of 0xFF pixels), then re-lay the lines for the world.
MATCH_FUNC(0x443B50)
int C_diam_map_rge::LoadMask_443B50(char* name, int id)
{
    if (spans_12c) {
        free_5F90B0(spans_12c);
        spans_12c = 0;
    }
    if (lines_130) {
        free_5F90B0(lines_130);
        lines_130 = 0;
    }
    DiamMapBmp* bmp = new DiamMapBmp(name, id, 0, 0, 0);
    if (bmp == 0)
        return 0;
    if (bmp->valid_00 == 0) {
        delete bmp;
        return 0;
    }
    short h = (short)bmp->height_18;
    short w = (short)bmp->width_14;
    spans_12c = (DiamMapSpan*)calloc_5F8FF0(h, 6);
    unsigned char* row;
    short pitch;
    if (bmp->top_down_1c == 1) {
        row = bmp->bits_08;
        pitch = bmp->Pitch_4A9F20();
    } else {
        row = bmp->bits_08 + bmp->Pitch_4A9F20() * (h - 1);
        pitch = -bmp->Pitch_4A9F20();
    }
    y0_138 = -1;
    max_w_13a = 0;
    h_13c = 0;
    for (short y = 0; y < h; y++) {
        unsigned char* p = row;
        short start = -1;
        short x;
        for (x = 0; x < w; p++, x++) {
            if (*p == 0xff) {
                start = x;
                break;
            }
        }
        if (start != -1) {
            short n = 0;
            while (x < w && *p == 0xff) {
                n++;
                p++;
                x++;
            }
            spans_12c[h_13c].x0 = start;
            spans_12c[h_13c].width = n;
            h_13c++;
            if (n > max_w_13a)
                max_w_13a = n;
            if (y0_138 == -1)
                y0_138 = y;
        }
        row += pitch;
    }
    delete bmp;
    if (world_f8)
        SetWorld_443D90(world_f8);
    return 1;
}

// 0x443D90 — lay the map's diagonals onto the diamond's screen rows: each
// row picks a diagonal and stores its tile/pixel steps; diagonals no row
// picked copy the previous laid-out one. Then request a full redraw.
MATCH_FUNC(0x443D90)
void C_diam_map_rge::SetWorld_443D90(DiamMapGameWorld* world)
{
    world_f8 = world;
    if (world == 0 || spans_12c == 0) {
        map_100 = 0;
        return;
    }
    map_100 = world->map_34;
    width_134 = (short)map_100->width_08;
    short h = (short)map_100->height_0c;
    height_136 = h;
    diag_13e = width_134 + h - 1;
    if (lines_130)
        free_5F90B0(lines_130);
    lines_130 = (DiamMapLine*)calloc_5F8FF0(diag_13e, 0x24);
    float half = 0;
    step_140 = (float)diag_13e / h_13c;
    if (diag_13e > h_13c)
        half = step_140 * 0.5f;
    float acc = 0.0f;
    short sum = 0;
    short i;
    for (i = 0; i < h_13c; i++) {
        DiamMapSpan* s = &spans_12c[i];
        short wd = s->width;
        short d = (short)half;
        if (d >= diag_13e)
            d = diag_13e - 1;
        s->line = d;
        short n;
        if (d < width_134) {
            n = height_136;
            if (d < n)
                n = d + 1;
        } else
            n = width_134 - d + height_136 - 1;
        float fn = n;
        float fw = wd;
        float r = fn / fw;
        float inv = 1.0f / r;
        short n2 = (short)inv;
        if (n2 != inv)
            n2++;
        lines_130[d].span_00 = i;
        lines_130[d].used_02 = 1;
        lines_130[d].len_04 = n;
        lines_130[d].scale = r;
        lines_130[d].n_14 = n2;
        lines_130[d].step_18 = inv;
        lines_130[d].n_1c = (short)(fw / inv);
        lines_130[d].step_20 = fw / fn;
        lines_130[d].offset = lines_130[d].step_20 < 1.0f ? r * 0.5f : 0.0f;
        if (d < width_134) {
            lines_130[d].row0 = 0;
            lines_130[d].col0 = width_134 - d - 1;
        } else {
            lines_130[d].row0 = d - width_134 + 1;
            lines_130[d].col0 = 0;
        }
        sum += n2;
        acc += lines_130[d].step_20;
        half += step_140;
    }
    float q = 1.0f / step_140;
    n_14c = (short)q;
    if (n_14c != q)
        n_14c++;
    n_14e = sum / h_13c;
    if (n_14e == 0)
        n_14e = 1;
    float fh = h_13c;
    tile_w_144 = acc / fh;
    tile_h_148 = fh / diag_13e;
    short last = 0;
    for (i = 0; i < diag_13e; i++) {
        if (lines_130[i].used_02)
            last = i;
        else {
            lines_130[i].span_00 = lines_130[last].span_00;
            lines_130[i].len_04 = lines_130[last].len_04;
            lines_130[i].scale = lines_130[last].scale;
            lines_130[i].n_14 = lines_130[last].n_14;
            lines_130[i].step_18 = lines_130[last].step_18;
            lines_130[i].n_1c = lines_130[last].n_1c;
            lines_130[i].step_20 = lines_130[last].step_20;
            lines_130[i].offset = lines_130[last].offset;
        }
    }
    last_x_150 = -1;
    last_y_152 = -1;
    slot_08(2);
}

// 0x4441C0 — set the viewing player (+0xFC) and request a full redraw.
MATCH_FUNC(0x4441C0)
void C_diam_map_rge::SetPlayer_4441C0(DiamMapPlayer* p)
{
    player_fc = p;
    slot_08(2);
}

// 0x4441E0 — slot 8 (set redraw): a full redraw (2) also rebuilds the image.
MATCH_FUNC(0x4441E0)
void C_diam_map_rge::SetRedraw_4441E0(int v)
{
    Hook_4A08C0(v);
    if (v == 2)
        full_108 = 1;
}

// 0x444260 — create the offscreen image (or resize the existing one).
MATCH_FUNC(0x444260)
int C_diam_map_rge::M_444260()
{
    if (area_16c == 0) {
        area_16c = (TField20Obj*)new TDrawArea((char*)"Diamond map (restored)", 0);
        if (area_16c == 0)
            return 0;
        if (!((TDrawArea*)area_16c)->M_45FB60(field_20->field_00, field_14, field_18, 0, 0)) {
            delete (TDrawArea*)area_16c;
            area_16c = 0;
            return 0;
        }
        restored_168 = 1;
    } else if (restored_168)
        ((TDrawArea*)area_16c)->SetSize_45FED0(field_14, field_18, 0);
    return 1;
}

// 0x444370 — slot 12, "diam_map::draw".
MATCH_FUNC(0x444370)
void C_diam_map_rge::Draw_444370()
{
    if (field_20 == 0 || area_16c == 0 || field_70 == 0 || field_6c == 0) {
        field_38 = 0;
        return;
    }
    if (map_100 && player_fc && spans_12c && lines_130) {
        slot_10(0);
        mask_164 = 1 << world_f8->cur_player_94;
        if (full_108) {
            if (field_40) {
                field_40->DrawBackground_34(field_24);
                field_20->Blt_460880(area_16c, 0, 0, &field_90, 0);
                M_444540();
            } else
                area_16c->Fill_460180(0, field_f3);
            M_4446D0();
            full_108 = 0;
        } else
            M_444740();
        M_444690();
        if (g_6645c4->field_1DC != 0x15)
            slot_62();
        slot_63();
        if (field_20->Lock_45FD90("diam_map::draw", 1)) {
            slot_66();
            field_20->Unlock_45FE10("diam_map::draw");
        }
        slot_11();
        player_fc->vis_c0.M_4AF020();
        return;
    }
    slot_10(0);
    if (spans_12c) {
        M_444540();
        M_444690();
    } else if (field_40)
        field_40->DrawBackground_34(field_24);
    else
        field_20->Fill_460180(field_24, field_f3);
    slot_11();
}

// 0x444540 — "diam_map::clear_image": fill the diamond's rows of the image
// with the background colour, clipped to the panel rectangle.
MATCH_FUNC(0x444540)
void C_diam_map_rge::M_444540()
{
    if (!area_16c->Lock_45FD90("diam_map::clear_image", 1))
        return;
    TDrawArea* a = (TDrawArea*)area_16c;
    short y0 = y0_138;
    unsigned char* row;
    short pitch;
    if (a->Orientation == 1) {
        row = a->Bits + y0 * a->Pitch;
        pitch = (short)a->Pitch;
    } else {
        row = a->Bits + (a->Height - y0 - 1) * a->Pitch;
        pitch = -(short)a->Pitch;
    }
    short top = (short)field_10 + y0;
    short bottom = h_13c + top;
    DiamMapSpan* r = spans_12c;
    for (short y = top; y < bottom; y++) {
        if (y >= field_24[1] && y <= field_24[3]) {
            short x = r->x0;
            short left = (short)field_0c + x;
            short right = r->width + left - 1;
            if (left < field_24[0]) {
                x += field_24[0] - left;
                left = field_24[0];
            }
            if (right > field_24[2])
                right = field_24[2];
            if (left >= field_24[0] && right <= field_24[2])
                memset(row + x, field_f3, right - left + 1);
        }
        r++;
        row += pitch;
    }
    area_16c->Unlock_45FE10("diam_map::clear_image");
}

// 0x444690 — copy the offscreen image onto the panel's draw area.
MATCH_FUNC(0x444690)
void C_diam_map_rge::M_444690()
{
    int r[4];
    r[0] = 0;
    r[1] = 0;
    r[2] = field_14 - 1;
    r[3] = field_18 - 1;
    area_16c->Blt_460880(field_20, field_0c, field_10, r, 0);
}

// 0x4446D0 — "diam_map::draw_all_tiles": draw every map tile into the image.
MATCH_FUNC(0x4446D0)
void C_diam_map_rge::M_4446D0()
{
    if (!area_16c->Lock_45FD90("diam_map::draw_all_tiles", 1))
        return;
    for (short y = 0; y < height_136; y++)
        for (short x = 0; x < width_134; x++)
            slot_61(x, y, 0, 0);
    area_16c->Unlock_45FE10("diam_map::draw_all_tiles");
}

// 0x444740 — "diam_map::draw_explored_tiles": draw the tiles newly explored
// by the current player.
MATCH_FUNC(0x444740)
void C_diam_map_rge::M_444740()
{
    DiamMapCell* list;
    int count;
    player_fc->vis_c0.Get_4AF0B0(&list, &count);
    if (count <= 0)
        return;
    if (!area_16c->Lock_45FD90("diam_map::draw_explored_tiles", 1))
        return;
    for (int i = 0; i < count; i++, list++)
        slot_61(list->x, list->y, 0, 0);
    area_16c->Unlock_45FE10("diam_map::draw_explored_tiles");
}

// 0x444C90 — slot 62, "diam_map::draw_selected_area": redraw every tile of
// the selection rectangle directly.
MATCH_FUNC(0x444C90)
void C_diam_map_rge::DrawSelectedArea_444C90()
{
    int x0, y0, x1, y1;
    if (sel_154 == 0)
        return;
    if (!sel_154->M_5D4190(&x0, &y0, &x1, &y1, 1))
        return;
    if (!field_20->Lock_45FD90("diam_map::draw_selected_area", 1))
        return;
    for (int y = y0; y <= y1; y++)
        for (int x = x0; x <= x1; x++)
            slot_61(x, y, 1, 0);
    field_20->Unlock_45FE10("diam_map::draw_selected_area");
}

// 0x4450E0 — slot 65: draw a marker of the given shape at map tile (x, y).
MATCH_FUNC(0x4450E0)
void C_diam_map_rge::Mark_4450E0(short x, short y, unsigned char color, short shape, void* obj)
{
    DiamMapLine* l = &lines_130[width_134 - x + y - 1];
    short m = x;
    if (x >= y)
        m = y;
    short v;
    if (l->step_20 < 1.0f)
        v = (short)(m * l->step_20);
    else
        v = (short)(m * l->step_18);
    short span = l->span_00;
    short sx = spans_12c[span].x0 + (short)field_0c + v;
    short sy = y0_138 + (short)field_10 + span;
    if (shape == 1) {
        field_20->FillRect_461490(sx - 1, sy - 1, sx + 1, sy + 1, color);
    } else if (shape == 2) {
        field_20->FillRect_461490(sx, sy - 1, sx, sy + 1, color);
        field_20->FillRect_461490(sx - 1, sy, sx + 1, sy, color);
    } else if (shape == 3) {
        field_20->FillRect_461490(sx - 3, sy, sx + 3, sy + 1, color);
        field_20->FillRect_461490(sx - 2, sy - 1, sx + 2, sy + 2, color);
    } else if (shape == 4) {
        field_20->FillRect_461490(sx - 1, sy - 1, sx + 1, sy + 1, color);
        field_20->FrameRect_461130(sx - 2, sy - 2, sx + 2, sy + 2, 0xff);
    }
}

// 0x445270 — slot 66: outline the main view's rectangle on the minimap
// (recomputed when the view tile moved), clipped to the diamond rows.
// WIP: the original re-runs ftol on view_x/view_y for the line index; VC6 CSEs
// ours into the cached vx/vy (tried float locals, (int)/(short)(int) casts, int
// locals; plain (int) stops the CSE but drops the movsx), so registers diverge.
// Bucket RA-SPILL (docs/wip_analysis.md). Scripts/permute.py: no exact form.
// w3 sweep: (short)(int)/(double)/(float)/(long) casts on either side are all
// still CSE'd (124 lines); permute reaches 114 by line moves only (not applied).
WIP_FUNC(0x445270)
void C_diam_map_rge::DrawView_445270()
{
    DiamMapPlayer* p = player_fc;
    short vx = (short)p->view_x_168;
    short vy = (short)p->view_y_16c;
    if (vx != last_x_150 || vy != last_y_152) {
        if (vx < 0 || vx >= map_100->width_08 || vy < 0 || vy >= map_100->height_0c)
            return;
        DiamMapLine* l = &lines_130[width_134 - (short)p->view_x_168 + (short)p->view_y_16c - 1];
        short m = vy;
        if (vx < vy)
            m = vx;
        short v;
        if (l->step_20 < 1.0f)
            v = (short)(m * l->step_20);
        else
            v = (short)(m * l->step_18);
        short span = l->span_00;
        short sx = spans_12c[span].x0 + (short)field_0c + v;
        short sy = y0_138 + (short)field_10 + span;
        short w, h;
        sel_154->M_5D6120(&w, &h);
        float fx = sx;
        int hw = w / 2;
        view_x0_118 = (int)(fx - hw * tile_w_144);
        float fy = sy;
        view_y0_11c = (int)(fy - h * tile_h_148);
        view_x1_120 = (int)(fx + (hw + 2) * tile_w_144);
        view_y1_124 = (int)(fy + (h + 4) * tile_h_148);
        last_x_150 = vx;
        last_y_152 = vy;
    }
    for (int y = view_y0_11c; y <= view_y1_124; y++) {
        if (y < field_10 + y0_138 || y > field_10 + y0_138 + h_13c - 1)
            continue;
        DiamMapSpan* r = &spans_12c[y - field_10 - y0_138];
        int x0 = view_x0_118;
        int x1 = view_x1_120;
        if (y == view_y0_11c || y == view_y1_124) {
            int left = r->x0 + field_0c;
            int right = r->x0 + field_0c + r->width;
            if (x0 < right && x1 >= left) {
                if (x0 < left)
                    x0 = left;
                if (x1 >= right)
                    x1 = right - 1;
                field_20->HLine_461370(x0, y, x1 - x0 + 1, 0xff);
            }
        } else {
            if (x0 < r->x0 + field_0c + r->width && x0 >= r->x0 + field_0c)
                field_20->SetPixel_460F20(x0, y, 0xff);
            if (x1 < r->x0 + field_0c + r->width && x1 >= r->x0 + field_0c)
                field_20->SetPixel_460F20(x1, y, 0xff);
        }
    }
}

// 0x445560 — screen point -> map tile under the minimap diamond. Returns 0 when
// the point is outside; otherwise writes col/row/tile (each optional).
MATCH_FUNC(0x445560)
int C_diam_map_rge::Pick_445560(int x, int y, short* col, short* row, DiamMapTile** tile)
{
    if (map_100 == 0 || spans_12c == 0)
        return 0;
    x -= field_0c;
    y -= field_10;
    if (y < y0_138 || y > y0_138 + h_13c - 1)
        return 0;
    DiamMapSpan* r = &spans_12c[y - y0_138];
    if (x < r->x0 || x > r->x0 + r->width - 1)
        return 0;
    DiamMapLine* s = &lines_130[r->line];
    short v = (short)(int)((x - r->x0) * s->scale + s->offset);
    short c = s->col0 + v;
    short rr = s->row0 + v;
    if (col)
        *col = c;
    if (row)
        *row = rr;
    if (tile)
        *tile = &map_100->rows_8e8c[rr][c];
    return 1;
}

// 0x445660 — slot 20 (resize): lay out, forget the drawn view and rebuild.
MATCH_FUNC(0x445660)
int C_diam_map_rge::Resize_445660(int w, int h)
{
    Resize_4A11F0(w, h);
    last_x_150 = -1;
    last_y_152 = -1;
    M_444260();
    return 0;
}

// 0x4457F0 — clear +0x158 and release the mouse capture (0x4A1CD0).
MATCH_FUNC(0x4457F0)
void C_diam_map_rge::Release_4457F0()
{
    f_158 = 0;
    Hook_4A1CD0();
}
