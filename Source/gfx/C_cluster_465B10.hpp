// C_cluster_465B10 — unit formation layout (gfx region 0x465B10..0x469xxx).
// Slot array at +0x0C (0x48-byte records), a column x row grid (+0x14/+0x18)
// and an array of 0x14-byte TFormTable (gfx/C_cluster_465940.cpp) at +0x28.
#pragma once
#include "ptrint.h"

#include "Function.hpp"
#include "app/C_vt61CE24.hpp"   // Vector3, unit objects
#include "C_cluster_46A700.hpp"  // S46A260 per-rank group list
#include "C_cluster_469570.hpp"  // formation path (+0x130)

typedef Vector3 TFormVec;

struct TFormSlot {
    int id_00;                    // +0x00 unit id (-1 = free)
    TFormVec dir_04;              // +0x04 offset / direction
    TFormVec pos_10;              // +0x10
    TFormVec pos_1c;              // +0x1C
    int stamp_28;                 // +0x28 world +0x10 stamp
    int kind_2c;                 // +0x2C
    int field_30;                 // +0x30
    int used_34;                  // +0x34
    int rank_38;                  // +0x38 0x465770 rank
    int field_3c;                 // +0x3C
    int field_40;                 // +0x40
    int field_44;                 // +0x44
};

class TFormTable {
public:
    int count;
    int field_04;
    int* table;
    float min_0c;                 // +0x0C (0x467EB0 smallest unit 0x128 value)
    float dist_10;                // +0x10 row distance behind the group (0x4678E0)
    TFormTable();                 // 0x465900 (body: Init_465900)
    ~TFormTable();                // 0x465910 (body: Dtor_465910)
    TFormTable* Init_465900();
    void Dtor_465910();
    int Get_465920(int i);
    int Init_465940(int count, int a2);
    int Set_4659A0(int i, int v);
    void Save_4659D0(int fd);
    void Load_465A20(int fd);
    void Reset_465AE0();
};

class C_cluster_465B10;

// Unit group the formation is laid out for (+0xD0 count, +0xD8 unit ids);
// a view of the unit group RGE_Unit_Group (slots +0x04..+0x14 return its
// position and the three axis vectors).
class TFormGroup {
public:
    virtual void slot00();
    virtual const Vector3& Center_04();   // +0x04 group centre (0x46A900: &+0x04)
    virtual void slot08();
    virtual Vector3* Dir_0c();            // +0x0C heading (0x46A940: &+0x10)
    virtual Vector3* Up_10();             // +0x10 (0x46A950: &+0x1C)
    virtual Vector3* Side_14();           // +0x14 (0x46A960: &+0x28)
    char pad_004[PAD(0xd0 - 0x04, 228)];
    int count_d0;                 // +0xD0 unit count
    char pad_0d4[0xd8 - 0xd4];
    int* ids_d8;                  // +0xD8 unit ids
    char pad_0dc[PAD(0xec - 0xdc, 32)];
    C_cluster_465B10* prev_ec;    // +0xEC previous formation layout (form_EC)
    char pad_0f0[PAD(0xf4 - 0xf0, 8)];
    int field_f4;                 // +0xF4
    char pad_0f8[0xfc - 0xf8];
    unsigned flags_fc;            // +0xFC
    char pad_100[0x118 - 0x100];
    float spacing_118;            // +0x118
    char pad_11c[PAD(0x130 - 0x11c, 24)];
    C_cluster_469570 path_130;    // +0x130 formation path
    S46A260 ranks_174;            // +0x174 per-rank groups (C_cluster_469D80 nodes)
    char pad_330[PAD(0x354 - 0x330, 40)];
    Vector3 target_354;           // +0x354 order target point

    int Pick_46C1B0(TFormVec* pos, int a2, int a3, int* taken, int ntaken);
    int Pick_46C330(TFormVec* pos, int rank, int* taken, int ntaken, class C_cluster_465B10* f,
                    int a6);
};

// Saved formation (0x466730 input): count at +0, 0x28-byte records at +8.
struct TFormRec {
    int id_00;                    // +0x00
    int field_04;
    int field_08;
    Vector3 pos_0c;               // +0x0C
    Vector3 dir_18;               // +0x18
    int field_24;                 // +0x24
};
struct TFormSaved {
    int count_00;                 // +0x00
    int field_04;
    TFormRec* recs_08;            // +0x08
};

class C_cluster_465B10 {
public:
    int type_00;                  // +0x00 formation type
    int count_04;                 // +0x04 slots in use
    int cap_08;                   // +0x08 slot capacity
    TFormSlot* slots_0c;          // +0x0C
    int total_10;                 // +0x10
    int cols_14;                  // +0x14
    int rows_18;                  // +0x18
    int field_1c;                 // +0x1C
    int field_20;                 // +0x20
    int field_24;                 // +0x24
    TFormTable* tables_28;        // +0x28
    int field_2c;                 // +0x2C
    Vector3 vec_30;               // +0x30

    C_cluster_465B10* Init_465B10();
    void Clear_465B50();
    int Box_466430(TFormGroup* g);
    int Load_466730(TFormGroup* g, TFormSaved* L, PTRINT a3);
    int Build_4668F0(TFormGroup* g);
    int Loose_466B00(TFormGroup* g);
    int Build_466D00(TFormGroup* g, C_cluster_465B10* prev);  // 0x466D00
    int Layout_4678E0(TFormGroup* g, int* a2, int a3);
    int Grow_469340(int n);
    void M_467760(float a1);
    int Find_465BB0(int id);
    int Line_465BE0(TFormGroup* g, int mode, int a3, int* a4, int a5, int a6);
    void Refill_4677C0(TFormGroup* g);
    int Place_467D60(PTRINT a1, Matrix3* rot, Vector3* center, int idx, PTRINT a5, PTRINT a6, int mode);
    void MinRange_467EB0();
    void Save_467F70(int fd);
    void Load_468110(int fd);
    void SetStamp_468530(int v);
    int Resize_4694B0(int n);
    int M_4691A0(TFormGroup* g);
    int Place_468CF0(TFormGroup* g, int n, Vector3* pts, int max, Vector3* lo, Vector3* hi,
                      float spacing);
    void Reset_4670E0();
    void Assign_467110(TFormGroup* g, int* mode);
    void Assign_467310(TFormGroup* g);
    void Normalize_4676F0(float len);
    void M_468560(TFormGroup* g);      // 0x468560 debug draw
    void Draw3_4688C0(TFormGroup* g);  // 0x4688C0 debug draw mode 3 (row outline)
};
