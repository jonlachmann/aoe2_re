// rge_action_attack.cpp: TU001 of the original link order (0x401000-0x402990), medium confidence; name: inferred: core vt:0x61C524 RGE_Action_Attack.
// Classes: vt:0x61C524; attack unit action, type 9 (struct1 correction: was recorded as move-to; it read
// Assembled by Scripts/tu_move.py from Source/app/C_vt61C524.cpp; functions in address order (docs/source_layout.md).

// ---- from Source/app/C_vt61C524.cpp
#include "C_vt61CB58.hpp"
#include "sim/C_vt627428.hpp"   // downcasts of folded views
#include "C_vt61D2C0.hpp"
#include "C_vt61C71C.hpp"
#include "C_vt61C524.hpp"
#include "C_vt61CAB4.hpp"

// 0x4013E0 — install the vtable at 0x61C524 and forward to 0x409630.
extern void sub_409630();

// 0x402EB0 — install the vtable at 0x61C71C and forward to 0x409630.

// Scalar deleting destructor wrappers.
extern void __cdecl sub_5F90B0(void* p);

class Td409630 {
public:
    void Dtor_409630();
};

// --- 0x406330: mode write + node/data derived value pair.
#include "sim/S589AF0.hpp"   // folded: D403FC0, T6288B8Type, T628FE4Task, T5415A0Type, T53DAC0Type, T541250Type, T548870Type, T542B80Type, T53FB30Type, D61C71C, T54B2B0Type, T402AF0Target, T6280B4Owner, T61C800Target, V406300Obj, T548BC0Type, T542E00Type, T53E1C0Type, T4093F0, T406330Node, O408F90, Id02_4098D0, T4053A0Node, D403250, E407A00, T543ED0Type
#include "sim/C_vt627094.hpp"   // folded: T406330Data, U_409BD0
#ifndef MATCHED_NATIVE
void __cdecl sub_4BE980(int fd, void* buf, int n);
extern float g_6611fc;
// The move-to actor as the load ctor 0x401000 sees it: its master record and 0x529B60.
class U401000 { public: char pad_00[8]; RGE_Master_Combat_Object* master_08; int Get_529B60(short id); };
// Action base: 0x4095A0 load ctor, 0x409600 ctor, 0x409630 dtor.
#include "app/BActApp.hpp"
// 0x61C524 move-to action (type 9) fields after the action base.
#define MOVE_FIELDS \
    short type_04;                /* +0x04 */ \
    char pad_06[2]; \
    U401000* unit_08;             /* +0x08 */ \
    char pad_0c[0x20 - 0x0c]; \
    float field_20;               /* +0x20 */ \
    float field_24;               /* +0x24 */ \
    float field_28;               /* +0x28 */ \
    char pad_2c[0x40 - 0x2c]; \
    int field_40;                 /* +0x40 */ \
    int field_44;                 /* +0x44 */ \
    int field_48;                 /* +0x48 */ \
    float field_4c;               /* +0x4C */ \
    int field_50;                 /* +0x50 */ \
    short field_54;               /* +0x54 */ \
    short field_56;               /* +0x56 */ \
    unsigned char field_58;       /* +0x58 */ \
    unsigned char field_59;       /* +0x59 */ \
    unsigned char field_5a;       /* +0x5A */ \
    char pad_5b; \
    float field_5c;               /* +0x5C */ \
    float field_60;               /* +0x60 */ \
    float field_64;               /* +0x64 */
class T_401000 : public BActApp {
public:
    MOVE_FIELDS
    T_401000(int fd, int a2);
};
class T_4012F0 : public BActApp {
public:
    MOVE_FIELDS
    T_4012F0(RGE_Action_Object* unit, float x, float y, float z, int a5, int a6, int a7,
             float a8, int a9, short a10, short a11);
};
#endif
#ifndef MATCHED_NATIVE
// 0x401170 — move-to action constructor (type 9): base 0x409600(unit, 1),
// target (a garrison's container when the actor's speed is positive and the
// target is a type-0x50 object with one), destination point, and the
// defaults the actor's master object supplies for zero arguments.
class B401170 {
public:
    B401170(RGE_Action_Object* unit, int a2);   // 0x409600
    ~B401170();
    virtual void V0();
};
class T_401170 : public B401170 {
public:
    short type_04;                // +0x04
    char pad_06[2];
    RGE_Action_Object* unit_08;             // +0x08
    char pad_0c[0x20 - 0x0c];
    float field_20;               // +0x20
    float field_24;               // +0x24
    float field_28;               // +0x28
    char pad_2c[0x40 - 0x2c];
    int field_40;                 // +0x40
    int field_44;                 // +0x44
    int field_48;                 // +0x48
    float field_4c;               // +0x4C
    float field_50;               // +0x50 (x87 in 0x402230)
    short field_54;               // +0x54
    short field_56;               // +0x56
    unsigned char field_58;       // +0x58
    unsigned char field_59;       // +0x59
    unsigned char field_5a;       // +0x5A
    char pad_5b;
    float field_5c;               // +0x5C
    float field_60;               // +0x60
    float field_64;               // +0x64

    T_401170(RGE_Action_Object* unit, RGE_Action_Object* target, int a3, int a4, int a5, float a6,
             float a7, short a8, short a9);
    void M_402960(RGE_Action_Object* t);
};
#endif

#ifndef MATCHED_NATIVE
// 0x4013F0 — vtable +0x14 save: base 0x4098D0, the saved fields, and the ids
// (+0x72) of the three master-object references (-1 when unset).
extern void __cdecl sub_4BEBD0(int file, void* buf, int len);
#include "app/C_vt61C62C.hpp"   // folded: Ta4098D0_4013F0
struct Id72_4013F0 { char pad[0x72]; short id_72; };
#endif
#ifndef MATCHED_NATIVE
// 0x61C71C action (type 3): +0x30 parameter, +0x40 flag (1 by default).
#define T3_FIELDS \
    short type_04;                /* +0x04 */ \
    char pad_06[2]; \
    RGE_Action_Object* unit_08;             /* +0x08 */ \
    char pad_0c[0x20 - 0x0c]; \
    float field_20;               /* +0x20 */ \
    float field_24;               /* +0x24 */ \
    char pad_28[0x30 - 0x28]; \
    int field_30;                 /* +0x30 */ \
    char pad_34[0x40 - 0x34]; \
    int field_40;                 /* +0x40 */
// 0x402D50 (type-3 load ctor) lives in app/C_vt61C71C.cpp: it matches only as
// the first function of its TU (own EH epilogue on the read branch).
// 0x402E10 — ctor: base 0x409600(unit, 1), target (a type-0x50 object's
// +0x1C4 container when it has one), then the 0x403740 point into +0x20/+0x24.
class T_402E10 : public BActApp {
public:
    T3_FIELDS
    T_402E10(RGE_Action_Object* unit, int a2, RGE_Action_Object* target);
    void Hook_409AD0(RGE_Action_Object* t);
    int TargetPoint_403740(float* x, float* y);
};
#endif
#ifndef MATCHED_NATIVE
// 0x402EC0 — type-3 action slot +0x1C: a busy actor (+0x20) fails (0xD); no
// target, or a target whose slot +0xDC refuses, moves on (state 4); else post
// 0xBF9 (type-80 target) / 0xBFA for the owner's player and enter state 0xB.
class G402EC0 {
public:
    virtual void g0(); virtual void g1(); virtual void g2(); virtual void g3();
    virtual void g4(); virtual void g5(); virtual void g6(); virtual void g7();
    virtual void g8(); virtual void g9(); virtual void g10(); virtual void g11();
    virtual void g12(); virtual void g13(); virtual void g14(); virtual void g15();
    virtual void g16();
    virtual void V_44(int msg, int player);   // +0x44
};
class G403490;
extern G403490* g_game_6645c4;   // game object (view type as at 0x403490)
#endif
#ifndef MATCHED_NATIVE
// 0x403250 — type-3 action update: drop a vanished/finished/hostile target
// (state 0xB), then per state: 11 waits for the approach, 4 checks range and
// completes through 0x403490, 2 counts the +0x2C delay down, 13 notifies.
// The break/return choice per exit sets the block layout: the out-of-range
// arms `break` to the shared exit (placed after case 4's else), case 3 and
// the in-range arms `return 0` (brute-forced over 32 break/return combos).
#include "types/engine-late/C_cluster_5EA420.h"
#include "ui/C_vt622368.hpp"   // folded: O4090D0, Ow403250, P403490, S417A40Player, S418930Player, SPlayer98, T4355E0Owner, T435E30Owner, T4866B0Player, T531BF0Owner, T542E00Player, T54B2B0Player, T570150Owner, T586570Player, TCmdObjOwner, TPathOwner_4A83B0, U544EA0Player, Owner529B90, T435AD0Player, T48F990Player, TUGPlayer_488930, TActPlayer, P61C524
#include "types/game/T5836B0Units.h"
#define V8(p, n) virtual void p##n##_0(); virtual void p##n##_1(); virtual void p##n##_2(); virtual void p##n##_3(); \
    virtual void p##n##_4(); virtual void p##n##_5(); virtual void p##n##_6(); virtual void p##n##_7();
#undef V8
#include "app/C_vt61CAB4.hpp"   // folded: TActList, T628FE4Sub, T6280B4ActionList, T402AF0List, L403250, V403FC0, T61C800List, T6288B8List, T548870List, T530A20List, T5377F0Acts, Q4015F0, T621518Queue
#endif
#ifndef MATCHED_NATIVE
// 0x403490 — type-3 action (gather/attack-object) completion step: a
// villager carrying a stockpile resource drops its rounded load on the owner,
// a depleted 0x50 target ends the action (message 0xBEB), otherwise the
// target is handed to the actor (slot +0xE0), the selection/minimap ping and
// owner-change bookkeeping run, and the action finishes with state 1.
#include "ui/C_vt621200.hpp"   // folded: M403490, T4075D0Master, M4093F0, M408F90, S417A40Master, S418930Master, S413Master, TrkType45DB, TUGType_46FE80, T472970Master, T53Type, Type55D580, Type568DA0, Type569F40, T582730Type, T583930Type, Type5685F0, T52CF70Kind, T6280B4Proto, T6280B4TargetProto, T53E790Master, T540E70Master, U6286E8Master, T5464C0Master, T628D40Master, T5485A0Master, T54C850Master, Type56C0A0, T570150Type, T577D20Type, S57BAC0Type, T629C5CType, Type584AC0, T585060Type, Type62A1AC, T58AD40Type, T5B5D00Master, T5BD640Type, PProto_4A7900, TArrInfo, TPathMaster_4A83B0
#include "ui/C_cluster_51FB60.hpp"   // folded: X403490, T4355E0Snd, T51FF10Snd541, T5464C0Snd, T6288B8Snd, T51FF10Snd53D, T543ED0Snd, T54B2B0Snd, T548870Ping, T542B80Ping, T53FB30Snd
struct Z403490 { char pad_00[0x660]; RGE_Sound* field_660; };
#include "engine-late/C_vt62D238.hpp"   // folded: M6213PlayerInfo, PTab_4A7900, S5EA3D0, S5EA3F0, T41C330World, T421CB0, T426740Opt, T4284B0Opt, T531BF0Map, TWorld43A750, TWorld8C6299, View524F30, W403490, W4090D0, W4093F0, W41CCC0, W41EB60, W41ECF0, W41F630
#include "ui/C_vt622368.hpp"   // folded: O4090D0, Ow403250, P403490, S417A40Player, S418930Player, SPlayer98, T4355E0Owner, T435E30Owner, T4866B0Player, T531BF0Owner, T542E00Player, T54B2B0Player, T570150Owner, T586570Player, TCmdObjOwner, TPathOwner_4A83B0, U544EA0Player, Owner529B90, T435AD0Player, T48F990Player, TUGPlayer_488930, TActPlayer, P61C524
class U403490 {
public:
    virtual void u_0();
    virtual void u_4();
    virtual void u_8();
    virtual void u_c();
    virtual void u_10();
    virtual void u_14();
    virtual void u_18();
    virtual void u_1c();
    virtual void u_20();
    virtual void u_24();
    virtual void u_28();
    virtual void u_2c();
    virtual void u_30();
    virtual void u_34();
    virtual void u_38();
    virtual void u_3c();
    virtual void u_40();
    virtual void u_44();
    virtual void u_48();
    virtual void u_4c();
    virtual void u_50();
    virtual void u_54();
    virtual void u_58();
    virtual void u_5c();
    virtual void u_60();
    virtual void u_64();
    virtual void u_68();
    virtual void u_6c();
    virtual void u_70();
    virtual void u_74();
    virtual void u_78();
    virtual void u_7c();
    virtual void u_80();
    virtual void u_84();
    virtual void V_88(int a1, float a2);
    virtual void u_8c();
    virtual void u_90();
    virtual void u_94();
    virtual void u_98();
    virtual void u_9c();
    virtual void u_a0();
    virtual void u_a4();
    virtual void u_a8();
    virtual void u_ac();
    virtual void u_b0();
    virtual void u_b4();
    virtual void u_b8();
    virtual void u_bc();
    virtual void u_c0();
    virtual void u_c4();
    virtual void u_c8();
    virtual void u_cc();
    virtual void u_d0();
    virtual void u_d4();
    virtual void u_d8();
    virtual void u_dc();
    virtual void V_E0(void* t, int a2);
    virtual void u_e4();
    virtual void u_e8();
    virtual void u_ec();
    virtual void u_f0();
    virtual void u_f4();
    virtual void u_f8();
    virtual void u_fc();
    virtual void u_100();
    virtual void u_104();
    virtual void u_108();
    virtual void u_10c();
    virtual void u_110();
    virtual void u_114();
    virtual void u_118();
    virtual void u_11c();
    virtual void u_120();
    virtual void u_124();
    virtual void u_128();
    virtual void u_12c();
    virtual void u_130();
    virtual void u_134();
    virtual void u_138();
    virtual void u_13c();
    virtual void u_140();
    virtual void u_144();
    virtual void u_148();
    virtual void u_14c();
    virtual void u_150();
    virtual void u_154();
    virtual void u_158();
    virtual void u_15c();
    virtual void u_160();
    virtual void u_164();
    virtual void u_168();
    virtual void u_16c();
    virtual void V_170(int a1, int a2, int a3, int a4, int a5, int a6);
    int id_04;                    // +0x04
    RGE_Master_Static_Object* master_08;           // +0x08
    RGE_Player* owner_0c;            // +0x0C
    char pad_10[0x20 - 0x10];
    int field_20;                 // +0x20
    char pad_24[0x36 - 0x24];
    unsigned char byte_36;        // +0x36
    char pad_37[0x44 - 0x37];
    float field_44;               // +0x44
    char pad_48[0x4c - 0x48];
    short field_4c;               // +0x4C
    char M_52C240(int* x, int* y);
};
class H403490 { public: char pad_00[0x24c]; int field_24c; void SelectAdd_4AD680(RGE_Static_Object* t, int a2); };
class G403490 {
public:
    virtual void g_0();
    virtual void g_4();
    virtual void g_8();
    virtual void g_c();
    virtual void g_10();
    virtual void g_14();
    virtual void g_18();
    virtual void g_1c();
    virtual void g_20();
    virtual void g_24();
    virtual void g_28();
    virtual void g_2c();
    virtual void g_30();
    virtual void g_34();
    virtual void g_38();
    virtual void g_3c();
    virtual void g_40();
    virtual void V_44(int msg, int player);
    H403490* CurrentPlayer_41F840();
};
#endif
#ifndef MATCHED_NATIVE
// 0x403740 — type-3 action target point: the target's position, a free tile
// next to it (0x1DC search, or the actor's own tile centre on a type-2 map
// cell) for a living gatherable target, or its +0x130 resource point.
extern "C" double __cdecl floor(double);
#include "types/game/T5836B0Units.h"
class S409DE0P { public: float TargetX_409DE0(); float Get_409DF0(); };
class S406170P { public: S409DE0P* CurrentAction_406170(); };
#include "ui/C_vt6213C0.hpp"   // folded: Map403740
struct W403740 { char pad_00[0x34]; RGE_Map* map_34; };
struct P403740 { char pad_00[0x8c]; W403740* world_8c; };
#include "ui/C_vt621200.hpp"   // folded: M_402110v, M403740
#include "app/C_vt61CE24.hpp"   // folded: U403740, U_402110
#endif

// 0x409DE0 (formerly app/free_app.cpp).

#ifndef MATCHED_NATIVE
// Views for the attack action's update (0x401930) and range step (0x402230).
// Unit +0x10: the unit's own master copy (+0x5E work range, +0x70 flags).
struct D401930 {
    char pad_00[0x5e];
    short range_5e;               // +0x5E
    char pad_60[0x70 - 0x60];
    unsigned char flags_70;       // +0x70
};
// Unit +0x18: the unit's sprite/animation object.
class S401930 {
public:
    virtual void s_0(); virtual void s_4(); virtual void s_8(); virtual void s_c(); virtual void s_10(); virtual void s_14();
    virtual void s_18(); virtual void s_1c(); virtual void s_20();
    virtual char V_24(D401930* d, short frame);   // +0x24
    virtual char V_28(D401930* d);   // +0x28
};
// Object found by the unit's +0x78 id (0x5EB0F0).
class O401930 {
public:
    char pad_00[0xf4];
    int field_f4;                 // +0xF4
    int M_46C770(int a, int b);   // 0x46C770
};
class U401930;
class W401930 {
public:
    char pad_00[0xa8];
    float rate_a8;                // +0xA8 frame time
    U401930* Get_5EA420(int id);
    O401930* Find_5EB0F0(int id);
};
class P401930 {
public:
    virtual void p_0(); virtual void p_4(); virtual void p_8(); virtual void p_c(); virtual void p_10(); virtual void p_14();
    virtual void p_18();
    virtual int V_1C(int player);   // +0x1C
    char pad_04[0x8c - 4];
    W401930* world_8c;            // +0x8C
    char pad_90[0x9c - 0x90];
    int id_9c;                    // +0x9C
    int Get_48F970();
};
#include "ui/C_vt620E50.hpp"   // folded: M401930L
// Unit AI (0x52BDA0).
class A401930 {
public:
    virtual void a_0(); virtual void a_4(); virtual void a_8(); virtual void a_c(); virtual void a_10(); virtual void a_14();
    virtual void a_18(); virtual void a_1c(); virtual void a_20(); virtual void a_24(); virtual void a_28(); virtual void a_2c();
    virtual void a_30(); virtual void a_34(); virtual void a_38(); virtual void a_3c(); virtual void a_40(); virtual void a_44();
    virtual void a_48(); virtual void a_4c(); virtual void a_50(); virtual void a_54(); virtual void a_58(); virtual void a_5c();
    virtual void a_60(); virtual void a_64(); virtual void a_68(); virtual void a_6c(); virtual void a_70(); virtual void a_74();
    virtual void a_78(); virtual void a_7c(); virtual void a_80(); virtual void a_84(); virtual void a_88(); virtual void a_8c();
    virtual void a_90(); virtual void a_94(); virtual void a_98(); virtual void a_9c(); virtual void a_a0(); virtual void a_a4();
    virtual void a_a8(); virtual void a_ac(); virtual void a_b0(); virtual void a_b4(); virtual void a_b8(); virtual void a_bc();
    virtual void a_c0(); virtual void a_c4();
    virtual int V_C8(int id);   // +0xC8
    char pad_04[0x169 - 4];
    unsigned char stance_169;     // +0x169
    char pad_16a[2];
    float hx_16c;                 // +0x16C
    float hy_170;                 // +0x170
    int Order_412BD0();
    void F_416D20();
    float HomeX() { return hx_16c; }
    float HomeY() { return hy_170; }
};
class U401930 {
public:
    virtual void u_0(); virtual void u_4(); virtual void u_8(); virtual void u_c(); virtual void u_10(); virtual void u_14();
    virtual void u_18(); virtual void u_1c(); virtual void u_20(); virtual void u_24(); virtual void u_28(); virtual void u_2c();
    virtual void u_30(); virtual void u_34(); virtual void u_38(); virtual void u_3c(); virtual void u_40(); virtual void u_44();
    virtual void u_48(); virtual void u_4c(); virtual void u_50(); virtual void u_54(); virtual void u_58(); virtual void u_5c();
    virtual void u_60(); virtual void u_64(); virtual void u_68(); virtual void u_6c(); virtual void u_70(); virtual void u_74();
    virtual void u_78(); virtual void u_7c(); virtual void u_80();
    virtual char V_84();   // +0x84
    virtual void u_88(); virtual void u_8c(); virtual void u_90(); virtual void u_94(); virtual void u_98(); virtual void u_9c();
    virtual void u_a0(); virtual void u_a4(); virtual void u_a8(); virtual void u_ac(); virtual void u_b0(); virtual void u_b4();
    virtual void u_b8(); virtual void u_bc(); virtual void u_c0(); virtual void u_c4(); virtual void u_c8(); virtual void u_cc();
    virtual void u_d0(); virtual void u_d4(); virtual void u_d8(); virtual void u_dc(); virtual void u_e0(); virtual void u_e4();
    virtual void u_e8(); virtual void u_ec(); virtual void u_f0(); virtual void u_f4(); virtual void u_f8();
    virtual unsigned char V_FC(P401930* owner);   // +0xFC
    virtual void u_100(); virtual void u_104(); virtual void u_108(); virtual void u_10c(); virtual void u_110(); virtual void u_114();
    virtual float V_118();   // +0x118
    virtual void u_11c(); virtual void u_120(); virtual void u_124();
    virtual float V_128();   // +0x128
    virtual void u_12c(); virtual void u_130(); virtual void u_134(); virtual void u_138(); virtual void u_13c(); virtual void u_140();
    virtual void u_144(); virtual void u_148(); virtual void u_14c(); virtual void u_150(); virtual void u_154(); virtual void u_158();
    virtual void u_15c(); virtual void u_160(); virtual void u_164(); virtual void u_168(); virtual void u_16c();
    virtual void V_170(int a1, int a2, int a3, int a4, int a5, int a6);   // +0x170
    virtual void u_174(); virtual void u_178(); virtual void u_17c(); virtual void u_180(); virtual void u_184(); virtual void u_188();
    virtual void u_18c(); virtual void u_190(); virtual void u_194(); virtual void u_198(); virtual void u_19c(); virtual void u_1a0();
    virtual void u_1a4(); virtual void u_1a8(); virtual void u_1ac(); virtual void u_1b0(); virtual void u_1b4(); virtual void u_1b8();
    virtual void u_1bc(); virtual void u_1c0(); virtual void u_1c4(); virtual void u_1c8(); virtual void u_1cc(); virtual void u_1d0();
    virtual void u_1d4(); virtual void u_1d8(); virtual void u_1dc(); virtual void u_1e0(); virtual void u_1e4(); virtual void u_1e8();
    virtual void u_1ec(); virtual void u_1f0(); virtual void u_1f4(); virtual void u_1f8(); virtual void u_1fc(); virtual void u_200();
    virtual void u_204(); virtual void u_208(); virtual void u_20c(); virtual void u_210(); virtual void u_214(); virtual void u_218();
    virtual void u_21c(); virtual void u_220(); virtual void u_224(); virtual void u_228(); virtual void u_22c(); virtual void u_230();
    virtual void u_234(); virtual void u_238(); virtual void u_23c(); virtual void u_240(); virtual void u_244(); virtual void u_248();
    virtual void u_24c(); virtual void u_250(); virtual void u_254(); virtual void u_258(); virtual void u_25c(); virtual void u_260();
    virtual void u_264(); virtual void u_268(); virtual void u_26c(); virtual void u_270(); virtual void u_274(); virtual void u_278();
    virtual void u_27c(); virtual void u_280(); virtual void u_284(); virtual void u_288(); virtual void u_28c(); virtual void u_290();
    virtual void u_294(); virtual void u_298(); virtual void u_29c(); virtual void u_2a0(); virtual void u_2a4(); virtual void u_2a8();
    virtual void u_2ac(); virtual void u_2b0(); virtual void u_2b4(); virtual void u_2b8(); virtual void u_2bc(); virtual void u_2c0();
    virtual void u_2c4(); virtual void u_2c8(); virtual void u_2cc(); virtual void u_2d0(); virtual void u_2d4(); virtual void u_2d8();
    virtual void u_2dc(); virtual void u_2e0();
    virtual int V_2E4(int i);   // +0x2E4
    virtual void u_2e8(); virtual void u_2ec();
    virtual char V_2F0(U401930* t, float x, float y);   // +0x2F0
    int id_04;                    // +0x04
    RGE_Master_Combat_Object* master_08;           // +0x08
    P401930* owner_0c;            // +0x0C
    D401930* data_10;             // +0x10
    char pad_14[4];
    S401930* sprite_18;           // +0x18
    char pad_1c[4];
    int field_20;                 // +0x20
    char pad_24[0x38 - 0x24];
    float x_38;                   // +0x38
    float y_3c;                   // +0x3C
    float z_40;                   // +0x40
    char pad_44[0x48 - 0x44];
    unsigned char state_48;       // +0x48
    char pad_49[0x78 - 0x49];
    int field_78;                 // +0x78
    A401930* Get_52BDA0();
    float Dist_52B460(U401930* t);
    float Dist_52B510(float x, float y, float z);
    void M_435830();
};
class L401930 {
public:
    virtual void l_0(); virtual void l_4(); virtual void l_8(); virtual void l_c();
    virtual unsigned char Poll_10();   // +0x10
};
#include <math.h>
#define ACT ((U401930*)actor_08)
#define TGT ((U401930*)target_10)

#endif

#ifndef MATCHED_NATIVE
// 0x402110 — retarget to unit t (a type-80 unit's +0x1C4 holder replaces it
// when the actor has +0x138 range): accept if already moving to it, else when
// in work range (0x52BDA0 slot +0xC8) or within the +0x4C range (+0.5 when
// slot +0x128 <= 0.1): set the target, store its point, state 4.
#include "ui/C_vt621200.hpp"   // folded: M_402110v, M403740
#endif

#ifndef MATCHED_NATIVE
// 0x402230 — attack range step (state 6). Returns 2 when an obstruction
// blocks the target and it is out of range, 0 after a state change (too
// close: 0x1FE; out of range: 0x1FD and re-approach with state 4, or give up
// with 0xD), else 1 with *out = 1 when the actor can start the attack
// (slot +0x2F0 accepts the target point) and slot +0x84 reports ready.
// A moving target is re-measured once it has moved more than 0.5 on an axis;
// a type-0x27 target also counts its two linked objects (slot +0x2E4).
// Matched 2026-12-17 (Scripts/guided_search.py, blk 16 -> 0): the out-of-range
// give-up `SetState(0xD)` jumps to the final `return 0` (label `ret0`) instead of
// returning itself; that one shared return lets the six 0xD exits cross-jump like
// the original (96 inline/goto combinations of the 0xD tails had not found it).
class G402230 { public: char pad_00[0x41c]; W401930* world_41c; };
#endif

// 0x402890 — master-object upgrade: remap the +0x40/+0x44/+0x48 references
// from the old task entry to the new one, else from the actor's current
// master defaults (+0xC8/+0x11C/+0x18) to the new master's.
struct E_402890 {
    char pad_00[0x34];
    int f34, f38, f3c, f40;       // +0x34..+0x40
};

class D61C524 { public: virtual void Delete(int flags); };

// 0x4095A0 / 0x409600 / 0x409660 — base action (vptr 0x61D2C0) ctor bodies and
// load, as methods of the base-action model RGE_Action_Attack (formerly view S409600).
// 0x409600 — base constructor: default fields, vtable, optional hook.
extern char g_vt_61D2C0f;
extern void __cdecl sub_4BE980(int fd, void* buf, int n);
extern float g_61c718;
extern float g_6611fc;
// Nested lookup behind the +0x08 unit: unit->field_08->field_f8->field_04[idx].
class W409600C {
public:
    char pad_00[4];
    RGE_Task** field_04;   // +0x04
};
class W409600B {
public:
    char pad_00[0xf8];
    W409600C* field_f8;           // +0xf8
};
#include "sim/C_vt627094.hpp"   // folded: W409600

#ifndef MATCHED_NATIVE
class N409810 {
public:
    N409810(RGE_Action_Object* u);
    int f0, f4, f8;
};
#endif

// 0x409880 — slot +0x10: rebuild the +0x10 / +0x14 object pointers from the
// ids loaded into them (unit 0x529B40), refresh their ids, and relink the
// +0x34 list (0x405860).
#ifndef MATCHED_NATIVE
class R409880 { public: RGE_Action_Object* Relink_529B40(int id); };
class L409880 { public: void Relink_405860(); };

// 0x4098D0 — base action save (vtable +0x14): type, state, the ids of the
// +0x10/+0x14 objects (-1 when unset), the stored point/parameters, the +0x30
// record id, the sub-action list (0x405880) and the +0x38 master id.
struct Id72_4098D0 { char pad[0x72]; short id_72; };

// 0x409A80 — Check_409A40, then the +0x34 sub-action list's slot +0x10 while
// it holds entries, else state == 1 (the ternary drops VC6's xor eax).
class L409A80 {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual bool Done_10();                     // +0x10
    char pad_04[4];
    int count_08;                 // +0x08
};
#endif

#ifndef MATCHED_NATIVE
// 0x409BD0 — re-target the +0x30 entry: find the entry with the same +0x06 id
// in the object's +0xF8 list (searching backwards), restart the actor's 0x40
// slot with the matching +0x34..+0x40 value, notify via slot +0x44 and the
// +0x34 list's slot +0x1C, and store the new entry; no list clears both.
struct E_409BD0 {
    char pad_00[6];
    short id_06;                  // +0x06
    char pad_08[0x34 - 8];
    int f34, f38, f3c, f40;       // +0x34..+0x40
    int Match(int d)
    {
        if (d == f34) return f34;
        if (d == f38) return f38;
        if (d == f3c) return f3c;
        if (d == f40) return f40;
        return 0;
    }
};
struct L_409BD0 {
    char pad_00[4];
    E_409BD0** items_04;          // +0x04
    short count_08;               // +0x08
};
struct O_409BD0 {
    char pad_00[0xf8];
    L_409BD0* list_f8;            // +0xF8
};
class Q_409BD0 {
public:
    virtual void q0(); virtual void q1(); virtual void q2(); virtual void q3();
    virtual void q4(); virtual void q5(); virtual void q6();
    virtual void V_1C(O_409BD0* o, E_409BD0* from, E_409BD0* to);
};
#endif

// 0x409CC0 — action state name (state +0x0C) into buf.
#include <string.h>

// 0x409E10 (formerly app/free_app.cpp).
#include "app/S40SetBulk.hpp"

#ifndef MATCHED_NATIVE
#include "app/C_vt61CAB4.hpp"   // folded: TActList, T628FE4Sub, T6280B4ActionList, T402AF0List, L403250, V403FC0, T61C800List, T6288B8List, T548870List, T530A20List, T5377F0Acts, Q4015F0, T621518Queue
#endif

#undef MOVE_FIELDS
#undef T3_FIELDS
#undef V8
#undef ACT
#undef TGT

#ifndef MATCHED_NATIVE
#define MOVE_FIELDS \
    short type_04;                /* +0x04 */ \
    char pad_06[2]; \
    U401000* unit_08;             /* +0x08 */ \
    char pad_0c[0x20 - 0x0c]; \
    float field_20;               /* +0x20 */ \
    float field_24;               /* +0x24 */ \
    float field_28;               /* +0x28 */ \
    char pad_2c[0x40 - 0x2c]; \
    int field_40;                 /* +0x40 */ \
    int field_44;                 /* +0x44 */ \
    int field_48;                 /* +0x48 */ \
    float field_4c;               /* +0x4C */ \
    int field_50;                 /* +0x50 */ \
    short field_54;               /* +0x54 */ \
    short field_56;               /* +0x56 */ \
    unsigned char field_58;       /* +0x58 */ \
    unsigned char field_59;       /* +0x59 */ \
    unsigned char field_5a;       /* +0x5A */ \
    char pad_5b; \
    float field_5c;               /* +0x5C */ \
    float field_60;               /* +0x60 */ \
    float field_64;               /* +0x64 */
#endif
#ifndef MATCHED_NATIVE
// 0x401000 — move-to action load ctor: base 0x4095A0(fd, a2, 1), the saved
// fields, the three master-object references rebuilt from saved ids, and the
// +0x5C point when the data version is >= 9.02.
MATCH_FUNC(0x401000)
T_401000::T_401000(int fd, int a2) : BActApp(fd, a2, 1)
{
    short id;
    this->type_04 = 9;
    sub_4BE980(fd, &this->field_4c, 4);
    sub_4BE980(fd, &this->field_50, 4);
    sub_4BE980(fd, &this->field_54, 2);
    sub_4BE980(fd, &this->field_56, 2);
    sub_4BE980(fd, &this->field_58, 1);
    sub_4BE980(fd, &this->field_59, 1);
    sub_4BE980(fd, &this->field_5a, 1);
    sub_4BE980(fd, &id, 2);
    this->field_40 = this->unit_08->Get_529B60(id);
    sub_4BE980(fd, &id, 2);
    this->field_44 = this->unit_08->Get_529B60(id);
    sub_4BE980(fd, &id, 2);
    this->field_48 = this->unit_08->Get_529B60(id);
    if (g_6611fc >= 9.02f)
    {
        sub_4BE980(fd, &this->field_5c, 4);
        sub_4BE980(fd, &this->field_60, 4);
        sub_4BE980(fd, &this->field_64, 4);
    }
}
#endif
#undef MOVE_FIELDS

#ifndef MATCHED_NATIVE
#define MOVE_FIELDS \
    short type_04;                /* +0x04 */ \
    char pad_06[2]; \
    U401000* unit_08;             /* +0x08 */ \
    char pad_0c[0x20 - 0x0c]; \
    float field_20;               /* +0x20 */ \
    float field_24;               /* +0x24 */ \
    float field_28;               /* +0x28 */ \
    char pad_2c[0x40 - 0x2c]; \
    int field_40;                 /* +0x40 */ \
    int field_44;                 /* +0x44 */ \
    int field_48;                 /* +0x48 */ \
    float field_4c;               /* +0x4C */ \
    int field_50;                 /* +0x50 */ \
    short field_54;               /* +0x54 */ \
    short field_56;               /* +0x56 */ \
    unsigned char field_58;       /* +0x58 */ \
    unsigned char field_59;       /* +0x59 */ \
    unsigned char field_5a;       /* +0x5A */ \
    char pad_5b; \
    float field_5c;               /* +0x5C */ \
    float field_60;               /* +0x60 */ \
    float field_64;               /* +0x64 */
#endif
MATCH_FUNC(0x401150)
RGE_Action_Attack* RGE_Action_Attack::D_401150(int flags)
{
    Dtor_4013E0();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}
#undef MOVE_FIELDS

#ifndef MATCHED_NATIVE
#define MOVE_FIELDS \
    short type_04;                /* +0x04 */ \
    char pad_06[2]; \
    U401000* unit_08;             /* +0x08 */ \
    char pad_0c[0x20 - 0x0c]; \
    float field_20;               /* +0x20 */ \
    float field_24;               /* +0x24 */ \
    float field_28;               /* +0x28 */ \
    char pad_2c[0x40 - 0x2c]; \
    int field_40;                 /* +0x40 */ \
    int field_44;                 /* +0x44 */ \
    int field_48;                 /* +0x48 */ \
    float field_4c;               /* +0x4C */ \
    int field_50;                 /* +0x50 */ \
    short field_54;               /* +0x54 */ \
    short field_56;               /* +0x56 */ \
    unsigned char field_58;       /* +0x58 */ \
    unsigned char field_59;       /* +0x59 */ \
    unsigned char field_5a;       /* +0x5A */ \
    char pad_5b; \
    float field_5c;               /* +0x5C */ \
    float field_60;               /* +0x60 */ \
    float field_64;               /* +0x64 */
#endif
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x401170)
T_401170::T_401170(RGE_Action_Object* unit, RGE_Action_Object* target, int a3, int a4, int a5, float a6,
                   float a7, short a8, short a9)
    : B401170(unit, 1)
{
    this->type_04 = 9;
    if (((RGE_Master_Combat_Object*)this->unit_08->master_08)->blast_width_138 > 0.0f &&
        ((RGE_Master_Combat_Object*)target->master_08)->type_04 == 0x50 && ((TRIBE_Building_Object*)target)->field_1c4 != 0)
        target = ((TRIBE_Building_Object*)target)->field_1c4;
    M_402960(target);
    if (target != 0)
    {
        this->field_5c = target->world_x_38;
        this->field_60 = target->world_y_3c;
        this->field_64 = target->world_z_40;
    }
    else
    {
        this->field_5c = -1.0f;
        this->field_60 = -1.0f;
        this->field_64 = -1.0f;
    }
    this->field_20 = -1.0f;
    this->field_24 = -1.0f;
    this->field_28 = -1.0f;
    this->field_40 = a3;
    this->field_44 = a4;
    this->field_48 = a5;
    this->field_4c = a6;
    this->field_50 = a7;
    this->field_54 = a8;
    this->field_56 = a9;
    this->field_58 = 0;
    this->field_5a = 0;
    if (target != 0 && target->owner_0c == unit->owner_0c)
        this->field_59 = 1;
    else
        this->field_59 = 0;
    if (!a3)
    {
        RGE_Master_Combat_Object* m = ((RGE_Master_Combat_Object*)this->unit_08->master_08);
        if (((int)m->run_graphic_CC))
            this->field_40 = ((int)m->run_graphic_CC);
        else
            this->field_40 = ((int)m->walk_graphic_C8);
    }
    if (!a4)
    {
        RGE_Master_Combat_Object* m = ((RGE_Master_Combat_Object*)this->unit_08->master_08);
        this->field_44 = ((int)m->attack_graphic_11c);
    }
    if (!a5)
    {
        RGE_Master_Combat_Object* m = ((RGE_Master_Combat_Object*)this->unit_08->master_08);
        this->field_48 = ((int)m->standing_graphic_18);
    }
    if (a6 == 0.0f)
    {
        RGE_Master_Combat_Object* m = ((RGE_Master_Combat_Object*)this->unit_08->master_08);
        this->field_4c = m->max_range_134;
    }
}
#endif
#undef MOVE_FIELDS

#ifndef MATCHED_NATIVE
#define MOVE_FIELDS \
    short type_04;                /* +0x04 */ \
    char pad_06[2]; \
    U401000* unit_08;             /* +0x08 */ \
    char pad_0c[0x20 - 0x0c]; \
    float field_20;               /* +0x20 */ \
    float field_24;               /* +0x24 */ \
    float field_28;               /* +0x28 */ \
    char pad_2c[0x40 - 0x2c]; \
    int field_40;                 /* +0x40 */ \
    int field_44;                 /* +0x44 */ \
    int field_48;                 /* +0x48 */ \
    float field_4c;               /* +0x4C */ \
    int field_50;                 /* +0x50 */ \
    short field_54;               /* +0x54 */ \
    short field_56;               /* +0x56 */ \
    unsigned char field_58;       /* +0x58 */ \
    unsigned char field_59;       /* +0x59 */ \
    unsigned char field_5a;       /* +0x5A */ \
    char pad_5b; \
    float field_5c;               /* +0x5C */ \
    float field_60;               /* +0x60 */ \
    float field_64;               /* +0x64 */
#endif
#ifndef MATCHED_NATIVE
// 0x4012F0 — move-to action ctor to a point: no target, defaults from the
// actor's master object for zero arguments.
MATCH_FUNC(0x4012F0)
T_4012F0::T_4012F0(RGE_Action_Object* unit, float x, float y, float z, int a5, int a6, int a7,
                   float a8, int a9, short a10, short a11)
    : BActApp(unit, 1)
{
    this->type_04 = 9;
    this->field_5c = -1.0f;
    this->field_60 = -1.0f;
    this->field_64 = -1.0f;
    this->field_20 = x;
    this->field_24 = y;
    this->field_28 = z;
    this->field_40 = a5;
    this->field_44 = a6;
    this->field_48 = a7;
    this->field_4c = a8;
    this->field_50 = a9;
    this->field_54 = a10;
    this->field_56 = a11;
    this->field_58 = 0;
    this->field_59 = 0;
    this->field_5a = 2;
    if (!a5)
    {
        RGE_Master_Combat_Object* m = this->unit_08->master_08;
        if (((int)m->run_graphic_CC))
            this->field_40 = ((int)m->run_graphic_CC);
        else
            this->field_40 = ((int)m->walk_graphic_C8);
    }
    if (!a6)
    {
        RGE_Master_Combat_Object* m = this->unit_08->master_08;
        this->field_44 = ((int)m->attack_graphic_11c);
    }
    if (!a7)
    {
        RGE_Master_Combat_Object* m = this->unit_08->master_08;
        this->field_48 = ((int)m->standing_graphic_18);
    }
    if (a8 == 0.0f)
    {
        RGE_Master_Combat_Object* m = this->unit_08->master_08;
        this->field_4c = m->max_range_134;
    }
}
#endif
#undef MOVE_FIELDS

#ifndef MATCHED_NATIVE
#define MOVE_FIELDS \
    short type_04;                /* +0x04 */ \
    char pad_06[2]; \
    U401000* unit_08;             /* +0x08 */ \
    char pad_0c[0x20 - 0x0c]; \
    float field_20;               /* +0x20 */ \
    float field_24;               /* +0x24 */ \
    float field_28;               /* +0x28 */ \
    char pad_2c[0x40 - 0x2c]; \
    int field_40;                 /* +0x40 */ \
    int field_44;                 /* +0x44 */ \
    int field_48;                 /* +0x48 */ \
    float field_4c;               /* +0x4C */ \
    int field_50;                 /* +0x50 */ \
    short field_54;               /* +0x54 */ \
    short field_56;               /* +0x56 */ \
    unsigned char field_58;       /* +0x58 */ \
    unsigned char field_59;       /* +0x59 */ \
    unsigned char field_5a;       /* +0x5A */ \
    char pad_5b; \
    float field_5c;               /* +0x5C */ \
    float field_60;               /* +0x60 */ \
    float field_64;               /* +0x64 */
#endif
MATCH_FUNC(0x4013E0)
void RGE_Action_Attack::Dtor_4013E0()
{
    *(void**)this = (void*)0x61C524;
    sub_409630();
}
#undef MOVE_FIELDS

#ifndef MATCHED_NATIVE
#define MOVE_FIELDS \
    short type_04;                /* +0x04 */ \
    char pad_06[2]; \
    U401000* unit_08;             /* +0x08 */ \
    char pad_0c[0x20 - 0x0c]; \
    float field_20;               /* +0x20 */ \
    float field_24;               /* +0x24 */ \
    float field_28;               /* +0x28 */ \
    char pad_2c[0x40 - 0x2c]; \
    int field_40;                 /* +0x40 */ \
    int field_44;                 /* +0x44 */ \
    int field_48;                 /* +0x48 */ \
    float field_4c;               /* +0x4C */ \
    int field_50;                 /* +0x50 */ \
    short field_54;               /* +0x54 */ \
    short field_56;               /* +0x56 */ \
    unsigned char field_58;       /* +0x58 */ \
    unsigned char field_59;       /* +0x59 */ \
    unsigned char field_5a;       /* +0x5A */ \
    char pad_5b; \
    float field_5c;               /* +0x5C */ \
    float field_60;               /* +0x60 */ \
    float field_64;               /* +0x64 */
#endif
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x4013F0)
void RGE_Action_Attack::Save_4013F0(int fd)
{
    short id;
    Save_4098D0(fd);
    sub_4BEBD0(fd, &field_4c, 4);
    sub_4BEBD0(fd, &field_50, 4);
    sub_4BEBD0(fd, &field_54, 2);
    sub_4BEBD0(fd, &field_56, 2);
    sub_4BEBD0(fd, &field_58, 1);
    sub_4BEBD0(fd, &field_59, 1);
    sub_4BEBD0(fd, &field_5a, 1);
    if ((*(Id72_4013F0 **)&field_40)) id = (*(Id72_4013F0 **)&field_40)->id_72; else id = -1;
    sub_4BEBD0(fd, &id, 2);
    if ((*(Id72_4013F0 **)&field_44)) id = (*(Id72_4013F0 **)&field_44)->id_72; else id = -1;
    sub_4BEBD0(fd, &id, 2);
    if ((*(Id72_4013F0 **)&field_48)) id = (*(Id72_4013F0 **)&field_48)->id_72; else id = -1;
    sub_4BEBD0(fd, &id, 2);
    sub_4BEBD0(fd, &world_x_5c, 4);
    sub_4BEBD0(fd, &field_60, 4);
    sub_4BEBD0(fd, &field_64, 4);
}
#endif
#undef MOVE_FIELDS

#ifndef MATCHED_NATIVE
#define MOVE_FIELDS \
    short type_04;                /* +0x04 */ \
    char pad_06[2]; \
    U401000* unit_08;             /* +0x08 */ \
    char pad_0c[0x20 - 0x0c]; \
    float field_20;               /* +0x20 */ \
    float field_24;               /* +0x24 */ \
    float field_28;               /* +0x28 */ \
    char pad_2c[0x40 - 0x2c]; \
    int field_40;                 /* +0x40 */ \
    int field_44;                 /* +0x44 */ \
    int field_48;                 /* +0x48 */ \
    float field_4c;               /* +0x4C */ \
    int field_50;                 /* +0x50 */ \
    short field_54;               /* +0x54 */ \
    short field_56;               /* +0x56 */ \
    unsigned char field_58;       /* +0x58 */ \
    unsigned char field_59;       /* +0x59 */ \
    unsigned char field_5a;       /* +0x5A */ \
    char pad_5b; \
    float field_5c;               /* +0x5C */ \
    float field_60;               /* +0x60 */ \
    float field_64;               /* +0x64 */
#endif
#ifndef MATCHED_NATIVE
#define T3_FIELDS \
    short type_04;                /* +0x04 */ \
    char pad_06[2]; \
    RGE_Action_Object* unit_08;             /* +0x08 */ \
    char pad_0c[0x20 - 0x0c]; \
    float field_20;               /* +0x20 */ \
    float field_24;               /* +0x24 */ \
    char pad_28[0x30 - 0x28]; \
    int field_30;                 /* +0x30 */ \
    char pad_34[0x40 - 0x34]; \
    int field_40;                 /* +0x40 */
#endif
// The final state choice is a nested `if (r == 0) { out == 1 ? 6 : 0xd; return; } 6`:
// its codegen order gives the original's eax/edx vtable loads.
MATCH_FUNC(0x401500)
void RGE_Action_Attack::M_401500(char a1)
{
    int out;
    if (((G61C524*)this->actor_08->AI_52BDA0()) == 0)
    {
        SetState_4015F0(0xd);
        return;
    }
    if (this->actor_08->inside_obj_20 != 0)
    {
        SetState_4015F0(0xd);
        return;
    }
    if (a1)
        ((TRIBE_Combat_Object*)this->actor_08)->field_164 = 0;
    out = -1;
    int r = M_402230(&out);
    if (r == 2)
        SetState_4015F0(0xd);
    if (this->actor_08->Get_48E2D0() != 0.0f)
    {
        if (((G61C524*)this->actor_08->AI_52BDA0())->V_C8(this->targetId_18))
        {
            SetState_4015F0(4);
            return;
        }
    }
    if (r == 0)
    {
        if (out == 1)
            SetState_4015F0(6);
        else
            SetState_4015F0(0xd);
        return;
    }
    SetState_4015F0(6);
}
#undef MOVE_FIELDS
#undef T3_FIELDS

#ifndef MATCHED_NATIVE
#define MOVE_FIELDS \
    short type_04;                /* +0x04 */ \
    char pad_06[2]; \
    U401000* unit_08;             /* +0x08 */ \
    char pad_0c[0x20 - 0x0c]; \
    float field_20;               /* +0x20 */ \
    float field_24;               /* +0x24 */ \
    float field_28;               /* +0x28 */ \
    char pad_2c[0x40 - 0x2c]; \
    int field_40;                 /* +0x40 */ \
    int field_44;                 /* +0x44 */ \
    int field_48;                 /* +0x48 */ \
    float field_4c;               /* +0x4C */ \
    int field_50;                 /* +0x50 */ \
    short field_54;               /* +0x54 */ \
    short field_56;               /* +0x56 */ \
    unsigned char field_58;       /* +0x58 */ \
    unsigned char field_59;       /* +0x59 */ \
    unsigned char field_5a;       /* +0x5A */ \
    char pad_5b; \
    float field_5c;               /* +0x5C */ \
    float field_60;               /* +0x60 */ \
    float field_64;               /* +0x64 */
#endif
#ifndef MATCHED_NATIVE
#define T3_FIELDS \
    short type_04;                /* +0x04 */ \
    char pad_06[2]; \
    RGE_Action_Object* unit_08;             /* +0x08 */ \
    char pad_0c[0x20 - 0x0c]; \
    float field_20;               /* +0x20 */ \
    float field_24;               /* +0x24 */ \
    char pad_28[0x30 - 0x28]; \
    int field_30;                 /* +0x30 */ \
    char pad_34[0x40 - 0x34]; \
    int field_40;                 /* +0x40 */
#endif
MATCH_FUNC(0x4015E0)
int RGE_Action_Attack::M_4015E0()
{
    SetState_4015F0(1);
    return 1;
}
#undef MOVE_FIELDS
#undef T3_FIELDS

#ifndef MATCHED_NATIVE
#define MOVE_FIELDS \
    short type_04;                /* +0x04 */ \
    char pad_06[2]; \
    U401000* unit_08;             /* +0x08 */ \
    char pad_0c[0x20 - 0x0c]; \
    float field_20;               /* +0x20 */ \
    float field_24;               /* +0x24 */ \
    float field_28;               /* +0x28 */ \
    char pad_2c[0x40 - 0x2c]; \
    int field_40;                 /* +0x40 */ \
    int field_44;                 /* +0x44 */ \
    int field_48;                 /* +0x48 */ \
    float field_4c;               /* +0x4C */ \
    int field_50;                 /* +0x50 */ \
    short field_54;               /* +0x54 */ \
    short field_56;               /* +0x56 */ \
    unsigned char field_58;       /* +0x58 */ \
    unsigned char field_59;       /* +0x59 */ \
    unsigned char field_5a;       /* +0x5A */ \
    char pad_5b; \
    float field_5c;               /* +0x5C */ \
    float field_60;               /* +0x60 */ \
    float field_64;               /* +0x64 */
#endif
#ifndef MATCHED_NATIVE
#define T3_FIELDS \
    short type_04;                /* +0x04 */ \
    char pad_06[2]; \
    RGE_Action_Object* unit_08;             /* +0x08 */ \
    char pad_0c[0x20 - 0x0c]; \
    float field_20;               /* +0x20 */ \
    float field_24;               /* +0x24 */ \
    char pad_28[0x30 - 0x28]; \
    int field_30;                 /* +0x30 */ \
    char pad_34[0x40 - 0x34]; \
    int field_40;                 /* +0x40 */
#endif
#ifndef MATCHED_NATIVE
#define ACT ((U401930*)actor_08)
#endif
#ifndef MATCHED_NATIVE
#define TGT ((U401930*)target_10)
#endif
// State change: 2 resets the retry count; 4/5/11 (re)queue the sub-move
// (to the stored point for 5/11, else to the target, the +0x20 point or the
// +0x5C point), giving up with state 1 when there is nothing to move to;
// 6 runs the 0x402230 step; 7 and 1/13/14 restart the actor's 0x40 slot.
MATCH_FUNC(0x4015F0)
void RGE_Action_Attack::SetState_4015F0(unsigned char st)
{
#ifndef MATCHED_NATIVE
    subActions_34->Clear_4058C0();
    state_0c = st;
    switch (st)
    {
    case 2:
        field_5a = 0;
        return;
    case 4:
    case 5:
    case 11:
    {
        if (field_5a > 0)
            field_5a--;
        N4073F0* a;
        if (st == 5)
            a = new N4073F0(actor_08, world_x_5c, field_60, field_64, field_4c, field_40);
        else if (st == 11)
            a = new N4073F0(actor_08, world_x_5c, field_60, field_64, 0, field_40);
        else if (target_10 != 0)
            a = (N4073F0*)new N407460(actor_08, (int)target_10, field_4c, field_40);
        else if (targetX_20 != -1.0f)
            a = new N4073F0(actor_08, targetX_20, targetY_24, targetZ_28, field_4c, field_40);
        else if (world_x_5c != -1.0f)
            a = new N4073F0(actor_08, world_x_5c, field_60, field_64, field_4c, field_40);
        else
            a = 0;
        if (a == 0)
        {
            if (!field_3c)
                actor_08->M_407BF0(actor_08->id_04, actor_08->id_04, 0x1f9, 0x258, 0, 0);
            SetState_4015F0(1);
            return;
        }
        a->SetByte_409E10(1);
        subActions_34->Prepend_405F00(a);
        a->field_3d = field_3d;
        timer_2C = 0;
        return;
    }
    case 6:
    {
        if (target_10 == 0 && targetX_20 == -1.0f)
        {
            if (!field_3c)
                actor_08->M_407BF0(actor_08->id_04, actor_08->id_04, 0x1fa, 0x258, 0, 0);
            SetState_4015F0(1);
            return;
        }
        if (field_5a > 0 && target_10 != 0)
            field_5a = 0;
        int out = -1;
        int r = M_402230(&out);
        if (r == 1)
        {
            ((TRIBE_Combat_Object*)actor_08)->M_435830();
            SetState_4015F0(7);
            return;
        }
        if (r == 2)
        {
            SetState_4015F0(0xd);
            return;
        }
        if (field_54 == -1)
            actor_08->SetGraphic_52A380(field_44);
        else
            actor_08->SetGraphic_52A380(field_48);
        return;
    }
    case 7:
        actor_08->SetGraphic_52A380(field_44);
        field_58 = 1;
        return;
    case 1:
    case 13:
    case 14:
        actor_08->SetGraphic_52A380(field_48);
        return;
    }
#endif
}
#undef MOVE_FIELDS
#undef T3_FIELDS
#undef ACT
#undef TGT

#ifndef MATCHED_NATIVE
#define MOVE_FIELDS \
    short type_04;                /* +0x04 */ \
    char pad_06[2]; \
    U401000* unit_08;             /* +0x08 */ \
    char pad_0c[0x20 - 0x0c]; \
    float field_20;               /* +0x20 */ \
    float field_24;               /* +0x24 */ \
    float field_28;               /* +0x28 */ \
    char pad_2c[0x40 - 0x2c]; \
    int field_40;                 /* +0x40 */ \
    int field_44;                 /* +0x44 */ \
    int field_48;                 /* +0x48 */ \
    float field_4c;               /* +0x4C */ \
    int field_50;                 /* +0x50 */ \
    short field_54;               /* +0x54 */ \
    short field_56;               /* +0x56 */ \
    unsigned char field_58;       /* +0x58 */ \
    unsigned char field_59;       /* +0x59 */ \
    unsigned char field_5a;       /* +0x5A */ \
    char pad_5b; \
    float field_5c;               /* +0x5C */ \
    float field_60;               /* +0x60 */ \
    float field_64;               /* +0x64 */
#endif
#ifndef MATCHED_NATIVE
#define T3_FIELDS \
    short type_04;                /* +0x04 */ \
    char pad_06[2]; \
    RGE_Action_Object* unit_08;             /* +0x08 */ \
    char pad_0c[0x20 - 0x0c]; \
    float field_20;               /* +0x20 */ \
    float field_24;               /* +0x24 */ \
    char pad_28[0x30 - 0x28]; \
    int field_30;                 /* +0x30 */ \
    char pad_34[0x40 - 0x34]; \
    int field_40;                 /* +0x40 */
#endif
#ifndef MATCHED_NATIVE
#define ACT ((U401930*)actor_08)
#endif
#ifndef MATCHED_NATIVE
#define TGT ((U401930*)target_10)
#endif
#ifndef MATCHED_NATIVE
// 0x401930 — attack action update (slot +0x28). Advances the +0x2C timer,
// drops stale targets, follows a moving target (re-queueing the approach),
// handles a lost target (re-search through the AI or give up: state 1/5),
// ends on an allied target (0x1FB), then runs the state machine: 4/5/11 poll
// the approach move, 6 runs the 0x402230 range step, 7 waits for the attack
// frame and fires through 0x402850, 2 waits for the reload, 13 reports.
// WIP: one round-robin pick off. Case 4 of the poll switch loads the vtable
// for SetState(0xE) into edx (original eax), so the dead-target path's
// SetState(1) (edx) cross-jumps into it instead of keeping its own call:
// 5 bytes short, all later code identical. Tried: switch on a local, every
// inner/outer case source order, a goto for the shared 0x1FB tail, permute.py.
// close2: ralog -l: outer switch index is a pref pick, Poll_10's vptr rr eax
// (cursor 1), so SetState(0xE) gets edx; orig needs cursor 0 there. Rule-1
// split of the outer case 4/5/11 bodies: 303 (copies are not merged back).
// pickwhatif 2026-12-17: only rr cursor -1 just before the SetState(0xE) vptr (pick 54) matches: one rr pick fewer after the Poll_10 vptr (pure count).
// WIP 2026-12-17 goto-join study (20 tries, build/study/goto_join_log.txt): best 5 (baseline), no drop. Case-4 target SetState(0xE) copies fix the pick (orig eax) but leave a visible branch/call (9-13); V_170 tail copy merges away yet duplicate SetState stays visible (9); dead-path copy 10; locals 36.
WIP_FUNC(0x401930)
char RGE_Action_Attack::Update_401930()
{
    timer_2C += ACT->owner_0c->world_8c->rate_a8;
    if (target_10 && targetId_18 == -1)
        target_10 = 0;
    if (target2_14 && target2Id_1C == -1)
        target2_14 = 0;
    int id = ACT->field_78;
    O401930* obj = ACT->owner_0c->world_8c->Find_5EB0F0(id);
    if (targetId_18 != -1)
    {
        if (target_10 && ACT->owner_0c->world_8c->Get_5EA420(targetId_18) &&
            (!target_10 || TGT->state_48 < 3))
        {
            if (TGT->x_38 != world_x_5c || TGT->y_3c != field_60)
            {
                world_x_5c = TGT->x_38;
                field_60 = TGT->y_3c;
                field_64 = TGT->z_40;
                unsigned char r = TGT->V_FC(ACT->owner_0c);
                if (r != 0xf && (r != 0x80 || !TGT->master_08->fog_visibility_6d))
                {
                    if (state_0c == 4 || state_0c == 5)
                    {
                        if (ACT->owner_0c->id_9c == 0)
                            goto fail;
                        if (ACT->Get_52BDA0() && ACT->Get_52BDA0()->Order_412BD0() == -1)
                            goto fail;
                        if (state_0c != 5)
                        {
                            SetState_4015F0(5);
                            return 0;
                        }
                    }
                }
                else if (state_0c == 5 || state_0c == 11)
                {
                    SetState_4015F0(4);
                    return 0;
                }
            }
        }
        else
        {
            if (target_10 && !ACT->owner_0c->world_8c->Get_5EA420(targetId_18))
                SetTarget_402960(0);
            if (ACT->Get_52BDA0())
            {
                if (!target_10 || TGT->owner_0c->id_9c != 0 || ACT->master_08->cls_16 != 4)
                    ACT->Get_52BDA0()->F_416D20();
            }
            SetTarget_402960(0);
            targetX_20 = -1.0f;
            targetY_24 = -1.0f;
            targetZ_28 = -1.0f;
            if (!ACT->owner_0c->id_9c || ACT->owner_0c->Get_48F970() ||
                (ACT->Get_52BDA0() && ACT->Get_52BDA0()->Order_412BD0() == -1))
            {
                if (!field_3c)
                    ACT->V_170(ACT->id_04, ACT->id_04, 0x1fa, 0x258, 0, 0);
                SetState_4015F0(1);
                return 5;
            }
            if (!ACT->Get_52BDA0()->stance_169 && ACT->V_118() > 0.0f &&
                ACT->master_08->cls_16 != 4 && (!obj || !obj->field_f4))
            {
                SetState_4015F0(5);
                return 5;
            }
            if (!field_3c)
                ACT->V_170(ACT->id_04, ACT->id_04, 0x1fa, 0x258, 0, 0);
            SetState_4015F0(1);
            return 5;
        }
    }
    if (target2Id_1C != -1 && !ACT->owner_0c->world_8c->Get_5EA420(target2Id_1C))
        SetTarget2_409B50(0);
    if (target_10 && ACT->owner_0c->id_9c)
    {
        if ((!field_59 && TGT->master_08->cls_16 == 0x3a) || TGT->master_08->cls_16 != 0x3a)
        {
            if (ACT->owner_0c->V_1C(TGT->owner_0c->id_9c))
            {
                SetState_4015F0(1);
                if (!field_3c)
                    ACT->V_170(ACT->id_04, ACT->id_04, 0x1fb, 0x258, targetId_18, 0);
                return 1;
            }
        }
    }
    if (target_10 && TGT->field_20)
    {
        if (ACT->owner_0c->id_9c && !ACT->owner_0c->Get_48F970() &&
            (!ACT->Get_52BDA0() || ACT->Get_52BDA0()->Order_412BD0() != -1))
        {
            SetTarget_402960(0);
            targetX_20 = -1.0f;
            targetY_24 = -1.0f;
            targetZ_28 = -1.0f;
            if (ACT->Get_52BDA0())
                ACT->Get_52BDA0()->F_416D20();
            SetState_4015F0(5);
            return 0;
        }
        SetState_4015F0(1);
        if (!field_3c)
            ACT->V_170(ACT->id_04, ACT->id_04, 0x1fb, 0x258, targetId_18, 0);
        return 4;
    }
    switch (state_0c)
    {
    case 4:
    case 5:
    case 11:
        switch (subActions_34->Status_10())
        {
        case 4:
            SetState_4015F0(0xe);
            if (!field_3c)
                ACT->V_170(ACT->id_04, ACT->id_04, 0x1fb, 0x258, targetId_18, 0);
            return 4;
        case 1:
        case 2:
            if (state_0c == 5 || state_0c == 11)
            {
                if (!target_10)
                {
                    if (!field_3c)
                        ACT->V_170(ACT->id_04, ACT->id_04, 0x1fa, 0x258, 0, 0);
                    SetState_4015F0(1);
                    return 1;
                }
                unsigned char r = TGT->V_FC(ACT->owner_0c);
                if (r == 0 || (r == 0x80 && !TGT->master_08->fog_visibility_6d))
                {
                    if (state_0c == 5 && ACT->owner_0c->id_9c && field_4c >= 1.0f &&
                        !ACT->owner_0c->Get_48F970())
                    {
                        SetState_4015F0(0xb);
                        return 0;
                    }
                    goto fail;
                }
            }
            SetState_4015F0(6);
            return 0;
        fail:
            SetTarget_402960(0);
        case 3:
            SetState_4015F0(0xd);
            if (!field_3c)
                ACT->V_170(ACT->id_04, ACT->id_04, 0x1f9, 0x258, 0, 0);
            return 3;
        case 0:
            if (target_10 && fabs(field_4c) > 1e-7f &&
                ACT->Dist_52B460(TGT) <= field_4c)
            {
                SetState_4015F0(6);
                return 0;
            }
            break;
        }
        break;
    case 6:
    {
        int out = -1;
        int r = M_402230(&out);
        if (r == 2)
        {
            SetState_4015F0(0xd);
            return 0;
        }
        if (r == 1)
        {
            ACT->M_435830();
            SetState_4015F0(7);
            return 0;
        }
        break;
    }
    case 7:
        if (!field_58 && ACT->V_84() == 1)
        {
            if (!target_10 && !field_5a)
            {
                SetState_4015F0(2);
                return 0;
            }
            ACT->M_435830();
            SetState_4015F0(6);
            if (state_0c == 0xd || state_0c == 4 || state_0c == 5)
                return 0;
            SetState_4015F0(7);
        }
        if (!field_58)
        {
            if (ACT->sprite_18->V_28(ACT->data_10) != 1 && (ACT->data_10->flags_70 & 1))
                return 0;
            if (!target_10 && !field_5a)
            {
                SetState_4015F0(2);
                return 0;
            }
            SetState_4015F0(6);
            return 0;
        }
        if (ACT->master_08->cls_16 == 0x33 && ACT->owner_0c->Get_48F970())
        {
            M_402850();
            return 1;
        }
        {
            U401930* u = ACT;
            short frame;
            if (u->master_08->projectile_144 == -1)
                frame = (short)(u->data_10->range_5e * 0.5f);
            else
                frame = field_56;
            if (frame && !u->sprite_18->V_24(u->data_10, frame))
                return 0;
            M_402850();
            return 0;
        }
    case 1:
        return 1;
    case 2:
        if (ACT->sprite_18->V_28(ACT->data_10) != 1)
            return 0;
        SetTarget_402960(0);
        if (!field_3c)
            ACT->V_170(ACT->id_04, ACT->id_04, 0x1fa, 0x258, 0, 0);
        SetState_4015F0(1);
        if (field_3c == 1)
            return 5;
        return 2;
    case 13:
        if (!field_3c)
            ACT->V_170(ACT->id_04, ACT->id_04, 0x1f9, 0x258, 0, 0);
        return 3;
    }
    return 0;
}
#endif
#undef MOVE_FIELDS
#undef T3_FIELDS
#undef ACT
#undef TGT

#ifndef MATCHED_NATIVE
#define MOVE_FIELDS \
    short type_04;                /* +0x04 */ \
    char pad_06[2]; \
    U401000* unit_08;             /* +0x08 */ \
    char pad_0c[0x20 - 0x0c]; \
    float field_20;               /* +0x20 */ \
    float field_24;               /* +0x24 */ \
    float field_28;               /* +0x28 */ \
    char pad_2c[0x40 - 0x2c]; \
    int field_40;                 /* +0x40 */ \
    int field_44;                 /* +0x44 */ \
    int field_48;                 /* +0x48 */ \
    float field_4c;               /* +0x4C */ \
    int field_50;                 /* +0x50 */ \
    short field_54;               /* +0x54 */ \
    short field_56;               /* +0x56 */ \
    unsigned char field_58;       /* +0x58 */ \
    unsigned char field_59;       /* +0x59 */ \
    unsigned char field_5a;       /* +0x5A */ \
    char pad_5b; \
    float field_5c;               /* +0x5C */ \
    float field_60;               /* +0x60 */ \
    float field_64;               /* +0x64 */
#endif
#ifndef MATCHED_NATIVE
#define T3_FIELDS \
    short type_04;                /* +0x04 */ \
    char pad_06[2]; \
    RGE_Action_Object* unit_08;             /* +0x08 */ \
    char pad_0c[0x20 - 0x0c]; \
    float field_20;               /* +0x20 */ \
    float field_24;               /* +0x24 */ \
    char pad_28[0x30 - 0x28]; \
    int field_30;                 /* +0x30 */ \
    char pad_34[0x40 - 0x34]; \
    int field_40;                 /* +0x40 */
#endif
#ifndef MATCHED_NATIVE
#define ACT ((U401930*)actor_08)
#endif
#ifndef MATCHED_NATIVE
#define TGT ((U401930*)target_10)
#endif
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x402110)
int RGE_Action_Attack::Retarget_402110(RGE_Action_Object* t, int a2, int a3, int a4)
{
    if (t != 0)
    {
        if (((RGE_Master_Combat_Object*)actor_08->master_08)->blast_width_138 > 0.0f && t->master_08->type_04 == 0x50 && ((TRIBE_Building_Object*)t)->field_1c4)
            t = ((TRIBE_Building_Object*)t)->field_1c4;
        if (t == (RGE_Action_Object*)target_10)
        {
            if (state_0c == 4 || state_0c == 5 || state_0c == 11 || state_0c == 6 || state_0c == 7)
                return 1;
        }
        if (actor_08->Get_48E2D0() != 0.0f && ((G61C524*)actor_08->AI_52BDA0())->V_C8(t->id_04))
            goto set;
        {
        float d = actor_08->Dist_52B460(t);
        float r = field_4c;
        if (actor_08->F_474800() <= 0.1f)
            r += 0.5f;
        if (d <= r)
            goto set;
        }
    }
    return 0;
set:
    field_5a = 0;
    SetTarget_402960(t);
    world_x_5c = t->world_x_38;
    field_60 = t->world_y_3c;
    field_64 = t->world_z_40;
    SetState_4015F0(4);
    return 1;
}
#endif
#undef MOVE_FIELDS
#undef T3_FIELDS
#undef ACT
#undef TGT

#ifndef MATCHED_NATIVE
#define MOVE_FIELDS \
    short type_04;                /* +0x04 */ \
    char pad_06[2]; \
    U401000* unit_08;             /* +0x08 */ \
    char pad_0c[0x20 - 0x0c]; \
    float field_20;               /* +0x20 */ \
    float field_24;               /* +0x24 */ \
    float field_28;               /* +0x28 */ \
    char pad_2c[0x40 - 0x2c]; \
    int field_40;                 /* +0x40 */ \
    int field_44;                 /* +0x44 */ \
    int field_48;                 /* +0x48 */ \
    float field_4c;               /* +0x4C */ \
    int field_50;                 /* +0x50 */ \
    short field_54;               /* +0x54 */ \
    short field_56;               /* +0x56 */ \
    unsigned char field_58;       /* +0x58 */ \
    unsigned char field_59;       /* +0x59 */ \
    unsigned char field_5a;       /* +0x5A */ \
    char pad_5b; \
    float field_5c;               /* +0x5C */ \
    float field_60;               /* +0x60 */ \
    float field_64;               /* +0x64 */
#endif
#ifndef MATCHED_NATIVE
#define T3_FIELDS \
    short type_04;                /* +0x04 */ \
    char pad_06[2]; \
    RGE_Action_Object* unit_08;             /* +0x08 */ \
    char pad_0c[0x20 - 0x0c]; \
    float field_20;               /* +0x20 */ \
    float field_24;               /* +0x24 */ \
    char pad_28[0x30 - 0x28]; \
    int field_30;                 /* +0x30 */ \
    char pad_34[0x40 - 0x34]; \
    int field_40;                 /* +0x40 */
#endif
#ifndef MATCHED_NATIVE
#define ACT ((U401930*)actor_08)
#endif
#ifndef MATCHED_NATIVE
#define TGT ((U401930*)target_10)
#endif
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x402230)
int RGE_Action_Attack::M_402230(int* out)
{
    float dist = 3.4028235e38f;
    float x, x2, range, dx, dy, dz, hx, hy, d;
    if (target_10)
        dist = ACT->Dist_52B460(TGT);
    if (ACT->V_128() <= 0.1f)
        dist -= 0.5f;
    int id = ACT->field_78;
    O401930* obj = ACT->owner_0c->world_8c->Find_5EB0F0(id);
    if (obj && obj->field_f4 == 1 && target_10 && !obj->M_46C770(ACT->id_04, TGT->id_04))
    {
        if (dist > field_4c || (dist < field_50 && field_50 > 0.1f))
            return 2;
    }
    if (!target_10)
    {
        x = targetX_20;
        if (x != -1.0f)
            dist = ACT->Dist_52B510(x, targetY_24, targetZ_28);
        else
        {
            x2 = world_x_5c;
            if (x2 == -1.0f)
                goto fail;
            dist = ACT->Dist_52B510(x2, field_60, field_64);
        }
        if (dist < field_50)
        {
            *out = 0;
            if (!field_3c)
                ACT->V_170(ACT->id_04, ACT->id_04, 0x1fe, -1, -1, -1);
            if (ACT->V_118() == 0.0f || !ACT->Get_52BDA0()->V_C8(targetId_18))
            {
                SetState_4015F0(0xd);
                return 0;
            }
            return 0;
        }
        range = field_4c;
        if (ACT->V_128() <= 0.1f)
            range += 0.5f;
        if (dist > range)
        {
            *out = 2;
            if (!field_3c)
                ACT->V_170(ACT->id_04, ACT->id_04, 0x1fd, 0, 0, 0);
            if (ACT->V_118() != 0.0f && ACT->Get_52BDA0()->V_C8(targetId_18))
            {
                SetState_4015F0(4);
                return 0;
            }
        fail2:
            SetState_4015F0(0xd);
            return 0;
        }
    }
    else
    {
        if (TGT->owner_0c->id_9c > 0)
        {
            unsigned char r = TGT->V_FC(ACT->owner_0c);
            if (r == 0 || (r == 0x80 && !TGT->master_08->fog_visibility_6d))
            {
                if (!ACT->Get_52BDA0()->stance_169 && ACT->V_118() > 0.0f &&
                    ACT->Get_52BDA0()->V_C8(targetId_18) == 1)
                {
                    SetState_4015F0(5);
                    return 0;
                }
                goto fail2;
            }
        }
        if (TGT->x_38 != targetX_20 || TGT->y_3c != targetY_24 || TGT->z_40 != targetZ_28)
        {
            dx = TGT->x_38 - targetX_20;
            dy = TGT->y_3c - targetY_24;
            dz = TGT->z_40 - targetZ_28;
            if (dx > 0.5f || dx < -0.5f || dy > 0.5f || dy < -0.5f || dz > 0.5f || dz < -0.5f)
            {
                dist = ACT->Dist_52B460(TGT);
                if (dist < field_50)
                {
                    *out = 0;
                    if (!field_3c)
                        ACT->V_170(ACT->id_04, ACT->id_04, 0x1fe, -1, -1, -1);
                    if (ACT->V_118() == 0.0f || !ACT->Get_52BDA0()->V_C8(targetId_18))
                    {
                        SetState_4015F0(0xd);
                        return 0;
                    }
                    return 0;
                }
                range = field_4c;
                if (ACT->V_128() <= 0.1f)
                    range += 0.5f;
                if (TGT->master_08->cls_16 == 0x27)
                {
                    for (int i = 0; i < 2; i++)
                    {
                        W401930* w = ((G402230*)g_game_6645c4)->world_41c;
                        U401930* u = w->Get_5EA420(TGT->V_2E4(i));
                        if (u)
                        {
                            float du = ACT->Dist_52B460(u);
                            if (du < dist)
                                dist = du;
                        }
                    }
                }
                if (dist > range)
                {
                    *out = 2;
                    if (!field_3c)
                        ACT->V_170(ACT->id_04, ACT->id_04, 0x1fd, 0, 0, 0);
                    if (ACT->Get_52BDA0()->stance_169 == 1)
                    {
                        hx = TGT->x_38 - ACT->Get_52BDA0()->HomeX();
                        hy = TGT->y_3c - ACT->Get_52BDA0()->HomeY();
                        d = (float)sqrt(hx * hx + hy * hy);
                        if (d >= ACT->V_128() + 5.0f)
                        {
                        fail:
                            SetState_4015F0(0xd);
                            return 0;
                        }
                    }
                    if (ACT->V_118() != 0.0f && ACT->Get_52BDA0()->V_C8(targetId_18))
                    {
                        SetState_4015F0(4);
                        return 0;
                    }
                    SetState_4015F0(0xd);
                    goto ret0;
                }
                targetX_20 = TGT->x_38;
                targetY_24 = TGT->y_3c;
                targetZ_28 = TGT->z_40;
            }
        }
    }
    *out = 1;
    if (!ACT->V_2F0(TGT, targetX_20, targetY_24)) {
    ret0:
        return 0;
    }
    return ACT->V_84() != 0;
}
#endif
#undef MOVE_FIELDS
#undef T3_FIELDS
#undef ACT
#undef TGT

#ifndef MATCHED_NATIVE
#define MOVE_FIELDS \
    short type_04;                /* +0x04 */ \
    char pad_06[2]; \
    U401000* unit_08;             /* +0x08 */ \
    char pad_0c[0x20 - 0x0c]; \
    float field_20;               /* +0x20 */ \
    float field_24;               /* +0x24 */ \
    float field_28;               /* +0x28 */ \
    char pad_2c[0x40 - 0x2c]; \
    int field_40;                 /* +0x40 */ \
    int field_44;                 /* +0x44 */ \
    int field_48;                 /* +0x48 */ \
    float field_4c;               /* +0x4C */ \
    int field_50;                 /* +0x50 */ \
    short field_54;               /* +0x54 */ \
    short field_56;               /* +0x56 */ \
    unsigned char field_58;       /* +0x58 */ \
    unsigned char field_59;       /* +0x59 */ \
    unsigned char field_5a;       /* +0x5A */ \
    char pad_5b; \
    float field_5c;               /* +0x5C */ \
    float field_60;               /* +0x60 */ \
    float field_64;               /* +0x64 */
#endif
#ifndef MATCHED_NATIVE
#define T3_FIELDS \
    short type_04;                /* +0x04 */ \
    char pad_06[2]; \
    RGE_Action_Object* unit_08;             /* +0x08 */ \
    char pad_0c[0x20 - 0x0c]; \
    float field_20;               /* +0x20 */ \
    float field_24;               /* +0x24 */ \
    char pad_28[0x30 - 0x28]; \
    int field_30;                 /* +0x30 */ \
    char pad_34[0x40 - 0x34]; \
    int field_40;                 /* +0x40 */
#endif
#ifndef MATCHED_NATIVE
#define ACT ((U401930*)actor_08)
#endif
#ifndef MATCHED_NATIVE
#define TGT ((U401930*)target_10)
#endif
MATCH_FUNC(0x402850)
void RGE_Action_Attack::M_402850()
{
    if (this->target_10 != 0)
    {
        ((TRIBE_Combat_Object*)this->actor_08)->Slot_338(this->target_10, this->actor_08);
        this->field_58 = 0;
        return;
    }
    ((TRIBE_Combat_Object*)this->actor_08)->Slot_334(this->targetX_20, this->targetY_24, this->targetZ_28, this->actor_08);
    this->field_58 = 0;
}
#undef MOVE_FIELDS
#undef T3_FIELDS
#undef ACT
#undef TGT

#ifndef MATCHED_NATIVE
#define MOVE_FIELDS \
    short type_04;                /* +0x04 */ \
    char pad_06[2]; \
    U401000* unit_08;             /* +0x08 */ \
    char pad_0c[0x20 - 0x0c]; \
    float field_20;               /* +0x20 */ \
    float field_24;               /* +0x24 */ \
    float field_28;               /* +0x28 */ \
    char pad_2c[0x40 - 0x2c]; \
    int field_40;                 /* +0x40 */ \
    int field_44;                 /* +0x44 */ \
    int field_48;                 /* +0x48 */ \
    float field_4c;               /* +0x4C */ \
    int field_50;                 /* +0x50 */ \
    short field_54;               /* +0x54 */ \
    short field_56;               /* +0x56 */ \
    unsigned char field_58;       /* +0x58 */ \
    unsigned char field_59;       /* +0x59 */ \
    unsigned char field_5a;       /* +0x5A */ \
    char pad_5b; \
    float field_5c;               /* +0x5C */ \
    float field_60;               /* +0x60 */ \
    float field_64;               /* +0x64 */
#endif
#ifndef MATCHED_NATIVE
#define T3_FIELDS \
    short type_04;                /* +0x04 */ \
    char pad_06[2]; \
    RGE_Action_Object* unit_08;             /* +0x08 */ \
    char pad_0c[0x20 - 0x0c]; \
    float field_20;               /* +0x20 */ \
    float field_24;               /* +0x24 */ \
    char pad_28[0x30 - 0x28]; \
    int field_30;                 /* +0x30 */ \
    char pad_34[0x40 - 0x34]; \
    int field_40;                 /* +0x40 */
#endif
#ifndef MATCHED_NATIVE
#define ACT ((U401930*)actor_08)
#endif
#ifndef MATCHED_NATIVE
#define TGT ((U401930*)target_10)
#endif
MATCH_FUNC(0x402890)
void RGE_Action_Attack::Remap_402890(RGE_Master_Combat_Object* m, E_402890* from, E_402890* to)
{
    if (field_40)
    {
        if (from && to && field_40 == from->f34)
            field_40 = to->f34;
        else if (field_40 == ((int)(RGE_Sprite*)((RGE_Master_Combat_Object*)actor_08->master_08)->walk_graphic_C8))
            field_40 = ((int)(RGE_Sprite*)m->walk_graphic_C8);
    }
    if (field_44)
    {
        if (from && to && field_44 == from->f38)
            field_44 = to->f38;
        else if (from && to && field_44 == from->f3c)
            field_44 = to->f3c;
        else if (field_44 == ((int)(RGE_Sprite*)((RGE_Master_Combat_Object*)actor_08->master_08)->attack_graphic_11c))
            field_44 = ((int)(RGE_Sprite*)m->attack_graphic_11c);
    }
    if (field_48)
    {
        if (from && to && field_48 == from->f38)
            field_48 = to->f38;
        else if (from && to && field_48 == from->f3c)
            field_48 = to->f3c;
        else if (field_48 == ((int)(RGE_Sprite*)actor_08->master_08->standing_graphic_18))
            field_48 = ((int)(RGE_Sprite*)m->standing_graphic_18);
    }
}
#undef MOVE_FIELDS
#undef T3_FIELDS
#undef ACT
#undef TGT

#ifndef MATCHED_NATIVE
#define MOVE_FIELDS \
    short type_04;                /* +0x04 */ \
    char pad_06[2]; \
    U401000* unit_08;             /* +0x08 */ \
    char pad_0c[0x20 - 0x0c]; \
    float field_20;               /* +0x20 */ \
    float field_24;               /* +0x24 */ \
    float field_28;               /* +0x28 */ \
    char pad_2c[0x40 - 0x2c]; \
    int field_40;                 /* +0x40 */ \
    int field_44;                 /* +0x44 */ \
    int field_48;                 /* +0x48 */ \
    float field_4c;               /* +0x4C */ \
    int field_50;                 /* +0x50 */ \
    short field_54;               /* +0x54 */ \
    short field_56;               /* +0x56 */ \
    unsigned char field_58;       /* +0x58 */ \
    unsigned char field_59;       /* +0x59 */ \
    unsigned char field_5a;       /* +0x5A */ \
    char pad_5b; \
    float field_5c;               /* +0x5C */ \
    float field_60;               /* +0x60 */ \
    float field_64;               /* +0x64 */
#endif
#ifndef MATCHED_NATIVE
#define T3_FIELDS \
    short type_04;                /* +0x04 */ \
    char pad_06[2]; \
    RGE_Action_Object* unit_08;             /* +0x08 */ \
    char pad_0c[0x20 - 0x0c]; \
    float field_20;               /* +0x20 */ \
    float field_24;               /* +0x24 */ \
    char pad_28[0x30 - 0x28]; \
    int field_30;                 /* +0x30 */ \
    char pad_34[0x40 - 0x34]; \
    int field_40;                 /* +0x40 */
#endif
MATCH_FUNC(0x402960)
void RGE_Action_Attack::SetTarget_402960(RGE_Static_Object* a1)
{
    if (a1 != this->target_10)
    {
        int p = (int)this->actor_08;
        *(int*)((char*)p + 0x164) = 0;
    }
    this->SetTarget_409AD0(a1);
}
#undef MOVE_FIELDS
#undef T3_FIELDS
