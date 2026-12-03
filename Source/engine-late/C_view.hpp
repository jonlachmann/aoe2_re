// C_view — vtable class 0x62CC3C (skeleton: Source/skeleton/engine-late/
// C_view_62CC3C.h holds all slots and lifted methods).
#pragma once

#include "Function.hpp"

// One map tile (28 bytes; row pointer table at map+0x8E8C).
struct ViewTile {
    short sx;                     // +0x00 screen x
    short sy;                     // +0x02 screen y
    unsigned char terrain;        // +0x04 tile-size index
    unsigned char f5;             // +0x05 terrain type
    unsigned char elevation;      // +0x06
    unsigned char f7;             // +0x07
    char pad_08;
    unsigned char f9;             // +0x09
    char pad_0a[28 - 10];
};

struct ViewTileSize {
    short w;                      // +0
    short h;                      // +2
    short dy;                     // +4
};

struct ViewTerrain {              // 0x1A0 bytes
    char pad_00[0xd8 - 0x8c];
    unsigned char fd8;            // +0x4C (map+0xD8)
    unsigned char fd9;            // +0x4D (map+0xD9)
    char pad_4e[0x14c - 0xda];
    short f14c;                   // +0xC0 (map+0x14C) replacement terrain or -1
    char pad_c2[0x1a0 - 0xc2];
};

struct ViewMap {
    char pad_00[8];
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
    short f8eae;                  // +0x8EAE tile width
    short f8eb0;                  // +0x8EB0 tile height
    short f8eb2;                  // +0x8EB2 half tile height
    short f8eb4;                  // +0x8EB4 half tile width
    short f8eb6;                  // +0x8EB6 elevation height
    char pad_8eb8[0x8ecd - 0x8eb8];
    char f8ecd;                   // +0x8ECD
    char f8ece;                   // +0x8ECE

    void Sub_481410(short dx, short dy, ViewTile* tile, float* fx, float* fy);
    void M_47C740(int x0, int y0, int x1, int y1, int flags);
    void M_47C850();
    void M_482D90(class C_view* view);
};

struct ViewVisMap {
    char Get_5DDB50(int x, int y);
};

struct ViewRectSrc {
    void Get_4AF0B0(int* a, int* b);
};

struct ViewWorld {
    char pad_00[0x88];
    ViewVisMap* vis;              // +0x88
    char pad_8c[0xac - 0x8c];
    ViewRectSrc rect_ac;          // +0xAC
    char pad_ad[0x168 - 0xad];
    float view_x;                 // +0x168 view centre (tiles)
    float view_y;                 // +0x16C
};

struct ViewPlayerInfo {          // the object's master (unit type)
    char pad_00[4];
    unsigned char f4;             // +0x04 type (0x50 building)
    char pad_05[0x16 - 0x05];
    short f16;                    // +0x16 class
    char pad_18[0x95 - 0x18];
    unsigned char f95;
};

struct ViewObjRef {
    int f0;
    int f4;                       // +0x04 id
};

struct ViewObject {
    char pad_00[8];
    ViewPlayerInfo* f8;           // +0x08
    char pad_0c[0x38 - 0x0c];
    float f38;                    // +0x38
    float f3c;                    // +0x3C
    char pad_40[0x48 - 0x40];
    unsigned char f48;            // +0x48
    char pad_49[0x1c4 - 0x49];
    ViewObjRef* f1c4;             // +0x1C4
};

struct ViewObjTable {
    char pad_00[0x34];
    ViewMap* map;                 // +0x34
    char pad_38[0xac - 0x38];
    ViewObject** objs;            // +0xAC
};

// Pick result (20 bytes) written by 0x5E1A50.
struct ViewPick {
    float x;                      // +0x00
    float y;                      // +0x04
    short sx;                     // +0x08
    short sy;                     // +0x0A
    ViewObject* obj;              // +0x0C
    int f10;                      // +0x10
};

struct ViewCursor {
    char pad_00[0xcc];
    int fcc;                      // +0xCC
    int fd0;                      // +0xD0
};

struct ViewPoint {
    short x;
    short pad_2;
    short y;
};

struct ViewRect {
    int left, top, right, bottom;
};

struct ViewDrawSys {
    char pad_00[0x3c];
    unsigned char f3c;            // +0x3C
    unsigned char windowed_3d;    // +0x3D (0x5D95E0: 1 = map to client coords)
};

// TDrawArea subset used by view::draw.
struct ViewDrawArea {
    ViewDrawSys* sys;             // +0x00
    void* hwnd_04;                // +0x04
    char pad_08[0x18 - 0x08];
    int width;                    // +0x18
    int height;                   // +0x1C
    char pad_20[0x28 - 0x20];
    ViewRect rect_28;             // +0x28
    char pad_38[0xbc - 0x38];
    unsigned char** rows;         // +0xBC
    char pad_c0[0xe8 - 0xc0];
    int fe8;                      // +0xE8

    int Lock_45FD90(const char* who, int flags);
    void Unlock_45FE10(const char* who);
    void Fill_460180(ViewRect* rect, int color);
    void Fill_460360(ViewRect* rect, int color);
    void SetOrigin_460570(int x, int y);
    void Scroll_460D40(ViewRect* dst, ViewRect* src, int dx, int dy, int cx, int cy);
};

struct ViewList {
    void Sub_523060();
};

struct ViewHitObj;
struct ViewOverlay {              // the 0x7407B0 draw list
    char pad_00[0x5c];
    ViewHitObj** layers;          // +0x5C per-layer queued shapes (0x5D9B00)
    char pad_60[0x7c - 0x60];     // sizeof == 0x7C (operator new in 0x5D3CF0)

    ViewOverlay(int a1, int a2, int a3, int a4, int a5, int a6);  // 0x5DC3F0
    ~ViewOverlay();                                               // 0x5DC4C0
    void SetClip_5DC6A0(int x0, int y0, int x1, int y1);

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
    int f4;
};

struct ViewMousePtr {
    void Sub_48B5B0();
    void M_48A840(int a);
    void M_48A850(int a);
    void M_48A890(int x0, int y0, int x1, int y1);
};

// Virtual slots of the view (vtable 0x62CC3C) reached through a cast.
struct ViewVt {
    virtual void slot_00(); virtual void slot_04(); virtual void slot_08(); virtual void slot_0c();
    virtual void slot_10(); virtual void slot_14(); virtual void slot_18(); virtual void slot_1c();
    virtual void SetRedraw_20(int a); virtual void slot_24();
    virtual void BeginDraw_28(int a);
    virtual void EndDraw_2c();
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
    virtual int Contains_cc(int x, int y);
    virtual void slot_d0();
    virtual void slot_d4();
    virtual void slot_d8();
    virtual void slot_dc();
    virtual void slot_e0();
    virtual void slot_e4();
    virtual void slot_e8();
    virtual void slot_ec();
    virtual void slot_f0();
    virtual int IsLocal_f4(ViewObject* obj);
    virtual int Score_f8(ViewObject* obj, int a);
    virtual void slot_fc();
    virtual void slot_100();
    virtual void slot_104();
    virtual void slot_108();
    virtual void slot_10c();
    virtual void slot_110();
    virtual int Collect_114(int x, int y, int a3, int a4, int a5, int a6, int a7);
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


class C_view {
public:
    char pad_00[0x14];
    int pnl_wid;                  // +0x14
    int pnl_hgt;                  // +0x18
    char pad_1c[4];
    ViewDrawArea* render_area;    // +0x20
    ViewRect render_rect;         // +0x24
    char pad_34[0x70 - 0x34];
    int f70;                      // +0x70 visible
    char pad_74[4];
    int f78;                      // +0x78
    char pad_7c[0x80 - 0x7c];
    int next_id;                  // +0x80 next free id >= 0 (0x5EA470)
    int next_neg_id;              // +0x84 next negative id, counts down (0x5EA4D0)
    int fixed_id;                 // +0x88 id handed out while +0x8C is set
    unsigned char f8c;            // +0x8C (cleared by 0x5EA510 on replace)
    char pad_8d[3];
    int clip_left;                // +0x90
    int clip_top;                 // +0x94
    int clip_right;               // +0x98
    int clip_bottom;              // +0x9C
    char pad_a0[0xac - 0xa0];
    struct ViewSlotObj** objs;    // +0xAC objects by id >= 0 (mirrored to g_772274)
    int num_objs;                 // +0xB0
    int max_objs;                 // +0xB4
    struct ViewSlotObj** negs;    // +0xB8 objects by -id
    int num_negs;                 // +0xBC
    int max_negs;                 // +0xC0
    char pad_c4[0xf3 - 0xc4];
    unsigned char bg_color;       // +0xF3
    char pad_f4[4];
    int scroll_x;                 // +0xF8
    int scroll_y;                 // +0xFC
    ViewCursor* cursor;           // +0x100
    int f104;                     // +0x104
    ViewObjTable* f108;           // +0x108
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
    unsigned char f146;           // +0x146 scroll-blit cache valid
    char pad_147;
    int f148;                     // +0x148 map rect (0x5D40F0)
    int f14c;                     // +0x14C
    int f150;                     // +0x150
    int f154;                     // +0x154
    char pad_158[4];
    void* f15c;                   // +0x15C GetStockObject(6)
    void* f160;                   // +0x160 CreatePen(0, 1, 0xFF)
    void* f164;                   // +0x164 GetStockObject(5)
    class T51E7F0Entry* f168;     // +0x168 "g_wtr.slp" shape
    char pad_16c[0x18c - 0x16c];
    int f18c;                     // +0x18C TClipSpan* (0x5D3B30)
    int f190;                     // +0x190
    int f194;                     // +0x194
    ViewSpanSet** spans;          // +0x198 [shape][+0x1B4] tile row spans
    char pad_19c[0x1b4 - 0x19c];
    unsigned char span_set;       // +0x1B4
    char pad_1b5[0x2b4 - 0x1b5];
    int dirty1;                   // +0x2B4
    int dirty2;                   // +0x2B8
    ViewRect dirty1_rect;         // +0x2BC
    ViewRect dirty2_rect;         // +0x2CC
    char pad_2dc[0x2e4 - 0x2dc];
    int buf_x;                    // +0x2E4 ring-buffer origin in `back`
    int buf_y;                    // +0x2E8
    int f2ec;                     // +0x2EC
    char pad_2f0[0x310 - 0x2f0];
    ViewHit* hit_pool[5];         // +0x310 per-level hit pools (64 each, 1..4)
    int hit_used[5];              // +0x324
    ViewDrawArea* back;           // +0x338 cached back buffer
    char pad_33c[0x348 - 0x33c];
    ViewOverlay* f348;            // +0x348
    ViewOverlay* f34c;            // +0x34C
    char pad_350[4];
    int f354;                     // +0x354
    char pad_358[0x360 - 0x358];
    int f360;                     // +0x360
    char pad_364[0x8a4 - 0x364];
    int* edge_mask_8a4;           // +0x8A4 256 bit masks of the edge shapes (0x5D2DA0)
    unsigned char* edge_list_8a8; // +0x8A8 256 x 4 edge shape ids, 0xFF = none (0x5D2DA0)

    int Setup_5D2410(int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8,
                     char* name);
    void Sub_5D25C0();
    void Sub_5D28D0();
    void BuildEdges_5D2DA0();     // 0x5D2DA0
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
    void Sub_5D42B0(ViewRect* dst, ViewRect* src, int dx, int dy);
    void Sub_5D45E0(int a);
    void Sub_5D4DC0();
    void Sub_5D5050(int a, ViewDrawArea* area);
    void Sub_5D5AB0();
    void slot08_5D3FE0(int a);   // 0x5D3FE0 shared slot +0x20 body

    int Rect_5D4190(int* x0, int* y0, int* x1, int* y1, int a5);
    int Pick_5D6140(unsigned char mode, unsigned char mode2, ViewPoint* pt, int a4,
                    void** out_obj, float* out_x, float* out_y,
                    short* out_sx, short* out_sy);
    int Shape_5D8990(int c, int r, int w, int h, int mask, unsigned char edge);
    int Hit_5DA370(ViewTile* tile, short sx, short sy, short tx, short ty, ViewPoint* pt);
    ViewObject* Find_5DA460(ViewTile* tile, short sx, short sy, short tx, short ty,
                            ViewPoint* pt, int a4, short* a8, short* a9,
                            ViewObject* prev, char flag);
    int Bounds_5D9990(int c, int r, int* idx, int* x0, int* y0, int* x1, int* y1);
    int MouseIn_5D95E0(struct ViewMousePt* pt, int dx, int dy);
    int Tile_5D9680(int x, int y, int* out_c, int* out_r);
    int Hits_5D9B00(int x, int y, int lo, int hi, int slop, int max_level, int need_id);
    int Find_5DA140(ViewOverlay* l, int x, int y, int lo, int hi, int* out);
    char Pick_5E1A50(unsigned char mode, unsigned char level, int x, int y, ViewPick* out,
                     ViewObject* sel, int any);
    char Pick_5D5BD0(unsigned char mode, unsigned char level, int x, int y, ViewPick* out,
                     ViewObject* sel);
    int Get194_5EA3A0();          // 0x5EA3A0 lazily cached g_6645c4 Get9BE
    int M_5EA410(int unused);
    struct ViewSlotObj* Get_5EA420(int id);
    int NextId_5EA470();
    int NextNegId_5EA4D0();
    int Add_5EA510(struct ViewSlotObj* o);
};
