// RGE_View — vtable class 0x62CC3C (skeleton: Source/skeleton/engine-late/
// C_view_62CC3C.h holds all slots and lifted methods).
#pragma once
#include "ptrint.h"

#include "Function.hpp"

class TShape;
class TClipSpan;          // TClipSpan (sim/C_cluster_522EB0.hpp)
struct ViewOutline;               // draw-list node outline view (C_view.cpp)

// One map tile (28 bytes; row pointer table at map+0x8E8C).
struct ViewTile {
    short sx;                     // +0x00 screen x
    short sy;                     // +0x02 screen y
    unsigned char terrain;        // +0x04 tile-size index
    unsigned char terrain_5;             // +0x05 terrain type
    unsigned char elevation;      // +0x06
    unsigned char f7;             // +0x07
    char pad_08;
    unsigned char f9;             // +0x09
    unsigned char ba;             // +0x0A draw flags (0x5D8B30)
    unsigned char bb;             // +0x0B bit 0: blend pending
    char pad_0c;
    unsigned char num_objs;       // +0x0D objects on this tile (0x5DA460)
    char pad_0e[0x10 - 0x0e];
    TShape* pic;            // +0x10 cached blended tile image (0x5DA370)
    struct ViewObject** objs;     // +0x14
    char pad_18[28 - 0x18];
};

// Tile view used by the cached-image builders (0x5D3630..0x5D3930).
struct ViewElevTile {
    char pad_00[4];
    unsigned char height;         // +0x04
    char pad_05[0x10 - 5];
    TShape* pic;            // +0x10 cached tile image (0x483080)
};

struct ViewTileSize {
    short w;                      // +0
    short h;                      // +2
    short dy;                     // +4
};

// Shape frames of one tile size: frame = mul * variant + add (0x5DA280).
struct ViewFrameSet {
    short n;                      // +0 frames (0 = none)
    short mul;                    // +2
    short add;                    // +4
};

struct ViewTerrain {              // 0x1A0 bytes
    unsigned char loaded;         // +0x00 (map+0x8C)
    char pad_01[0x20 - 0x01];
    TShape* pic;            // +0x20 (map+0xAC) terrain shape
    char pad_24[0x28 - 0x24];
    int prio;                     // +0x28 (map+0xB4) blend priority
    int btype;                    // +0x2C (map+0xB8) blend type
    char pad_30[0x4c - 0x30];
    unsigned char fd8;            // +0x4C (map+0xD8)
    unsigned char fd9;            // +0x4D (map+0xD9)
    ViewFrameSet frames[19];      // +0x4E by tile-size index (0x5DA280)
    short replacement_14c;                   // +0xC0 (map+0x14C) replacement terrain or -1
    unsigned char rep_r;          // +0xC2 row repeat of the variant pattern
    char pad_c3;
    unsigned char rep_c;          // +0xC4 column repeat
    char pad_c5[0x1a0 - 0xc5];
};

struct ViewMap {
    char pad_00[PAD(8, 16)];
    int width;                    // +0x08
    int height;                   // +0x0C
    char pad_10[0x18 - 0x10];
    ViewTileSize tile_sizes[19];  // +0x18
    char pad_8a[2];
    ViewTerrain terrains[87];     // +0x8C
    char pad_8dec[0x8e8c - 0x8dec];
    ViewTile** rows;              // +0x8E8C
    char pad_8e90[0x8ea8 - 0x8e90];
    short num_terrains;           // +0x8EA8
    char pad_8eaa[0x8eae - 0x8eaa];
    short tile_width_8eae;                  // +0x8EAE tile width
    short tile_height_8eb0;                  // +0x8EB0 tile height
    short half_tile_height_8eb2;                  // +0x8EB2 half tile height
    short half_tile_width_8eb4;                  // +0x8EB4 half tile width
    short elev_height_8eb6;                  // +0x8EB6 elevation height
    char pad_8eb8[PAD(0x8ecd - 0x8eb8, 33)];
    char f8ecd;                   // +0x8ECD
    char f8ece;                   // +0x8ECE
    char pad_8ecf[PAD(0x9038 - 0x8ecf, 493)];
    int drop_tile_cache_9038;                    // +0x9038 drop cached tile images after drawing

    void Sub_481410(short dx, short dy, ViewTile* tile, float* fx, float* fy);
    void Fill_47C740(PTRINT x0, PTRINT y0, PTRINT x1, PTRINT y1, int flags);
    void RefreshAll_47C850();
    void FreeShapes_483010();
    void Update_483080(ViewElevTile* t);
    void InitShapes_482D90(class RGE_View* view);
};

// Slot view of the map's vtable (editor brushes, 0x5DAFC0).
struct ViewMapVt {
    virtual void slot_00(); virtual void slot_04(); virtual void slot_08(); virtual void slot_0c();
    virtual void Terrain_10(int x0, int y0, int x1, int y1, int brush, short terrain);
    virtual void slot_14();
    virtual void Elev_18(int x0, int y0, int x1, int y1, int brush, short elev);
    virtual void slot_1c();
    virtual void Cliff_20(int x0, int y0, int x1, int y1, int a5, int erase);
    virtual void slot_24();
    virtual void Line_28(int x0, int y0, int x1, int y1);
};
#include "engine-late/C_visgrid.hpp"   // folded: Map55E640, S62AMap, ScoreExplore5C30C0, T5DDB50Target, T628FE4Vis, TB5Obj88, ViewVisMap

struct ViewRectSrc {
    void Get_4AF0B0(int* a, int* b);
};

struct ViewWorld {
    char pad_00[0x74];
    class RGE_Master_Moving_Object** objs_74;   // +0x74 master objects by id (0x5D5210)
    char pad_78[PAD(0x88 - 0x78, 32)];
    VisGrid* vis;              // +0x88
    char pad_8c[PAD(0x9c - 0x8c, 32)];
    int f9c;                      // +0x9C (0x5D5C70 slot +0x118 arg)
    char pad_a0[PAD(0xac - 0xa0, 20)];
    ViewRectSrc rect_ac;          // +0xAC
    char pad_ad[PAD(0x158 - 0xad, 183)];
    PTRINT player_color_158;                     // +0x158 player colour (0x5D5210)
    char pad_15c[PAD(0x168 - 0x15c, 16)];
    float view_x;                 // +0x168 view centre (tiles)
    float view_y;                 // +0x16C
    char pad_170[PAD(0x1a4 - 0x170, 56)];
    struct ViewObject* sel_1a4;   // +0x1A4 current selection

    int Sel_4AD680(struct ViewObject* o, int a);     // 0x4AD680 add to selection
    void Unsel_4AD800();                             // 0x4AD800 clear selection
    unsigned char Level_4ADD10();                    // 0x4ADD10 selection level
    void SetPos_4ACA30(float x, float y, int force); // 0x4ACA30 centre the view
};

#include "ui/C_vt621200.hpp"   // folded: M403250, ViewPlayerInfo, DiamMapMaster, T5836B0Type, T5A02F0Proto, S62AType, M6213Type, S622368Rec

#include "sim/C_vt627094.hpp"   // folded: ViewObjRef

struct ViewObject {
    char pad_00[PAD(4, 8)];
    int id_04;                    // +0x04

    RGE_Master_Static_Object* f8;           // +0x08
    ViewWorld* owner_0c;          // +0x0C owning player
    char pad_10[PAD(0x28 - 0x10, 48)];
    short screen_x_28;                    // +0x28 screen offset x (0x5DA460)
    short f2a;                    // +0x2A
    char pad_2c[0x35 - 0x2c];
    unsigned char f35;            // +0x35 (wall/gate state, 0x5D5210)
    unsigned char flags_36;       // +0x36 flash bits (0x5D3A00)
    char pad_37;
    float f38;                    // +0x38
    float f3c;                    // +0x3C
    char pad_40[0x48 - 0x40];
    unsigned char f48;            // +0x48
    char pad_49[PAD(0x1c4 - 0x49, 503)];
    RGE_Static_Object* f1c4;             // +0x1C4

    char Hit_52B670(short sx, short sy, short ax, short ay, short px, short py);
    char Hit_52B590(short sx, short sy, short px, short py, int slop);
    int HasGroup_52C040();
    int Bounds_52AD70(short* x0, short* y0, short* x1, short* y1);   // passes them to 0x526160 (short*)
};

struct ViewObjTable {
    char pad_00[PAD(0x10, 24)];
    unsigned f10;                 // +0x10 (bits 7..9 / 8..9: 0x5D5210 colour)
    char pad_14[0x34 - 0x14];
    ViewMap* map;                 // +0x34
    char pad_38[PAD(0xac - 0x38, 200)];
    ViewObject** objs;            // +0xAC
};

// Pick result (20 bytes) written by 0x5E1A50.
// 0x771F08: the 64-entry hit list the view's pick (0x5D9B00) fills and the main view's
// command click (0x5C56B0) / object find (0x5E1F30) read.
struct ViewHitOut {
    int id;
    short level;
    short prio;
    short s8;
    short sa;
};
extern ViewHitOut g_view_hits_771f08[64];

struct ViewPick {
    float x;                      // +0x00
    float y;                      // +0x04
    short sx;                     // +0x08
    short sy;                     // +0x0A
    ViewObject* obj;              // +0x0C
    PTRINT f10;                      // +0x10
};

struct ViewPoint {
    short x;
    short pad_2;
    short y;
};

#include "gfx/TRect.hpp"   // folded: DARect460180, DARect460880, E5E0_Rect, R446EA0Rect, R6251Rect, Rect445E70, S4B6AARect, S4B75E0Rect, S59A0Rect, S5AC4Rect, SGOvRect_4DA4B0, T45DFRect, T4B3950Rect, T4B4030Rect, T5AC2E0Rect, T5B4590Rect, TMousePtrRect, TObRect, TPanelRect, TRect41D6A0, V5D_Rect, ViewRect, tagRECT_

struct ViewDrawSys {
    char pad_00[0x3c];
    unsigned char f3c;            // +0x3C
    unsigned char windowed_3d;    // +0x3D (0x5D95E0: 1 = map to client coords)
};

// TDrawArea subset used by view::draw.
#include "gfx/TDrawArea.hpp"   // folded: TField20Obj, ViewDrawArea, C_cluster_461130, C_cluster_460660

#include "sim/C_cluster_522EB0.hpp"   // folded: ViewList
#include "ui/C_vt621F6C.hpp"

struct ViewHitObj;
#include <stddef.h>
#include "sim/C_cluster_522D20.hpp"
struct ViewOverlay {              // the 0x7407B0 draw list
    char pad_00[offsetof(TDrawList5DC, arr_5c)];
    ViewHitObj** layers;          // +0x5C per-layer queued shapes (0x5D9B00)
    char pad_60[sizeof(TDrawList5DC) - offsetof(TDrawList5DC, arr_60)];     // sizeof == 0x7C (operator new in 0x5D3CF0)

    ViewOverlay(int a1, int a2, int a3, int a4, int a5, int a6);  // 0x5DC3F0
    ~ViewOverlay();                                               // 0x5DC4C0
    void SetClip_5DC6A0(int x0, int y0, int x1, int y1);
    struct ViewHitObj* Find_5DC9D0(int id, int a2, int a3, int a4);

    void Scroll_5DCA40(int dx, int dy);
};

// One queued shape (0x50-byte draw-list node, filled by 0x5DC6D0).
struct ViewHitObj {
    char pad_00[4];
    ViewHitObj* next;             // +0x04
    int id;                       // +0x08
    struct TShpRow51E* row;       // +0x0C
    char pad_10[4];
    short w14;                    // +0x14
    char pad_16[2];
    short w18;                    // +0x18
    char pad_1a[2];
    int flags;                    // +0x1C bit 1: mirrored
    unsigned char* data;          // +0x20
    char pad_24[8];
    char hidden;                  // +0x2C
    char pad_2d[3];
    short l, t, r, b;             // +0x30 screen bounds
    short pad_38;
    short prio;                   // +0x3A
};

// Hit record (20 bytes) in the +0x310 per-level pools (0x5D9B00).
struct ViewHit {
    int id;                       // +0x00
    short level;                  // +0x04
    short prio;                   // +0x06
    short s8;                     // +0x08
    short sa;                     // +0x0A
    ViewHit* next;                // +0x0C
    ViewHit* prev;                // +0x10
};

// Per-row tile span {?, lo, hi} (0x5D9680).
struct ViewSpan {
    unsigned char f0;
    unsigned char lo;
    unsigned char hi;
};
struct ViewSpanSet {
    ViewSpan* rows;               // +0x00
    PTRINT f4;
};



struct ViewObjVt {
    virtual void slot_00();
    virtual void slot_04();
    virtual void slot_08();
    virtual void slot_0c();
    virtual void slot_10();
    virtual void slot_14();
    virtual void slot_18();
    virtual void slot_1c();
    virtual void slot_20();
    virtual void slot_24();
    virtual void slot_28();
    virtual void slot_2c();
    virtual void slot_30();
    virtual void slot_34();
    virtual void slot_38();
    virtual void slot_3c();
    virtual void slot_40();
    virtual void slot_44();
    virtual void slot_48();
    virtual void slot_4c();
    virtual void slot_50();
    virtual void slot_54();
    virtual void slot_58();
    virtual void slot_5c();
    virtual void slot_60();
    virtual void slot_64();
    virtual void slot_68();
    virtual void slot_6c();
    virtual void slot_70();
    virtual void slot_74();
    virtual void slot_78();
    virtual void slot_7c();
    virtual void slot_80();
    virtual void slot_84();
    virtual void slot_88();
    virtual void slot_8c();
    virtual void slot_90();
    virtual void slot_94();
    virtual void slot_98();
    virtual void slot_9c();
    virtual void slot_a0();
    virtual void slot_a4();
    virtual void slot_a8();
    virtual void slot_ac();
    virtual void slot_b0();
    virtual void slot_b4();
    virtual void slot_b8();
    virtual void slot_bc();
    virtual void slot_c0();
    virtual void slot_c4();
    virtual void slot_c8();
    virtual void slot_cc();
    virtual void slot_d0();
    virtual void slot_d4();
    virtual void slot_d8();
    virtual void slot_dc();
    virtual void slot_e0();
    virtual void slot_e4();
    virtual void slot_e8();
    virtual void slot_ec();
    virtual void slot_f0();
    virtual void slot_f4();
    virtual void slot_f8();
    virtual char Kind_fc(ViewWorld* w);
};


class C_cluster_47DA00;
// vtable 0x62CC3C (was C_view)
class RGE_View : public TPanel {     // vtable 0x62CC3C: the panel base (0x621F6C) plus the view slots below
public:
    // the view's own slots after the panel base's 61
    virtual int IsLocal_f4(ViewObject* obj);
    virtual int Score_f8(ViewObject* obj, int a);
    virtual void slot_fc();
    virtual void slot_100();
    virtual void slot_104();
    virtual int Click_108(int x0, int y0, int x1, int y1, int a5);  // +0x108 (0x5DAE90)
    virtual void slot_10c();
    virtual void slot_110();
    virtual int Collect_114(int x, int y, int a3, int a4, int a5, int a6, int a7);
    virtual int Collect_118(int x0, int y0, int x1, int y1, int a5, int a6, int a7, int a8,
                            int a9);
    int scroll_x;                 // +0xF8
    int scroll_y;                 // +0xFC
    TDrawArea* area_100;       // +0x100 area of the running view function (0x5D5050)
    int f104;                     // +0x104
    ViewObjTable* table_108;           // +0x108
    ViewWorld* world;             // +0x10C
    ViewMap* map;                 // +0x110
    short tile_w;                 // +0x114
    short tile_h;                 // +0x116
    short half_w;                 // +0x118
    short half_h;                 // +0x11A
    short elev_h;                 // +0x11C
    char pad_11e[0x122 - 0x11e];
    short cols;                   // +0x122
    short rows;                   // +0x124
    short org_x;                  // +0x126 screen origin of the centre tile
    short org_y;                  // +0x128
    short centre_sx;              // +0x12A
    short centre_sy;              // +0x12C
    short centre_tx;              // +0x12E
    short centre_ty;              // +0x130
    short start_x;                // +0x132
    short start_y;                // +0x134
    short start_tx;               // +0x136
    short start_ty;               // +0x138
    char pad_13a[2];
    float last_x;                 // +0x13C view centre at the last re-centre
    float last_y;                 // +0x140
    unsigned char mode;          // +0x144
    unsigned char mode2;          // +0x145
    unsigned char scroll_cache_ok_146;           // +0x146 scroll-blit cache valid
    char pad_147;
    int map_left_148;                     // +0x148 map rect (0x5D40F0)
    int map_top_14c;                     // +0x14C
    int map_right_150;                     // +0x150
    int map_bottom_154;                     // +0x154
    char pad_158[4];
    void* white_pen_15c;                   // +0x15C GetStockObject(6)
    void* red_pen_160;                   // +0x160 CreatePen(0, 1, 0xFF)
    void* null_brush_164;                   // +0x164 GetStockObject(5)
    class TShape* water_168;     // +0x168 "g_wtr.slp" shape
    unsigned char drag_16c;       // +0x16C pending mouse action (1..9, 0x5DAE90)
    char pad_16d[3];
    int drag_x_170;               // +0x170 drag start
    int drag_y_174;               // +0x174
    ViewObject* preview_178;             // +0x178 (0x5D5210)
    char pad_17c[0x18c - 0x17c];
    PTRINT clip_18c;                     // +0x18C TClipSpan* (0x5D3B30)
    PTRINT clip_span_190;                     // +0x190
    PTRINT clip_span_194;                     // +0x194
    ViewSpanSet** spans;          // +0x198 [shape][+0x1B4] tile row spans
    int** blk_19c;                // +0x19C 17 x 47 block edge offsets (0x5D25C0, BLKEDGE.DAT)
    char pad_1a0[0x1b4 - 0x1a0];
    unsigned char span_set;       // +0x1B4
    char pad_1b5[0x2b4 - 0x1b5];
    int dirty1;                   // +0x2B4
    int dirty2;                   // +0x2B8
    TRect dirty1_rect;         // +0x2BC
    TRect dirty2_rect;         // +0x2CC
    char pad_2dc[0x2e4 - 0x2dc];
    int buf_x;                    // +0x2E4 ring-buffer origin in `back`
    int buf_y;                    // +0x2E8
    int scroll_blits_2ec;                     // +0x2EC scroll blits pending (0x5D42B0)
    struct ViewScroll* scrolls_2f0; // +0x2F0 queued scroll blits
    int num_scrolls_2f4;          // +0x2F4
    int max_scrolls_2f8;          // +0x2F8
    int cur_scroll_2fc;           // +0x2FC
    int scroll_ox_300;            // +0x300 clip origin when queued
    int scroll_oy_304;            // +0x304
    int drag_tx_308;              // +0x308 last editor drag tile (0x5DAFC0)
    int drag_ty_30c;              // +0x30C
    ViewHit* hit_pool[5];         // +0x310 per-level hit pools (64 each, 1..4)
    int hit_used[5];              // +0x324
    TDrawArea* back;           // +0x338 cached back buffer
    int row_bits_33c;                     // +0x33C bits the row table was built for (never stored)
    unsigned char** rows_340;     // +0x340 clip-rect row pointers (0x5D8280)
    int num_rows_344;             // +0x344
    ViewOverlay* overlay_348;            // +0x348
    ViewOverlay* overlay_34c;            // +0x34C
    int highlight_on_350;                     // +0x350 highlight on
    int highlight_id_354;                     // +0x354 highlighted object id
    char pad_358[0x360 - 0x358];
    int f360;                     // +0x360
    class TMessagePanel* message_364;   // +0x364 the game screen's message line (set by 0x4D70C0)
    struct ViewAnimNode* anims_368; // +0x368 animation overlay list
    struct ViewFlash* flash_36c;  // +0x36C flash records (0x5D3AA0)
    int num_flash_370;            // +0x370
    int max_flash_374;            // +0x374
    unsigned char* icm_378[9];    // +0x378 VIEW_ICM.DAT 9 x 0x8000 remap tables (0x5D28D0)
    struct ViewTemplate* templ_39c[17]; // +0x39C STEMPLET.DAT (+0x14/+0x18 offsets fixed up)
    void* filter_3e0[17];         // +0x3E0 FilterMaps.dat
    void* loq_424[17];            // +0x424 LoqMaps.dat
    void* light_468[18];          // +0x468 LightMaps.dat
    unsigned char* pattern_4b0[40]; // +0x4B0 PatternMasks.dat
    struct ViewBlend {            // +0x550 blendomatic.dat, 4 modes of 0xA4 bytes
        int size;                 // +0x00 bytes per tile
        int* bits;                // +0x04 size dwords
        void* tiles[31];          // +0x08
        unsigned char used[31];   // +0x84
        char pad_a3;
    } blends_550[4];
    int row_w_7e0[49];            // +0x7E0 diamond row widths 1,5,..,97,..,5,1
    int* edge_mask_8a4;           // +0x8A4 256 bit masks of the edge shapes (0x5D2DA0)
    unsigned char* edge_list_8a8; // +0x8A8 256 x 4 edge shape ids, 0xFF = none (0x5D2DA0)
    TShape* tile_8ac;       // +0x8AC scratch tile image (0x5D28D0, 0x51E9E0 over templ_39c[0])

    RGE_View* Delete_5D2210(int flags);
    void GetSize_5D6120(unsigned short* a, unsigned short* b);
    int Setup_5D2410(PTRINT a1, PTRINT a2, int a3, int a4, int a5, int a6, int a7, int a8,
                     char* name);
    void Sub_5D25C0();
    void Sub_5D28D0();
    void BuildEdges_5D2DA0();     // 0x5D2DA0
    void Free_5D2FB0();           // 0x5D2FB0
    char Blend_5D3170(TShape* dst, int df, TShape* a, int af,
                      TShape* b, int bf, int edge, int mode, int shift);
    char Elev_5D3630(ViewElevTile* t, unsigned char* remap, unsigned char* pattern,
                     unsigned char** list, int n);
    char Elev_5D37E0(ViewElevTile* t, unsigned char* remap, unsigned char* pattern,
                     unsigned char** list, int n);
    char Elev_5D3930(ViewElevTile* t, unsigned char* remap, int a3);
    void Focus_5D2590(int on);    // slot +0xD0
    void SetPos_5D3B30(int x, int y, int w, int h);   // slot +0x0C
    int Sub_5D3CF0();
    void Sub_5D3F00();
    void SetTable_5D4000(ViewObjTable* t);
    void SetWorld_5D40C0(ViewWorld* w);
    void SetRect_5D40F0(int x0, int y0, int x1, int y1);
    int GetRect_5D4190(int* x0, int* y0, int* x1, int* y1, int sort);
    int Hit_5DB170(int x, int y, int* a3, int* a4, int a5, int* a6, char* a7, int a8);  // slot +0xF0
    void Draw_5D46C0();
    void FlashTick_5D3A00();
    void Flash_5D3AA0(int id, int ms, int kind, int clear);
    void FreeBack_5D3CC0();
    void Sub_5D42B0(TRect* dst, TRect* src, int dx, int dy);
    void Sub_5D45E0(int a);
    void Sub_5D4DC0();
    void DrawView_5D5050(unsigned char fn, TDrawArea* area);
    int DrawTerrain_5D6B70(unsigned char flag, TRect r);   // C_cluster_5D3A00.cpp
    void Preview_5D5210();       // 0x5D5210 placement preview
    void Sub_5D5AB0();
    char Select_5D5C70(int a1, int x0, int y0, int x1, int y1);
    int Cursor_5D5F30(ViewObject* obj, int mode);
    void MouseUp_5DAE90();
    int EditDrag_5DAFC0(int x0, int y0, int x1, int y1, int down);
    void Hook_4A1CD0();           // panel base: release capture
    int CaptureMouse_4A1C70();    // panel base: capture
    int MouseDown_5DA620(unsigned char action, int x, int y, int a4, int a5);
    int Screen_5D6000(short tx, short ty, short* sx, short* sy, int elev);
    void Post_5D8280();
    void Dirty_5D8340(ViewOutline* s, TClipSpan* clip);
    void Outline_5D8650(struct ViewOutline* s, class TDrawArea* da);
    void FreeAnims_5DB200();
    char Visible_5DB240(int id, char any);
    void Elev_5DB280(int* h, unsigned char** out, int* n);
    void Elev_5DB400(int* h, unsigned char** out, int* n);
    void Elev_5DB580(int* h, unsigned char** out, int* n);
    void Elev_5DB680(int* h, unsigned char** out, int* n);
    void Elev_5DB780(int* h, unsigned char** out, int* n);
    void Elev_5DB920(int* h, unsigned char** out, int* n);
    void Elev_5DBAD0(int* h, unsigned char** out, int* n);
    void Elev_5DBC70(int* h, unsigned char** out, int* n);
    void Elev_5DBDF0(int* h, unsigned char** out, int* n);
    void Elev_5DBF90(int* h, unsigned char** out, int* n);
    void Elev_5DC0F0(int* h, unsigned char** out, int* n);
    void Elev_5DC270(int* h, unsigned char** out, int* n);
    void slot08_5D3FE0(int a);   // 0x5D3FE0 shared slot +0x20 body

    int Pick_5D6140(unsigned char mode, unsigned char mode2, ViewPoint* pt, PTRINT a4,
                    void** out_obj, float* out_x, float* out_y,
                    short* out_sx, short* out_sy);
    int Shape_5D8990(int c, int r, int w, int h, int mask, unsigned char edge);
    short Frame_5DA280(unsigned char terrain, unsigned char h, short c, short r);
    char Blend_5D3320(TShape* dst, int df, TShape* a, int af,
                      TShape* b, int bf, int edge, int mode, int shift);
    int DrawTerrain_5D8B30(ViewTile* tile, unsigned char terrain, int x, int y, int c, int r,
                           unsigned char vis, int a8, int a9);
    int Hit_5DA370(ViewTile* tile, short sx, short sy, short tx, short ty, int* pt);
    ViewObject* Find_5DA460(ViewTile* tile, short sx, short sy, short tx, short ty,
                            ViewPoint* pt, PTRINT a4, short* a8, short* a9,
                            ViewObject* prev, char flag);
    int Bounds_5D9990(int c, int r, int* idx, int* x0, int* y0, int* x1, int* y1);
    void DrawShape_5D9410(int x, int y, TShape* shape, int frame, unsigned char vis,
                          unsigned char flags, int fog, int lit);
    int MouseIn_5D95E0(struct ViewMousePt* pt, int dx, int dy);
    int Tile_5D9680(int x, int y, int* out_c, int* out_r);
    int Hits_5D9B00(int x, int y, int lo, int hi, int slop, int max_level, int need_id);
    int Collect_5D9F20(int x0, int y0, int x1, int y1, int lo, int hi, int player,
                       unsigned char min_level, int a9);   // slot +0x118
    int Find_5DA140(ViewOverlay* l, int x, int y, int lo, int hi, int* out);
    char Pick_5E1A50(unsigned char mode, unsigned char level, int x, int y, ViewPick* out,
                     ViewObject* sel, int any);
    char Pick_5D5BD0(unsigned char mode, unsigned char level, int x, int y, ViewPick* out,
                     ViewObject* sel);
    // 0x5EA3A0..0x5EA510 (formerly filed here) are world methods: engine-late/C_vt62D238.cpp.
};
