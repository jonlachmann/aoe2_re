// C_vt620A64 — vtable class 0x620A64 (skeleton: Source/skeleton/gfx/
// C_vt620A64_620A64.h holds all 43 slots and lifted methods).
// This TU carries the 26 byte-verified methods. Only the virtual slots needed
// by 0x4886F0 (+0x28 and +0x4C) are declared here; the rest stay in the
// evidence skeleton. The +0x64/+0x70 regions are 3-int subobjects (Three46).
#pragma once

#include "Function.hpp"
#include "crt/Three46.hpp"
#include "C_cluster_46A700.hpp"   // S46A260 per-rank group list (+0x174)
#include "C_cluster_469570.hpp"   // formation path list (+0x130)

class C_cluster_465B10;           // formation layout (gfx/C_cluster_465B10.hpp)
class C_vt61CE24;                 // unit
class Vector3;
struct TFormSaved;
struct TUGRec;                    // 0x30-byte per-unit record (C_vt620A64.cpp)

// +0x370 list node / sentinel: next pointer at +0x1C.
struct TUGNode {
    int type_00;                  // +0x00 (0x2712 = re-lay the formation)
    int field_04;                 // +0x04
    int arg_08;                   // +0x08
    Three46 pos_0c;               // +0x0C
    unsigned time_18;             // +0x18 world time it fires
    TUGNode* next_1c;             // +0x1C
    TUGNode* prev_20;             // +0x20
};

class C_vt620A64 {
public:
    virtual void slot_00();
    virtual Vector3* Pos_04();            // +0x04 0x46A900: &pos_04
    virtual void SetGoal_08(Vector3 p);   // +0x08
    virtual Vector3* Dir_0C();            // +0x0C 0x46A940: &dir_10
    virtual void slot_04();
    virtual void slot_05();
    virtual void Face_18(Vector3 dir, Vector3 up, int a3);   // +0x18
    virtual void slot_07();
    virtual void slot_08();
    virtual void slot_09();
    virtual void Vat_28(int v);
    virtual void SetPathZ_2C(float v);    // +0x2C 0x46A9C0 (path_z_B0)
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
    virtual int Done_488680();        // +0x78 0x488680
    int M_4886C0();                   // 0x4886C0 head order (+0xA8 +0x1C) is 1 or 2
    virtual void slot_31();
    virtual void slot_32();
    virtual void slot_33();
    virtual void slot_34();
    virtual void Reached_8C(Vector3* p);   // +0x8C (end point of the order's path)
    virtual void slot_36();
    virtual int Check_94(int a);  // +0x94 0x46AAD0
    virtual void Set_98(int a, int b);  // +0x98
    virtual void slot_39();
    virtual void Save_46E8B0(int fd);   // +0xA0 0x46E8B0
    virtual void Load_46ECF0(int fd);   // +0xA4 0x46ECF0
    virtual int Update_46B270();      // +0xA8 0x46B270 per-tick group update

    float pos_04[3];              // +0x04 group position (Ref_46A900)
    Three46 dir_10;               // +0x10 heading (Ref_46A940)
    char pad_1c[0x34 - 0x1c];
    Three46 pos_34;               // +0x34 position (set with +0x04 by 0x46A910)
    Three46 vec_40;               // +0x40
    Three46 vec_4c;               // +0x4C
    Three46 vec_58;               // +0x58
    Three46 field_64;             // +0x64
    Three46 field_70;             // +0x70
    char pad_7C[0x94 - 0x7C];
    float field_94;               // +0x94
    float field_98;               // +0x98
    float field_9C;               // +0x9C
    float period_A0;               // +0xA0 (0x488640)
    float rate_A4;               // +0xA4 2pi / +0xA0
    struct TUGA8* orders_A8;       // +0xA8 (+0x10 passed to the 0x43FAC0 planner)
    int mask_AC;                 // +0xAC
    float path_z_B0;              // +0xB0 (passed to unit 0x48F490)
    int field_B4;                 // +0xB4
    C_vt61CE24* nearest_B8;       // +0xB8 member closest to +0x04 (0x472840)
    char pad_BC[0xC4 - 0xBC];
    int id_C4;                    // +0xC4 world group id (0x46AE40, set by 0x5E5CF0)
    int player_C8;                 // +0xC8 passed to 0x4A7720 (path flags)
    int stance_CC;                 // +0xCC stance (0x46AE50)
    int count_D0;                 // +0xD0 unit count
    int cap_D4;                   // +0xD4 capacity of the three arrays below
    int* ids_D8;                  // +0xD8 unit ids
    TUGRec* recs_DC;              // +0xDC per-unit 0x30-byte records
    int serial_E0;                 // +0xE0 (0x46ECF0: bumps g_669554)
    int* ids_E4;                  // +0xE4 copied id list (0x46B1B0)
    int count_E4;                 // +0xE8 its length
    C_cluster_465B10* form_EC;    // +0xEC formation layout
    C_cluster_465B10* form_F0;    // +0xF0 formation layout (current)
    int pending_F4;                 // +0xF4
    int active_stance_F8;                 // +0xF8 stance in use (0x46C910)
    unsigned int flags_FC;        // +0xFC state bits (0x620960.. masks)
    Three46 goal_100;             // +0x100 goal point (0x46D390)
    union { int field_10C; float centre_y_10C; };   // +0x10C waypoint y (0x46E1B0; /n by 0x46CE10)
    union { int field_110; float radius_max_110; }; // +0x110 largest member radius (0x46CE10)
    union { int field_114; float radius_min_114; }; // +0x114 smallest member radius
    union { int field_118; float spacing_118; };    // +0x118 2 * largest radius
    float attack_range_11C;              // +0x11C default attack range (0x46E2D0)
    union { int field_120; float range_min_pos_120; }; // +0x120 smallest positive range
    union { int field_124; float range_max_124; };  // +0x124 largest member range (slot +0x128)
    union { int field_128; float range_min_pos_128; }; // +0x128 smallest positive range (again)
    union { int field_12C; float width_12C; };      // +0x12C 2 * (radius sum + largest radius)
    C_cluster_469570 path_130;    // +0x130 formation path (0x44 bytes)
    S46A260 ranks_174;            // +0x174 per-rank groups (0x1BC bytes, ends at +0x330)
    Three46* arr_330;             // +0x330 12-byte entries
    int count_334;                // +0x334
    int cap_338;                  // +0x338
    int order_33C;                // +0x33C current order (0x2713 = attack-move)
    int saved_340[3];             // +0x340 TFormSaved {count, ?, recs} filled by 0x43FAC0
    int target_34C;               // +0x34C target object id
    int field_350;                // +0x350
    float pos_354[3];             // +0x354 target point
    float range_360;              // +0x360 order range
    float target_radius_364;              // +0x364 target footprint radius (0x46E6D0)
    int field_368;                // +0x368
    unsigned int timer_36C;       // +0x36C (sound/idle timer, rand()%750)
    TUGNode events_370;             // +0x370 list sentinel (next at +0x1C)
    int event_count_394;                // +0x394
    int selected_398;             // +0x398 a member is selected (0x46CE10)
    float field_39C;              // +0x39C (re-layout when > 6)
    float* vals_3A0;              // +0x3A0 per-unit floats (+inf = unset)
    int responder_count_3A4;                // +0x3A4
    int responders_3A8[4];        // +0x3A8 id list (0x46F770, at most 4)
    int targets_3B8[50];          // +0x3B8 members' target candidates (0x417040, 0x46CE10)
    int target_count_480;         // +0x480

    C_vt620A64* Ref_46A900();
    void SetPos_46A910(Three46 v);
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
    int Check_46AAD0(int bit);
    void SetBit_46AB00(int bit, int on);
    void SetInt_46AB60(int v);
    void SetId_46AE40(int v);
    void SetStance_46AE50(int v);
    void Vote_46B080();
    int SetIds_46B1B0(int* ids, int n);
    int Drop_46B230(int id);
    void DebugDraw_46BC20();
    void Refresh_46CE10(char force);   // 0x46CE10 recompute the group statistics
    void M_46D7B0(float k);
    void M_4701F0(int id, int i, struct TFormSlot* s);
    int AttackStep_4712D0(int* done);   // 0x4712D0 per-tick attack step
    void Sort_46FCC0(int* ids, int n);   // 0x46FCC0 ids by distance to +0x04 -> 0x66D9C8 count, 0x66D9CC ids
    int M_46BB90();
    void PushPath_46BBB0();
    void M_488900();
    int Has_46C0C0(int id);
    int SlotIs3_46C0E0(int id);
    int AllMovable_46C130();
    int Pick_46C1B0(Vector3* pos, int rank, int cls, int* excl, int n);
    int Pick_46C330(Vector3* pos, int rank, int* excl, int n, C_cluster_465B10* f, int lim);
    int CanJoin_46C4B0(int id);
    int RecId_46C530(int id);
    int RecField8_46C690(int id);
    Vector3 RecPos_46C6C0(int id);
    int Clear_46C730(int i);
    int* Count_46C750(int i);
    int InRange_46C770(int id, int targetId);
    void AdoptStance_46C910(int stance);
    void ClearStance_46C950();
    void M_46C980(int stance);
    int FormType_46CDF0();
    void GoNearest_46D390();
    void FaceMembers_46D500();
    void GoAhead_46D640(float k);
    int AddWaypoint_46E1B0(float x, float z);
    int Reset_46E290();
    int Index_472440(int id);
    void M_46AED0(int a1, int stance);
    void M_472970(int a);
    void FillInf_472A70();
    void HaltMembers_470D00();
    void Disband_46BF90();
    int CheckDone_470DA0(int* done);
    int Step_470EA0(int* done);
    int M_46DEF0(C_vt61CE24* t, float x, float z, float r, int a5);
    int M_46E2D0(C_vt61CE24* t, float x, float z);
    int M_46FE80(int order, C_vt61CE24* t, float x, float z, float flag);
    int Order_46DCE0(C_vt61CE24* t, float x, float z);
    int Attack_471A90(int* done);
    void Reset_471BE0();
    void StopDropped_471C30();
    void Path_471CB0();
    void Order_471E30(int* ids, int n, int targetId, int remove);
    void Order_471F60(TFormSaved* L, int* ids, int n);
    void MoveToSlots_472170(C_cluster_465B10* f, int mode, int targetId, int* ids, int n);
    void HandOver_472380(C_vt61CE24* target);
    void PickResponders_46F7B0(C_vt61CE24* target);
    int Grow_472470(int n);
    int Grow_472700(int n);
    void ClearList_4727D0();
    int Remove_46BE70(int id);
    int Place_46C560(int id, int a2, int a3, Vector3 pos, float a5, float a6);
    int Regroup_46E470();
    int DropTarget_46E620(int a);
    int Order_46E6D0(int order, C_vt61CE24* target, float x, float z, float range);
    int IsIdle_46E810(int mode);
    struct TUG4887C0* CurPath_4887C0();
    int M_46E890();
    int IsResponder_46F770(int id);
    void Load_46F530(int fd);
    void Attack_46FA60(int a1, int busy, int targetId, int a4, int a5);
    void FireEvents_46FB80();
    void SortNear_46FCC0(int* ids, int n);
    int AddEvent_46FC10(int type, int a2, int a3, Three46* pos, unsigned time);
    void SetFormation_46FDE0(TFormSaved* L);
    void M_48A010(int a);
    void RandTimer_472820();
    void Nearest_472840();
    int Add_46BCE0(int id, int a);
    int SetRadii_4885E0(float a, float b);
    void SetPeriod_488640(float v);
    void ResetOrder_488710();
    int Tick_488850(int a, int b);
    int M_488930(int a, int b);         // 0x488930 per-tick path following of the +0xA8 orders
    Vector3 Advance_489C60(Vector3* p, Vector3* dir, float dt);
    int Dir_489CD0(Vector3* from, Vector3* to, Vector3* out);
    float Turn_489D40(Vector3* a1, Vector3* a2, float a3, int clamp);
    int Side_489DD0(Vector3* a1, Vector3* a2, Vector3* a3, int unused);
    float Integrate_489EE0(float x, float rate, float dt, float* pos);
    void RotA_489EF0(float a);
    void RotC_489F50(float a);
    void RotB_489FB0(float a);
    void M_4886F0();
    void PopOrders_488730();
    int PathDone_488800();
    C_vt620A64* D_46AB70(int flags);   // 0x46AB70 scalar deleting dtor
};
