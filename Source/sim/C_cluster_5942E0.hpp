// C_cluster_5942E0 — sim-region cluster anchored at 0x5942E0. It owns the
// three linear table searches 0x595380/0x5953D0/0x595420 over different
// strides; the count bytes and base pointers sit at +0/+4, +8/+C and +10/+14.
#pragma once
#include "ptrint.h"

#include "Function.hpp"

struct S595380Rec {            // 0x90-byte row (search 0x595380)
    int field_0;                    // +0x00
    int f4;                         // +0x04 (0x593BD0 case 1)
    char pad_08[4];
    unsigned char count_c;          // +0x0C 0x88-table ids (0x594E90)
    char pad_0d[3];
    int* list_10;                   // +0x10
    unsigned char count_14;         // +0x14 0x7C-table ids (0x594A60)
    char pad_15[3];
    int* list_18;                   // +0x18
    unsigned char count_1c;         // +0x1C 0x84-table ids (0x594790)
    char pad_1d[3];
    int* list_20;                   // +0x20
    char pad_24[0x78 - 0x24];
    unsigned char b78;              // +0x78 (cleared by 0x5945E0)
    unsigned char b79[10];          // +0x79
    unsigned char b83[10];          // +0x83
    unsigned char b8d;              // +0x8D
    char pad_8e[2];
};

struct S5953D0Rec {            // 0x88-byte row (search 0x5953D0)
    int field_0;                    // +0x00
    char pad_04[4];
    int f8;                         // +0x08 (0x593BD0 case 2)
    int fc;                         // +0x0C
    unsigned char count_10;         // +0x10 prerequisite count (TechHelp 0x456540)
    char pad_11[3];
    int* list_14;                   // +0x14 prerequisite ids
    unsigned char count_18;         // +0x18 0x7C-table ids (0x594D20)
    char pad_19[3];
    int* list_1c;                   // +0x1C
    unsigned char count_20;         // +0x20 0x84-table ids (0x594D20)
    char pad_21[3];
    int* list_24;                   // +0x24
    unsigned char nReq_28;          // +0x28 requirement count (0x5942E0)
    char pad_29[3];
    int reqId_2c[10];               // +0x2C requirement ids
    int reqKind_54[10];             // +0x54 requirement table (0..3)
    unsigned char b7c;              // +0x7C
    unsigned char b7d[5];           // +0x7D per 0x90-row link counts (0x594D20)
    unsigned char b82[5];           // +0x82
    char pad_87;
};

class S595420 {
public:
    int field_0;                    // +0x00
    char pad_04[4];
    int f8;                         // +0x08 (0x593BD0 case 3)
    int fc;                         // +0x0C
    int f10;                        // +0x10 (0x595540)
    int f14;                        // +0x14
    unsigned char count_18;         // +0x18 child count (TechHelp 0x456B60)
    char pad_19[3];
    int* list_1c;                   // +0x1C child ids
    unsigned char nReq_20;          // +0x20 requirement count (0x5942E0)
    char pad_21[3];
    int reqId_24[10];               // +0x24 requirement ids
    int reqKind_4c[10];             // +0x4C requirement table (0..3)
    int f74;                        // +0x74 depth (0x594CD0)
    int f78;                        // +0x78 depth (0x594C40)
};

struct S595470Rec {            // 0x84-byte row (search 0x595470)
    int field_0;                    // +0x00
    int f4;                         // +0x04 (0x593BD0 case 4)
    int f8;                         // +0x08 (0x456FD0: node-B t20c)
    int fc;                         // +0x0C
    char pad_10[4];
    int* list_14;                   // +0x14 (freed by 0x592960)
    char pad_18[4];
    int* list_1c;                   // +0x1C (freed by 0x592960)
    unsigned char count_20;         // +0x20 child ids
    char pad_21[3];
    int* list_24;                   // +0x24
    unsigned char nReq_28;          // +0x28 requirement count (0x5942E0)
    char pad_29[3];
    int reqId_2c[10];               // +0x2C requirement ids
    int reqKind_54[10];             // +0x54 requirement table (0..3)
    int f7c;                        // +0x7C depth (0x594A10)
    int f80;                        // +0x80 depth (0x594970)
};

struct T595600Out {             // requirement link list (0x595600/0x595780/0x5958F0)
    unsigned char count_0;          // +0x00
    char pad_01[3];
    int id_4[10];                   // +0x04 row ids
    int kind_2c[10];                // +0x2C row kinds (1..3)
};

class C_cluster_5942E0 {
public:
    unsigned char count_0;          // +0x00
    char pad_01[3];
    S595380Rec* arr_4;              // +0x04
    unsigned char count_8;          // +0x08
    char pad_09[3];
    S5953D0Rec* arr_c;              // +0x0C
    unsigned char count_10;         // +0x10
    char pad_11[3];
    S595420* arr_14;                // +0x14
    unsigned char count_18;         // +0x18
    char pad_19[3];
    S595470Rec* arr_1c;             // +0x1C
    int f20;                        // +0x20
    int civ_24;                     // +0x24 (0x594E10: 11 gets one more)
    int n_28;                       // +0x28 running depth (0x594930)

    S595380Rec* Find_595380(int a1);
    S5953D0Rec* Find_5953D0(int a1);
    int Column_594E10(S5953D0Rec* rec);  // used by TechHelp 0x456360
    int M_595500(S5953D0Rec* rec);  // used by TechHelp 0x456540/0x456650
    int M_595580(S5953D0Rec* rec);  // used by TechHelp 0x456540
    int M_5954C0(S595420* rec);     // used by TechHelp 0x456B60
    int Count_595540(S595420* rec);     // used by TechHelp 0x456B60
    S595420* Find_595420(int a1);
    S595470Rec* Find_595470(int a1);
    int Set_593BD0(int k, int id, int value);
    int Update_5942E0();
    int Layout_594060();
    void Free_592960();
    void Clear_5945E0();
    void SetAll_5946C0(int v, int keep);
    void Apply_5940C0(void* player);   // 0x5940C0 apply a player's researched techs
    int Count_595A20();
    int Links_594790(S595380Rec* row);
    int Link_594820(S595470Rec* r, S595380Rec* row);
    PTRINT Root_594930(S595470Rec* r);
    int Mark_594970(S595470Rec* r, int key, int depth);
    PTRINT Chain_594A10(S595470Rec* r, int depth);
    int Links_594A60(S595380Rec* row);
    int Link_594B00(S595420* r, S595380Rec* row);
    PTRINT Root_594C00(S595420* r);
    int Mark_594C40(S595420* r, int key, int depth);
    PTRINT Chain_594CD0(S595420* r, int depth);
    int Count_594D20(S5953D0Rec* t);
    PTRINT SetFlag_594E70(PTRINT object);
    int Links_594E90(S595380Rec* row);
    int Link_594F20(S5953D0Rec* t, S595380Rec* row);
    int Mark_594FC0(S5953D0Rec* t, int key, int depth);
    int Place_595060(S5953D0Rec* t);
    int Count_595560(S595470Rec* rec);
    int M_5955C0(S595470Rec* r);    // first child id (body: sim/free_sim.cpp sub_5955C0)
    int M_5955E0(S595420* r);       // first child id (body: sim/free_sim.cpp sub_5955E0)
    int Deps_595600(T595600Out* out, S595420* t);
    int Deps_595780(T595600Out* out, S595470Rec* t);
    int Deps_5958F0(T595600Out* out, S5953D0Rec* t);
};
