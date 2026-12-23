// UnitAIModule — unit AI (vtable 0x61D890, size 0x1A0; skeleton: Source/skeleton/app/
// C_vt61D890_61D890.h holds all slots and lifted methods). The layout and slot
// signatures come from the former TU-local view S413AI; WIP bodies 0x412C30,
// 0x417A40 and 0x418930 still read this object through their own views
// (S412C30AI / S417A40AI / S418930AI in app/C_vt61D890.cpp).
#pragma once
#include "ptrint.h"

#include "Function.hpp"
#include "crt/crt_callees.hpp"
#include "sim/S4199Rec.hpp"   // S4199Vec / S4199Rec (+0x60 memory ring)

class RGE_Action_Object;                // unit (RGE_Action_Object view, app/C_vt61D890.cpp)
struct S413Note;              // notify record (0x18 bytes)
struct S413Ord;               // order record (0x24 bytes)
struct S413Ent { int a; unsigned int t; };
struct S413Pos { float x, y; char pad_08[8]; };
#include "app/C_vt61CE24.hpp"   // folded: C_cluster_483790_Pt, P3_9710, Pt3_496480, S413Pt, S48BPt, S4A68C0Vec, TPt48DCD0, Vec532CD0, P43E7F0, T577F10Vec, T582250Pt, Three46, V3_531BF0
// by-value point (unit slot +0x23C result)
class TPtList_4A6E60;         // ui/C_cluster_494560.hpp


// engine: unit AI module (object at unit +0x6C)
// vtable 0x61D890 (was C_vt61D890)
class UnitAIModule {
public:

    virtual void m_0(); virtual void m_4(); virtual void m_8(); virtual void m_C();
    virtual int V_10(int id, int order, int target, int a4, float x, float y, float z, float r, int a9, int a10, int a11);   // +0x10 (0x413350)
    virtual void m_14();
    virtual int Notify_18(int caller, int recip, int type, int p1, int p2, int p3);   // +0x18
    virtual void ForwardNotify_1C(S413Note* n);   // +0x1C
    virtual void V_20(float x, float y, int f);   // +0x20
    virtual void m_24();
    virtual int V_28(int a);   // +0x28
    virtual void m_2C(); virtual void m_30(); virtual void m_34(); virtual void m_38();
    virtual int V_3C(int id, int a, int b, int c, int d, int* e);   // +0x3C
    virtual int V_40(int kind, int id, int maxv, int* out);   // +0x40 (0x415160)
    virtual int V_44(int* x, int* y, int f);   // +0x44
    virtual void __cdecl Log_4197C0(char* fmt, int val);   // +0x48
    virtual int AcceptsTarget_4C(RGE_Action_Object* o);   // +0x4C
    virtual int V_50(int type);   // +0x50
    virtual void V_54(int f);   // +0x54
    virtual int Attack_58(int id, int f);   // +0x58
    virtual int V_5C(int id);   // +0x5C
    virtual int V_60(int id, int f);   // +0x60
    virtual int V_64(int id, int f);   // +0x64
    virtual int V_68(int id, int f);   // +0x68
    virtual int V_6C(int id, int f);   // +0x6C
    virtual int V_70(int id, int f);   // +0x70
    virtual int V_74(int id, int f);   // +0x74
    virtual int V_78(int id, int f);   // +0x78
    virtual int V_7C(int x, int y, int f);   // +0x7C
    virtual int V_80(int id, int f);   // +0x80
    virtual int V_84(int f, float x, float y);   // +0x84
    virtual int V_88(float x, float y, float z, int f);   // +0x88
    virtual int V_8C(float x, float y, float z, float r, int a, int b);   // +0x8C
    virtual int V_90(int id, float range, int a);   // +0x90
    virtual void m_94();
    virtual int V_98(float x, float y, float z, int a);   // +0x98
    virtual int MoveNear_9C(float x, float y, float z, int a4, int a5);   // +0x9C (0x416360)
    virtual int Flee_A0(int a, int b);   // +0xA0
    virtual int V_A4(int id, float r, int f);   // +0xA4
    virtual int V_A8(int id, float r, int f);   // +0xA8
    virtual int V_AC(float x, float y, float r, int f);   // +0xAC
    virtual int V_B0(int id, int x, int y, int f);   // +0xB0
    virtual int V_B4(int x, int y, int f);   // +0xB4
    virtual void m_B8(); virtual void m_BC(); virtual void m_C0(); virtual void m_C4();
    virtual int V_C8(int id);   // +0xC8 (0x4175E0)
    virtual void m_CC();
    virtual int V_D0(S413Ord* o, int i);   // +0xD0
    virtual void m_D4(); virtual void m_D8(); virtual void m_DC();
    virtual int V_E0();   // +0xE0
    virtual int V_E4(int a);   // +0xE4

    UnitAIModule* DeletingDtor_411F60(int flags);
    int F_413350_413350(int a1, int a2, int a3, int a4, float a5, float a6, float a7, float a8, int a9, int a10, int a11);
    int F_413450_413450(int a1, int a2, int a3, int a4, int a5, int a6);
    void ForwardNotify_413510(S413Note* n);
    int Notify_413540(int caller, int recip, int type, int p1, int p2, int p3);
    void F_4135D0_4135D0(float x, float y, char f);
    int F_4137C0_4137C0(int a);
    int PickTarget_413810(Vector3 pt, float range, char noCur, char check, int* ids, int nids, char allTypes,
                 char keep);   // 0x413810 pick a target

    int F_413790_413790(int a);
    float F_414AD0_414AD0();
    int F_414F00_414F00(int type, int side, int state, int id, int hp, int* val);
    int FindNearbyOfClass_415160(int kind, int id, int maxv, int* out);
    int PickExploreTile_4153F0(int* outx, int* outy, int checkVisited);
    unsigned char TileVisibility_416E20(PTRINT a, int x, int y);
    int F_418880_418880(int a);   // 0x418880
    int AddVisited_4156B0(int a1, int a2);
    int WasVisited_415700(int a1, int a2);
    int F_415760_415760(int a);
    char* Name_417560(int a1);
    int F_415D90_415D90(int a1, int a2, int a3);
    int Enter_415E00(int a1, int a2);
    int UnloadAt_415E60(float a1, float a2, float a3, int a4);
    int TransportTo_415ED0(int a1, float a2, float a3);
    int Attack_415F70(int a1, int a2);
    int AttackTarget_416000(int a1, float a2, int a3);
    int UseUnit_4157E0(int a1, int a2);
    int F_415870(int a1);
    int Hunt_415920(int a1, int a2);
    int F_4159D0(int a1, int a2);
    int Heal_415A70(int a1, int a2);
    int Gather_415B10(int a1, int a2);
    int Repair_415BB0(int a1, int a2);
    int Build_415C50(int a1, int a2);
    int Trade_415CF0(int a1, int a2);
    int F_416090_416090(float x, float y, float z, float a4, int a5, int a6);
    int F_416AC0(int a1, float a2, int a3);
    int MoveToObject_416B60(int a1, float a2, int a3);
    int MoveToPoint_416BE0(float a1, float a2, float a3, int a4);
    int UseUnitAt_416C40(int a1, int a2, int a3, int a4);
    int Explore_416CB0(int a1, int a2, int a3);
    void SetTarget_416DA0(int a1, int a2, float a3, float a4, float a5);
    void SetStance_4174A0(char a1);       // 0x4174A0 stance (body in app/C_vt62A628.cpp)
    int F_416DE0(int v);
    int F_4175B0();
    void ResetTimer_416E60();
    void F_416E90_416E90(unsigned int t);
    void F_416EE0_416EE0();
    int F_4174F0_4174F0();
    int F_4175E0_4175E0(int id);
    int F_417690_417690(S413Ord* o, int idx);
    int HasOrderType_417220(int a1);
    void NotifyGroup_413580(S413Note* n);
    void CollectTargets_417040(int player, int* ids, int* count, int max);
    int Action_5BF820();           // 0x5BF820 folded getter: action_30
    int AddEvent_419200(int a, int t);
    int CurrentPath_419820();
    int ReplayPath_419850();
    int PathHasFlags_419960();
    void FreePath_419980();
    int F_419120_419120();
    void F_419190_419190();
    void F_419700_419700(unsigned long t);
    void SetAction_412BF0(int v);   // 0x412BF0 save +0x30 into +0x54, set +0x30
    void ClearTarget_416D20();
    void CallForHelp_417250(int id);
    void SetTargetPos_416D50(int id, float x, float y, float z);
    int MoveTo_416100(float x, float y, float z, int a4);
    int MoveNear_416360(float x, float y, float z, int a4, int a5);   // slot +0x9C
    int Flee_416610(int a, int id);   // slot +0xA0
    int Target_4159D0(int a1, int order);
    int AddOrder_419350(int a1, int a2, int a3, int a4, float a5, float a6, float a7, float a8, int a9, int a10);
    int AddNote_4195E0(int a1, int a2, int a3, int a4, int a5, int a6);
    void F_419700(unsigned long t);
    RGE_Action_Object* Lookup_419790(int id);
    int FindStrongest_414BD0(float* out);     // 0x414BD0 (slot +0x34 twin)
    int FindClosest_414CA0(float* out);     // 0x414CA0 slot +0x34
    int NearestTracked_414D30(float* out);
    bool F_4199C0_4199C0(int a1, int a2, S4199Vec pos, int target, S4199Vec pos2);
    bool F_419E80_419E80(S4199Rec* r);
    S4199Rec* PopRecord_419EE0();
    void ClearRing_419F20();
    void AddOrderRecord_419310(S413Ord* o, int a2);
    int AddNoteRecord_4195B0(S413Note* n);
    bool PushRecord_419EB0(S4199Rec* r);
    int F_419F60();
    void Save_412080(int fd);   // slot +0x04
    int BackAway_419B20(int id, float r, int f);   // 0x419B20 back away from id

    // 0x412BC0..0x412C20 accessors (were views S412BD0/S412BE0/S412C00/S412C10/S412C20)
    PTRINT GetOwner_412BC0();             // unit +0x0C
    int Order_412BD0();             // +0x28
    void SetOrder_412BE0(int v);         // save +0x28 into +0x50, set +0x28
    int Target_412C00();             // +0x34
    int TargetType_412C10();             // +0x38
    int PrevTargetType_412C20();             // +0x5C
    int M_415750(int unused);
    int Notify_417A40(struct S417A40Notify* n, unsigned long time);   // processNotify; body uses S417A40AI (view of this)
    int Order_418930();          // slot +0xDC; body uses S418930AI (view of this)
    bool HasPath_419810();          // +0x180 path list present
    int M_5A4790(int unused);


    RGE_Action_Object* unit_04;                // +0x04
    int field_08;                    // +0x08
    char pad_0c[4];
    int norders_10;                      // +0x10
    int orderCap_14;                      // +0x14
    S413Ord* orders_18;                // +0x18
    int nnotes_1C;                      // +0x1c
    int noteCap_20;                      // +0x20
    S413Note* notes_24;               // +0x24
    int order_28;                    // +0x28
    int field_2c;                    // +0x2c
    int action_30;                    // +0x30
    int target_34;                   // +0x34
    int targetType_38;                    // +0x38
    float tx_3c, ty_40, tz_44;       // +0x3c
    float range_48;                  // +0x48
    int field_4c;                    // +0x4c
    int prevOrder_50;                    // +0x50
    int prevAction_54;                    // +0x54
    int prevTarget_58;                    // +0x58 saved target
    int prevTargetType_5C;                    // +0x5c saved sub-target
    S4199Rec ring_60;                // +0x60 sentinel
    int nring_94;                    // +0x94
    int field_98;                    // +0x98
    int* arr_9c;                     // +0x9c
    int num_a0;                      // +0xa0
    char pad_a4[4];
    int max_a8;                      // +0xa8
    S413Pos visited_AC[8];               // +0xac 8-entry position ring
    int nvisited_12C;                   // +0x12c ring count
    unsigned int t_130;             // +0x130
    int field_134;                   // +0x134
    unsigned int timer_138;          // +0x138 timer (0x416E60)
    unsigned int period_13c;         // +0x13c
    int field_140;                   // +0x140
    int field_144;                   // +0x144
    int field_148;                   // +0x148
    char blk_14c[0x10];              // +0x14c
    int field_15c;                   // +0x15c
    int* cols_160;                   // +0x160
    int ncols_164;                   // +0x164
    char mode_168;                   // +0x168
    char stance_169;                   // +0x169
    char pad_16a[2];
    float hx_16c, hy_170;            // +0x16c
    float timer_174;                 // +0x174
    char flag_178;                   // +0x178
    char pad_179[3];
    int field_17c;                   // +0x17c
    TPtList_4A6E60* path_180;        // +0x180
    int field_184;                   // +0x184
    unsigned int field_188;          // +0x188
    int field_18c;                   // +0x18c
    char flag_190;                   // +0x190
    char pad_191[3];
    int nevents_194;                    // +0x194
    int eventCap_198;                     // +0x198
    S413Ent* events_19C;                // +0x19c

    int Contains(int v) {
        for (int i = 0; i < num_a0; i++) {
            if (i >= max_a8) return 0;
            if (arr_9c[i] == v) return 1;
        }
        return 0;
    }
    int At(int i) {
        int n = i + 1;
        if (i > max_a8 - 1) {
            int size;
            if (n < max_a8) size = n;
            else size = max_a8 + 32 > n ? max_a8 + 32 : n;
            int* p = (int*)new_5F8F60(size * 4);
            if (p != 0) {
                for (int j = 0; j < max_a8 && j < size; j++)
                    p[j] = arr_9c[j];
                int* old = arr_9c;   // the original: delete [] arr_9c
                free_5F90B0(old);
                arr_9c = p;
                max_a8 = size;
            }
        }
        return *(int*)((char*)arr_9c + i * 4);
    }
    void Add(int v) {
        if (num_a0 > max_a8 - 1) {
            int need = num_a0 + 1;
            int size;
            if (need < max_a8) size = need;
            else size = max_a8 + 32 > need ? max_a8 + 32 : need;
            int* p = (int*)new_5F8F60(size * 4);
            if (p != 0) {
                for (int i = 0; i < max_a8 && i < size; i++)
                    p[i] = arr_9c[i];
                int* old = arr_9c;   // the original: delete [] arr_9c
                free_5F90B0(old);
                arr_9c = p;
                max_a8 = size;
            }
        }
        arr_9c[num_a0] = v;
        num_a0++;
    }
    void AddUnique(int v) { if (!Contains(v)) Add(v); }
};
