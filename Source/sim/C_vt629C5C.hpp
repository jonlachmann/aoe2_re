// TribeTacticalAIModule — tactical AI module (vtable 0x629C5C, 17 slots; ctor 0x571760,
// dtor 0x573360; the AI +0x40E4 object). Base AI module init 0x4119E0
// (BuildAIModule layout). +0xF4 is the owning AI player (world/info at +0xF0);
// +0x1A8 starts the 239 strategic-number values (0x579640 reads them by index);
// +0xA1C is the sentinel of the unit-group list (TacticalAIGroup).
// Shared by sim/C_vt629C5C.cpp, sim/C_vt629C38.cpp and sim/C_cluster_580060.cpp.
#pragma once
#include "ptrint.h"

#include "Function.hpp"
#include "crt/crt_callees.hpp"
#include "guest_ptr.hpp"
#include "sim/XY55FA40.hpp"
#include "app/C_vt61CE24.hpp"
#include "sim/C_vt629C38.hpp"

typedef TacticalAIGroup T629C5CGroup;

class C_vt629C5C_Ratio {
public:
    float Ratio_5DDCF0();
};
// World map (+0x34) and unit commander (+0x68) of the game world.
#include "ui/C_vt6213C0.hpp"   // folded: T629C5CMap
class T629C5CCmd {
public:
    void Order_58E4A0(RGE_Action_Object** objs, int n, int kind, int a, RGE_Action_Object* target, float x, float y, int b);
    void Order_58E5E0(RGE_Action_Object** objs, int n, float x, float y, int kind, PTRINT target);
    void SendDelete_58E080(RGE_Action_Object* o);
    // Base command object (game/C_vt61E8A0) senders, as 0x570BF0 calls them.
    void Cmd02_43D7B0(int flag, int* ids, int count, int a4, int a5, float x, float y);
    void Send1F_43DDF0(int* ids, short n, short m, unsigned char* a, unsigned char* b, int flag);
};
class C_vt629C5C_World;
// World clock reached through info +0x8C.
class C_vt629C5C_Clock {
public:
    char pad_00[0x10];
    unsigned int time_10;         // +0x10
    char pad_14[0x24 - 0x14];
    float f24;                    // +0x24 (0x579AF0: x10 = notify time budget)
    char pad_28[0x34 - 0x28];
    RGE_Map* map_34;           // +0x34
    char pad_38[0x48 - 0x38];
    short count_48;               // +0x48 player count
    char pad_4a[0x4c - 0x4a];
    GPTR(GPTR(C_vt629C5C_World)) players_4c; // +0x4C
    char pad_50[0x68 - 0x50];
    T629C5CCmd* cmd_68;           // +0x68
    // This is the game world: 0x5EA420 looks an object up by id.
    RGE_Action_Object* GetObject_5EA420(PTRINT id);
    int Difficulty_5EA3A0();
};
// Unit type (object +0x08) id.
#include "ui/C_vt621200.hpp"   // folded: M403490, T4075D0Master, M4093F0, M408F90, S417A40Master, S418930Master, S413Master, TrkType45DB, TUGType_46FE80, T472970Master, T53Type, Type55D580, Type568DA0, Type569F40, T582730Type, T583930Type, Type5685F0, T52CF70Kind, T6280B4Proto, T6280B4TargetProto, T53E790Master, T540E70Master, U6286E8Master, T5464C0Master, T628D40Master, T5485A0Master, T54C850Master, Type56C0A0, T570150Type, T577D20Type, S57BAC0Type, T629C5CType, Type584AC0, T585060Type, Type62A1AC, T58AD40Type, T5B5D00Master, T5BD640Type, PProto_4A7900, TArrInfo, TPathMaster_4A83B0
class RGE_Static_Object;
// The player's world/info object (+0xF0).
class C_vt629C5C_World {
public:
    virtual void v00(); virtual void v04(); virtual void v08(); virtual void v0c();
    virtual void v10(); virtual void v14();
    virtual int Rel_18(int player);  // +0x18
    virtual int Rel_1c(int player);  // +0x1C diplomacy relation (1 = ally)
    virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2c();
    // +0x30: queue an order (id, group, kind, target, obj, x, y, z, range, flag, 0, arg)
    virtual void Order_30(int id, PTRINT a, int kind, int target, int obj, float x, float y,
                          float z, float range, int b, int c, int d);
    virtual void v34(); virtual void v38(); virtual void v3c();
    virtual void Notify_40(RGE_Action_Object* o, RGE_Static_Object* s, float x, float y);  // +0x40
    virtual void Mark_44(int id, void* tile, int flag);  // +0x44 (0x580640)
    virtual void v48(); virtual void v4c(); virtual void v50(); virtual void v54();
    virtual void v58(); virtual void v5c(); virtual void v60(); virtual void v64();
    virtual void v68(); virtual void v6c(); virtual void v70(); virtual void v74();
    virtual void v78(); virtual void v7c(); virtual void v80(); virtual void v84();
    virtual void v88(); virtual void v8c(); virtual void v90(); virtual void v94();
    virtual void v98(); virtual void v9c(); virtual void va0(); virtual void va4();
    virtual void va8(); virtual void vac(); virtual void vb0(); virtual void vb4();
    virtual void vb8(); virtual void vbc();
    virtual void Garrison_c0(RGE_Action_Object* u, RGE_Action_Object* t, float x, float y);  // +0xC0 (0x570BF0)

    char pad_04[0x88 - 0x04];
    GPTR(C_vt629C5C_Ratio) ratio_88; // +0x88
    GPTR(C_vt629C5C_Clock) clock_8c; // +0x8C
    char pad_90[0x9c - 0x90];
    int id_9c;                    // +0x9C
    int M_48F970();
};
#include "sim/C_vt627094.hpp"   // folded: C_vt629C5C_Obj
// Owner +0x3720 resource-amount block; +0x5278 retasker.
class T629C5CRes { public: int Amount_56C520(int res); };
// A build-list node (0x40A0xx accessors; slot 0 = deleting dtor).
class T629C5CNode {
public:
    virtual void Delete_00(int flags);
    float X_40A0E0();
    float Y_40A0F0();
    float Range_40A110();
    void SetInt_40A3A0(int v);
    void SetInt_40A3B0(int v);
    int Id_47DA00();
    int Type_48F970();
};
// Owner +0x104 / +0x1030 build lists (C_cluster_5502B0).
class T629C5CBuild { public: T629C5CNode* Next_54FED0(int a); };
class T629C5CBuild2 { public: T629C5CNode* Place_550C70(T629C5CNode* n, int id, void* out, unsigned int t, int a); };
// Owner +0x1348 diplomacy AI module (DiplomacyAIModule).
class T629C5CDiplo {
public:
    void Set_40CE70(int p, int kind, int v);
    int Pick_40D030(int a, int b, int c, int d);
    int Pick_40D160(int a, int b);
    int IsEnemy_40D230(int p);
    int IsNeutral_40D280(int p);
    int IsAlly_40D2D0(int p);
    int M_40CF70(int p);
    int Get_40CCC0(int p, int kind);
    void Nop_408050(int p, int v);   // COMDAT-folded empty `ret 8`
    void Set_40CFB0(int p, int v);
    void Add_40CD50(int p, int kind, int v);
};
class T629C5CRetask {
public:
    char pad_00[0x8c];
    GPTR(C_vt629C5C_Clock) objects_8c; // +0x8C
    char Can_59EF50(RGE_Static_Object* o);
    char Retask_59F000(int id, int res);
};
// A site record returned by 0x568DA0 (id, tile x/y/z bytes at +8..+A).
struct T629C5CSite {
    int id_0;                     // +0x0
    int f4;                       // +0x4
    unsigned char x_8;            // +0x8
    unsigned char y_9;            // +0x9
    unsigned char z_a;            // +0xA
};
// The AI player's +0x1658 object (C_cluster_55FA40).
class C_vt629C5C_Sites {
public:
    int Nearest_569F40(float x, float y);
    T629C5CSite* Find_5671F0(int unit);
    int Count_55F0E0(int a, int b);
    int IsSet_55EAD0(int x, int y);
    void Clear_55EB20(int x, int y);
    int Width_55F910();
    int Height_55F940();
    int Place_565B80(PTRINT id, int* xy);
    RGE_Static_Object* Site_566C80(RGE_Action_Object* o);
    int M_5605B0(RGE_Action_Object* o);
    int Clamp_564E20(int* pt);
    int Radius_564E80(int kind);
    int Pick_56A0A0(void* u);     // best target id for unit u, < 0 none
    void Fail_565100(int type, int x, int y, int a);
    void SetInt_565B70(int v);
    void Check_567C90();
    T629C5CSite* Nearest_563200(int id);   // nearest recorded enemy (id, short class at +4)
    int Mark_567020(int k, int id, char v);
    int Pick_55EB60(int a, RGE_Action_Object* o, float* p1, float* p2, int* p3, int* skip, int nskip); // target id or -1 (p1/p2: float x/y, 0x55EB60)
    int Land_565E30(XY55FA40 at, int* out, int a, int r, int unit, int target);
    int NoteObject_55FF90(RGE_Action_Object* o, int flag);
    int IsType_560620(RGE_Action_Object* o);
    int AddTile_565470(unsigned char b4, unsigned char x, unsigned char y, unsigned char player,
                       unsigned char kind, short fc, unsigned char fe, unsigned int time, int f14);
    void Set_567770(int index, unsigned char value);
    void Set_567790(int index, unsigned char value);
    void Hit_5677B0(int a, PTRINT b);
    int Add_5654B0(unsigned char b4, unsigned char x0, unsigned char y0, unsigned char x1,
                   unsigned char y1, unsigned char player, unsigned char kind, short fc,
                   unsigned char fe, unsigned int time, int f14);
};

// Growable int vector (data, count, limit, cap); At() grows through 0x440A20.
struct T629C5CList {
    GPTR(int) data;               // +0x0
    int count;                    // +0x4
    int limit;                    // +0x8
    int cap;                      // +0xC
    int Resize_440A20(int n);
    void Clear() { count = 0; }
    int Contains_567FC0(const int& v);
    int Remove_578760(int v);     // RemoveValue, 1 if found
    // Append v unless 0x567FC0 finds it; grows through 0x440A20.
    int AddUniqueC(int v)
    {
        if (Contains_567FC0(v) == 1)
            return 0;
        if (count > cap - 1)
            Resize_440A20(count + 1);
        data[count] = v;
        count++;
        return 1;
    }
    // At() with Grow inlined (0x581070, 0x581F10).
    int& AtG(int i)
    {
        if (i > cap - 1)
            Grow(i + 1);
        return data[i];
    }
    int& At(int i)
    {
        if (i > cap - 1)
            Resize_440A20(i + 1);
        return data[i];
    }
    int Contains(PTRINT v)
    {
        for (int k = 0; k < count && k < cap; k++)
            if (data[k] == v) return 1;
        return 0;
    }
    void Grow(int n)
    {
#ifndef MATCHED_NATIVE
        int nc;
        if (n < cap)
            nc = n;
        else
            nc = (cap + 32 > n) ? cap + 32 : n;
        int* p = (int*)new_5F8F60(nc * 4);
        if (!p) return;
        for (int j = 0; j < cap && j < nc; j++) p[j] = data[j];
        free_5F90B0(data);
        data = p;
        cap = nc;
#endif
    }
    // Remove the first v (search bounded by cap); count floors at 0.
    void RemoveValue(PTRINT v)
    {
        int k;
        for (k = 0; k < cap; k++)
            if (data[k] == v) break;
        if (k < cap) {
            for (; k < cap - 1; k++)
                data[k] = data[k + 1];
            if (--count < 0)
                count = 0;
        }
    }
    // AddUnique growing through 0x440A20 instead of the inline Grow.
    void AddUniqueR(int v)
    {
        if (Contains(v)) return;
        if (count > cap - 1) Resize_440A20(count + 1);
        data[count] = v;
        count++;
    }
    void AddUnique(PTRINT v)
    {
        if (Contains(v)) return;
        if (count > cap - 1) Grow(count + 1);
        data[count] = v;
        count++;
    }
};

// Owning AI player (C_vt61D5A8 layout).
class C_vt629C5C_Owner {
public:
    char pad_00[0xf0];
    GPTR(C_vt629C5C_World) info_f0; // +0xF0
    char pad_f4[0x104 - 0xf4];
    T629C5CBuild build_104;       // +0x104 build list (0x54FED0)
    char pad_105[0x1030 - 0x105];
    T629C5CBuild2 build_1030;     // +0x1030 placement list (0x550C70)
    char pad_1031[0x1348 - 0x1031];
    T629C5CDiplo diplo_1348;      // +0x1348 diplomacy AI (DiplomacyAIModule)
    char pad_1349[0x1658 - 0x1349];
    C_vt629C5C_Sites sites_1658;  // +0x1658
    char pad_1659[0x174c - 0x1659];
    int f174c;                    // +0x174C
    char pad_1750[0x1990 - 0x1750];
    T629C5CList list_1990;        // +0x1990 building ids
    char pad_19a0[0x36bc - 0x19a0];
    int f36bc;                    // +0x36BC (0x582250: >0 enables retargeting)
    char pad_36c0[0x36c8 - 0x36c0];
    T629C5CList list_36c8;        // +0x36C8 (0x582D30)
    T629C5CList list_36d8;        // +0x36D8 enemy unit ids
    char pad_36e8[0x3720 - 0x36e8];
    T629C5CRes res_3720;          // +0x3720
    char pad_3721[0x5278 - 0x3721];
    GPTR(T629C5CRetask) retask_5278; // +0x5278
    RGE_Static_Object* Get_410F20(PTRINT id);
    RGE_Static_Object* Find_410F40(int id, int t10, int t16, int player, int v, int g1,
                                int g2, int unused, int b48, int f44);
};

// A unit's +0x6C action (C_vt61D5A8 accessors).
class T629C5CAction { public: int Id_5BF820(); int Target_412C00(); int Id_412BD0(); PTRINT M_5BFA50(); int HasOrderType_417220(int id); void Candidates_417040(int player, int* ids, int* n, int max); };
// World +0x1E4 object (0x5E2CF0), the formation planner: 0x440760 estimates a
// fight between two id lists (body in gfx/free_gfx.cpp as a stdcall; called as
// a member from 0x5815E0).
#include "game/T5E2CF0Obj1E4.hpp"
// Get_410F20's result seen as a unit (vtable calls; 0x581510/0x580950).
class T629C5CUnit : public RGE_Action_Object {
public:
    T629C5CAction* Get_52BDA0();
};
// The world unit group returned by 0x5EB0F0.
class T629C5CWorldGroup { public: int IsIdle_46E810(int a); };
// A tracked-unit record (50 at +0x564, count +0xA14; 0x580950/0x580A20).
struct T629C5CRec {
    int id;                       // +0x00
    int f4;                       // +0x04
    int f8;                       // +0x08
    int fc;                       // +0x0C
    int f10;                      // +0x10
    int time_14;                  // +0x14 timeGetTime() when added
};


// A 0x124-byte node of the +0xF30 list (links +0x11C / +0x120).
struct T629C5CNodeF30 {
    char pad_00[0x11c];
    GPTR(T629C5CNodeF30) next_11c; // +0x11C
    GPTR(T629C5CNodeF30) prev_120; // +0x120
};
class VisGrid;
// engine: TribeTacticalAIModule
// vtable 0x629C5C (was C_vt629C5C)
class TribeTacticalAIModule {
public:
    PTRINT vtbl_00;                  // +0x00 0x629C5C
    char pad_4[0x48];
    int f_4c;  // +0x4C aka players_4c
    char pad_50[0x38];
    VisGrid *zones_88;  // +0x88 aka map_88, ratio_88
    char pad_8C[0x10];
    int id_9c;  // +0x9C
    char pad_A0[0x54];
    GPTR(C_vt629C5C_Owner) player_f4; // +0xF4
    T629C5CList list_f8;          // +0xF8
    T629C5CList list_108;         // +0x108
    T629C5CList list_118;         // +0x118 candidate unit ids
    T629C5CList list_128;         // +0x128 unit ids (0x580290)
    T629C5CList list_138;         // +0x138 unit ids
    T629C5CList list_148;         // +0x148
    T629C5CList list_158;         // +0x158
    T629C5CList list_168;         // +0x168 gatherer unit ids
    T629C5CList list_178;         // +0x178
    T629C5CList list_188;         // +0x188
    T629C5CList list_198;         // +0x198 unit ids
    int sn_1a8;  // +0x1A8
    char pad_1AC[0x84];
    int sn_zero_priority_distance_230;                     // +0x230 sn[34]
    char pad_234[0x2d0 - 0x234];
    int sn_maximum_town_size_2d0;                     // +0x2D0 sn[74] retarget radius
    char pad_2d4[0x2d8 - 0x2d4];
    int sn_consecutive_idle_unit_limit_2d8;                     // +0x2D8 sn[76]
    char pad_2DC[0x6C];
    int sn_initial_attack_delay_348;  // +0x348
    char pad_34C[0x74];
    int sn_initial_attack_delay_type_3c0;                     // +0x3C0 sn[134]
    char pad_3c4[0x3f8 - 0x3c4];
    int sn148_3f8;                // +0x3F8 sn[148]
    char pad_3fc[0x444 - 0x3fc];
    int sn_initial_exploration_required_444;                     // +0x444 sn[167]
    char pad_448[0x4b8 - 0x448];
    int sn_coop_share_attacking_4b8;                     // +0x4B8 sn[196]
    int sn_coop_share_attacking_interval_4bc;                     // +0x4BC sn[197] seconds
    char pad_4c0[0x508 - 0x4c0];
    int sn_minimum_amount_for_trading_508;                     // +0x508 sn[216]
    char pad_50c[0x530 - 0x50c];
    int sn_number_forward_builders_530;                     // +0x530 sn[226]
    int sn_percent_attack_soldiers_534;                     // +0x534 sn[227] % of 0x57E4E0 candidates to group
    int sn_percent_attack_boats_538;                     // +0x538 sn[228] % of 0x57F0E0 candidates to group
    int sn_do_not_scale_for_difficulty_level_53c;                     // +0x53C
    int sn_group_form_distance_540;                     // +0x540 sn[230] grouping radius
    char pad_544[0x564 - 0x544];
    T629C5CRec recs_564[50];      // +0x564 tracked (gatherer) units
    int recCount_a14;             // +0xA14
    int fa18;                     // +0xA18
    T629C5CGroup groups_a1c;      // +0xA1C list sentinel (next +0xA54, prev +0xA58)
    int next_group_id_c74;        // +0xC74
    int group_count_c78;          // +0xC78
    int fc7c;                     // +0xC7C
    int fc80;                     // +0xC80
    int fc84;                     // +0xC84
    int fc88;                     // +0xC88
    unsigned int time_c8c;        // +0xC8C 0x573760 throttle
    int fc90;                     // +0xC90
    int fc94;                     // +0xC94
    T629C5CList list_c98;         // +0xC98
    T629C5CList list_ca8;         // +0xCA8
    T629C5CList list_cb8;         // +0xCB8
    T629C5CList list_cc8;         // +0xCC8
    int fcd8[4];                  // +0xCD8
    int fce8[8];                  // +0xCE8 per-kind counts (tracked record +0x04)
    int attack_allowed_d08;                     // +0xD08
    int step_d0c;                 // +0xD0C update step (0x573680 names it)
    int fd10[4];                  // +0xD10
    int fd20[4];                  // +0xD20
    int fd30;                     // +0xD30 type 0x114 placed
    int fd34;                     // +0xD34
    char fd38[0xea0 - 0xd38];     // +0xD38 (0x550C70 out)
    int fea0;                     // +0xEA0
    int id_ea4;                     // +0xEA4 group id to resume at (0x576B40)
    int id_ea8;                     // +0xEA8 group id to resume at (-1 none)
    int feac, feb0, feb4, feb8, febc, fec0; // +0xEAC
    unsigned int time_ec4;        // +0xEC4 0x580BF0 throttle
    int fec8;                     // +0xEC8
    int fecc;                     // +0xECC
    int fed0[11];                 // +0xED0
    int fefc[9];                  // +0xEFC
    char pad_f20[0xf30 - 0xf20];
    T629C5CNodeF30 nodes_f30;     // +0xF30 list sentinel (0x582100)
    T629C5CList list_1054;        // +0x1054 tracked object ids
    T629C5CList list_1064;        // +0x1064
    int f1074;                    // +0x1074
    float x_1078;                 // +0x1078
    float z_107c;                 // +0x107C
    float y_1080;                 // +0x1080
    int phase_1084;               // +0x1084 0x582250 phase (1 units, 2 groups, 3 list +0xF8)
    int idx_1088;                 // +0x1088 0x582250 resume index
    int retargeted_108c;          // +0x108C 0x582250 retarget count
    unsigned int time_1090;       // +0x1090
    unsigned int time_1094;       // +0x1094
    unsigned int time_1098;       // +0x1098 0x583E60 throttle
    unsigned int time_109c;       // +0x109C 0x583DD0 throttle

    int& Sn(int i) { return ((&this->sn_1a8))[i]; } // strategic number i

    void Log_4378C0();            // folded empty debug hook
    void __cdecl Log_4378C0(int group, const char* fmt, ...);  // same hook, group debug log
    int Update_573760(int unused);
    int Save_573F60(int fd);
    void Notify_579AF0(int id, int a2, int kind, PTRINT other, int a5, int a6);
    void M_5815E0(int a, PTRINT b);
    int Update_574CA0();          // body: S574CA0 view in sim/C_vt629C5C.cpp
    void Refresh_573CC0();
    void Plan_575F30();
    void Update_576B40(unsigned int start, unsigned int budget);
    void Update_576DB0(unsigned int start, unsigned int budget);
    void Task_577020(T629C5CGroup* g);
    void Task_577200(T629C5CGroup* g);
    void Task_5774F0(T629C5CGroup* g);
    void Nop_408650(T629C5CGroup* g);  // COMDAT-folded empty body
    void Task_577890(T629C5CGroup* g);
    void Task_577A90(T629C5CGroup* g);
    void Task_577B30(T629C5CGroup* g);
    void Retask_577C00(T629C5CGroup* g);
    void Task_577C90(T629C5CGroup* g);
    void Task_577F10(T629C5CGroup* g, int start);
    void Task_5782D0(T629C5CGroup* g, int start);
    void Task_578600(T629C5CGroup* g);
    void Groups_5787C0();         // idle-group task starts / target upkeep
    void Gatherers_5767F0();
    void Scan_577D20();
    void Scan_577E20();
    void Recall_578260(T629C5CGroup* g, int unused);
    int Order_57BE80(PTRINT id, int target);
    void Detask_579600(PTRINT id);
    int HasAction_57BA60(int id, int kind);
    int Order_57BF20(int id, int target, float x, float y, float z, float range, int arg);
    int PickNear_57B420(int mode, int* pt, int flag);
    int Build_57C4D0(int id, T629C5CNode* node, T629C5CNode* n, unsigned int t);
    int Nearest_57B7B0(int* pt);
    int Mark_57D2A0(int id, int flag);
    void Mark_57D3D0(PTRINT id, float x, float y);
    int Send_57D520(PTRINT id, float x, float y, int flag);
    int Collect_57A910(int v, int cmp, int reset, int chk);
    int Collect_57ABE0(int v, int cmp, int chk);
    int Pick_57B190(int mode);
    int Hit_57BF70(int id, int flag);
    int Order_57C830(int id, T629C5CUnit* t);
    int Order_57CB10(int id, T629C5CUnit* t);
    int Assign_57CCA0(int id, int slot, int a3, unsigned long t0, int* tried);
    int Rate_580B20(int slot);    // sn[148]
    int Assign_57D730(int id, int b, float x, float y);
    int Order_57DAC0(int id, int target);
    int Order_57DBE0(int id, float x, float y);
    int MoveBeside_5754B0(int id, float x0, float y0, float x1, float y1);
    void Add_575660(T629C5CUnit* u);
    void Drop_575C20(int id);
    void Prune_579070();
    void Forget_57DD40(PTRINT id);
    void Regroup_57DE40();
    void Regroup_57E780();
    int Percent_57DE20(float d);
    int M_5795E0();               // SumGroupUnits_580140(0x65)
    void Step_57BAC0();
    int Get_579640(int i);        // sn value (body in sim/free_sim.cpp, S579640)
    void SetSn_579660(int i, int v);
    T629C5CGroup* NewGroup_57FC20(int numbered);
    int Disband_57FCD0(int id);
    void FreeNodes_582100();
    void Dropsite_582B90(RGE_Action_Object* o);
    void Reassign_582C10(int slot);
    char Keep_582CE0(T629C5CRec* e, int* tried, unsigned long t0);  // body: S57BAC0 view
    int DisbandType_57FD30(int type);
    const char* StepName_573680();
    int RemoveUnit_580060(int unit);
    T629C5CGroup* FindGroup_5800B0(PTRINT unit);
    int CountGroups_5800F0(int type, int sub);
    int SumGroupUnits_580140(int type);
    int InGroup_580180(int unit);
    T629C5CGroup* Find_57FDA0(int a, int type, int b, int c);
    T629C5CGroup* Near_57FE10(int type, int owner, int maxd, int* pt, int side);
    T629C5CGroup* Nearest_57FF60(int type, int maxd, int* pt);
    int SiteCount_5801A0();
    int Gather_580240(T629C5CGroup* g);
    void Paint_580290(class C_vt620BF8* map);
    void EndAttackDelay_580680(int id);
    T629C5CRec* FindRec_580920(PTRINT id);
    T629C5CRec* AddRec_580950(int id);
    void Assign_57E250();
    int Collect_57E4E0();
    void Fill_57EDF0();
    int Collect_57F0E0();
    void Form_581340();
    int Collect_57F320();
    int Collect_57F560();
    int Collect_57F7A0();
    int Collect_57F9E0();
    int Locate_5806B0(PTRINT id, int* xy); // xy[0], xy[1] tile position
    int RemoveRec_580A20(PTRINT id);
    int ExplorationDone_580BA0();
    bool M_581510(int id);
    int IsTracked_580AF0(int id);         // 0x580AF0 id among recs_564
    int Get_580E50(int kind);     // 0x580E50 fce8[kind] (0..3) or -1
    int Sum_5812E0();             // 0x5812E0 group +0xF0 total, type 100
    int Sum_581310();             // 0x581310 group +0xF0 total, type 102
    char Contains_583670(int v);  // 0x583670 type-108 group with +0xFC == v
    void Rebalance_581070();
    void Rally_581F10();
    int Order_57BED0(int id, float x, float y, float range, int flag);
    int Order_57D850(int id, float x, float y, PTRINT target, int owner, PTRINT a, int b, int c, int d, int e);
    int CountTraders_583510(int* out);
    void Garrison_583930();
    void Mark_580640(int id, char x, char y);
    int Retaskable_580B60(int id);
    int M_580DD0(int unused, int p, int b, int c);
    int CountNear_581020(RGE_Action_Object* target);
    int CountPending_581250();
    char Usable_5812A0(RGE_Action_Object* o);
    int Near_582160(int i, RGE_Action_Object* target);
    char Retarget_582250(unsigned int start, unsigned int budget);
    void AllyMessage_580BF0(int a, int b, int c);
    void Send_580E70(int unused, int max, int tid);
    char Retarget_582730(class T582730Unit* u);
    int Cost_582960(short type);
    void Retarget_582D30();
    int CountOn_583290(int target);
    int CountOn_5833D0(int target);
    void Garrison_5836B0(RGE_Action_Object* b, RGE_Action_Object* threat);
    void Scatter_583C40(RGE_Action_Object* src, T629C5CList* list, float range, float dist);
    void Scatter_583DD0(PTRINT id);
    void ScatterFrom_583E60(PTRINT id);
    TribeTacticalAIModule* D_571B50(int flags);   // 0x571B50 scalar deleting dtor (slot 0)
    int Get_579580();
    int Get_579590();
    int GetRecCount_5795A0();
    int Get_5795B0();
    int Get_5795C0();
    int Get_5795D0();
    int Get_5795F0();
};
