// C_zonemap — authoritative header for the terrain connectivity zone classes
// (vtable-less engine objects 0x5EB500..0x5EC754). A TZoneMap (0x52C bytes)
// labels every map tile with a zone byte for one terrain-cost table (+0x510,
// +0x514 entries; a tile is passable when its cost > 0); the TZoneMapList keeps
// one TZoneMap per distinct passability pattern.
#pragma once
#include "ptrint.h"

struct TZoneTile {                            // 0x1C bytes
    char pad_00[5];
    unsigned char terrain_5;                  // +0x05
    char pad_06[PAD(0x16, 34)];
};

struct TZoneWorldMap {
    char pad_0000[PAD(8, 16)];
    int width_8;                              // +0x08
    int height_c;                             // +0x0C
    char pad_0010[PAD(0x8e8c - 0x10, 36864)];
    TZoneTile** rows_8e8c;                    // +0x8E8C
    unsigned char Terrain_481740(int x, int y);  // 0x481740
};

// C_pool_487760 view with its inline destructor (block chain freed via the
// out-of-line deleting dtor 0x487880).
class TZoneBlock {
public:
    char* data;                               // +0x00
    TZoneBlock* next;                         // +0x04
    ~TZoneBlock()
    {
        operator delete(data);
        if (next)
            delete next;
    }
};

class TZonePool {
public:
    TZoneBlock* blocks;                       // +0x00
    int elem_size;                            // +0x04
    unsigned int per_block;                   // +0x08
    int free_count;                           // +0x0C
    unsigned int free_cap;                    // +0x10
    char** free_list;                         // +0x14
    unsigned char zero_fill;                  // +0x18
    void* Alloc_487760();                    // 0x487760 element pop
    void Free_487860(void* p);               // 0x487860 free-stack push
    TZonePool()
    {
        blocks = 0;
        elem_size = 0;
        per_block = 0;
        free_count = 0;
        free_cap = 0;
        free_list = 0;
        zero_fill = 0;
    }
    ~TZonePool()
    {
        operator delete(free_list);
        if (blocks)
            delete blocks;
    }
    bool Set_487740(int size, int count, unsigned char zero);
};

struct TZoneNode {                            // queue node from the +0x528 pool
    int a;                                    // +0x00
    int b;                                    // +0x04
    TZoneNode* next;                          // +0x08
};

class TZoneMap;
struct ZonePt { int x, y; };   // tile, passed by value (its parameter homes are never reused)
class TZoneMapData {
public:
    bool Pop_5EB310(TZoneNode** head, TZoneNode** tail, int* a, int* b);
    void Push_5EB360(TZoneNode** head, TZoneNode** tail, int a, int b);
    bool Refresh_5EB770();
    char Get_5EB8B0(unsigned char a, unsigned char b);
    void SetVia_5EBD00(unsigned char a, unsigned char b);
    void Compute_5EB8F0();
    void Fill_5EBD80(int x, int y, unsigned char passable, int zone);
    unsigned char Get_5EC090(int byte_index, int row_index);
    TZoneMap* Match_5EC030(float* costs, int n);
    void Save_5EB6E0(int fd);
    int FindAt_5EC0B0(ZonePt p, ZonePt c, float r, int* out);
    int Find_5EC0F0(unsigned char zone, ZonePt p, float r, int* out);
    int Count_5EC1F0(unsigned char zone);
    int Nearest_5EC270(ZonePt p, int* out, int zone_a, int zone_b, int r);

    int counts_0[255];                        // +0x000
    char pad_3fc[8];
    unsigned char* grid_404;                  // +0x404 width*height zone bytes
    unsigned char** rows_408;                 // +0x408 row pointers into grid_404
    unsigned char zone_40c[255];              // +0x40C
    char pad_50b[5];
    float* costs_510;                         // +0x510
    int cost_count_514;                       // +0x514
    TZoneWorldMap* map_518;                   // +0x518
    int zone_count_51c;                       // +0x51C
    unsigned char* links_520;                 // +0x520 n*n link table
    unsigned char* via_524;                 // +0x524 n*n via table
    TZonePool* pool_528;                      // +0x528
};

// The ctor (0x5EB500) and dtor (0x5EB690) are defined through one-function
// alias classes in the body TU so match.py finds each by its own address suffix.
class TZoneMap : public TZoneMapData {
public:
    TZoneMap(TZoneWorldMap* map, float* costs, int n);  // 0x5EB500
    TZoneMap(int fd, TZoneWorldMap* map);              // 0x5EB3A0 load
    ~TZoneMap();                                       // 0x5EB690
};

class TZoneMapList {
public:
    TZoneMap** maps_0;                        // +0x00
    int count_4;                              // +0x04
    TZoneWorldMap* map_8;                     // +0x08
    TZoneMapList* Init_5EC440(TZoneWorldMap* v);
    void Save_5EC470(int fd);
    void Clear_5EC460();
    int Add_5EC4B0(float* costs, int n);
    TZoneMap* Get_5EC5D0(float* costs, int n, int* index);
    PTRINT Get_5EC6E0(int index);
    void Clear_5EC700();
};
