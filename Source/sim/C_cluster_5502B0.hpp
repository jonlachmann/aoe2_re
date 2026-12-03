// C_cluster_5502B0 — AI build lists. Two list objects share the 0x40B6B0 base
// layout (embedded sentinel node, nodes chained through +0x6C):
//   T5502B0List — the AI player's +0x104 object (rule-engine context
//     0x741F64): sentinel +0xF0, AI player back pointer +0x5C0.
//   T6296A0List — the AI player's +0x1030 object (C_vt6296A0, ctor 0x550900):
//     sentinel +0xF4, AI player back pointer +0x314.
// Views only (guest layout, bodies are guest-only).
#pragma once

#include "Function.hpp"

struct T5502B0Type { char pad_00[0x10]; short id_10; };
// The unit object handed to the lists (type +0x08, tile position +0x38/+0x3C).
struct T5502B0Unit {
    int f0;
    int id_4;                     // +0x04
    T5502B0Type* type_8;          // +0x08
    char pad_0c[0x38 - 0x0c];
    float x_38;                   // +0x38
    float y_3c;                   // +0x3C
};
// A build-list node (0x40A0xx/0x40A3xx accessors).
class T5502B0Node {
public:
    float X_40A0E0();
    float Y_40A0F0();
    char* Name_40A0D0();
    float X_40A110();
    float Y_40A120();
    int M_40A310();
    int M_40A330();
    int M_40B630();
    void M_40A3A0(int v);
    void M_40A3B0(int v);
    void M_40A3C0(int v);
    void M_40A410();
    void M_40B660(int v);
    int Key_47D9F0();
    int Id_47DA00();
    int Type_48F970();
    void SetUnit_5BFB20(int id);
    char pad_00[0x6c];
    T5502B0Node* next_6c;         // +0x6C
};
#define V5502B0(n) virtual void v5502b0_##n();
class T5502B0Info { public: int M_5605B0(T5502B0Unit* u); void M_565100(int type, int x, int y, int a); void M_55FF90(int v, int a); };
class T5502B0Diplo {
public:
    V5502B0(00) V5502B0(01) V5502B0(02) V5502B0(03) V5502B0(04) V5502B0(05) V5502B0(06)
    virtual int Ally_1c(int player);              // +0x1C
    char pad_04[0x9c - 4];
    int id_9c;                                    // +0x9C
};
class T5502B0Stats { public: void M_582B90(int v); };
// The AI player as seen from the lists.
struct T5502B0Ai {
    char pad_00[0xf0];
    T5502B0Diplo* diplo_f0;                       // +0xF0
    char pad_f4[0x1030 - 0xf4];
    char list_1030[0x1658 - 0x1030];              // +0x1030 T6296A0List
    char info_1658[0x40e4 - 0x1658];              // +0x1658 info (C_cluster_55FA40)
    char stats_40e4[0x4e18 - 0x40e4];             // +0x40E4
    int f4e18;                                    // +0x4E18 type 0x114 placed
    int M_410F20(int key);
};
class T5502B0Player {
public:
    V5502B0(00) V5502B0(01) V5502B0(02) V5502B0(03) V5502B0(04) V5502B0(05) V5502B0(06)
    virtual int Ally_1c(int player);              // +0x1C
    int Active_48F970();
    char pad_04[0x1068 - 4];
    char* ai_1068;                                // +0x1068
};
class T6296A0List {
public:
    char pad_00[0xf0];
    int f_f0;                     // +0xF0
    T5502B0Node sentinel_f4;      // +0xF4 (head = +0x160)
    char pad_164[0x2fc - 0x164];
    float f2fc;                   // +0x2FC
    float f300;                   // +0x300
    char pad_304[4];
    int f308;                     // +0x308
    int f30c;                     // +0x30C
    char pad_310[4];
    T5502B0Ai* ai_314;            // +0x314
    int M_5509A0(T5502B0Node* u);
    void Line_550B60(class T550B60Obj* o, int x0, int y0, int x1, int y1, int* out);
    void M_5513B0(T5502B0Unit* u, int a);
};
class T5502B0List {
public:
    char pad_00[0xf0];
    T5502B0Node sentinel_f0;      // +0xF0 (head = +0x15C)
    char pad_160[0x2a9 - 0x160];
    char name_2a9[0x40];          // +0x2A9
    char pad_2e9[0x5ac - 0x2e9];
    int id_5ac;                   // +0x5AC
    char pad_5b0[0x5c0 - 0x5b0];
    T5502B0Ai* ai_5c0;            // +0x5C0
    int counts_5c4[(0xf24 - 0x5c4) / 4]; // +0x5C4 per-type counts
    int count_f24;                // +0xF24
    void Remove_40B3B0(T5502B0Node* n);
    int M_5502B0(T5502B0Unit* u, int flag);
    int M_550380(T5502B0Unit* u, int key);
    int M_550560(int key);
};
