// C_cluster_522D20 — appendable record container (sim, 0x522C70..0x522E90).
// Base class of the clip-span builder TClipSpan (TClipSpan). Former
// views merged here: S522C70 (ctor 0x522C70), the base half of
// C_cluster_522CD0 (dtor 0x522CD0) and the reset 0x522E90.
// 0x522D20 stores an entry in the +0x00 pointer array and its size in the
// +0x04 count array, growing the +0x0C capacity through 0x5DC590 first.
// (S522E10 in sim/S522E10.hpp is still a separate view of +0x10/+0x20.)
#pragma once

#include "Function.hpp"
#include "ptrint.h"

class C_cluster_522D20 {
public:
    PTRINT* field_0;              // +0x00 record pointer array
    int* field_4;                 // +0x04 per-record size array
    int field_8;                  // +0x08 entry count
    int field_c;                  // +0x0C capacity
    PTRINT field_10;              // +0x10 head node
    int field_14;                 // +0x14 current bucket, -1 when unset
    int field_18;                 // +0x18 bucket offset
    int field_1c;                 // +0x1C byte total
    int field_20;                 // +0x20 entry total
    int field_24;                 // +0x24 grow increment
    int field_28;                 // +0x28 record stride
    int f_2c;  // +0x2C
    int f_30;  // +0x30
    int field_34;                 // +0x34 appended counter
    int field_38;                 // +0x38 reset counter (0x522E90)
    // sizeof == 0x3C (derived TClipSpan starts at +0x3C)

    C_cluster_522D20(int a1, int a2, int a3);           // 0x522C70
    C_cluster_522D20* M_522C70(int a1, int a2, int a3); // 0x522C70 same body, named
    ~C_cluster_522D20();                                // 0x522CD0
    void Free_522CD0();                                    // 0x522CD0 same body, named
    void Grow_522D20(int a1);                              // 0x522D20
    void* Pop_522D90();                                   // 0x522D90
    void M_522E90();                                    // 0x522E90 reset
    void Hook_5DC590(int a1);                           // 0x5DC590 grow
    void M_5DCC30();                                    // 0x5DCC30
};

// The draw list (0x7407B0 object, 0x5DC3F0..0x5DCC30) on this container: the
// node pool is the base block (stride 0x50). Also viewed as ViewOverlay
// (engine-late/C_view.hpp) and V5D_List (engine-late/V5D_List.hpp).
struct TDrawRow5DC {
    char pad_00[0x10];
    int w10;                      // +0x10
    int h14;                      // +0x14
    int hx18;                     // +0x18
    int hy1c;                     // +0x1c
};

struct TDrawNode5DC {
    TDrawNode5DC* next;           // +0x00
    PTRINT f4;                       // +0x04
    int f8;                       // +0x08
    TDrawRow5DC* row;             // +0x0c
    int f10;                      // +0x10
    int x;                        // +0x14
    int y;                        // +0x18
    int flags;                    // +0x1c
    void* data;                   // +0x20
    int color;                    // +0x24
    int f28;                      // +0x28
    char b2c;                     // +0x2c
    char b2d;                     // +0x2d
    short w2e;                    // +0x2e
    union {
        struct {
            short r30, r32, r34, r36; // +0x30 bounds
            short x38, y3a;           // +0x38
            short w3c, w3e;           // +0x3c
        };
        short w30[8];             // +0x30 as x/y pairs (0x5DCA40)
    };
    union {
        struct {
            void* shape;          // +0x40
            int frame;            // +0x44
            int f48;              // +0x48
            int f4c;
        };
        short w40[8];             // +0x40 polygon points (kinds 6..8)
    };
};

class TDrawList5DC : public C_cluster_522D20 {
public:
    // +0x38 is the base's field_38
    int clip_l;                   // +0x3c
    int clip_r;                   // +0x40
    int clip_t;                   // +0x44
    int clip_b;                   // +0x48
    int nlayers;                  // +0x4c layer count (<= 0x28)
    int lay_min;                  // +0x50
    int lay_max;                  // +0x54
    TDrawNode5DC** buckets;       // +0x58
    PTRINT* arr_5c;                  // +0x5c per-layer array (nlayers + 1)
    PTRINT* arr_60;               // +0x60 last node per layer, array (nlayers + 1)
    int base;                     // +0x64
    int nbuckets;                 // +0x68
    TDrawNode5DC** list;          // +0x6c
    int cap;                      // +0x70
    int count;                    // +0x74
    short* rect;                  // +0x78

    TDrawList5DC* Init_5DC3F0(int a1, int a2, int a3, int a4, int a5, int a6);
    void Free_5DC4C0();
    void Prep_5DC550(int a, int b);
    TDrawNode5DC* Alloc_5DC620();
    void SetClip_5DC6A0(int l, int t, int r, int b);
    TDrawNode5DC* Find_5DC9D0(int id, int lo, int hi, int b);
    TDrawNode5DC* AddPrim_5DC8F0(unsigned char kind, int a2, short a3, short a4, short a5,
                                 short a6, short a7, short a8, short a9, short a10, int layer,
                                 int flags, int id);
    void Scroll_5DCA40(int dx, int dy);
    void Clear_5DCBB0();
    void Add_5DC6D0(void* data, TDrawRow5DC* row, int a3, int x, PTRINT y, int flags, int color,
                    int a8, int a9, int a10, void* shape, int frame);
};
