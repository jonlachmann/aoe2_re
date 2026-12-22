// diam_map.cpp: TU063 of the original link order (0x443970-0x445850), low confidence; name: stem.
// Classes: vt:0x61E9CC
// Assembled by Scripts/tu_move.py from Source/game/C_vt61E9CC.cpp, Source/gfx/C_diam_map_rge.cpp; functions in address order (docs/source_layout.md).

// ---- from Source/gfx/C_diam_map_rge.cpp
// RGE_Diamond_Map — RGE base of the isometric diamond minimap (vtable 0x61E9CC,
// 67 slots; diam_map::draw* at 0x444370..0x444D30, see docs/symbol_map.md).
// Derives from the panel base TPanel; slots 61..66 and fields from +0xF8
// are its own. The diamond is described by a per-screen-row span table
// (+0x12c) and per-diagonal line parameters (+0x130).
#include "Function.hpp"
#include "crt/crt_callees.hpp"
#include "C_diam_map_rge.hpp"
#include "ui/C_vt621F6C.hpp"
#include "sim/C_vt62C1E0.hpp"   // game object g_game_6645c4
#include "gfx/TDrawArea.hpp"

struct DiamMapObj;
class DiamMapObj;
struct DiamMapTile {              // 0x1C bytes
    char pad_00[4];
    unsigned char type_04;        // +0x04 shape (0 flat)
    unsigned char terrain_05;     // +0x05 terrain type
    char pad_06[0xd - 6];
    unsigned char nobj_0d;        // +0x0D objects on the tile
    char pad_0e[0x14 - 0xe];
    DiamMapObj** objs_14;         // +0x14
    char pad_18[4];
};
struct DiamMapTerrain {           // 0x1A0 bytes
    char pad_00[0x31];
    unsigned char color_hi_31;    // +0x31 minimap colour (flat)
    unsigned char color_mid_32;   // +0x32 minimap colour (sloped)
    char pad_33[0x1a0 - 0x33];
};
struct DiamMapWorld {
    char pad_00[8];
    int width_08;                 // +0x08 tiles
    int height_0c;                // +0x0C
    char pad_10[0x8c - 0x10];
    DiamMapTerrain terrain_8c[32]; // +0x8C
    char pad_348c[0x8e8c - 0x348c];
    DiamMapTile** rows_8e8c;      // +0x8E8C tile rows [row][col]
    char pad_8e90[0x8ecd - 0x8e90];
    unsigned char all_visible_8ecd; // +0x8ECD reveal map
    unsigned char no_fog_8ece;    // +0x8ECE
};
#include "sim/C_diam_map.hpp"   // folded: DiamMapSpan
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
struct DiamMapPlayer;
#include "engine-late/C_vt62D238.hpp"   // folded: DiamMapGameWorld
struct DiamMapCell {               // 8 bytes, explored-tile list entry
    int x;
    int y;
};
class DiamMapVisible {            // player +0xC0
public:
    void Reset_4AF020();
    void Get_4AF0B0(DiamMapCell** list, int* count);
};
struct DiamMapList {              // object list: items/count
    int pad_00;
    DiamMapObj** items_04;        // +0x04
    int count_08;                 // +0x08
};
struct DiamMapPlayer {
    char pad_00[0x78];
    DiamMapList* objects_78;      // +0x78
    int pad_7c;
    DiamMapList* objects_80;      // +0x80 (doppelgangers)
    int pad_84;
    int fog_88;                   // +0x88 fog of war on
    char pad_8c[0xc0 - 0x8c];
    DiamMapVisible vis_c0;        // +0xC0
    char pad_c1[0xfc - 0xc1];
    int diplomacy_fc[9];          // +0xFC per player (1 = ally)
    unsigned int explored_120;    // +0x120 explored-tile mask bits
    unsigned int visible_124;     // +0x124 visible-tile mask bits
    char pad_128[0x158 - 0x128];
    DmColorInfo* civ_158;          // +0x158
    char pad_15c[0x168 - 0x15c];
    float view_x_168;             // +0x168
    float view_y_16c;             // +0x16C
    char pad_170[0x1a8 - 0x170];
    DiamMapObj* selected_1a8[40]; // +0x1A8
    int pad_248;
    int selected_count_24c;       // +0x24C
    void SetPos_4ACA30(float x, float y, int force); // 0x4ACA30 centre the view
};
class DiamMapSel {                // +0x154
public:
    virtual void v_00(); virtual void v_01(); virtual void v_02(); virtual void v_03();
    virtual void v_04(); virtual void v_05(); virtual void v_06(); virtual void v_07();
    virtual int slot_08(int v);   // +0x20 set redraw (panel slot 8)
    int GetRect_5D4190(int* x0, int* y0, int* x1, int* y1, int a5);
    void GetSize_5D6120(short* w, short* h);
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

#ifndef MATCHED_NATIVE
// 0x443A70 — destructor body: release the offscreen image (0x444210), free
// the line and span tables, then the panel base dtor 0x4A03B0.
// local view kept: an EH dtor needs a real base class with the 0x4A03B0 dtor.
class B443A70_4A03B0 {
public:
    virtual void vslot_00();
    ~B443A70_4A03B0();            // 0x4A03B0
    char pad_04[0x12c - 4];
};
class C_diam_map_rge_443A70 : public B443A70_4A03B0 {
public:
    void* spans_12c;
    void* lines_130;
    virtual void vslot_00();
    ~C_diam_map_rge_443A70();
};
#endif

// Minimap view of a world object (unit): owner player, master record,
// position and minimap colours.
// local view kept: the unit class RGE_Action_Object models +0x0C/+0xC0 differently.
#include "ui/C_vt622368.hpp"   // folded: P405710, T407650Player, O4093F0, P416D50, T435AD0Owner, TrkGame45DB, DiamMapOwner, Info55FA40, Info569DD0, T582730Owner, T583930Info, Owner5685F0, Own52F480, Own52C930, T6280B4Player, T53D900Owner, T53ECA0Player, P53F200, T540E70Owner, T544AE0Owner, B544FD0, T5464C0Player, P5482B0, T628E24Player, T5485A0Player, T54B9D0Player, T54C3D0Player, T54C060Player, T54C850Player, O54CAB0, T54CC60Player, Info584AC0, Info584F20, TObOwner, POwner_4A7900, M6213Player, T621518Owner, C_vt621A28_Outer, TArrPlayer
#include "ui/C_vt621200.hpp"   // folded: M403250, ViewPlayerInfo, DiamMapMaster, T5836B0Type, T5A02F0Proto, S62AType, M6213Type, S622368Rec
class DiamMapObj {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v0a();
    virtual void v0b();
    virtual void v0c();
    virtual void v0d();
    virtual void v0e();
    virtual void v0f();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v1a();
    virtual void v1b();
    virtual void v1c();
    virtual void v1d();
    virtual void v1e();
    virtual void v1f();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v2a();
    virtual void v2b();
    virtual void v2c();
    virtual void v2d();
    virtual void v2e();
    virtual void v2f();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v3a();
    virtual void v3b();
    virtual void v3c();
    virtual void v3d();
    virtual void v3e();
    virtual void v3f();
    virtual void v40();
    virtual char Selected_104();  // +0x104
    int pad_04;
    RGE_Master_Static_Object* master_08;     // +0x08
    RGE_Player* owner_0c;       // +0x0C
    char pad_10[0x1c - 0x10];
    void* tile_1c;                // +0x1C (placed on the map)
    char pad_20[0x36 - 0x20];
    unsigned char flags_36;       // +0x36 bit 0: hidden
    char pad_37;
    float x_38;                   // +0x38
    float y_3c;                   // +0x3C
    char pad_40[0x4e - 0x40];
    unsigned char type_4e;        // +0x4E object type (0x19 = doppelganger)
    char pad_4f[0xc0 - 0x4f];
    int seen_mask_c0;             // +0xC0 players that saw it
    unsigned char mode_c4;        // +0xC4 remembered minimap mode
    unsigned char color_c5;       // +0xC5 remembered colour
};

// 0x4447D0 — slot 61, draw one map tile (x, y) into the image: the tile's
// pixel run on its diagonal (skipped when the diagonal is not laid out, the
// tile is unexplored, or a compressed diagonal skips it); colour `color`, or
// the terrain colour (flat/sloped), overridden by a minimap-mode-4 object on
// the tile or its 8 neighbours. `direct` draws straight onto the panel's
// draw area in the +0x15C colour instead.
// Matched with Scripts/permute (added 3 dead pad locals pad1..pad3 in the
// direct-branch block to shift symbol-id keys; pads are dead, logic same).
#include "globals.hpp"

// ---- from Source/game/C_vt61E9CC.cpp
#include "game/C_vt61E9CC.hpp"

// 0x443970 — constructor body: panel-base init 0x4A0270, clear the map state,
// vtable 0x61E9CC, last view tile -1/-1, full redraw pending, +0x15C = 0xFF.
// Store order found with Scripts/hc_order.py (mask_164 between the -1 stores).
MATCH_FUNC(0x443970)
RGE_Diamond_Map* RGE_Diamond_Map::Init_443970()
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
RGE_Diamond_Map* RGE_Diamond_Map::Delete_443A50(int flags)
{
    Dtor_443A70();
    if (flags & 1)
        free_5F90B0(this);
    return this;
}

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x443A70)
C_diam_map_rge_443A70::~C_diam_map_rge_443A70()
{
    ((RGE_Diamond_Map*)this)->ReleaseArea_444210();
    if (lines_130) {
        free_5F90B0(lines_130);
        lines_130 = 0;
    }
    if (spans_12c) {
        free_5F90B0(spans_12c);
        spans_12c = 0;
    }
}
#endif

// 0x443B00 — panel setup: base 0x4A0460 with the first seven args, keep a9
// at +0x16C, clear +0x168.
MATCH_FUNC(0x443B00)
int C_vt61E9CC::Setup_443B00(int a1, int a2, int a3, int a4, int a5, int a6, int a7,
                             int a8, int a9)
{
    field_16c = a9;
    field_168 = 0;
    Setup_4A0460(a1, a2, a3, a4, a5, a6, a7);
    return 1;
}

// 0x443B50 — build the per-row span table from the diamond mask bitmap
// (each row's first run of 0xFF pixels), then re-lay the lines for the world.
MATCH_FUNC(0x443B50)
int RGE_Diamond_Map::LoadMask_443B50(char* name, int id)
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
    spans_12c = (DmCol*)calloc_5F8FF0(h, 6);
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
            spans_12c[h_13c].x_02 = start;
            spans_12c[h_13c].f4 = n;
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
void RGE_Diamond_Map::SetWorld_443D90(RGE_Game_World* world)
{
    world_f8 = world;
    if (world == 0 || spans_12c == 0) {
        map_100 = 0;
        return;
    }
    map_100 = ((DiamMapWorld*)world->map_34);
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
        DmCol* s = &spans_12c[i];
        short wd = s->f4;
        short d = (short)half;
        if (d >= diag_13e)
            d = diag_13e - 1;
        s->f0 = d;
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
    SetRedraw_20(2);
}

// 0x4441C0 — set the viewing player (+0xFC) and request a full redraw.
MATCH_FUNC(0x4441C0)
void RGE_Diamond_Map::SetPlayer_4441C0(DiamMapPlayer* p)
{
    player_fc = p;
    SetRedraw_20(2);
}

// 0x4441E0 — slot 8 (set redraw): a full redraw (2) also rebuilds the image.
MATCH_FUNC(0x4441E0)
void RGE_Diamond_Map::SetRedraw_4441E0(int v)
{
    Hook_4A08C0(v);
    if (v == 2)
        full_108 = 1;
}

// 0x444210 — release the offscreen image when this map created it.
MATCH_FUNC(0x444210)
void RGE_Diamond_Map::ReleaseArea_444210()
{
    if (area_16c && restored_168) {
        delete area_16c;
        area_16c = 0;
        restored_168 = 0;
    }
}

// 0x444260 — create the offscreen image (or resize the existing one).
MATCH_FUNC(0x444260)
int RGE_Diamond_Map::CreateImage_444260()
{
    if (area_16c == 0) {
        area_16c = new TDrawArea((char*)"Diamond map (restored)", 0);
        if (area_16c == 0)
            return 0;
        if (!area_16c->Attach_45FB60(((int)render_area_20->DrawSystem_0), width_14, height_18, 0, 0)) {
            delete area_16c;
            area_16c = 0;
            return 0;
        }
        restored_168 = 1;
    } else if (restored_168)
        area_16c->SetSize_45FED0(width_14, height_18, 0);
    return 1;
}

// 0x444370 — slot 12, "diam_map::draw".
MATCH_FUNC(0x444370)
void RGE_Diamond_Map::Draw_444370()
{
    if (render_area_20 == 0 || area_16c == 0 || visible_70 == 0 || active_6c == 0) {
        need_redraw_38 = 0;
        return;
    }
    if (map_100 && player_fc && spans_12c && lines_130) {
        BeginDraw_28(0);
        mask_164 = 1 << world_f8->curr_player_94;
        if (full_108) {
            if (parent_40) {
                parent_40->DrawBackground_34(clip_rect_24);
                render_area_20->Blt_460880(area_16c, 0, 0, &rect_l_90, 0);
                ClearImage_444540();
            } else
                area_16c->Fill_460180(0, color_f3);
            DrawAllTiles_4446D0();
            full_108 = 0;
        } else
            DrawExploredTiles_444740();
        BlitImage_444690();
        if (g_game_6645c4->game_state_1DC != 0x15)
            DrawSelectedArea_f8();
        DrawObjects_fc();
        if (render_area_20->Lock_45FD90("diam_map::draw", 1)) {
            DrawView_108();
            render_area_20->Unlock_45FE10("diam_map::draw");
        }
        EndDraw_2C();
        player_fc->vis_c0.Reset_4AF020();
        return;
    }
    BeginDraw_28(0);
    if (spans_12c) {
        ClearImage_444540();
        BlitImage_444690();
    } else if (parent_40)
        parent_40->DrawBackground_34(clip_rect_24);
    else
        render_area_20->Fill_460180(clip_rect_24, color_f3);
    EndDraw_2C();
}

// 0x444540 — "diam_map::clear_image": fill the diamond's rows of the image
// with the background colour, clipped to the panel rectangle.
MATCH_FUNC(0x444540)
void RGE_Diamond_Map::ClearImage_444540()
{
    if (!area_16c->Lock_45FD90("diam_map::clear_image", 1))
        return;
    TDrawArea* a = area_16c;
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
    short top = (short)y_10 + y0;
    short bottom = h_13c + top;
    DmCol* r = spans_12c;
    for (short y = top; y < bottom; y++) {
        if (y >= clip_rect_24[1] && y <= clip_rect_24[3]) {
            short x = r->x_02;
            short left = (short)x_0c + x;
            short right = r->f4 + left - 1;
            if (left < clip_rect_24[0]) {
                x += clip_rect_24[0] - left;
                left = clip_rect_24[0];
            }
            if (right > clip_rect_24[2])
                right = clip_rect_24[2];
            if (left >= clip_rect_24[0] && right <= clip_rect_24[2])
                memset(row + x, color_f3, right - left + 1);
        }
        r++;
        row += pitch;
    }
    area_16c->Unlock_45FE10("diam_map::clear_image");
}

// 0x444690 — copy the offscreen image onto the panel's draw area.
MATCH_FUNC(0x444690)
void RGE_Diamond_Map::BlitImage_444690()
{
    int r[4];
    r[0] = 0;
    r[1] = 0;
    r[2] = width_14 - 1;
    r[3] = height_18 - 1;
    area_16c->Blt_460880(render_area_20, x_0c, y_10, r, 0);
}

// 0x4446D0 — "diam_map::draw_all_tiles": draw every map tile into the image.
MATCH_FUNC(0x4446D0)
void RGE_Diamond_Map::DrawAllTiles_4446D0()
{
    if (!area_16c->Lock_45FD90("diam_map::draw_all_tiles", 1))
        return;
    for (short y = 0; y < height_136; y++)
        for (short x = 0; x < width_134; x++)
            DrawTile_f4(x, y, 0, 0);
    area_16c->Unlock_45FE10("diam_map::draw_all_tiles");
}

// 0x444740 — "diam_map::draw_explored_tiles": draw the tiles newly explored
// by the current player.
MATCH_FUNC(0x444740)
void RGE_Diamond_Map::DrawExploredTiles_444740()
{
    DiamMapCell* list;
    int count;
    player_fc->vis_c0.Get_4AF0B0(&list, &count);
    if (count <= 0)
        return;
    if (!area_16c->Lock_45FD90("diam_map::draw_explored_tiles", 1))
        return;
    for (int i = 0; i < count; i++, list++)
        DrawTile_f4(list->x, list->y, 0, 0);
    area_16c->Unlock_45FE10("diam_map::draw_explored_tiles");
}

MATCH_FUNC(0x4447D0)
void RGE_Diamond_Map::DrawTile_4447D0(short x, short y, int direct, unsigned char color)
{
    unsigned char c = 0;
    DiamMapLine* line = &lines_130[width_134 - x + y - 1];
    if (!line->used_02)
        return;
    DiamMapWorld* map = map_100;
    DiamMapTile** rows = map->rows_8e8c;
    DiamMapTile* tile = &rows[y][x];
    if (!map->all_visible_8ecd && !(g_vis_rows_77227c[y][x] & player_fc->explored_120))
        return;
    short pos;
    if (x < y)
        pos = x;
    else
        pos = y;
    if (line->step_20 < 1.0f) {
        float f = pos * line->step_20;
        pos = (short)f;
        if (f - pos >= line->step_20)
            return;
    } else
        pos = (short)(pos * line->step_18);
    int px = spans_12c[line->span_00].x_02 + pos;
    int py = y0_138 + line->span_00;
    unsigned char t = tile->terrain_05;
    short n;
    short i;
    short k;
    if (!direct) {
        if (color > 0)
            c = color;
        else
            switch (tile->type_04) {
            case 0:
                c = map->terrain_8c[t].color_hi_31;
                break;
            case 1:
                c = map->terrain_8c[t].color_mid_32;
                break;
            case 2:
                goto mid;
            case 3:
                goto mid;
            case 4:
                goto mid;
            case 5:
                goto mid;
            case 6:
                goto mid;
            case 7:
                goto mid;
            case 8:
                goto mid;
            case 9:
                goto mid;
            case 10:
                goto mid;
            case 11:
                goto mid;
            case 12:
                goto mid;
            case 13:
                goto mid;
            case 14:
                goto mid;
            case 15:
                goto mid;
            case 16:
            mid:
                c = map->terrain_8c[t].color_mid_32;
                break;
            }
        short r = y - 1;
        while (1) {
            if (r >= y + 2)
                break;
            if (r > -1 && r < height_136) {
                short col = x - 1;
                while (1) {
                    if (col >= x + 2)
                        break;
                    if (col > -1 && col < width_134) {
                        DiamMapTile* nt = &rows[r][col];
                        if (nt->nobj_0d) {
                            for (int k = 0; k < nt->nobj_0d; k++) {
                                DiamMapObj* o = nt->objs_14[k];
                                if (o->master_08->minimap_mode_96 == 4) {
                                    c = o->master_08->minimap_color_98;
                                    break;
                                }
                            }
                        }
                    }
                    col++;
                }
            }
            r++;
        }
        n = line->n_14;
        if (n_14c == 1) {
            if (n == 1) {
                area_16c->SetPixel_460F20(px, py, c);
                return;
            }
            if (n == 2) {
                area_16c->SetPixel_460F20(px, py, c);
                area_16c->SetPixel_460F20(px + 1, py, c);
                return;
            }
            for (i = 0; i < n; i++)
                area_16c->SetPixel_460F20(px + i, py, c);
        } else {
            for (k = 0; k < n_14c; k++)
                for (i = 0; i < n; i++)
                    area_16c->SetPixel_460F20(px + i, py + k, c);
        }
    } else {
        px += x_0c;
        py += y_10;
        n = line->n_14;
        if (n_14c == 1) {
            int pad1 = 0;
            int pad2 = 0;
            int pad3 = 0;
            if (n == 1) {
                render_area_20->SetPixel_460F20(px, py, b_15c);
                return;
            }
            if (n == 2) {
                render_area_20->SetPixel_460F20(px, py, b_15c);
                render_area_20->SetPixel_460F20(px + 1, py, b_15c);
                return;
            }
            for (i = 0; i < n; i++)
                render_area_20->SetPixel_460F20(px + i, py, b_15c);
        } else {
            for (k = 0; k < n_14c; k++)
                for (i = 0; i < n; i++)
                    render_area_20->SetPixel_460F20(px + i, py + k, b_15c);
        }
    }
}

// 0x444C90 — slot 62, "diam_map::draw_selected_area": redraw every tile of
// the selection rectangle directly.
MATCH_FUNC(0x444C90)
void RGE_Diamond_Map::DrawSelectedArea_444C90()
{
    int x0, y0, x1, y1;
    if (sel_154 == 0)
        return;
    if (!sel_154->GetRect_5D4190(&x0, &y0, &x1, &y1, 1))
        return;
    if (!render_area_20->Lock_45FD90("diam_map::draw_selected_area", 1))
        return;
    for (int y = y0; y <= y1; y++)
        for (int x = x0; x <= x1; x++)
            DrawTile_f4(x, y, 1, 0);
    render_area_20->Unlock_45FE10("diam_map::draw_selected_area");
}

// 0x444D30 — slot 63 (diam_map::draw_objects): gaia objects in white,
// every other player's doppelgangers and visible objects (ours only when
// not selected) in the player colour, our selection in white, then our
// selected objects in our colour on top. +0x160 = the pass.
MATCH_FUNC(0x444D30)
void RGE_Diamond_Map::DrawObjects_444D30()
{
    unsigned char c1;
    unsigned char c2;
    if (!render_area_20->Lock_45FD90("diam_map::draw_objects", 1))
        return;
    f_160 = 1;
    DiamMapList* l = ((DiamMapPlayer**)world_f8->players_4c)[0]->objects_78;
    DiamMapObj** items = l->items_04;
    int count = l->count_08;
    int k;
    for (k = 0; k < count; k++)
        if (items[k])
            DrawObject_100(items[k], 0xff, 0xff);
    f_160 = 2;
    for (int i = 1; i < world_f8->player_count_48; i++) {
        DiamMapPlayer* pl = ((DiamMapPlayer**)world_f8->players_4c)[i];
        c1 = pl->civ_158->color_1c;
        c2 = pl->civ_158->color_1c;
        l = pl->objects_80;
        items = l->items_04;
        count = l->count_08;
        for (k = 0; k < count; k++)
            if (items[k])
                DrawObject_100(items[k], c1, c2);
        l = pl->objects_78;
        items = l->items_04;
        count = l->count_08;
        for (k = 0; k < count; k++) {
            DiamMapObj* o = items[k];
            if (o && !(o->flags_36 & 1)) {
                if (o->owner_0c != (RGE_Player*)player_fc || !o->Selected_104())
                    DrawObject_100(o, c1, c2);
            }
        }
    }
    if (player_fc->selected_count_24c > 0) {
        f_160 = 3;
        int k = 0;
        for (int j = 0; j < 40; j++) {
            if (k >= player_fc->selected_count_24c)
                break;
            if (player_fc->selected_1a8[j]) {
                DrawObject_100(player_fc->selected_1a8[j], 0xff, 0xff);
                k++;
            }
        }
    }
    f_160 = 4;
    c1 = player_fc->civ_158->color_1c;
    c2 = player_fc->civ_158->color_1c;
    l = player_fc->objects_78;
    items = l->items_04;
    count = l->count_08;
    for (k = 0; k < count; k++) {
        DiamMapObj* o = items[k];
        if (o && o->Selected_104())
            DrawObject_100(o, c1, c2);
    }
    render_area_20->Unlock_45FE10("diam_map::draw_objects");
}

// 0x444F40 — slot 64: put one object on the minimap when the player can see
// it (fog: visible / explored bits of its tile); remembered (type 0x19)
// objects use their stored mode/colour, others the master's minimap mode
// (3 = master colour, else c1 / c2). Drawn through slot 65 with shape 1/2.
MATCH_FUNC(0x444F40)
void RGE_Diamond_Map::DrawObject_444F40(DiamMapObj* obj, unsigned char c1, unsigned char c2)
{
    if (!obj->tile_1c)
        return;
    short x = (short)obj->x_38;
    short y = (short)obj->y_3c;
    DiamMapPlayer* p = player_fc;
    unsigned char vis;
    if (!p->fog_88)
        vis = 0xf;
    else {
        DiamMapWorld* m = map_100;
        unsigned char all = m->all_visible_8ecd;
        if (all && !m->no_fog_8ece)
            vis = 0xf;
        else {
            unsigned int bit = g_vis_rows_77227c[y][x];
            vis = 0;
            if (p->explored_120 & bit)
                vis = 0x80;
            if (p->visible_124 & bit)
                vis = 0xf;
            if (all && !vis)
                vis = 0x80;
            if (!m->no_fog_8ece && vis == 0x80)
                vis = 0xf;
            else if (vis != 0xf) {
                if (vis != 0x80)
                    return;
                if (!obj->master_08->fog_visibility_6d)
                    return;
            }
        }
    }
    int mode;
    unsigned int color;
    unsigned int color2;
    if (obj->type_4e == 0x19) {
        if (vis == 0xf)
            return;
        if (p->diplomacy_fc[obj->owner_0c->player_id] == 1 && !(obj->seen_mask_c0 & mask_164)) {
            mode = obj->mode_c4;
            color = obj->color_c5;
            color2 = color;
        } else {
            color = 0xff;
            mode = 0;
            color2 = color;
        }
    } else {
        RGE_Master_Static_Object* ms = obj->master_08;
        mode = ms->minimap_mode_96;
        if (mode == 3)
            color = ms->minimap_color_98;
        else
            color = c1;
        color2 = c2;
    }
    switch (mode) {
    case 1:
        Mark_104(x, y, (unsigned char)color2, 1, obj);
        break;
    case 2:
        Mark_104(x, y, (unsigned char)color, 2, obj);
        break;
    case 3:
        Mark_104(x, y, (unsigned char)color, 2, obj);
        break;
    }
}

// 0x4450E0 — slot 65: draw a marker of the given shape at map tile (x, y).
MATCH_FUNC(0x4450E0)
void RGE_Diamond_Map::Mark_4450E0(short x, short y, unsigned char color, short shape, void* obj)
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
    short sx = spans_12c[span].x_02 + (short)x_0c + v;
    short sy = y0_138 + (short)y_10 + span;
    if (shape == 1) {
        render_area_20->FillRect_461490(sx - 1, sy - 1, sx + 1, sy + 1, color);
    } else if (shape == 2) {
        render_area_20->FillRect_461490(sx, sy - 1, sx, sy + 1, color);
        render_area_20->FillRect_461490(sx - 1, sy, sx + 1, sy, color);
    } else if (shape == 3) {
        render_area_20->FillRect_461490(sx - 3, sy, sx + 3, sy + 1, color);
        render_area_20->FillRect_461490(sx - 2, sy - 1, sx + 2, sy + 2, color);
    } else if (shape == 4) {
        render_area_20->FillRect_461490(sx - 1, sy - 1, sx + 1, sy + 1, color);
        render_area_20->FrameRect_461130(sx - 2, sy - 2, sx + 2, sy + 2, 0xff);
    }
}

// 0x445270 — slot 66: outline the main view's rectangle on the minimap
// (recomputed when the view tile moved), clipped to the diamond rows.
// WIP: 87 instructions differ (was 90; permute: comm swap last_y_152 != vy, reordered right/left declarations, field pointer fp1 = &r->x0, ++y). Left: the original re-runs ftol on view_x/view_y for the line index; VC6 CSEs
// ours into the cached vx/vy (tried float locals, (int)/(short)(int) casts, int
// locals; plain (int) stops the CSE but drops the movsx), so registers diverge.
// Bucket RA-SPILL (docs/wip_analysis.md). Scripts/permute.py: no exact form.
// w3 sweep: (short)(int)/(double)/(float)/(long) casts on either side are all
// still CSE'd (124 lines); permute reaches 114 by line moves only (not applied).
// W6: re-reading player_fc in the index (`(short)player_fc->view_x_168`) does
// stop the CSE (ftol re-run), but VC6 then converts view_y before view_x and
// keeps vy (not vx) in ebp; split/reordered index sums: same (120 lines).
// W9-6: inline TileX/TileY getters (first part, index, or both) and `* 1.0f` /
// `* 1.0` in the index are folded and CSE'd as well: 121.
// WIP: 69 instructions differ (blk 69 unchanged; guided_search L1075 comm swap `x1 >= left` -> `left <= x1`; was 70; permute: comm swap vy/last_y, moved m=vy before bounds check, if->ternary step, comm swap fy addition; cleaned pads; kept (h+4) parens because removing loses gain). Left: register/scheduling differences.
// logic-check 2026-12-16: calls 13/11 = codegen: the original re-runs _ftol on view_x/view_y for the line index, VC6 CSEs ours into vx/vy (same values, see above)
// 2026-12-21 wave 6 (69 -> 67): the permuter's `fp1 = &r->x_02` slot pointer removed and guided
// search's `left <= x1` back to `x1 >= left`. Re-reading player_fc for the line index in 8 sum orders:
// 71..77.
// 2026-12-21 wave 6 (67 -> 41): no left/right locals in the edge rows; the span ends are written out like the
// middle rows' tests (unname sweep: left alone 53, both 41).
// 2026-12-22 wave 7 (41): a slot pointer `DiamMapPlayer** pp = &player_fc;` read for the index's view_x and
// player_fc for vy (copysub) re-runs the index ftol like the original (39), but by reloading player_fc
// where the original keeps p in ebx: not taken. `(RGE_Player*)p` reads, (int)/(long)/(unsigned short)
// conversions on either side: the ftol is still CSE'd (41).
WIP_FUNC(0x445270)
void RGE_Diamond_Map::DrawView_445270()
{
    DiamMapPlayer* p = player_fc;
    short vx = (short)p->view_x_168;
    short vy = (short)p->view_y_16c;
    if (vx != last_x_150 || vy != last_y_152) {
        short m = vy;
        if (vx < 0 || vx >= map_100->width_08 || vy < 0 || vy >= map_100->height_0c)
            return;
        DiamMapLine* l = &lines_130[width_134 - (short)p->view_x_168 + (short)p->view_y_16c - 1];
        if (vx < vy)
            m = vx;
        short v;
        v = l->step_20 < 1.0f ? (short)(m * l->step_20) : (short)(m * l->step_18);
        short span = l->span_00;
        short sx = spans_12c[span].x_02 + (short)x_0c + v;
        short sy = y0_138 + (short)y_10 + span;
        short w, h;
        sel_154->GetSize_5D6120(&w, &h);
        float fx = sx;
        int hw = w / 2;
        view_x0_118 = (int)(fx - hw * tile_w_144);
        float fy = sy;
        view_y0_11c = (int)(fy - h * tile_h_148);
        view_x1_120 = (int)(fx + (hw + 2) * tile_w_144);
        view_y1_124 = (int)((h + 4) * tile_h_148 + fy);
        last_x_150 = vx;
        last_y_152 = vy;
    }
    for (int y = view_y0_11c; y <= view_y1_124; ++y) {
        if (y < y_10 + y0_138 || y > y_10 + y0_138 + h_13c - 1)
            continue;
        DmCol* r = &spans_12c[y - y_10 - y0_138];
        int x0 = view_x0_118;
        int x1 = view_x1_120;
        if (y == view_y0_11c || y == view_y1_124) {
            if (x0 < r->x_02 + x_0c + r->f4 && x1 >= r->x_02 + x_0c) {
                if (x0 < r->x_02 + x_0c)
                    x0 = r->x_02 + x_0c;
                if (x1 >= r->x_02 + x_0c + r->f4)
                    x1 = r->x_02 + x_0c + r->f4 - 1;
                render_area_20->HLine_461370(x0, y, x1 - x0 + 1, 0xff);
            }
        } else {
            if (x0 < r->x_02 + x_0c + r->f4 && x0 >= r->x_02 + x_0c)
                render_area_20->SetPixel_460F20(x0, y, 0xff);
            if (x1 < r->x_02 + x_0c + r->f4 && x1 >= r->x_02 + x_0c)
                render_area_20->SetPixel_460F20(x1, y, 0xff);
        }
    }
}

// 0x445560 — screen point -> map tile under the minimap diamond. Returns 0 when
// the point is outside; otherwise writes col/row/tile (each optional).
MATCH_FUNC(0x445560)
int RGE_Diamond_Map::Pick_445560(int x, int y, short* col, short* row, DiamMapTile** tile)
{
    if (map_100 == 0 || spans_12c == 0)
        return 0;
    x -= x_0c;
    y -= y_10;
    if (y < y0_138 || y > y0_138 + h_13c - 1)
        return 0;
    DmCol* r = &spans_12c[y - y0_138];
    if (x < r->x_02 || x > r->x_02 + r->f4 - 1)
        return 0;
    DiamMapLine* s = &lines_130[r->f0];
    short v = (short)(int)((x - r->x_02) * s->scale + s->offset);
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
int RGE_Diamond_Map::Resize_445660(int w, int h)
{
    Resize_4A11F0(w, h);
    last_x_150 = -1;
    last_y_152 = -1;
    CreateImage_444260();
    return 0;
}

// 0x4456A0 — mouse press: on a diamond tile, capture the mouse, start a drag
// (+0x158), centre the player's view on the tile and redraw both panels.
MATCH_FUNC(0x4456A0)
void RGE_Diamond_Map::Press_4456A0(int x, int y)
{
    short col, row;
    DiamMapTile* tile;
    if (Pick_445560(x, y, &col, &row, &tile)) {
        CaptureMouse_4A1C70();
        f_158 = 1;
        player_fc->SetPos_4ACA30(col + 0.5f, row + 0.5f, 0);
        SetRedraw_20(1);
        if (sel_154)
            sel_154->slot_08(1);
        press_x_10c = x;
        press_y_110 = y;
    }
}

// 0x445750 — mouse drag: 0x4456A0 without the capture.
MATCH_FUNC(0x445750)
void RGE_Diamond_Map::Drag_445750(int x, int y)
{
    short col, row;
    DiamMapTile* tile;
    if (Pick_445560(x, y, &col, &row, &tile)) {
        player_fc->SetPos_4ACA30(col + 0.5f, row + 0.5f, 0);
        SetRedraw_20(1);
        if (sel_154)
            sel_154->slot_08(1);
        press_x_10c = x;
        press_y_110 = y;
    }
}

// 0x4457F0 — clear +0x158 and release the mouse capture (0x4A1CD0).
MATCH_FUNC(0x4457F0)
void RGE_Diamond_Map::Release_4457F0()
{
    f_158 = 0;
    Hook_4A1CD0();
}

// 0x445800 — slot 51 (point-in-panel): inside the panel and on the diamond.
MATCH_FUNC(0x445800)
int RGE_Diamond_Map::HitTest_445800(int x, int y)
{
    short col, row;
    DiamMapTile* tile;
    if (Contains_4A1D10(x, y))
        return Pick_445560(x, y, &col, &row, &tile);
    return 0;
}
