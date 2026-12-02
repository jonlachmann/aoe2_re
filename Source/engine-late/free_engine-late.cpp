// free_engine-late — engine-late region free functions migrated from
// Source/simple. Partial struct declarations travel with their bodies.
#include "Function.hpp"


// 0x5C1A00 — cluster C_cluster_4CED80: 20-byte record array at 0x1BAC,
// indexed by a2 + 12 * count (count at 0x4CD4).
class S5C1A00 {
public:
    char pad_00[1771 * 4];
    int records[0x3128 / 4];      // 0x1BAC .. 0x4CD4
    int count;                    // 0x4CD4

    int Get_5C1A00(int a2);
};

// 0x5D0C60 — clear a member when its tag is 7.
int __stdcall sub_5D0C60(int a1);

MATCH_FUNC(0x5D0C60)
int __stdcall sub_5D0C60(int a1)
{
    int result = *(int*)(a1 + 40);
    if (result) {
        if (*(unsigned char*)(result + 72) == 7) {
            *(unsigned char*)(a1 + 46) = 2;
            *(int*)(a1 + 40) = 0;
        }
    }
    return result;
}

class S5D17B0Node {
public:
    char pad_00[0x30];
    S5D17B0Node* field_30;
};

class S5D17B0 {
public:
    char pad_00[4];
    S5D17B0Node* field_4;
    S5D17B0Node* Index_5D17B0(int index);
};

MATCH_FUNC(0x5D17B0)
S5D17B0Node* S5D17B0::Index_5D17B0(int index)
{
    int i = 0;
    S5D17B0Node* p = field_4;
    while (p != 0) {
        if (i == index)
            return p;
        p = p->field_30;
        ++i;
    }
    return 0;
}

class S5D17D0 {
public:
    char pad_00[0x10];
    unsigned char field_10;
    bool Check_5D17D0();
};
MATCH_FUNC(0x5D17D0)
bool S5D17D0::Check_5D17D0()
{
    if (this->field_10 == 2)
        return true;
    return false;
}

// 0x5D1F00 — last matching node value in a link chain.
class S5D1F00 {
public:
    char pad_00[5*4];
    int* head;                    // self[5]

    int Find_5D1F00(char a2);
};

MATCH_FUNC(0x5D1F00)
int S5D1F00::Find_5D1F00(char a2)
{
    int* v2 = this->head;
    int result;
    for (result = 0; v2; v2 = *(int**)((char*)v2 + 36)) {
        if (*(unsigned char*)((char*)v2 + 2) == (unsigned char)a2)
            result = *(int*)((char*)v2 + 24);
    }
    return result;
}

class S5BC4D0 {
public:
    char pad_00[0x11c0];
    void Set_5BC4D0(int a, int b, int c, int d);
};

class S5D6120 {
public:
    char pad_00[0x122];
    void Get_5D6120(unsigned short* a, unsigned short* b);
};
MATCH_FUNC(0x5D6120)
void S5D6120::Get_5D6120(unsigned short* a, unsigned short* b)
{
    *a = *(unsigned short*)((char*)this + 0x122);
    *b = *(unsigned short*)((char*)this + 0x124);
}

// 0x5D6B70 — view::view_function_terrain (C_cluster_5D3A00 view class; vtable
// slots +0x10c/+0x110/+0x130 on this). Draws the visible terrain diamond row by
// row (fog/explored shapes 0x5D8990, tile blit 0x5D8B30, per-tile objects
// 0x482BB0/0x524810), the animation overlay list (+0x368), the selection/
// overlay rects (g_66db74), mouse picking, then diffs this frame's draw list
// (+0x34c) against the last one (+0x348) for dirty spans and swaps them.
// Struct names are local (V5D_*); layouts are only the fields this body uses.

#define V5D_VT_PAD10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); \
    virtual void p##3(); virtual void p##4(); virtual void p##5(); virtual void p##6(); \
    virtual void p##7(); virtual void p##8(); virtual void p##9();

#ifndef MATCHED_NATIVE
extern "C" __declspec(dllimport) unsigned long __stdcall timeGetTime(void);
#endif

extern "C" void __cdecl sub_6199C0(int a1);
extern "C" void __cdecl sub_619820(int a1, int a2, int a3, int a4, int a5, int a6, int a7);
extern "C" void __cdecl sub_619860(int a1);
extern "C" void __cdecl sub_619BC0(int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8);
extern "C" void __cdecl sub_619940(int a1, int a2);
extern "C" void __cdecl sub_619980(int a1, int a2);
extern "C" void __cdecl sub_619780(int a1, int a2, int a3, int a4);
extern "C" void __cdecl sub_61B1A0(int a1, int a2, int a3);
extern "C" void __cdecl sub_61B1E0(int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8);

struct V5D_Rect { int left, top, right, bottom; };

// Span/clip object (T522E90).
class V5D_Clip {
public:
    char pad_00[0x3c];
    int f3c;                      // +0x3c
    int f40;                      // +0x40
    char pad_44[0x14];
    int f58;                      // +0x58
    int f5c;                      // +0x5c
    int f60;                      // +0x60
    int f64;                      // +0x64
    void SetRect_522FF0(int l, int t, int r, int b);
    void ClipSpan_5230F0(int l, int r, int y);
    void Line_5235A0(int x0, int y0, int x1, int y1);
    void Span_5234B0(int a1, int a2, int a3, int a4, int a5);
    void Line_523700(int a1, int x, int y);
    void Over_523750(int a1, int x, int y);
    void Merge_5239A0(V5D_Clip* a, V5D_Clip* b);
};

class V5D_DrawArea {
public:
    char pad_00[0xcc];
    V5D_Clip* fcc;                // +0xcc
    V5D_Clip* fd0;                // +0xd0
    void Unlock_45FE10(const char* name);
};

class V5D_Surface {
public:
    char pad_00[0x18];
    int f18;                      // +0x18
    int f1c;                      // +0x1c
    char pad_20[8];
    V5D_Rect f28;                 // +0x28
    char pad_38[0x88];
    int fc0;                      // +0xc0
    void Blit_460BF0(V5D_DrawArea* da, int x, int y, V5D_Rect* r, int a5);
};

struct V5D_Pair { int a, b; };

struct V5D_Tile {
    short sx;                     // +0x00
    short sy;                     // +0x02
    unsigned char height;         // +0x04
    unsigned char terrain;        // +0x05
    unsigned char b6;             // +0x06
    unsigned char last_vis;       // +0x07
    unsigned char b8;             // +0x08
    unsigned char b9;             // +0x09
    unsigned char ba;             // +0x0a
    unsigned char bb;             // +0x0b
    char pad_0c[2];
    unsigned char be;             // +0x0e
    char pad_0f;
    struct V5D_Pic* pic;          // +0x10 cached blended tile image
    char pad_14[4];
    int objs;                     // +0x18
};

struct V5D_Elev { short a, b, c; };

struct V5D_Frame { int off; char pad_04[0x1c]; };
struct V5D_Pic {
    char pad_00[0xc];
    char* data;                   // +0x0c
    V5D_Frame* frames;            // +0x10
};

struct V5D_Terrain {
    char pad_00[0x20];
    struct V5D_Pic* pic;          // +0x20 (map +0xac)
    char pad_24[4];
    int prio;                     // +0x28 (map +0xb4) blend priority
    int btype;                    // +0x2c (map +0xb8) blend type
    char pad_30[0x4d - 0x30];
    unsigned char used;           // +0x4d (map +0xd9)
    char pad_4e[0xc0 - 0x4e];
    short f14c;                   // +0xc0 (map +0x14c)
    char pad_c2[0x1a0 - 0xc2];
};

class V5D_Map {
public:
    char pad_00[8];
    int width;                    // +0x08
    int height;                   // +0x0c
    char pad_10[6];
    V5D_Elev elev[16];            // +0x16
    char pad_76[0x8c - 0x76];
    V5D_Terrain terrain[87];      // +0x8c
    char pad_8dec[0x8e8c - 0x8dec];
    V5D_Tile** rows;              // +0x8e8c
    char pad_8e90[0x8ea8 - 0x8e90];
    short num_terrains;           // +0x8ea8
    char pad_8eaa[0x8ecd - 0x8eaa];
    unsigned char b8ecd;          // +0x8ecd
    unsigned char fog;            // +0x8ece
    char pad_8ecf[0x9038 - 0x8ecf];
    int f9038;                    // +0x9038
    void Update_483080(V5D_Tile* t);
    void DrawTile_482BB0(V5D_Tile* t, V5D_Surface* s, int x, short y, void* list, unsigned char vis);
};

class V5D_Player {
public:
    V5D_VT_PAD10(a) V5D_VT_PAD10(b) V5D_VT_PAD10(c) V5D_VT_PAD10(d)
    virtual void e0(); virtual void e1(); virtual void e2(); virtual void e3();
    virtual void Pick_B0(int a1, int a2, int a3, int a4, int a5, int* a6, int* a7);  // +0xb0
    char pad_04[0x84];
    int f88;                      // +0x88
    char pad_8c[0x120 - 0x8c];
    int f120;                     // +0x120
    int f124;                     // +0x124
    char pad_128[0x24c - 0x128];
    int f24c;                     // +0x24c
};

struct V5D_Node {                 // draw-list node
    V5D_Node* next;               // +0x00
    V5D_Node* link;               // +0x04
    int f08;
    struct V5D_Shape* fc;         // +0x0c
    int f10;                      // +0x10
    int f14;                      // +0x14
    int f18;                      // +0x18
    unsigned int f1c;             // +0x1c
    int f20;                      // +0x20
    char pad_24[4];
    int f28;                      // +0x28
    unsigned char b2c;            // +0x2c
    char pad_2d[0x13];
    class V5D_Anim* f40;          // +0x40
    int f44;                      // +0x44
    int f48;                      // +0x48
};

struct V5D_Shape {
    int f0, f4;
    char pad_08[8];
    int f10, f14;
    char pad_18[4];
    int f1c;
};

class V5D_Anim {
public:
    int Frame_51F360(int a);
};

class V5D_List {
public:
    char pad_00[0x58];
    V5D_Node** f58;               // +0x58
    V5D_Node** f5c;               // +0x5c
    V5D_Node** f60;               // +0x60
    char pad_64[4];
    int f68;                      // +0x68
    V5D_Node** f6c;               // +0x6c
    char pad_70[4];
    int f74;                      // +0x74
    void Clear_5DCBB0();
    void Prep_5DC550(int a, int b);
    V5D_Node* Add_5DC8F0(int a1, int a2, int a3, int a4, int a5, int a6, int a7,
                         int a8, int a9, int a10, int a11, int a12, int a13);
};

class V5D_Gfx {
public:
    void Draw_51EFF0(V5D_DrawArea* da, int x, int y, int frame, int a5);
};

struct V5D_AnimNode {
    V5D_AnimNode* next;           // +0x00
    V5D_Gfx* gfx;                 // +0x04
    int frame;                    // +0x08
    int x;                        // +0x0c
    int y;                        // +0x10
    int f14;                      // +0x14
    int mode;                     // +0x18
    unsigned int last;            // +0x1c
    unsigned int rate;            // +0x20
    int f24;                      // +0x24
};

class V5D_Objs { public: void Draw_524810(int list, int x, int y, V5D_Surface* s, unsigned char vis); };
class V5D_Game {
public:
    char pad_00[0x70];
    V5D_Objs* f70;                // +0x70
    char pad_74[8];
    struct { char pad[0x28]; struct { char pad[8]; int f8; }* f28; }* f7c;  // +0x7c
};

class V5D_Obj {
public:
    V5D_VT_PAD10(a) V5D_VT_PAD10(b) V5D_VT_PAD10(c) V5D_VT_PAD10(d) V5D_VT_PAD10(e)
    virtual void GetRect_C8(V5D_Rect* r);  // +0xc8
    char pad_04[0x34];
    int f38;                      // +0x38
    char pad_3c[0x30];
    int f6c;                      // +0x6c
    char pad_70[0x74];
    int fe4;                      // +0xe4
};
struct V5D_ObjNode { V5D_Obj* obj; int f4; V5D_ObjNode* next; };

class V5D_Timer {
public:
    void Tick_48B5B0();
    int Enabled_48A860();
    void Set_48B420(int a);
};
class V5D_App {
public:
    char pad_00[0x1d8];
    int f1d8;                     // +0x1d8
    int f1dc;                     // +0x1dc
    void Stat_41C800(int idx, unsigned v);
};

struct V5D_Pick { char pad[0xc]; struct { int f0; int f4; }* fc; int f10; };
struct V5D_Hit { int f0; int f4; };

extern V5D_Timer* g_66db7c;
extern V5D_App* g_6645c4;
extern int* g_77227c[];
extern int g_77220c;
extern int g_772210;
extern V5D_List* g_7407b0;
extern int g_77222c;
extern int g_7407ac;
extern int g_74079c;
extern int g_7407a8;
extern int g_7407a4;
extern int g_77221c;
extern int g_772220;
extern int g_772248;
extern int g_65e578;
extern unsigned long g_77223c;
extern int g_772240;
extern int g_772244;
extern unsigned char g_65e3c7;
extern int g_65e3c8;
struct V5D_Overlay {
    char pad_00[0x28];
    V5D_Rect* rects[8];           // +0x28
    int* colors[8];               // +0x48
    int counts[8];                // +0x68
};
extern V5D_Overlay* g_66db74;

class V5D_View {
public:
    V5D_VT_PAD10(a) V5D_VT_PAD10(b) V5D_VT_PAD10(c) V5D_VT_PAD10(d) V5D_VT_PAD10(e) V5D_VT_PAD10(f)
    virtual void g0(); virtual void g1(); virtual void g2(); virtual void g3();
    virtual void g4(); virtual void g5(); virtual void g6();
    virtual void Hook_10C();      // +0x10c
    virtual void Hook_110();      // +0x110
    virtual void h1(); virtual void h2(); virtual void h3(); virtual void h4();
    virtual void h5(); virtual void h6(); virtual void h7();
    virtual V5D_Hit* Hit_130(int x, int y, int* a3, int a4, int a5, int a6, int a7, int a8);  // +0x130

    char pad_04[0x1c];
    V5D_DrawArea* f20;            // +0x20
    char pad_24[0x34];
    V5D_ObjNode* f58;             // +0x58
    char pad_5c[0x1c];
    int f78;                      // +0x78
    char pad_7c[0x14];
    int left;                     // +0x90
    int top;                      // +0x94
    int right;                    // +0x98
    int bottom;                   // +0x9c
    char pad_a0[0x28];
    int fc8;                      // +0xc8
    int fcc;                      // +0xcc
    char pad_d0[0x28];
    int origin_x;                 // +0xf8
    int origin_y;                 // +0xfc
    char pad_100[4];
    int f104;                     // +0x104
    V5D_Game* f108;               // +0x108
    V5D_Player* f10c;             // +0x10c
    V5D_Map* map;                 // +0x110
    short tile_w;                 // +0x114
    char pad_116[4];
    short tile_hh;                // +0x11a
    char pad_11c[6];
    short f122;                   // +0x122
    short f124;                   // +0x124
    char pad_126[0x10];
    short f136;                   // +0x136
    short f138;                   // +0x138
    char pad_13a[0xa];
    unsigned char b144;           // +0x144
    char pad_145;
    unsigned char b146;           // +0x146
    char pad_147[0x25];
    unsigned char b16c;           // +0x16c
    char pad_16d[3];
    int f170;                     // +0x170
    int f174;                     // +0x174
    char pad_178[0x14];
    V5D_Clip* f18c;               // +0x18c
    V5D_Clip* f190;               // +0x190
    V5D_Clip* f194;               // +0x194
    V5D_Pair** f198;              // +0x198
    int** f19c;                   // +0x19c
    char pad_1a0[0x114];
    int f2b4;                     // +0x2b4
    int f2b8;                     // +0x2b8
    int f2bc;                     // +0x2bc
    int f2c0;                     // +0x2c0
    int f2c4;                     // +0x2c4
    int f2c8;                     // +0x2c8
    int f2cc;                     // +0x2cc
    int f2d0;                     // +0x2d0
    int f2d4;                     // +0x2d4
    int f2d8;                     // +0x2d8
    char pad_2dc[0x10];
    int f2ec;                     // +0x2ec
    char pad_2f0[0x48];
    V5D_Surface* f338;            // +0x338
    char pad_33c[4];
    int f340;                     // +0x340
    char pad_344[4];
    V5D_List* f348;               // +0x348
    V5D_List* f34c;               // +0x34c
    int f350;                     // +0x350
    int f354;                     // +0x354
    char pad_358[8];
    int f360;                     // +0x360
    char pad_364[4];
    V5D_AnimNode* f368;           // +0x368
    char pad_36c[4];
    int f370;                     // +0x370
    char pad_374[0x4b0 - 0x374];
    int f4b0[4];                  // +0x4b0 elevation shape tables by kind
    char pad_4c0[0x5d4 - 0x4c0];
    unsigned char b5d4[4][164];   // +0x5d4 blend-type x blend-mask flags
    char pad_864[0x8a8 - 0x864];
    unsigned char (*f8a8)[4];     // +0x8a8 neighbour bits -> blend masks (0xff end)
    struct V5D_Pic* f8ac;         // +0x8ac scratch tile image

    void Tick_5D3A00();
    void Flush_5D45E0(int all);
    int Shape_5D8990(int c, int r, int w, int h, int mask, int kind);
    int DrawTerrain_5D8B30(V5D_Tile* t, unsigned char terrain, int x, int y, int c, int r,
                           unsigned char vis, int a8, int a9);
    void Redraw_5DB200();
    int Mouse_5D95E0(int* pt, int dx, int dy);
    int Tile_5D9680(int x, int y, int* a3, int* a4);
    char Pick_5E1A50(int a1, int a2, int x, int y, V5D_Pick* out, int a6, int a7);
    int Find_5DA140(V5D_List* l, int x, int y, int a4, int a5, int* out);
    void Draw_5D8340(V5D_Node* n, V5D_Clip* clip);
    void Post_5D8280();
    void Draw_5D8650(V5D_Node* n, V5D_DrawArea* da);
    void Blend_5D3170(V5D_Pic* dst, int a2, V5D_Pic* pa, int fa, V5D_Pic* pb, int fb, int bits, int bl, int ph);
    void Blend_5D3320(V5D_Pic* dst, int a2, V5D_Pic* pa, int fa, V5D_Pic* pb, int fb, int bits, int bl, int ph);
    void Elev_5D3630(V5D_Tile* t, char* data, int a3, int* list, int n);
    void Elev_5D37E0(V5D_Tile* t, char* data, int a3, int* list, int n);
    void Elev_5D3930(V5D_Tile* t, char* data, int a3);
    void Draw_5D9410(int x, int y, V5D_Pic* pic, int frame, unsigned char vis, unsigned char flags, int a7, int a8);
    short Frame_5DA280(unsigned char terrain, unsigned char h, int c, int r);
    void Elev_5DB280(int* h, int* out, int* n);
    void Elev_5DB400(int* h, int* out, int* n);
    void Elev_5DB580(int* h, int* out, int* n);
    void Elev_5DB680(int* h, int* out, int* n);
    void Elev_5DB780(int* h, int* out, int* n);
    void Elev_5DB920(int* h, int* out, int* n);
    void Elev_5DBAD0(int* h, int* out, int* n);
    void Elev_5DBC70(int* h, int* out, int* n);
    void Elev_5DBDF0(int* h, int* out, int* n);
    void Elev_5DBF90(int* h, int* out, int* n);
    void Elev_5DC0F0(int* h, int* out, int* n);
    void Elev_5DC270(int* h, int* out, int* n);

    int DrawTerrain_5D6B70(unsigned char flag, int dx, int dy, int a4, int a5);
};

MATCH_FUNC(0x5D6B70)
int V5D_View::DrawTerrain_5D6B70(unsigned char flag, int dx, int dy, int a4, int a5)
{
#ifndef MATCHED_NATIVE
    int pt[2];
    int tx, ty;
    V5D_Rect rc;
    V5D_Pick out;
    if (this->f370 > 0)
        Tick_5D3A00();

    int col_start = this->f136;
    int rows = this->f124 * 2 + 12;
    int row_start = this->f138;
    int cols = this->f122 + 5;
    int w = this->map->width;
    int h = this->map->height;
    this->b144 = flag;
    int t;
    for (t = 0; t < this->map->num_terrains; t++)
        this->map->terrain[t].used = 0;
    int i;

    int emask = this->f10c->f120;
    int vmask = this->f10c->f124;
    g_77220c = emask;
    g_772210 = vmask;
    g_7407b0 = this->f34c;
    this->f34c->Clear_5DCBB0();

    int last_clip = -1;
    cols += 8;
    row_start -= 8;
    rows += 12;
    int all_explored;
    if (this->f10c->f88 && !this->map->b8ecd)
        all_explored = 0;
    else
        all_explored = 1;

    for (i = 0; i < rows; i++) {
        int c = col_start;
        int r = row_start;
        if ((i & 3) == 3 && g_66db7c)
            g_66db7c->Tick_48B5B0();
        if ((i & 1) == 1 && this->f2ec)
            Flush_5D45E0(0);
        int j;
        for (j = 0; j < cols; c++, r++, j++) {
            if (r < 0 || c < 0)
                continue;
            if (r >= h || c >= w) {
                j = cols;
                continue;
            }
            V5D_Tile* tile = &this->map->rows[r][c];
            int x = tile->sx - this->origin_x;
            int y = tile->sy - this->origin_y;
            int x2 = this->tile_w + x;
            int y2 = this->map->elev[tile->height].c + y;
            int vbits = g_77227c[r][c];
            unsigned char vis;
            if (vbits & vmask)
                vis = 15;
            else if (!(vbits & emask) && !all_explored) {
                vis = 0;
                tile->last_vis = 0;
                goto objects;
            } else
                vis = this->map->fog ? 0x80 : 15;

            if (x > this->right || y > this->bottom || x2 <= this->left || y2 <= this->top)
                goto objects;
            {
                unsigned char terrain = tile->terrain;
                if (this->f104 && terrain < this->map->num_terrains)
                    this->map->terrain[terrain].used++;
                int shape_a = -1;
                int shape_b = -1;
                int clip = 0;
                int clip2 = 0;
                if (this->b146 && tile->last_vis == vis) {
                    if (vis == 15) {
                        if (!this->map->fog)
                            shape_a = 0;
                        else
                            shape_a = Shape_5D8990(c, r, w, h, vmask, 0);
                        if (tile->b8 != shape_a)
                            goto draw;
                    }
                    if (vis == 15 || vis == 0x80) {
                        if (all_explored)
                            shape_b = 0;
                        else
                            shape_b = Shape_5D8990(c, r, w, h, emask, 1);
                        if (tile->be != shape_b)
                            goto draw;
                    }
                    if (!this->f2b4)
                        goto objects;
                    if (this->f2b8)
                        clip2 = x <= this->f2d4 && x2 >= this->f2cc && y <= this->f2d8 && y2 >= this->f2d0;
                    if (x <= this->f2c4 && x2 >= this->f2bc && y <= this->f2c8 && y2 >= this->f2c0)
                        clip = 1;
                    else {
                        if (!clip2)
                            goto objects;
                        clip2 = 0;
                        clip = 2;
                    }
                }
            draw:
                {
                    V5D_Pair* tblA = this->f198[tile->height];
                    int* tblB = this->f19c[tile->height];
                    if (!this->map->fog)
                        shape_a = 0;
                    if (all_explored)
                        shape_b = 0;
                    if (shape_a == -1) {
                        if (vis == 15)
                            shape_a = Shape_5D8990(c, r, w, h, vmask, 0);
                        else
                            shape_a = 0;
                    }
                    if (shape_b == -1)
                        shape_b = vis ? Shape_5D8990(c, r, w, h, emask, 1) : 0;
                    int a = tblA[shape_a].a;
                    int b = tblA[shape_a].b;
                    int ov = tblB[shape_b];
                    int drawA, drawB;
                    if (vis == 0x80) {
                        drawB = 1;
                        drawA = 0;
                        b = tblA->a;
                    } else {
                        drawA = a != 0;
                        drawB = b != 0;
                    }
                    int drawOv = shape_b > 0 && ov;
                    if (clip != last_clip) {
                        if (clip == 0) {
                            this->f18c->SetRect_522FF0(this->left, this->top, this->right, this->bottom);
                            this->f190->SetRect_522FF0(this->left, this->top, this->right, this->bottom);
                        } else if (clip == 1) {
                            this->f18c->SetRect_522FF0(this->f2bc, this->f2c0, this->f2c4, this->f2c8);
                            this->f190->SetRect_522FF0(this->f2bc, this->f2c0, this->f2c4, this->f2c8);
                        } else if (clip == 2) {
                            this->f18c->SetRect_522FF0(this->f2cc, this->f2d0, this->f2d4, this->f2d8);
                            this->f190->SetRect_522FF0(this->f2cc, this->f2d0, this->f2d4, this->f2d8);
                        }
                        last_clip = clip;
                    }
                    if (drawA)
                        this->f18c->Line_523700(a, x, y);
                    if (drawB)
                        this->f190->Line_523700(b, x, y);
                    if (drawOv) {
                        if (drawA)
                            this->f18c->Over_523750(ov, x, y);
                        if (drawB)
                            this->f190->Over_523750(ov, x, y);
                    }
                    if (clip2) {
                        this->f18c->SetRect_522FF0(this->f2cc, this->f2d0, this->f2d4, this->f2d8);
                        this->f190->SetRect_522FF0(this->f2cc, this->f2d0, this->f2d4, this->f2d8);
                        last_clip = 2;
                        if (drawA)
                            this->f18c->Line_523700(a, x, y);
                        if (drawB)
                            this->f190->Line_523700(b, x, y);
                        if (drawOv) {
                            if (drawA)
                                this->f18c->Over_523750(ov, x, y);
                            if (drawB)
                                this->f190->Over_523750(ov, x, y);
                        }
                    }
                    terrain = tile->terrain;
                    short alt = this->map->terrain[terrain].f14c;
                    if (alt != -1)
                        terrain = (unsigned char)alt;
                    tile->b8 = (unsigned char)shape_a;
                    tile->last_vis = vis;
                    tile->b9 = vis;
                    tile->be = (unsigned char)shape_b;
                    tile->ba &= 0xbf;
                    DrawTerrain_5D8B30(tile, terrain, x, y, c, r, vis, drawA, drawB);
                    g_77222c++;
                }
            }
        objects:
            if (tile) {
                g_7407ac = 1;
                if (vis == 0)
                    this->f34c->Prep_5DC550(0, 5);
                if (vis != 15)
                    g_74079c = 1;
                this->map->DrawTile_482BB0(tile, this->f338, x, y + tile->b6 * this->tile_hh,
                                           this->f34c, vis);
                this->f34c->Prep_5DC550(0, 0x28);
                g_74079c = 0;
                if (tile->objs)
                    this->f108->f70->Draw_524810(tile->objs, x, y + tile->b6 * this->tile_hh,
                                                 this->f338, vis);
                g_7407ac = 0;
            }
        }
        if ((i & 1) != 1)
            col_start--;
        else
            row_start++;
    }

    while (this->f2ec)
        Flush_5D45E0(1);
    if (g_66db7c)
        g_66db7c->Tick_48B5B0();

    this->left += dx;
    this->top += dy;
    this->right += dx;
    this->bottom += dy;
    g_7407ac = 1;
    if (this->b16c == 2)
        this->f34c->Add_5DC8F0(4, 0x14, this->fc8 - dx, this->fcc - dy, this->f170 - dx,
                               this->f174 - dy, 0, 0, 0, 0, 0x28, 0xff, 0);
    int st = g_6645c4->f1dc;
    if (st == 1 || (st > 6 && st <= 8))
        Hook_110();
    if (g_6645c4->f1dc == 0x15)
        Hook_10C();

    int redraw = 0;
    if (this->f368) {
        unsigned long now = timeGetTime();
        V5D_AnimNode* n;
        for (n = this->f368; n; n = n->next) {
            if (!n->gfx)
                continue;
            if (!n->last)
                n->last = now;
            else if (n->mode == 1 || n->mode == 2) {
                unsigned long el = now - n->last;
                while (el >= n->rate) {
                    n->frame++;
                    if (n->frame >= *(int*)((char*)n->gfx + 0x18)) {
                        n->frame = 0;
                        if (n->mode == 2)
                            redraw = 1;
                    }
                    el -= n->rate;
                    n->last += n->rate;
                }
            }
            g_7407a4 = n->f14;
            g_7407a8 = -1;
            n->gfx->Draw_51EFF0(this->f20, n->x - this->origin_x, n->y - this->origin_y,
                                n->frame, n->f24);
        }
        if (redraw)
            Redraw_5DB200();
    }

    int k;
    for (k = 0; k < 8; k++) {
        int m;
        for (m = 0; m < g_66db74->counts[k]; m++) {
            V5D_Rect* rc = &g_66db74->rects[k][m];
            int color = g_66db74->colors[k][m];
            int l = rc->left - g_77221c;
            int t = rc->top - g_772220;
            int rr = rc->right - g_77221c;
            int b = rc->bottom - g_772220;
            g_7407b0->Add_5DC8F0(5, (t + b) >> 1, l, t, rr, b, 0, 0, 0, 0, 0xb, color, -1);
        }
    }

    g_7407ac = 0;
    this->left -= dx;
    this->top -= dy;
    this->right -= dx;
    this->bottom -= dy;

    for (i = 0; i < this->f34c->f68; i++) {
        V5D_Node* n;
        for (n = this->f34c->f58[i]; n; n = n->next) {
            int layer = n->f10;
            V5D_Node* tail = this->f34c->f60[layer];
            if (!tail)
                this->f34c->f5c[layer] = n;
            else
                tail->link = n;
            this->f34c->f60[layer] = n;
        }
    }

    if (last_clip) {
        this->f18c->SetRect_522FF0(this->left, this->top, this->right, this->bottom);
        this->f190->SetRect_522FF0(this->left, this->top, this->right, this->bottom);
    }
    sub_6199C0(this->f108->f7c->f28->f8);

    for (k = 0; k <= 5; k++) {
        V5D_Node* n;
        for (n = this->f34c->f5c[k]; n; n = n->link) {
            if (n->b2c)
                continue;
            V5D_Clip* cl = this->f18c;
            sub_619820(this->f338->fc0, cl->f3c, cl->f40, cl->f58, cl->f60, cl->f5c, cl->f64);
            sub_619860(n->f28);
            V5D_Shape* s = n->fc;
            sub_619BC0(n->f20, n->f14, n->f18, s->f10, s->f14, s->f0, s->f4, n->f1c & 0xfffe);
            cl = this->f190;
            sub_619820(this->f338->fc0, cl->f3c, cl->f40, cl->f58, cl->f60, cl->f5c, cl->f64);
            sub_619BC0(n->f20, n->f14, n->f18, s->f10, s->f14, s->f0, s->f4, n->f1c | 1);
        }
    }

    if (g_66db7c)
        g_66db7c->Tick_48B5B0();
    int hit_id = 0;
    int pick_a = 0;
    int pick_b = 0;
    if (g_6645c4->f1d8 == 4 && this->f78 && g_66db7c->Enabled_48A860()) {
        unsigned long t0 = timeGetTime();
        if (Mouse_5D95E0(pt, -dx, -dy)) {
            int tile_id = Tile_5D9680(pt[0], pt[1], &tx, &ty);
            int found = 0;
            unsigned long t1 = timeGetTime();
            if (this->f10c->f24c > 0) {
                int dummy;
                V5D_Hit* hit = Hit_130(pt[0], pt[1], &dummy, -1, found, found, found, 1);
                if (hit) {
                    hit_id = hit->f4;
                    found = 1;
                    g_772248 = found;
                    goto picked;
                }
                if (g_772248) {
                    g_65e578 = this->f354;
                    g_77223c = t0;
                    g_772240 = pt[0] + dx;
                    g_772244 = pt[1] + dy;
                    g_772248 = 0;
                }
            }
            {
                if (Pick_5E1A50(0x29, 2, pt[0], pt[1], &out, 0, 0) == 0x34) {
                    found = 1;
                    hit_id = out.fc->f4;
                }
            }
        picked:
            g_6645c4->Stat_41C800(0x11, timeGetTime() - t1);
            if (!found)
                found = Find_5DA140(this->f34c, pt[0], pt[1], 10, 0x28, &hit_id);
            this->f10c->Pick_B0(found, hit_id, tile_id, tx, ty, &pick_a, &pick_b);
            g_66db7c->Set_48B420(pick_a);
            this->f350 = found;
            this->f360 = pick_b;
            if (found)
                this->f354 = hit_id;
            else
                this->f354 = 0x80000000;
        }
    }

    V5D_ObjNode* on;
    for (on = this->f58; on; on = on->next) {
        V5D_Obj* o = on->obj;
        if (o->f6c && o->f38) {
            o->GetRect_C8(&rc);
            int l = rc.left - dx;
            int t = rc.top - dy;
            int rr = rc.right - dx;
            int b = rc.bottom - dy;
            if (l < 0)
                l = 0;
            if (t < 0)
                t = 0;
            V5D_Node* nn = this->f34c->Add_5DC8F0(3, b, l, t, rr, b, 0, 0, 0, 0, 0x1e, o->fe4, 0);
            if (nn) {
                V5D_Node* tail = this->f34c->f60[30];
                if (!tail)
                    this->f34c->f5c[30] = nn;
                else
                    tail->link = nn;
                this->f34c->f60[30] = nn;
            }
        }
    }

    if (!this->b146) {
        for (i = 0; i < this->f338->f1c; i++)
            this->f194->ClipSpan_5230F0(0, this->f338->f18 - 1, i);
        this->f348->Clear_5DCBB0();
    } else {
        this->f194->Merge_5239A0(this->f18c, this->f190);
        if (this->f2b4) {
            if (this->f2bc >= 0) {
                for (i = this->f2c0; i <= this->f2c8; i++)
                    this->f194->ClipSpan_5230F0(this->f2bc, this->f2c4, i);
            }
            if (this->f2b8 && this->f2cc >= 0) {
                for (i = this->f2d0; i <= this->f2d8; i++)
                    this->f194->ClipSpan_5230F0(this->f2cc, this->f2d4, i);
            }
        }
        int bi;
        int size;
        for (bi = 0; bi < this->f34c->f68; bi++) {
            V5D_Node* n;
            V5D_Node* m;
            for (n = this->f34c->f58[bi]; n; n = n->next) {
                if (n->f10 < 6)
                    continue;
                m = this->f348->f58[bi];
                size = n->b2c ? 0x44 : 0x24;
                int found = 0;
                for (; m; m = m->next) {
                    if (memcmp(&n->fc, &m->fc, size) == 0) {
                        m->b2c = 0xff;
                        found = 1;
                        break;
                    }
                }
                if (!found) {
                    if (!n->b2c)
                        this->f194->Span_5234B0(n->f20, (int)n->fc, n->f14, n->f18, (n->f1c >> 1) & 1);
                    else
                        Draw_5D8340(n, this->f194);
                }
            }
            for (n = this->f348->f58[bi]; n; n = n->next) {
                if (n->f10 < 6)
                    continue;
                if (n->b2c == 0xffffffff)
                    continue;
                m = this->f34c->f58[bi];
                size = n->b2c ? 0x44 : 0x24;
                int found2 = 0;
                for (; m; m = m->next) {
                    if (memcmp(&m->fc, &n->fc, size) == 0) {
                        found2 = 1;
                        break;
                    }
                }
                if (!found2) {
                    if (!n->b2c)
                        this->f194->Span_5234B0(n->f20, (int)n->fc, n->f14, n->f18, (n->f1c >> 1) & 1);
                    else
                        Draw_5D8340(n, this->f194);
                }
            }
        }
    }

    this->left += dx;
    this->top += dy;
    this->right += dx;
    this->bottom += dy;
    this->f338->Blit_460BF0(this->f20, this->left, this->top, &this->f338->f28, this->f194->f3c);
    Post_5D8280();
    this->left -= dx;
    this->top -= dy;
    this->right -= dx;
    this->bottom -= dy;

    V5D_Clip* cl = this->f194;
    sub_619820(this->f340, cl->f3c, cl->f40, cl->f58, cl->f60, cl->f5c, cl->f64);
    this->f20->fd0 = this->f194;
    sub_619940(g_65e3c7, (unsigned char)g_65e3c8);
    sub_619980(0, 0);

    for (k = 6; k <= 40; k++) {
        V5D_Node* n;
        for (n = this->f34c->f5c[k]; n; n = n->link) {
            if (!n->b2c) {
            int flags = n->f1c & 0xffc;
            int tint = 0;
            if (flags) {
                if ((flags & 4) == 4)
                    sub_619780(0xffffff, 0, 0xffff00ff, 0);
                if ((flags & 8) == 8) {
                    int v = (flags >> 4) & 0xff;
                    int v2 = (v << 16) | v;
                    sub_619780(0xff00ff00, v2, 0xff00ff, v2 << 8);
                }
                tint = 1;
            }
            sub_619860(n->f28);
            V5D_Shape* s = n->fc;
            sub_619BC0(n->f20, n->f14, n->f18, s->f10, s->f14, s->f0, s->f4, n->f1c & 3);
            if (tint)
                sub_619780(0xff00ff, 0, 0xff00ff00, 0);
            if (n->f40) {
                int limit = s->f1c + n->f18;
                int ny = n->f10;
                int jj;
                for (jj = 0; jj < this->f34c->f74; jj++) {
                    int fr = n->f40->Frame_51F360(n->f44);
                    sub_61B1A0(fr, n->f14, n->f18);
                    V5D_Node* m = this->f34c->f6c[jj];
                    if (m) {
                        V5D_Shape* ms = m->fc;
                        if (ms->f1c + m->f18 <= limit && m->f10 <= ny) {
                            sub_619940(m->f48, m->f48);
                            sub_61B1E0(m->f20, m->f14, m->f18, ms->f10, ms->f14, ms->f0, ms->f4, m->f1c & 3);
                        }
                    }
                }
            }
            } else
                Draw_5D8650(n, this->f20);
        }
    }

    sub_619980(-1, -1);
    this->f20->Unlock_45FE10("view::view_function_terrain");
    this->f20->fd0 = this->f20->fcc;
    V5D_List* tmp = this->f348;
    this->f348 = this->f34c;
    this->f34c = tmp;
    return 0;
#else
    return 0;
#endif
}

// 0x5D8340 — add a draw-list node's dirty shape to the span/clip object:
// kind (+0x2C) 1 quad outline, 2/3 filled rect (4-pixel aligned), 4 rect
// outline, 5 line, 6 octagon, 7/8 open/closed polyline of +0x2D points.
struct V5D_DirtyShape {           // shape view of a V5D_Node
    char pad_00[0x2c];
    unsigned char kind;           // +0x2c
    unsigned char count;          // +0x2d
    char pad_2e[2];
    short v[16];                  // +0x30 points (x,y pairs; kinds 7/8: x[8] then y[8])
};
MATCH_FUNC(0x5D8340)
void V5D_View::Draw_5D8340(V5D_Node* node, V5D_Clip* clip)
{
    V5D_DirtyShape* s = (V5D_DirtyShape*)node;
    unsigned char k = s->kind;
    if (k == 1) {
        clip->Line_5235A0(s->v[0], s->v[1], s->v[2], s->v[3]);
        clip->Line_5235A0(s->v[2], s->v[3], s->v[4], s->v[5]);
        clip->Line_5235A0(s->v[4], s->v[5], s->v[6], s->v[7]);
        clip->Line_5235A0(s->v[6], s->v[7], s->v[0], s->v[1]);
    } else if (k == 2 || k == 3) {
        int l = s->v[0] & ~3;
        int r = s->v[2] | 3;
        int y0 = s->v[1];
        int y1 = s->v[3];
        if (y0 > y1) {
            int t = y0;
            y0 = y1;
            y1 = t;
        }
        for (int y = y0; y <= y1; y++)
            clip->ClipSpan_5230F0(l, r, y);
    } else if (k == 4) {
        int x0 = s->v[0];
        int x1 = s->v[2];
        if (x0 > x1) {
            int t = x0;
            x0 = x1;
            x1 = t;
        }
        int l0 = x0 & ~3;
        int r0 = x0 | 3;
        int l1 = x1 & ~3;
        int r1 = x1 | 3;
        int y0 = s->v[1];
        int y1 = s->v[3];
        if (y0 > y1) {
            int t = y0;
            y0 = y1;
            y1 = t;
        }
        clip->ClipSpan_5230F0(l0, r1, y0);
        clip->ClipSpan_5230F0(l0, r1, y1);
        for (int y = y0 + 1; y < y1; y++) {
            clip->ClipSpan_5230F0(l0, r0, y);
            clip->ClipSpan_5230F0(l1, r1, y);
        }
    } else if (k == 5) {
        clip->Line_5235A0(s->v[0], s->v[1], s->v[2], s->v[3]);
    } else if (k == 6) {
        clip->Line_5235A0(s->v[0], s->v[1], s->v[2], s->v[3]);
        clip->Line_5235A0(s->v[2], s->v[3], s->v[4], s->v[5]);
        clip->Line_5235A0(s->v[4], s->v[5], s->v[6], s->v[7]);
        clip->Line_5235A0(s->v[6], s->v[7], s->v[8], s->v[9]);
        clip->Line_5235A0(s->v[8], s->v[9], s->v[10], s->v[11]);
        clip->Line_5235A0(s->v[10], s->v[11], s->v[12], s->v[13]);
        clip->Line_5235A0(s->v[12], s->v[13], s->v[14], s->v[15]);
        clip->Line_5235A0(s->v[14], s->v[15], s->v[0], s->v[1]);
    } else if (k == 7 || k == 8) {
        int n = s->count;
        int i;
        for (i = 0; i < n; i++)
            clip->Line_5235A0(s->v[i], s->v[8 + i], s->v[i + 1], s->v[9 + i]);
        if (s->kind == 8)
            clip->Line_5235A0(s->v[n], s->v[8 + n], s->v[0], s->v[8]);
    }
}

// 0x5D8B30 — draw one terrain tile: blends the neighbouring higher-priority
// terrains into a cached tile image (+0x10), builds the elevation shape list
// (switch on tile height, mode g_65e3c0), grid overlay, then blits (0x5D9410).
struct V5D_Nb { int dx, dy, bit; };
extern V5D_Nb g_65e4d8[8];
extern int g_65e474[][5];
extern int g_65e3c0;
struct V5D_HOff { int a, b; };
extern V5D_HOff g_65e3ec[];
extern int g_772208;

// WIP: logic/control flow follow the asm (2320 vs 2176 bytes); the rest is
// register allocation. The original keeps `kind` in ebx across part 2 (spilled
// to [ebp-0x1c] around the heights loop) and puts the heights-loop table pointer
// in edx; VC6 here leaves kind in memory and gives ebx to loop temps, which
// shifts every stack slot and the dedupe loop. Case 0's bare int3 (`__asm int 3`)
// forces the ebp frame; `if (!shp)` (not `!pic`) keeps tile out of ebx. The
// four dead stores to one slot ([ebp-0x2c]) are only reproduced via a volatile.
WIP_FUNC(0x5D8B30)
int V5D_View::DrawTerrain_5D8B30(V5D_Tile* tile, unsigned char terrain, int x, int y, int c, int r,
                                 unsigned char vis, int a8, int a9)
{
#ifndef MATCHED_NATIVE
    int list[10];
    int out[16];
    int heights[8];
    int k;
    unsigned char flags = tile->ba;
    int ret = 0;
    V5D_Pic* shp = 0;
    if ((tile->bb & 1) && !tile->pic) {
        int t = tile->terrain;
        short alt = this->map->terrain[t].f14c;
        if (alt != -1)
            t = alt;
        int prio = this->map->terrain[t].prio;
        if (tile->height)
            shp = this->f8ac;
        else {
            this->map->Update_483080(tile);
            shp = tile->pic;
        }
        int* pl = list;
        int count = 0;
        for (k = 0; k < 8; k++) {
            int nx = g_65e4d8[k].dx + c;
            int ny = g_65e4d8[k].dy + r;
            if (ny >= 0 && nx >= 0 && nx < this->map->width && ny < this->map->height) {
                V5D_Tile* nt = &this->map->rows[ny][nx];
                int nter = nt->terrain;
                heights[k] = nt->height;
                short a = this->map->terrain[nter].f14c;
                if (a != -1)
                    nter = a;
                if (nter != t) {
                    int np = this->map->terrain[nter].prio;
                    if (np >= prio) {
                        int key = (np << 8) + nter;
                        int m;
                        for (m = 0; m < count; m++)
                            if (list[m] == key)
                                goto next;
                        count++;
                        *pl++ = key;
                    }
                }
            } else
                heights[k] = 0;
        next:;
        }
        if (count < 1)
            count = 2 - count;
        int n;
        for (n = 0; n < count; n++) {
            int best = -1;
            int bestv = 0x7fffffff;
            int m;
            for (m = 0; m < count; m++) {
                if (list[m] < bestv) {
                    bestv = list[m];
                    best = m;
                }
            }
            int* pb = &list[best];
            int bits = 0;
            int bt = *pb & 0xff;
            for (k = 0; k < 8; k++) {
                int nx = g_65e4d8[k].dx + c;
                int ny = g_65e4d8[k].dy + r;
                if (ny >= 0 && nx >= 0 && nx < this->map->width && ny < this->map->height) {
                    int nter = this->map->rows[ny][nx].terrain;
                    short a = this->map->terrain[nter].f14c;
                    if (a != -1)
                        nter = a;
                    if (nter == bt)
                        bits |= g_65e4d8[k].bit;
                }
            }
            V5D_Pic* pa;
            int fa;
            if (n == 0) {
                pa = this->map->terrain[t].pic;
                fa = Frame_5DA280(t, 0, c, r);
            } else {
                fa = 0;
                pa = shp;
            }
            V5D_Pic* pbp = this->map->terrain[bt].pic;
            int fb = Frame_5DA280(bt, 0, c, r);
            int bl = g_65e474[this->map->terrain[t].btype][this->map->terrain[bt].btype];
            int found = 0;
            unsigned char* p = this->f8a8[bits];
            for (m = 0; m < 4; m++) {
                if (p[m] == 0xff)
                    break;
                if (this->b5d4[bl][p[m]])
                    found = 1;
            }
            if (found)
                Blend_5D3320(shp, 0, pa, fa, pbp, fb, bits, bl, (c + r) & 3);
            else
                Blend_5D3170(shp, 0, pa, fa, pbp, fb, bits, bl, (c + r) & 3);
            *pb = 0x7fffffff;
        }
    }

    if (tile->height && !tile->pic) {
        int kind = -1;
        V5D_Pic* pic = shp;
        int frame;
        if (!shp) {
            pic = this->map->terrain[terrain].pic;
            frame = Frame_5DA280(terrain, 0, c, r);
        } else
            frame = 0;
        char* data = pic->data + *(int*)(pic->data + pic->frames[frame].off);
        int cnt = 0;
        if (g_65e3c0 >= 2) {
            if (tile->height) {
                volatile int v;
                v = g_65e3ec[tile->height].b + r;
                v = g_65e3ec[tile->height].a + c;
                v = r - g_65e3ec[tile->height].b;
                v = c - g_65e3ec[tile->height].a;
            }
            for (k = 0; k < 8; k++) {
                int nx = g_65e4d8[k].dx + c;
                int ny = g_65e4d8[k].dy + r;
                if (ny >= 0 && nx >= 0 && nx < this->map->width && ny < this->map->height)
                    heights[k] = this->map->rows[ny][nx].height;
                else
                    heights[k] = -1;
            }
            switch (tile->height) {
            case 0:
                __asm int 3
                break;
            case 5: kind = 0; Elev_5DB780(heights, out, &cnt); break;
            case 6: kind = 0; Elev_5DB920(heights, out, &cnt); break;
            case 7: kind = 1; Elev_5DBAD0(heights, out, &cnt); break;
            case 8: kind = 1; Elev_5DBC70(heights, out, &cnt); break;
            case 1: case 9: kind = 2; Elev_5DB280(heights, out, &cnt); break;
            case 2: case 10: kind = 2; Elev_5DB400(heights, out, &cnt); break;
            case 3: case 11: kind = 0; Elev_5DB580(heights, out, &cnt); break;
            case 4: case 12: kind = 1; Elev_5DB680(heights, out, &cnt); break;
            case 13: kind = 3; Elev_5DBDF0(heights, out, &cnt); break;
            case 14: kind = 3; Elev_5DBF90(heights, out, &cnt); break;
            case 15: kind = 1; Elev_5DC0F0(heights, out, &cnt); break;
            case 16: kind = 0; Elev_5DC270(heights, out, &cnt); break;
            }
            int i, j;
            for (i = 0; i < cnt - 1; i++) {
                for (j = i + 1; j < cnt; j++) {
                    if (out[i] == out[j]) {
                        if (j < cnt - 1)
                            out[j] = out[cnt - 1];
                        cnt--;
                        j--;
                    }
                }
            }
        }
        switch (g_65e3c0) {
        case 0: Elev_5D3930(tile, data, 1); break;
        case 1: Elev_5D3930(tile, data, 0); break;
        case 2: Elev_5D37E0(tile, data, this->f4b0[kind], out, cnt); break;
        case 3: Elev_5D3630(tile, data, this->f4b0[kind], out, cnt); break;
        }
    } else if (shp)
        tile->pic = shp;

    if (g_772208 > 0 && !(flags & 0xdf) && g_6645c4->f1d8 == 7) {
        if (c % g_772208 == 0)
            flags |= 0x20;
        if (r % g_772208 == 0)
            flags |= 0x20;
        if (!(flags & 0xa0) && (char)((c + r) & 1) == 1)
            flags |= 0x81;
    }

    V5D_Pic* pic2 = tile->pic;
    int frame2;
    if (!pic2) {
        pic2 = this->map->terrain[terrain].pic;
        frame2 = Frame_5DA280(terrain, tile->height, c, r);
    } else
        frame2 = 0;
    if (pic2 && frame2 != -1) {
        Draw_5D9410(x, y, pic2, frame2, vis, flags, a8, a9);
        ret = 1;
    }
    if (this->map->f9038)
        tile->pic = 0;
    return ret;
#else
    return 0;
#endif
}

class S5DCC30 {
public:
    char pad_00[0x2c];
    void Init_5DCC30();
};
MATCH_FUNC(0x5DCC30)
void S5DCC30::Init_5DCC30()
{
    int zero = 0;
    *(int*)((char*)this + 0x2c) = zero;
    *(int*)((char*)this + 0x30) = zero;
    *(int*)((char*)this + 0x34) = zero;
    *(int*)((char*)this + 0x38) = zero;
}

extern int g_77267c;
class S5DE800 {
public:
    void Set_5DE800(int v);
};
MATCH_FUNC(0x5DE800)
void S5DE800::Set_5DE800(int v)
{
    g_77267c = v;
}

// sub_5E3100 (VA 0x5E3100, 20 bytes) - member: forwards the byte arg to the
// pointer at +0x34 (a settings store). Null does nothing.
class Tc5E3100;
class T47C1F0 {
public:
    char pad_00[0x8ecd];
    unsigned char field_8ecd;
    void Other_47C1F0(int v);
};

class Tc5E3100 {
public:
    char pad_00[0x34];
    void* field_34;
    void Other_5E3100(int v);
};

MATCH_FUNC(0x5E3100)
void Tc5E3100::Other_5E3100(int v)
{
    if (field_34 != 0)
        ((T47C1F0*)field_34)->Other_47C1F0(v);
}

// sub_5E3120 (VA 0x5E3120, 20 bytes) - member: forwards the arg to the pointer
// at +0x34 (the companion of sub_5E3100, a different store slot).
class Tc5E3120;
class T47C200 {
public:
    char pad_00[0x8ecd];
    void Other_47C200(int v);
};

class Tc5E3120 {
public:
    char pad_00[0x34];
    void* field_34;
    void Other_5E3120(int v);
};

MATCH_FUNC(0x5E3120)
void Tc5E3120::Other_5E3120(int v)
{
    if (field_34 != 0)
        ((T47C200*)field_34)->Other_47C200(v);
}

class S5ESetBulk {
public:
    void SetInt_5E5160(int v);
};

MATCH_FUNC(0x5E5160)
void S5ESetBulk::SetInt_5E5160(int v)
{
    *(int*)((char*)this + 0x24) = v;
}

// sub_5E68A0 (VA 0x5E68A0, 20 bytes) - member: compares the dword at +0xD0
// with the argument and returns int 1/0.
class S5E68A0 {
public:
    char pad_00[0xd0];
    int field_d0;
    int M_5E68A0(int v);
};

MATCH_FUNC(0x5E68A0)
int S5E68A0::M_5E68A0(int v)
{
    return field_d0 == v;
}
class S5E68C0 {
public:
    char pad_00[0xd4];
    int Get_5E68C0(int index);
};

MATCH_FUNC(0x5E68C0)
int S5E68C0::Get_5E68C0(int index)
{
    return *(int*)((char*)this + 0xd4 + index * 4);
}

// 0x5EA290 — saturating subtraction against the count at self[70].
class S5EA290 {
public:
    char pad_00[70*4];
    unsigned count;               // self[70]

    unsigned Sub_5EA290(unsigned a2);
};

MATCH_FUNC(0x5EA290)
unsigned S5EA290::Sub_5EA290(unsigned a2)
{
    unsigned result = this->count;
    if (result < a2) {
        this->count = 0;
        return result;
    }
    result -= a2;
    this->count = result;
    return result;
}

// sub_5EA3D0 (VA 0x5EA3D0, 0x11 bytes) - member: byte at [+0x34]->+0x8ecd, or true when
// the +0x34 pointer is null.
class S5EA3D0 {
public:
    bool M_5EA3D0();
};

MATCH_FUNC(0x5EA3D0)
bool S5EA3D0::M_5EA3D0()
{
    char* p = *(char**)((char*)this + 0x34);
    if (p == 0)
        return true;
    return *(bool*)(p + 0x8ecd);
}

// sub_5EA3F0 (VA 0x5EA3F0, 0x11 bytes) - member: byte at [+0x34]->+0x8ece, or false when
// the +0x34 pointer is null.
class S5EA3F0 {
public:
    bool M_5EA3F0();
};

MATCH_FUNC(0x5EA3F0)
bool S5EA3F0::M_5EA3F0()
{
    char* p = *(char**)((char*)this + 0x34);
    if (p == 0)
        return false;
    return *(bool*)(p + 0x8ece);
}

extern void* g_664534;
extern float g_64d4bc;

class S5EB2F0 {
public:
    char pad_00[0xa8];
    float field_a8;
    float Get_5EB2F0();
};

MATCH_FUNC(0x5EB2F0)
float S5EB2F0::Get_5EB2F0()
{
    if (g_664534 == 0)
        return field_a8;
    return g_64d4bc;
}

class S5EC090 {
public:
    char pad_00[0x408];
    int** array_408;
    unsigned char Get_5EC090(int byte_index, int row_index);
};

MATCH_FUNC(0x5EC090)
unsigned char S5EC090::Get_5EC090(int byte_index, int row_index)
{
    int* row = array_408[row_index];
    return ((unsigned char*)row)[byte_index];
}

class S5EC440 {
public:
    int field_0;
    int field_4;
    int field_8;
    S5EC440* Init_5EC440(int v);
};

MATCH_FUNC(0x5EC440)
S5EC440* S5EC440::Init_5EC440(int v)
{
    field_8 = v;
    field_0 = 0;
    field_4 = 0;
    return this;
}

// 0x5EC6E0 — bounds-checked dword table lookup: zero outside [0, +0x4).
class S5EC6E0 {
public:
    int* array_0;                 // +0x00
    int count_4;                  // +0x04
    int Get_5EC6E0(int index);
};
MATCH_FUNC(0x5EC6E0)
int S5EC6E0::Get_5EC6E0(int index)
{
    if (index < count_4 && index >= 0)
        return array_0[index];
    return 0;
}

MATCH_FUNC(0x5EC8EE)
void M_5EC8EE()
{
}

MATCH_FUNC(0x5ED915)
int M_5ED915()
{
    return 0xad90;
}

extern unsigned char g_62ebf8;
MATCH_FUNC(0x5EDCB0)
bool Check_5EDCB0()
{
    return g_62ebf8 == 0xc;
}

MATCH_FUNC(0x5EE460)
void Clear_5EE460(int* p)
{
    int zero = 0;
    p[0] = zero;
    p[1] = zero;
    *(int*)((char*)p + 0x2c) = zero;
    *(int*)((char*)p + 0x28) = zero;
    *(int*)((char*)p + 0x24) = zero;
    *(int*)((char*)p + 0x20) = zero;
    p[2] = zero;
}

// Tail-jump forwarder (engine-late region).
void sub_5EC700();

MATCH_FUNC(0x5EC460)
void sub_5EC460()
{
    sub_5EC700();
}

// 0x5E4610 — store the argument then call the pointer field at +0x68.
class T43A410 {
public:
    void Other_43A410(int a1);
};
class S5E4610 {
public:
    char pad_00[0xc];
    int field_0c;                 // +0xc
    char pad_10[0x58];
    T43A410* field_68;            // +0x68
    void M_5E4610(int a1);
};
MATCH_FUNC(0x5E4610)
void S5E4610::M_5E4610(int a1)
{
    this->field_0c = a1;
    this->field_68->Other_43A410(a1);
}

// 0x5E7CB0 — two-argument thiscall on the pointer field at +0x34.
class T47D8B0 {
public:
    void Other_47D8B0(int a1, int a2);
};
class S5E7CB0 {
public:
    char pad_00[0x34];
    T47D8B0* field_34;            // +0x34
    void M_5E7CB0(int a1);
};
MATCH_FUNC(0x5E7CB0)
void S5E7CB0::M_5E7CB0(int a1)
{
    this->field_34->Other_47D8B0(a1, 0);
}

// 0x5DDCF0 — integer ratio converted to float.
class S5DDCF0 {
public:
    char pad_00[0x1c];
    int field_1c;                 // +0x1c
    int field_20;                 // +0x20
    float M_5DDCF0();
};
MATCH_FUNC(0x5DDCF0)
float S5DDCF0::M_5DDCF0()
{
    return (float)this->field_1c / this->field_20;
}

// Scalar deleting destructor wrappers.
extern int __cdecl sub_5F90B0(int a1);

class Td5d2230 {
public:
    void Other_5d2230();
};
class Sd5D2210 {
public:
    Sd5D2210* D_5D2210(int flags);
};
MATCH_FUNC(0x5D2210)
Sd5D2210* Sd5D2210::D_5D2210(int flags)
{
    ((Td5d2230*)this)->Other_5d2230();
    if (flags & 1)
        sub_5F90B0((int)this);
    return this;
}

class Td5c3200 {
public:
    void Other_5c3200();
};
class Sd5DE830 {
public:
    Sd5DE830* D_5DE830(int flags);
};
MATCH_FUNC(0x5DE830)
Sd5DE830* Sd5DE830::D_5DE830(int flags)
{
    ((Td5c3200*)this)->Other_5c3200();
    if (flags & 1)
        sub_5F90B0((int)this);
    return this;
}

class Td5defd0 {
public:
    void Other_5defd0();
};
class Sd5DEFB0 {
public:
    Sd5DEFB0* D_5DEFB0(int flags);
};
MATCH_FUNC(0x5DEFB0)
Sd5DEFB0* Sd5DEFB0::D_5DEFB0(int flags)
{
    ((Td5defd0*)this)->Other_5defd0();
    if (flags & 1)
        sub_5F90B0((int)this);
    return this;
}

// 0x5DF040 — main game view (vtable 0x62D080, called from its slot-19 update
// 0x5DF020): mouse edge-scrolling. In game modes 4..7 with edge scroll enabled
// (cfg+0x8C0), our window foreground and no mouse button held, scrolls the world
// view (+0x10C, 0x4ACA30) by an elapsed-time step clamped to cfg+0x8D0 (double
// for vertical), redraws, and returns the scrolling flag (+0x8B8).
struct tagRECT_ { long left, top, right, bottom; };
struct tagPOINT_ { long x, y; };
#ifndef MATCHED_NATIVE
extern "C" __declspec(dllimport) void* __stdcall GetForegroundWindow(void);
extern "C" __declspec(dllimport) int __stdcall GetWindowRect(void* h, tagRECT_* r);
extern "C" __declspec(dllimport) int __stdcall GetCursorPos(tagPOINT_* p);
extern "C" __declspec(dllimport) short __stdcall GetAsyncKeyState(int k);
#endif

struct E5DF_Cfg {
    char pad_00[0x8c0];
    int scroll_on;                // +0x8C0
    char pad_8c4[4];
    int border;                   // +0x8C8
    char pad_8cc[4];
    float max_step;               // +0x8D0
    unsigned step_div;            // +0x8D4
};
class E5DF_App {
public:
    char pad_00[0x24];
    E5DF_Cfg* cfg;                // +0x24
    char pad_28[0x1d8 - 0x28];
    int f1d8;                     // +0x1D8
    int Hook_41F660(int a);
};
#define E5DF_APP ((E5DF_App*)g_6645c4)   // g_6645c4 is declared above as V5D_App*
class E5DF_Ui {
public:
    int M_47DA00();
    void* M_48F970();
};
struct E5DF_Area { char pad_00[4]; void* hwnd; };
class E5DF_World {
public:
    char pad_00[0x168];
    float x;                      // +0x168
    float y;                      // +0x16C
    void Scroll_4ACA30(float x, float y, int a3);
};
class E5DF_Panel {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void SetRedraw(int a);
};
class E5DF_View : public E5DF_Panel {
public:
    char pad_04[0x20 - 4];
    E5DF_Area* area;              // +0x20
    char pad_24[0x10c - 0x24];
    E5DF_World* world;            // +0x10C
    char pad_110[0x8b0 - 0x110];
    E5DF_Panel* f8b0;             // +0x8B0
    unsigned long last_8b4;       // +0x8B4
    int scrolling_8b8;            // +0x8B8
    char pad_8bc[0x8c8 - 0x8bc];
    int f8c8;                     // +0x8C8
    int EdgeScroll_5DF040();
};

// WIP: one diff. The original computes `elapsed = now - last` (loads +0x8B4,
// then +0x8B8) before the scrolling-flag branch. VC6 sinks it into the else
// arm here (+8 bytes). A dead `(elapsed = 0, 1)` in the condition matched only in a TU with no
// functions before it. 0x5DF370 uses the same idiom, so the source is probably a shared form.
WIP_FUNC(0x5DF040)
int E5DF_View::EdgeScroll_5DF040()
{
#ifndef MATCHED_NATIVE
    int mode = E5DF_APP->f1d8;
    if ((mode == 4 || mode == 6 || mode == 7 || mode == 5)
        && !E5DF_APP->Hook_41F660(0)
        && E5DF_APP->cfg->scroll_on
        && GetForegroundWindow() == this->area->hwnd
        && !((E5DF_Ui*)0x66ea48)->M_47DA00()
        && (!((E5DF_Ui*)0x66ea48)->M_48F970() || ((E5DF_Ui*)0x66ea48)->M_48F970() == this)
        && !this->f8c8) {
        tagRECT_ r;
        tagPOINT_ pt;
        GetWindowRect(this->area->hwnd, &r);
        GetCursorPos(&pt);
        short dx = 0;
        short dy = 0;
        E5DF_Cfg* cfg = E5DF_APP->cfg;
        if (GetAsyncKeyState(1) >= 0 && GetAsyncKeyState(2) >= 0) {
            if (pt.x < r.left + cfg->border)
                dx = -1;
            else if (pt.x > r.right - cfg->border)
                dx = 1;
            if (pt.y < r.top + cfg->border)
                dy = -1;
            else if (pt.y > r.bottom - cfg->border)
                dy = 1;
            if (dx || dy) {
                unsigned long now = timeGetTime();
                unsigned long elapsed = now - this->last_8b4;
                float step;
                if (!this->scrolling_8b8) {
                    step = 1.0f;
                    this->scrolling_8b8 = 1;
                } else {
                    step = (float)elapsed / (float)cfg->step_div;
                    float whole = (float)(int)step;
                    step = whole + ((step - whole < 0.5f) ? 0.0f : 0.5f);
                }
                if (step > cfg->max_step)
                    step = cfg->max_step;
                if (step > 0.0f) {
                    float step2 = step + step;
                    if (step2 > cfg->max_step)
                        step2 = cfg->max_step;
                    if (dx == -1)
                        this->world->Scroll_4ACA30(this->world->x - step, this->world->y - step, 0);
                    else if (dx == 1)
                        this->world->Scroll_4ACA30(step + this->world->x, step + this->world->y, 0);
                    if (dy == -1)
                        this->world->Scroll_4ACA30(step2 + this->world->x, this->world->y - step2, 0);
                    else if (dy == 1)
                        this->world->Scroll_4ACA30(this->world->x - step2, step2 + this->world->y, 0);
                    this->SetRedraw(1);
                    if (this->f8b0)
                        this->f8b0->SetRedraw(1);
                    this->last_8b4 = now;
                }
            }
        }
        if (!dx && !dy)
            this->scrolling_8b8 = 0;
        return this->scrolling_8b8;
    }
    this->scrolling_8b8 = 0;
    return 0;
#else
    return 0;
#endif
}

class Td5e2cf0 {
public:
    void Other_5e2cf0();
};
class Sd5E2CD0 {
public:
    Sd5E2CD0* D_5E2CD0(int flags);
};
MATCH_FUNC(0x5E2CD0)
Sd5E2CD0* Sd5E2CD0::D_5E2CD0(int flags)
{
    ((Td5e2cf0*)this)->Other_5e2cf0();
    if (flags & 1)
        sub_5F90B0((int)this);
    return this;
}

// 0x5ECE26.. — function-pointer global thunks.
extern void (__cdecl *g_61C3B0)();
extern void (__cdecl *g_61C3A8)();
extern void (__cdecl *g_61C3AC)();
extern void (__cdecl *g_61C268)();
extern void (__cdecl *g_61C26C)();
extern void (__cdecl *g_61C020)();
extern void (__cdecl *g_61C02C)();
extern void (__cdecl *g_61C0B4)();
extern void (__cdecl *g_61C0AC)();
extern void (__cdecl *g_61C0C0)();
MATCH_FUNC(0x5ECE26)
void __cdecl sub_5ECE26() { g_61C3B0(); }
MATCH_FUNC(0x5ECE2C)
void __cdecl sub_5ECE2C() { g_61C3A8(); }
MATCH_FUNC(0x5ECE32)
void __cdecl sub_5ECE32() { g_61C3AC(); }
MATCH_FUNC(0x5ECE38)
void __cdecl sub_5ECE38() { g_61C268(); }
MATCH_FUNC(0x5ECE3E)
void __cdecl sub_5ECE3E() { g_61C26C(); }
MATCH_FUNC(0x5ECE50)
void __cdecl sub_5ECE50() { g_61C020(); }
MATCH_FUNC(0x5ECE56)
void __cdecl sub_5ECE56() { g_61C02C(); }
MATCH_FUNC(0x5ED9DC)
void __cdecl sub_5ED9DC() { g_61C0B4(); }
MATCH_FUNC(0x5ED9E2)
void __cdecl sub_5ED9E2() { g_61C0AC(); }
MATCH_FUNC(0x5ED9EE)
void __cdecl sub_5ED9EE() { g_61C0C0(); }
