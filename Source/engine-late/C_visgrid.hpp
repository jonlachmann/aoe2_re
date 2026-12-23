// C_visgrid — fog-of-war visibility (0x5DD890..0x5DE800). Owner header created
// by the S7 structure pass from the TU-local classes of C_visgrid.cpp:
// VisGrid, the per-player tile counter grid (0x34 bytes, ctor 0x5DD890), and
// VisBits, the global w x h visibility bit words behind g_vis_rows_77227c (0x5DE630).
// VisPlayer / VisMap are TU-local views of the player and the map.
#pragma once
#include "ptrint.h"

#include "Function.hpp"

class VisWorld;
class VisPlayer;                  // player view (C_visgrid.cpp)
class VisMap;                     // map view (C_visgrid.cpp)
struct VisSpan;                   // engine-late/VisSpan.hpp

class VisGrid {
public:
    unsigned char** rows_00;      // +0x00 per-tile visibility counters
    VisWorld* player_04;          // +0x04 the world
    VisPlayer* player_08;         // +0x08
    VisMap* map_0c;               // +0x0C
    unsigned char* grid_10;       // +0x10 w*h counters (rows_00 point into it)
    int w_14;                     // +0x14
    int h_18;                     // +0x18
    int explored_1c;              // +0x1C
    int size_20;                  // +0x20
    int or_24;                    // +0x24
    int and_28;                   // +0x28
    int or_2c;                    // +0x2C
    int and_30;                   // +0x30
    int field_34;                 // +0x34
    VisGrid* Init_5DD890(VisMap* map, VisPlayer* player);
    VisGrid* Load_5DD960(int fd, VisWorld* world);
    void Free_5DDA80();
    void Save_5DDAC0(int fd);
    unsigned char Get_5DDB50(int x, int y);
    void Fill_5DDB90(unsigned char v);
    void ExploreAll_5DDC60();
    float Ratio_5DDCF0();
    int Explore_5DDD40(int x, int y, int r, int square, int flag, int a6, PTRINT a7);
    int ExploreNew_5DE450(int x0, int y0, int x1, int y1, int flag, int a6);
    void Unsee_5DE000(int x, int y, int r, int square, int flag, int a6, PTRINT a7);
    int ExploreRect_5DE120(int x0, int y0, int x1, int y1, int flag, int a6, PTRINT a7);
    void UnseeRect_5DE320(int x0, int y0, int x1, int y1, int flag, int a6, PTRINT a7);
    VisSpan* Spans_5DDD00(int r, int square);
};

class VisBits {
public:
    int w_0;                      // +0x00
    int h_4;                      // +0x04
    unsigned int* bits_8;         // +0x08
    VisBits* Init_5DE630(int w, int h);
    void Load_5DE690(int fd);
    void Free_5DE730();
    void Save_5DE760(int fd);
    void Clear_5DE7B0();
    void Set_5DE800(int v);       // g_vis_off_77267c = v
};
