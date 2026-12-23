// C_cluster_5502B0 — AI build lists. Two list objects share the 0x40B6B0 base
// layout (embedded sentinel node, nodes chained through +0x6C):
//   T5502B0List — the AI player's +0x104 object (rule-engine context
//     0x741F64): sentinel +0xF0, AI player back pointer +0x5C0.
//   T6296A0List — the AI player's +0x1030 object (TribeConstructionAIModule, ctor 0x550900):
//     sentinel +0xF4, AI player back pointer +0x314.
// Views only (guest layout, bodies are guest-only).
#pragma once
#include "ptrint.h"

#include "Function.hpp"

#include "ui/C_vt621200.hpp"   // folded: T5502B0Type, T5502B0UType
// The unit object handed to the lists (type +0x08, tile position +0x38/+0x3C).
struct T5502B0Unit {
    PTRINT f0;
    int id_4;                     // +0x04
    NPAD(8, 4)
    RGE_Master_Static_Object* type_8;          // +0x08
    char pad_0c[PAD(0x38 - 0x0c, 72)];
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
    int M_40B640();
    void SetInt_40A3A0(int v);
    void SetInt_40A3B0(int v);
    void SetInt_40A3C0(int v);
    void Inc_40A410();
    void SetInt_40B660(int v);
    int Key_47D9F0();
    int Id_47DA00();
    int Type_48F970();
    void SetUnit_5BFB20(PTRINT id);
    void SetInt_40B650(int v);
    void Inc_40B670();
    void SetInt_43A090(int v);
    char pad_00[PAD(0x6c, 116)];
    T5502B0Node* next_6c;         // +0x6C
};
#define V5502B0(n) virtual void v5502b0_##n();
class T5502B0Info { public: int M_5605B0(T5502B0Unit* u); void M_565100(int type, int x, int y, int a); void NoteObject_55FF90(PTRINT v, int a); void Update_5652C0(int type, int x, int y, char c); class T551330Node* Dock_55F200(PTRINT a, float x, float y, int b, int c); };
class T5502B0Diplo {
public:
    V5502B0(00) V5502B0(01) V5502B0(02) V5502B0(03) V5502B0(04) V5502B0(05) V5502B0(06)
    virtual int Ally_1c(int player);              // +0x1C
    char pad_04[0x74 - 4];
    class RGE_Master_Static_Object** types_74;               // +0x74 unit types (kind byte +4)
    char pad_78[PAD(0x9c - 0x78, 72)];
    int id_9c;                                    // +0x9C
};
class T5502B0Stats { public: void Dropsite_582B90(PTRINT v); void MoveBeside_5754B0(int key, float x0, float y0, float x1, float y1); };
// The AI player as seen from the lists.
struct T5502B0Ai {
    char pad_00[PAD(0xf0, 256)];
    T5502B0Diplo* diplo_f0;                       // +0xF0
    char pad_f4[PAD(0x1030 - 0xf4, 3960)];
    char list_1030[PAD(0x1658 - 0x1030, 1688)];              // +0x1030 T6296A0List
    char info_1658[PAD(0x40e4 - 0x1658, 11160)];              // +0x1658 info (C_cluster_55FA40)
    char stats_40e4[PAD(0x4e14 - 0x40e4, 3536)];             // +0x40E4
    int f4e14;                                    // +0x4E14
    int f4e18;                                    // +0x4E18 type 0x114 placed
    PTRINT M_410F20(PTRINT key);
    void M_56BC40(int v);
    int M_56BC60(int v);
};
class T5502B0Player {
public:
    V5502B0(00) V5502B0(01) V5502B0(02) V5502B0(03) V5502B0(04) V5502B0(05) V5502B0(06)
    virtual int Ally_1c(int player);              // +0x1C
    int Active_48F970();
    char pad_04[PAD(0x1068 - 4, 4448)];
    char* ai_1068;                                // +0x1068
};
class T6296A0List {
public:
    char pad_00[PAD(0xf0, 256)];
    int f_f0;                     // +0xF0
    T5502B0Node sentinel_f4;      // +0xF4 (head = +0x160)
    char pad_164[PAD(0x174 - 0x164, 24)];
    int count_174;                // +0x174 second list: count
    T5502B0Node sentinel_178;     // +0x178 second list (head = +0x1E4)
    class T551330Node* tail_1e8;  // +0x1E8 second list tail (sentinel prev)
    char pad_1ec[PAD(0x2fc - 0x1ec, 276)];
    float f2fc;                   // +0x2FC
    float f300;                   // +0x300
    char pad_304[4];
    int f308;                     // +0x308
    int f30c;                     // +0x30C
    int f310;                     // +0x310 last error
    T5502B0Ai* ai_314;            // +0x314
    int M_5509A0(T5502B0Node* u);
    void Line_550B60(class T550B60Obj* o, int x0, int y0, int x1, int y1, int* out);
    void UnitPlaced_5513B0(T5502B0Unit* u, int a);
    class T551330Node* AddNode_551330(PTRINT a);
    T5502B0Node* Find_40C8E0(float x, float y);
    T5502B0Node* M_550C70(T5502B0Node* u, int a2, PTRINT a3, int a4, int a5);
    T5502B0Node* Lower_551450(T5502B0Node* a, T5502B0Node* b);
};
// A node with its back link (+0x70), as linked into the +0x178 list.
class T551330Node : public T5502B0Node {
public:
    T5502B0Node* prev_70;         // +0x70
};
class T5502B0List {
public:
    char pad_00[PAD(0xf0, 256)];
    T5502B0Node sentinel_f0;      // +0xF0 (head = +0x15C)
    char pad_160[PAD(0x2a9 - 0x160, 333)];
    char name_2a9[0x40];          // +0x2A9
    char pad_2e9[0x5ac - 0x2e9];
    int id_5ac;                   // +0x5AC
    char pad_5b0[PAD(0x5c0 - 0x5b0, 28)];
    T5502B0Ai* ai_5c0;            // +0x5C0
    int counts_5c4[(0xf24 - 0x5c4) / 4]; // +0x5C4 per-type counts
    int count_f24;                // +0xF24
    int UnitCreated_5502B0(T5502B0Unit* u, int flag);
    int BindUnit_550380(T5502B0Unit* u, int key);
    int RemoveNode_550560(int key);
    T5502B0Node* Find_40B480(PTRINT id);
    int M_550600(int kind, int key, int a3, float x, float y, PTRINT id, int a7);
    int Add_550870(int type, int arg);
    int Add_40B1A0(T5502B0Diplo* p, int type, int a, int b, int c, int arg);
    int Get_5508F0(int index);    // counts_5c4[index]
};
