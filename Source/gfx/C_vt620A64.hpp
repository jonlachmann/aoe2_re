// C_vt620A64 — vtable class 0x620A64 (skeleton: Source/skeleton/gfx/
// C_vt620A64_620A64.h holds all 43 slots and lifted methods).
// This TU carries the 26 byte-verified methods. Only the virtual slots needed
// by 0x4886F0 (+0x28 and +0x4C) are declared here; the rest stay in the
// evidence skeleton. The +0x64/+0x70 regions are 3-int subobjects (Three46).
#pragma once

#include "Function.hpp"
#include "crt/Three46.hpp"
#include "C_cluster_46A700.hpp"   // S46A260 per-rank group list (+0x174)

class C_cluster_465B10;           // formation layout (gfx/C_cluster_465B10.hpp)
class C_vt61CE24;                 // unit
class Vector3;
struct TFormSaved;
struct TUGRec;                    // 0x30-byte per-unit record (C_vt620A64.cpp)

// +0x370 list node / sentinel: next pointer at +0x1C.
struct TUGNode {
    char pad_00[0x1c];
    TUGNode* next_1c;             // +0x1C
};

class C_vt620A64 {
public:
    virtual void slot_00();
    virtual void slot_01();
    virtual void slot_02();
    virtual void slot_03();
    virtual void slot_04();
    virtual void slot_05();
    virtual void slot_06();
    virtual void slot_07();
    virtual void slot_08();
    virtual void slot_09();
    virtual void Vat_28(int v);
    virtual void slot_11();
    virtual void slot_12();
    virtual void slot_13();
    virtual void slot_14();
    virtual void slot_15();
    virtual void slot_16();
    virtual void slot_17();
    virtual void slot_18();
    virtual void Vat_4c(int v);
    virtual void slot_20();
    virtual void slot_21();
    virtual void slot_22();
    virtual void slot_23();
    virtual void slot_24();
    virtual void slot_25();
    virtual void slot_26();
    virtual void slot_27();
    virtual void slot_28();
    virtual void slot_29();
    virtual int Done_78();        // +0x78 0x488680
    virtual void slot_31();
    virtual void slot_32();
    virtual void slot_33();
    virtual void slot_34();
    virtual void slot_35();
    virtual void slot_36();
    virtual int Check_94(int a);  // +0x94 0x46AAD0

    float pos_04[3];              // +0x04 group position (Ref_46A900)
    char pad_10[0x64 - 0x10];
    Three46 field_64;             // +0x64
    Three46 field_70;             // +0x70
    char pad_7C[0x94 - 0x7C];
    float field_94;               // +0x94
    float field_98;               // +0x98
    float field_9C;               // +0x9C
    char pad_A0[0xA8 - 0xA0];
    struct TUGA8* field_A8;       // +0xA8 (+0x10 passed to the 0x43FAC0 planner)
    int field_AC;                 // +0xAC
    int field_B0;                 // +0xB0
    int field_B4;                 // +0xB4
    char pad_B8[0xC4 - 0xB8];
    int id_C4;                    // +0xC4 world group id (0x46AE40, set by 0x5E5CF0)
    int field_C8;                 // +0xC8 passed to 0x4A7720 (path flags)
    int field_CC;                 // +0xCC stance (0x46AE50)
    int count_D0;                 // +0xD0 unit count
    int cap_D4;                   // +0xD4 capacity of the three arrays below
    int* ids_D8;                  // +0xD8 unit ids
    TUGRec* recs_DC;              // +0xDC per-unit 0x30-byte records
    char pad_E0[0xE4 - 0xE0];
    int* ids_E4;                  // +0xE4 copied id list (0x46B1B0)
    int count_E4;                 // +0xE8 its length
    C_cluster_465B10* form_EC;    // +0xEC formation layout
    C_cluster_465B10* form_F0;    // +0xF0 formation layout (current)
    int field_F4;                 // +0xF4
    char pad_F8[0xFC - 0xF8];
    unsigned int flags_FC;        // +0xFC state bits (0x620960.. masks)
    char pad_100[0x174 - 0x100];
    S46A260 ranks_174;            // +0x174 per-rank groups (0x1BC bytes, ends at +0x330)
    Three46* arr_330;             // +0x330 12-byte entries
    int count_334;                // +0x334
    int cap_338;                  // +0x338
    int field_33C;                // +0x33C current order (0x2713 = attack-move)
    int saved_340[3];             // +0x340 TFormSaved {count, ?, recs} filled by 0x43FAC0
    int target_34C;               // +0x34C target object id
    int field_350;                // +0x350
    float pos_354[3];             // +0x354 target point
    float range_360;              // +0x360 order range
    int field_364;                // +0x364
    char pad_368[0x36C - 0x368];
    unsigned int field_36C;       // +0x36C (sound/idle timer, rand()%750)
    TUGNode list_370;             // +0x370 list sentinel (next at +0x1C)
    char pad_390[0x394 - 0x390];
    int count_394;                // +0x394
    char pad_398[0x3A0 - 0x398];
    float* vals_3A0;              // +0x3A0 per-unit floats (+inf = unset)

    C_vt620A64* Ref_46A900();
    C_vt620A64* Ref_46A940();
    C_vt620A64* Ref_46A950();
    C_vt620A64* Ref_46A960();
    C_vt620A64* Ref_46A970();
    void Copy_46A980(Three46* src);
    float Get_46A9A0();
    void SetInt_46A9B0(int v);
    void SetInt_46A9C0(int v);
    float Get_46A9D0();
    void SetInt_46A9E0(int v);
    float Get_46A9F0();
    void SetInt_46AA00(int v);
    C_vt620A64* Ref_46AA10();
    void Copy_46AA20(Three46* src);
    float Get_46AA40();
    void SetInt_46AA50(int v);
    float Get_46AA60();
    void SetInt_46AA70(int v);
    float Get_46AA80();
    void SetInt_46AA90(int v);
    float Get_46AAA0();
    float Get_46AAB0();
    float Get_46AAC0();
    void SetInt_46AB60(int v);
    void SetId_46AE40(int v);
    void SetStance_46AE50(int v);
    void Vote_46B080();
    int SetIds_46B1B0(int* ids, int n);
    int Clear_46C730(int i);
    int* Count_46C750(int i);
    void M_46C910(int stance);
    void M_46C950();
    int FormType_46CDF0();
    int M_470DA0(int* done);
    int Step_470EA0(int* done);
    void M_46DEF0(int a1, float x, float z, float r, int a5);
    void M_46E2D0(C_vt61CE24* t, float x, float z);
    int Attack_471A90(int* done);
    void Reset_471BE0();
    void M_471C30();
    void Path_471CB0();
    void Order_471E30(int* ids, int n, int targetId, int remove);
    void Order_471F60(TFormSaved* L, int* ids, int n);
    void M_472170(C_cluster_465B10* f, int mode, int targetId, int* ids, int n);
    void M_472380(C_vt61CE24* target);
    int Grow_472470(int n);
    int Grow_472700(int n);
    void ClearList_4727D0();
    void Remove_46BE70(int id);
    void Place_46C560(int id, int a2, int a3, Vector3 pos, int a5, int a6);
    int M_46F770(int id);
    void RandTimer_472820();
    void M_4886F0();
    void M_488730();
    int M_488800();
};
