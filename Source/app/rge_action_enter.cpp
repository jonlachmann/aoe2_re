// rge_action_enter.cpp: TU003 of the original link order (0x402D50-0x4039B0), medium confidence; name: inferred: core vt:0x61C71C RGE_Action_Enter.
// Classes: vt:0x61C71C
// Assembled by Scripts/tu_move.py from Source/app/C_vt61C524.cpp, Source/app/C_vt61C71C.cpp; functions in address order (docs/source_layout.md).

// ---- from Source/app/C_vt61C71C.cpp
// RGE_Action_Enter — unit action, vtable 0x61C71C (type 3). Only the load ctor
// lives here: it must be the first function compiled in its TU to get the
// original's separate EH epilogue on the read branch (see C_vt61C524.cpp for
// the class's other bodies).
#include "Function.hpp"
#include "C_vt61C71C.hpp"

#ifndef MATCHED_NATIVE
void __cdecl sub_4BE980(int fd, void* buf, int n);
extern float g_6611fc;
extern float g_61c718;            // 9.92
// Action base: 0x4095A0 load ctor.
#include "app/BActApp.hpp"
// 0x402D50 — load ctor: base 0x4095A0(fd, a2, 1); the +0x40 flag is saved
// from data version 9.92 on, else 1.
class T_402D50 : public BActApp {
public:
    short type_04;                // +0x04
    char pad_06[0x40 - 6];
    int field_40;                 // +0x40
    T_402D50(int fd, int a2);
};
#endif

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
MATCH_FUNC(0x402D50)
T_402D50::T_402D50(int fd, int a2) : BActApp(fd, a2, 1)
{
    this->type_04 = 3;
    if (g_6611fc >= g_61c718)
    {
        sub_4BE980(fd, &this->field_40, 4);
        return;
    }
    this->field_40 = 1;
}
#endif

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
MATCH_FUNC(0x402DF0)
RGE_Action_Enter* RGE_Action_Enter::D_402DF0(int flags)
{
    Dtor_402EB0();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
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
MATCH_FUNC(0x402E10)
T_402E10::T_402E10(RGE_Action_Object* unit, int a2, RGE_Action_Object* target) : BActApp(unit, 1), field_40(1)
{
    this->type_04 = 3;
    this->field_30 = a2;
    if (target != 0 && ((RGE_Master_Combat_Object*)target->master_08)->type_04 == 0x50 && ((TRIBE_Building_Object*)target)->field_1c4 != 0)
        target = ((TRIBE_Building_Object*)target)->field_1c4;
    Hook_409AD0(target);
    TargetPoint_403740(&this->field_20, &this->field_24);
}
#endif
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
MATCH_FUNC(0x402EB0)
void RGE_Action_Enter::Dtor_402EB0()
{
    *(void**)this = (void*)0x61C71C;
    sub_409630();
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
MATCH_FUNC(0x402EC0)
void RGE_Action_Enter::M_402EC0(char a1)
{
    if (actor_08->inside_obj_20)
    {
        SetState_4015F0(0xd);
        return;
    }
    if (((RGE_Action_Object*)target_10) == 0 || target_10->CanAttach_DC())
    {
        SetState_4015F0(4);
        return;
    }
    if (((RGE_Master_Combat_Object*)target_10->master_08)->type_04 == 0x50)
        ((G402EC0*)g_game_6645c4)->V_44(0xbf9, actor_08->owner_0c->player_id);
    else
        ((G402EC0*)g_game_6645c4)->V_44(0xbfa, actor_08->owner_0c->player_id);
    SetState_4015F0(0xb);
}
#endif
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
// 0x402F50 — type-3 action state change: 11 queues a move to the target
// point; 4 posts 0xBF9/0xBFA for a refused target, completes in range through
// 0x403490, else queues a move (to a type-80 target, or to the 0x403740
// point and tells the target where to meet); 2/1/13/14 restart the actor's
// 0x40 slot (2 also sets the +0x2C delay).
MATCH_FUNC(0x402F50)
void RGE_Action_Enter::SetState_402F50(unsigned char st)
{
#ifndef MATCHED_NATIVE
    subActions_34->Clear_4058C0();
    state_0c = st;
    switch (st)
    {
    case 11:
    {
        TargetPoint_403740(&targetX_20, &targetY_24);
        N4073F0* a = new N4073F0(actor_08, targetX_20, targetY_24, targetZ_28, 0, ((int)task_30->moveGfx_34));
        if (a == 0)
        {
            SetState_4015F0(0xd);
            return;
        }
        subActions_34->Prepend_405F00(a);
        a->SetByte_409E10(1);
        a->field_3d = 2;
        return;
    }
    case 4:
    {
        int is50 = 0;
        if (((RGE_Action_Object*)target_10) != 0 && ((RGE_Master_Combat_Object*)target_10->master_08)->type_04 == 0x50)
            is50 = 1;
        if (((RGE_Action_Object*)target_10) != 0 && !target_10->CanAttach_DC())
        {
            if (is50)
                ((G402EC0*)g_game_6645c4)->V_44(0xbf9, actor_08->owner_0c->player_id);
            else
                ((G402EC0*)g_game_6645c4)->V_44(0xbfa, actor_08->owner_0c->player_id);
            SetState_4015F0(0xb);
            return;
        }
        if (((RGE_Action_Object*)target_10) != 0 && actor_08->Dist_52B460(((RGE_Action_Object*)target_10)) <= task_30->workRange_24 && Complete_403490())
        {
            SetState_4015F0(1);
            return;
        }
        int r = 0;
        N4073F0* a;
        if (is50)
            a = (N4073F0*)new N407460(actor_08, (int)target_10, task_30->workRange_24, ((int)task_30->moveGfx_34));
        else
        {
            r = TargetPoint_403740(&targetX_20, &targetY_24);
            a = new N4073F0(actor_08, targetX_20, targetY_24, targetZ_28, 0, ((int)task_30->moveGfx_34));
        }
        if (a == 0)
        {
            SetState_4015F0(0xd);
            return;
        }
        subActions_34->Prepend_405F00(a);
        a->SetByte_409E10(1);
        a->field_3d = 2;
        if (!is50 && ((RGE_Action_Object*)target_10) != 0)
        {
            if (r == 1)
                target_10->M_407C30(targetX_20, targetY_24, target_10->world_z_40, 0, 1, 0);
            else if (r == 2)
                target_10->M_407C30(actor_08->world_x_38, actor_08->world_y_3c, target_10->world_z_40, 0, 1, 0);
        }
        return;
    }
    case 2:
        timer_2C = 1.0f;
        actor_08->SetGraphic_52A380(((int)actor_08->master_08->standing_graphic_18));
        return;
    case 1:
    case 13:
    case 14:
        if (subActions_34 != 0)
            subActions_34->Clear_4058C0();
        actor_08->SetGraphic_52A380(((int)actor_08->master_08->standing_graphic_18));
        return;
    }
#endif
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
MATCH_FUNC(0x403250)
char RGE_Action_Enter::Update_403250()
{
    if ((targetId_18 != -1 && !actor_08->owner_0c->world_8c->GetObject_5EA420(targetId_18)) ||
        (target_10 && target_10->object_state_48 >= 3) ||
        (target_10 && !actor_08->owner_0c->IsSelf_4AAEE0(target_10->owner_0c->player_id) &&
         target_10->owner_0c->player_id != 0)) {
        SetTarget_402960(0);
        SetState_4015F0(0xb);
    }
    if (target2Id_1C != -1 && !actor_08->owner_0c->world_8c->GetObject_5EA420(target2Id_1C))
        SetTarget2_409B50(0);
    if (target_10 && target_10->objects_24 &&
        target_10->master_08->garrison_capacity_30 <= target_10->objects_24->count_4) {
        SetTarget_402960(0);
        SetState_4015F0(0xb);
    }
    switch (state_0c) {
    case 11: {
        unsigned char r = subActions_34->Status_10();
        if (r > 0 && r <= 3) {
            SetState_4015F0(1);
            break;
        }
        break;
    }
    case 4:
        if (target_10 && !target_10->M_52AD50()) {
            switch (subActions_34->Status_10()) {
            case 4:
            case 5:
                SetTarget_402960(0);
                SetState_4015F0(0xb);
                break;
            case 3:
                if (field_40 == 1) {
                    field_40 = 0;
                    SetState_4015F0(4);
                    return 0;
                }
                SetState_4015F0(2);
                return 0;
            case 1:
            case 2:
                if (actor_08->Dist_52B460(target_10) <= task_30->workRange_24) {
                    if (Complete_403490()) {
                        SetState_4015F0(1);
                        return 0;
                    }
                    SetState_4015F0(2);
                    return 0;
                }
                SetState_4015F0(2);
                break;
            }
        } else {
            SetTarget_402960(0);
            SetState_4015F0(0xb);
        }
        break;
    case 2:
        timer_2C -= actor_08->owner_0c->world_8c->delta_sec_a8;
        if (timer_2C > 0.0f)
            break;
        SetState_4015F0(4);
        break;
    case 1:
        return 1;
    case 13:
        actor_08->M_407BF0(actor_08->id_04, actor_08->id_04, 0x1f9, 0x269, 0, 0);
        return 3;
    }
    return 0;
}
#endif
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
MATCH_FUNC(0x403490)
int RGE_Action_Enter::Complete_403490()
{
    U403490* u = ((U403490*)actor_08);
    if (u->master_08->cls_16 == 4)
    {
        RGE_Master_Static_Object* m = target_10->master_08;
        if (m->cls_16 != 0x34 && m->id_10 != 0x52 && u->field_44 > 0.0f &&
            m->type_04 == 0x50)
        {
            short type = u->field_4c;
            if (type == 0xf || type == 0x10 || type == 0x11)
                type = 0;
            if (type == 0 || type == 1 || type == 2 || type == 3 || type == 0x38)
            {
            u->field_44 = (float)(int)(u->field_44 + 0.5f);
            actor_08->owner_0c->AddAttr_4AC310(type, actor_08->attribute_amount_held_44, 1);
            u = ((U403490*)actor_08);
            u->owner_0c->AddSN_4AA5D0(u->id_04, type, (int)u->field_44);
            ((U403490*)actor_08)->V_88(-1, 0);
            }
        }
    }
    RGE_Static_Object* t = target_10;
    if (t->master_08->type_04 == 0x50 && t->master_08->hit_points_2a * 0.2f >= t->hp_30)
    {
        g_game_6645c4->V_44(0xbeb, actor_08->owner_0c->player_id);
        if (!field_3c)
            actor_08->M_407BF0(actor_08->id_04, actor_08->id_04, 0x1f9, 0x269, 0, 0);
        SetState_4015F0(0xd);
        return 0;
    }
    unsigned char flags = actor_08->selected_36;
    actor_08->Attach_E0(t, 0);
    if (((U403490*)actor_08)->field_20 != 0)
    {
        int x, y;
        if (target_10->master_08->type_04 == 0x50 && actor_08->SoundPos_52C240(&y, &x) &&
            ((Z403490*)actor_08->owner_0c->world_8c->sounds_3c)->field_660 != 0)
            ((Z403490*)actor_08->owner_0c->world_8c->sounds_3c)->field_660->Play_51FF10(1, y, x, -1, -1);
        if (target_10->owner_0c->player_id == 0)
            target_10->ChangeOwner_408960(actor_08->owner_0c);
        if (!field_3c)
            actor_08->M_407BF0(actor_08->id_04, actor_08->id_04, 0x1fa, 0x269, 0, 0);
        SetState_4015F0(1);
        if (flags & 1)
        {
            H403490* h = g_game_6645c4->CurrentPlayer_41F840();
            if (h->field_24c == 0)
                h->SelectAdd_4AD680(target_10, 1);
        }
        return 1;
    }
    if (target_10->master_08->type_04 == 0x50)
        g_game_6645c4->V_44(0xbf9, actor_08->owner_0c->player_id);
    else
        g_game_6645c4->V_44(0xbfa, actor_08->owner_0c->player_id);
    SetTarget_402960(0);
    SetState_4015F0(0xd);
    return 0;
}
#endif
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
MATCH_FUNC(0x403740)
int RGE_Action_Enter::TargetPoint_403740(float* x, float* y)
{
    int b[2];
    int a[2];
    int c[2];
    if (((RGE_Action_Object*)target_10) != 0)
    {
        if (((T5836B0Units*)target_10->objects_24) != 0 &&
            target_10->master_08->garrison_capacity_30 <= target_10->objects_24->count_4)
        {
            *x = target_10->world_x_38;
            *y = ((RGE_Action_Object*)target_10)->world_y_3c;
            return 0;
        }
        if (!(target_10->Get_48E2D0() > 0.0f))
            goto tail;
        if ((target_10->ActionState_408B90() == 2 || target_10->ActionState_408B90() == 0) &&
            target_10->CanAttach_DC() == 1)
        {
            RGE_Action_Object* u = actor_08;
            a[0] = (int)u->world_x_38;
            a[1] = (int)u->world_y_3c;
            RGE_Action_Object* t = ((RGE_Action_Object*)target_10);
            b[0] = (int)t->world_x_38;
            b[1] = (int)t->world_y_3c;
            int r = u->Line_48E120(a, b, c, 2, 2, 1);
            if (r == 1)
            {
                *x = c[0] + 0.5f;
                *y = c[1] + 0.5f;
                return r;
            }
            u = actor_08;
            if (u->owner_0c->world_8c->map_34->TerrainAt_481740((int)u->world_x_38, (int)u->world_y_3c) == 2 &&
                target_10->ActionState_408B90() != 0xb && target_10->ActionState_408B90() != 4 &&
                target_10->ActionState_408B90() != 3)
            {
                *x = (float)floor(actor_08->world_x_38) + 0.5f;
                *y = (float)floor(actor_08->world_y_3c) + 0.5f;
                return 1;
            }
            *x = target_10->world_x_38;
            *y = ((RGE_Action_Object*)target_10)->world_y_3c;
            return 0;
        }
        if (target_10->ActionState_408B90() != 0xb && target_10->ActionState_408B90() != 4 &&
            target_10->ActionState_408B90() != 3)
        {
tail:
            *x = target_10->world_x_38;
            *y = ((RGE_Action_Object*)target_10)->world_y_3c;
            return 0;
        }
        *x = ((S406170P*)((RGE_Action_Object*)target_10)->actions_130)->CurrentAction_406170()->TargetX_409DE0();
        *y = ((S406170P*)((RGE_Action_Object*)target_10)->actions_130)->CurrentAction_406170()->Get_409DF0();
    }
    return 0;
}
#endif
#undef MOVE_FIELDS
#undef T3_FIELDS
