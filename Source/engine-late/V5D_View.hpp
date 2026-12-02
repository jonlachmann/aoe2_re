// V5D_View — shared declaration (identical copies were in engine-late/C_cluster_5D3A00.cpp, engine-late/free_engine-late.cpp)
#pragma once
#include "engine-late/V5D_AnimNode.hpp"
#include "engine-late/V5D_Clip.hpp"
#include "engine-late/V5D_DrawArea.hpp"
#include "engine-late/V5D_Game.hpp"
#include "engine-late/V5D_Hit.hpp"
#include "engine-late/V5D_List.hpp"
#include "engine-late/V5D_Map.hpp"
#include "engine-late/V5D_Node.hpp"
#include "engine-late/V5D_ObjNode.hpp"
#include "engine-late/V5D_Pair.hpp"
#include "engine-late/V5D_Pic.hpp"
#include "engine-late/V5D_Pick.hpp"
#include "engine-late/V5D_Player.hpp"
#include "engine-late/V5D_Rect.hpp"
#include "engine-late/V5D_Surface.hpp"
#include "engine-late/V5D_Tile.hpp"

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
    V5D_DrawArea* f100;           // +0x100 area of the running view function
    int f104;                     // +0x104
    V5D_Game* f108;               // +0x108
    V5D_Player* f10c;             // +0x10c
    V5D_Map* map;                 // +0x110
    short tile_w;                 // +0x114
    short tile_h;                 // +0x116
    char pad_118[2];
    short tile_hh;                // +0x11a
    char pad_11c[6];
    short f122;                   // +0x122
    short f124;                   // +0x124
    char pad_126[0xc];
    short start_x;                // +0x132
    short start_y;                // +0x134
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
    int f33c;                     // +0x33c
    int f340;                     // +0x340 row pointer table
    int f344;                     // +0x344 its row count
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
    short Frame_5DA280(unsigned char terrain, unsigned char h, short c, short r);
    void Run_5D5050(unsigned char fn, V5D_DrawArea* area);
    int Pick_5D6140(unsigned char fn, int a2, int a3, int a4, int a5, int a6, int a7, int a8, int a9);
    int DrawTerrain_5D6B70(unsigned char flag, V5D_Rect r);
    int Bounds_5D9990(int c, int r, int* idx, int* x0, int* y0, int* x1, int* y1);
    int Hit_5DA370(V5D_Tile* tile, short sx, short sy, short tx, short ty, int* pt);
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
