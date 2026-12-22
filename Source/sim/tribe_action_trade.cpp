// tribe_action_trade.cpp: TU220 of the original link order (0x54AFE0-0x54BF70), medium confidence; name: inferred: core vt:0x6291AC TRIBE_Action_Trade.
// Classes: vt:0x6291AC; TRIBE_Action_Trade (code 0x6F = 111 trade)
// Assembled by Scripts/tu_move.py from Source/sim/C_vt61C8E4.cpp, Source/sim/C_vt6291AC.cpp; functions in address order (docs/source_layout.md).

// ---- from Source/sim/C_vt6291AC.cpp
#include "C_vt6291AC.hpp"

// Scalar deleting destructor wrappers.
extern void __cdecl sub_5F90B0(void* p);

#include "app/C_vt61C524.hpp"   // base action: Init_4095A0 / Init_409600
#include "app/C_vt61CAB4.hpp"

// 0x54B1A0 — five-argument constructor wrapper with fields at +0x20..+0x30.
extern char g_vt_6291ACf;

// 0x54AFE0 / 0x54B0F0 — ctors (saved game / unit, target, target object):
// base action 0x4095A0 / 0x409600, vptr 0x6291AC, code 0x6F. +0x40/+0x44
// (saves >= 10.07) and +0x48..+0x50 (saves >= 10.04) default to -1.
#ifndef MATCHED_NATIVE
void __cdecl sub_4BE980(int file, void* buf, int len);
extern float g_6611fc;                // data file version
class T54AFE0Obj {
public:
    char pad_00[0x0c];
    int owner_0c;                 // +0x0C
    char pad_10[0x38 - 0x10];
    float x_38;                   // +0x38
    float y_3c;                   // +0x3C
    float z_40;                   // +0x40
    char pad_44[4];
    unsigned char state_48;       // +0x48
};
class T54AFE0Unit { public: char pad_00[0x0c]; int owner_0c; };
class T54AFE0Action {
public:
    T54AFE0Action(T54AFE0Unit* unit, int a2);
    T54AFE0Action(int file, int unit, int a3);
    ~T54AFE0Action();
    virtual void V0();
    void SetTarget_409AD0(T54AFE0Obj* obj);
    void SetTarget2_409B50(T54AFE0Obj* obj);
    short code_04;                // +0x04
    short pad_06;
    T54AFE0Unit* unit_08;         // +0x08
    char pad_0c[0x20 - 0x0c];
    float x_20;                   // +0x20
    float y_24;                   // +0x24
    float z_28;                   // +0x28
    char pad_2c[4];
    int target_30;                // +0x30
    char pad_34[0x40 - 0x34];
    float f40;                    // +0x40
    float f44;                    // +0x44
    unsigned char b48;            // +0x48
    char pad_49[3];
    int f4c;                      // +0x4C
    int f50;                      // +0x50
};
class C_vt6291AC_54AFE0 : public T54AFE0Action {
public:
    C_vt6291AC_54AFE0(int file, int unit);
};
#endif
#ifndef MATCHED_NATIVE
class C_vt6291AC_54B0F0 : public T54AFE0Action {
public:
    C_vt6291AC_54B0F0(T54AFE0Unit* unit, int target, T54AFE0Obj* obj);
};
#endif

// 0x54B210 — vtable +0x14 save: base 0x4098D0, then +0x48 (1) / +0x4C /
// +0x50 / +0x40 / +0x44.
// 0x54B270 — vtable +0x1C: when a, code 4 (target) / 8 (+0x14 object) / 2;
// else code 3.
#include "sim/TActionView.hpp"
#include "sim/Ta4098D0.hpp"
extern void __cdecl sub_4BEBD0(int file, void* buf, int len);

// 0x54B2B0 — vtable +0x5C SetState: 3 plays 0x202 and sets the 0x54BDE0
// task; 2 idles (targets cleared, point -1); 11 / 4 queue a 0x44 move to
// the point / target (+0x30 range); 6 keeps working a foreign-owned target,
// else -> 8; 100 picks up a kind-3 load (amount 1, sound +0x44) -> 8; 8 finds
// a drop site (master +0x108, same player) and moves there, re-deriving the
// pickup point (+0x40/+0x44) and setting the load via target slot +0x228,
// else plays 0x203 -> 13; 101 credits the load by distance (|d| minus twice
// the site size, min 0.1) as kind 3 and 0x65 to the player.
#include <math.h>
#ifndef MATCHED_NATIVE
#define T54B2B0_P4(p) virtual void p##_0(); virtual void p##_1(); virtual void p##_2(); virtual void p##_3();
class RGE_Action_Object;
class T54B2B0Map { public: RGE_Action_Object* NearestReachable_49A6F0(int type, int a2, float x, float y, int a5, int a6, RGE_Action_Object* u); };
#include "ui/C_vt6213C0.hpp"   // folded: T54B2B0Res
#include "engine-late/C_vt62D238.hpp"   // folded: T54B2B0World, T54B9D0World
#include "ui/C_vt622368.hpp"   // folded: O4090D0, Ow403250, P403490, S417A40Player, S418930Player, SPlayer98, T4355E0Owner, T435E30Owner, T4866B0Player, T531BF0Owner, T542E00Player, T54B2B0Player, T570150Owner, T586570Player, TCmdObjOwner, TPathOwner_4A83B0, U544EA0Player, Owner529B90, T435AD0Player, T48F990Player, TUGPlayer_488930, TActPlayer, P61C524
#include "ui/C_vt620C7C.hpp"   // folded: TCmdObjType, Type563200, M403FC0, Kind52C930, T543ED0Master, T628B7CMaster, T548BC0Master, T628FE4Master, T6290C4Master, T54B2B0Master, C_vt621A28_Master
#define T54B2B0_P8(p) T54B2B0_P4(p##a) T54B2B0_P4(p##b)
#include "app/C_vt61CE24.hpp"   // folded: U403FC0, T628B7CUnit, T54B2B0Obj, T53FE60Obj
#include "ui/C_cluster_51FB60.hpp"   // folded: X403490, T4355E0Snd, T51FF10Snd541, T5464C0Snd, T6288B8Snd, T51FF10Snd53D, T543ED0Snd, T54B2B0Snd, T548870Ping, T542B80Ping, T53FB30Snd
#include "sim/S589AF0.hpp"   // folded: D403FC0, T6288B8Type, T628FE4Task, T5415A0Type, T53DAC0Type, T541250Type, T548870Type, T542B80Type, T53FB30Type, D61C71C, T54B2B0Type, T402AF0Target, T6280B4Owner, T61C800Target, V406300Obj, T548BC0Type, T542E00Type, T53E1C0Type, T4093F0, T406330Node, O408F90, Id02_4098D0, T4053A0Node, D403250, E407A00, T543ED0Type
class T54B2B0Move {
public:
    T54B2B0Move(RGE_Action_Object* unit, RGE_Action_Object* target, float range, int a4);
    void SetByte_409E10(unsigned char v);
    char pad_00[0x44];
};
class T54B2B0Move3 {
public:
    T54B2B0Move3(RGE_Action_Object* unit, float x, float y, float z, float range, int a6);
    void SetByte_409E10(unsigned char v);
    char pad_00[0x44];
};
#undef T54B2B0_P8
#undef T54B2B0_P4
#endif

// 0x54B9D0 — vtable update (gatherer-style action): drop vanished/dead
// targets; a target now owned by the unit's own player ends the action
// (state 1, sound 0x1FB unless +0x3C, returns 4); 11/4/8 wait on the +0x34
// move with a 0.5 s retry timer (+0x2C), 6 works the target via unit slot
// +0x2F0 (-> 0x64), 101 picks 4 or 2, 13 plays 0x1F9 and returns 3.
// WIP: full size, only block layout differs: the end-of-switch `xor al,al;
// pop esi; ret` lands after case 11's SetState(4) (ours) instead of after
// case 8's SetState(8) at 0x54BC51 (dupB move-up target), shifting the case
// 11 jumps. Tried break/return mixes, goto-shared SetState(2)/(8), if/else
// timers, case reorder, an explicit default arm.
#ifndef MATCHED_NATIVE
class T54B9D0List {
public:
    virtual void a0(); virtual void a1(); virtual void a2(); virtual void a3();
    virtual unsigned char State_10();
};
#include "engine-late/C_vt62D238.hpp"   // folded: T54B2B0World, T54B9D0World
#include "ui/C_vt622368.hpp"   // folded: P405710, T407650Player, O4093F0, P416D50, T435AD0Owner, TrkGame45DB, DiamMapOwner, Info55FA40, Info569DD0, T582730Owner, T583930Info, Owner5685F0, Own52F480, Own52C930, T6280B4Player, T53D900Owner, T53ECA0Player, P53F200, T540E70Owner, T544AE0Owner, B544FD0, T5464C0Player, P5482B0, T628E24Player, T5485A0Player, T54B9D0Player, T54C3D0Player, T54C060Player, T54C850Player, O54CAB0, T54CC60Player, Info584AC0, Info584F20, TObOwner, POwner_4A7900, M6213Player, T621518Owner, C_vt621A28_Outer, TArrPlayer
#define V8(p, n) virtual void p##n##_0(); virtual void p##n##_1(); virtual void p##n##_2(); virtual void p##n##_3(); \
    virtual void p##n##_4(); virtual void p##n##_5(); virtual void p##n##_6(); virtual void p##n##_7();
#include "sim/C_vt627094.hpp"   // folded: T54B9D0Unit
#undef V8
class C_vt6291AC_54B9D0 {
public:
    virtual void s00(); virtual void s01(); virtual void s02(); virtual void s03();
    virtual void s04(); virtual void s05(); virtual void s06(); virtual void s07();
    virtual void s08(); virtual void s09(); virtual void s10(); virtual void s11();
    virtual void s12(); virtual void s13(); virtual void s14(); virtual void s15();
    virtual void s16(); virtual void s17(); virtual void s18(); virtual void s19();
    virtual void s20();
    virtual void SetTarget_54(RGE_Static_Object* t);                // +0x54
    virtual void SetTarget2_58(RGE_Static_Object* t);               // +0x58
    virtual void SetState_5C(unsigned char s);                // +0x5C
    short code_04;
    short pad_06;
    RGE_Static_Object* unit_08;         // +0x08
    unsigned char state_0c;       // +0x0C
    char pad_0d[3];
    RGE_Static_Object* target_10;       // +0x10
    RGE_Static_Object* target2_14;      // +0x14
    int target_id_18;             // +0x18
    int target2_id_1c;            // +0x1C
    char pad_20[0x2c - 0x20];
    float timer_2c;               // +0x2C
    char pad_30[4];
    T54B9D0List* actions_34;      // +0x34
    char pad_38[4];
    unsigned char quiet_3c;       // +0x3C
    unsigned char Update_54B9D0();
};
#endif

// 0x54BE20 / 0x54BEB0 — vtable +0x30 / +0x34: a drop site of the unit's
// player whose type matches the unit type's +0x108 (code 8 via slot +0x58);
// else move to the point (code 0xB) / work a live (state 2) object (code 4).
class U6291ACMaster { public: char pad_00[0x10]; short id_10; char pad_12[0x108 - 0x12]; short drop_108; };
class U6291ACObj {
public:
    char pad_00[8];
    U6291ACMaster* master_08;     // +0x08
    void* player_0c;              // +0x0C
    char pad_10[0x48 - 0x10];
    unsigned char state_48;       // +0x48
};

#undef T54B2B0_P4
#undef T54B2B0_P8
#undef V8

// ---- from Source/sim/C_vt61C8E4.cpp
#include "C_vt61C8E4.hpp"

// 0x403CF0 / 0x403DE0 — the type-5 action ctors (real C++ ctors over the
// BActApp view of the 0x409600 action base; formerly app/free_app.cpp).
#ifndef MATCHED_NATIVE
// Action base: 0x4095A0 load ctor, 0x409600 ctor, 0x409630 dtor.
#include "app/BActApp.hpp"
#include "ui/C_cluster_51FB60.hpp"
#include "sim/C_vt62C1E0.hpp"
#include <math.h>
#include <stdlib.h>
#include "app/C_vt61C524.hpp"
#endif
#ifndef MATCHED_NATIVE
#include "types/game/M401930.h"
#include "app/C_vt61CAB4.hpp"
struct P403DE0 { char pad_00[0xa8]; float* field_a8; };     // owner player
struct O403DE0 {                  // target object
    char pad_00[8];
    struct { char pad_00[0x16]; short field_16; }* master_08;   // +0x08
    char pad_0c[0x38 - 0x0c];
    float field_38;               // +0x38
    float field_3c;               // +0x3C
    float field_40;               // +0x40
};
#include "sim/S589AF0.hpp"   // folded: D403DE0
struct U403DE0 { char pad_00[8]; M401930* master_08; P403DE0* owner_0c; };
// 0x61C8E4 action (type 5) fields after the action base.
#define T5_FIELDS \
    short type_04;                /* +0x04 */ \
    char pad_06[2]; \
    U403DE0* unit_08;             /* +0x08 */ \
    char pad_0c[0x20 - 0x0c]; \
    float field_20;               /* +0x20 */ \
    float field_24;               /* +0x24 */ \
    float field_28;               /* +0x28 */ \
    char pad_2c[0x30 - 0x2c]; \
    RGE_Task* field_30;            /* +0x30 */ \
    char pad_34[0x40 - 0x34]; \
    int field_40;                 /* +0x40 */ \
    unsigned char field_44;       /* +0x44 */ \
    unsigned char field_45;       /* +0x45 */ \
    char pad_46[2]; \
    float field_48;               /* +0x48 */ \
    int field_4c;                 /* +0x4C */ \
    unsigned char field_50;       /* +0x50 */ \
    unsigned char field_51;       /* +0x51 */
// 0x403CF0 — type-5 action load ctor; the +0x44..+0x51 state is saved from
// data version 9.01 on.
class T_403CF0 : public BActApp {
public:
    T5_FIELDS
    T_403CF0(int fd, int a2);
};
// 0x403DE0 — type-5 action ctor: data a2, target (its point and master
// +0x16 id); master id 0x31 with data starts in state 4 with the computed
// +0x48 rate.
class T_403DE0 : public BActApp {
public:
    T5_FIELDS
    T_403DE0(U403DE0* unit, RGE_Task* a2, O403DE0* target);
    void Hook_409AD0(O403DE0* t);
};
#endif

#include "app/C_vt61C524.hpp"   // base action: Init_4095A0 / Init_409600
// 0x403EF0 — five-argument constructor wrapper with fields at +0x20..+0x30.
extern char g_vt_61C8E4f;

extern void __stdcall sub_4098D0(void* a1);

#ifndef MATCHED_NATIVE
// Type-5 (gather) action view used by its slots 0x403FC0 / 0x405440.
#include "ui/C_vt620C7C.hpp"   // folded: TCmdObjType, Type563200, M403FC0, Kind52C930, T543ED0Master, T628B7CMaster, T548BC0Master, T628FE4Master, T6290C4Master, T54B2B0Master, C_vt621A28_Master
class U403FC0;
class P403FC0;
// Unit task list at [unit+0x6C] (0x52BDA0 getter), used by 0x404850.
class I403FC0 {
public:
    virtual void i0(); virtual void i1(); virtual void i2(); virtual void i3();
    virtual void i4(); virtual void i5(); virtual void i6(); virtual void i7();
    virtual void i8(); virtual void i9(); virtual void i10(); virtual void i11();
    virtual void i12(); virtual void i13(); virtual void i14(); virtual void i15();
    virtual int Find_40(int type, int target, int a3, int a4);   // +0x40
    virtual void i17(); virtual void i18(); virtual void i19();
    virtual void i20(); virtual void i21(); virtual void i22(); virtual void i23();
    virtual void i24(); virtual void i25(); virtual void i26(); virtual void i27();
    virtual void i28(); virtual void i29(); virtual void i30(); virtual void i31();
    virtual void i32(); virtual void i33(); virtual void i34(); virtual void i35();
    virtual void i36(); virtual void i37(); virtual void i38(); virtual void i39();
    virtual void i40(); virtual void i41(); virtual void i42(); virtual void i43();
    virtual void i44(); virtual void i45(); virtual void i46();
    virtual int Pick_BC(int v);   // +0xBC
    int GetA_412C10();            // 0x412C10
    int GetB_412C20();            // 0x412C20
};
#include "sim/C_vt627094.hpp"   // folded: R403FC0, T4053A0Data
class N403FC0 {                   // owner +0x78 (0x49A6F0 nearest drop site)
public:
    RGE_Static_Object* NearestReachable_49A6F0(int type1, int type2, float x, float y, char byOwner,
                                     unsigned char owner, U403FC0* ref);
};
#include "engine-late/C_vt62D238.hpp"   // folded: W403FC0
class P403FC0 {                   // owner player
public:
    virtual void p0(); virtual void p1(); virtual void p2(); virtual void p3();
    virtual void p4(); virtual void p5(); virtual void p6(); virtual void p7();
    virtual void p8(); virtual void p9(); virtual void p10(); virtual void p11();
    virtual void p12(); virtual void p13(); virtual void p14(); virtual void p15();
    virtual void p16(); virtual void p17(); virtual void p18(); virtual void p19();
    virtual void p20(); virtual void p21();
    virtual void V_58(int id, int type, int amount);     // +0x58
    virtual void p23(); virtual void p24(); virtual void p25(); virtual void p26();
    virtual void p27(); virtual void p28(); virtual void p29();
    virtual void V_78(short type, float amount, int a3);   // +0x78
    char pad_04[0x78 - 4];
    N403FC0* field_78;            // +0x78
    char pad_7c[0x8c - 0x7c];
    RGE_Game_World* world_8c;            // +0x8C
    char pad_90[0x9c - 0x90];
    int player_id_9c;             // +0x9C
    char pad_a0[0xa8 - 0xa0];
    float* field_a8;              // +0xA8
    int Get_48F970();             // 0x48F970
};
#define U4_403FC0(n) virtual void w##n##_0(); virtual void w##n##_1(); virtual void w##n##_2(); virtual void w##n##_3();
class U403FC0 {                   // unit / target object
public:
    virtual void u0(); virtual void u1(); virtual void u2(); virtual void u3();
    virtual void u4(); virtual void u5(); virtual void u6(); virtual void u7();
    virtual void u8(); virtual void u9(); virtual void u10(); virtual void u11();
    virtual void u12(); virtual void u13(); virtual void u14(); virtual void u15();
    virtual void V_40(int a);            // +0x40
    virtual void u17(); virtual void u18();
    virtual void V_4C(P403FC0* p);       // +0x4C
    virtual void u20(); virtual void u21(); virtual void u22(); virtual void u23();
    virtual void u24(); virtual void u25(); virtual void u26(); virtual void u27();
    virtual void u28(); virtual void u29(); virtual void u30(); virtual void u31();
    virtual void u32(); virtual void u33();
    virtual void V_88(short id, float a2);   // +0x88
    virtual void V_8C(float amount, int a2, int a3);  // +0x8C
    U4_403FC0(36) U4_403FC0(40) U4_403FC0(44) U4_403FC0(48) U4_403FC0(52)
    U4_403FC0(56) U4_403FC0(60) U4_403FC0(64) U4_403FC0(68) U4_403FC0(72)
    U4_403FC0(76) U4_403FC0(80)
    virtual void w84();
    virtual char V_154(int type);                     // +0x154
    virtual void w86(); virtual char V_15C();   // +0x15C
    virtual void w88(); virtual void w89();
    virtual void w90(); virtual void w91();
    virtual void V_170(int a, int b, int c, int d, int e, int f);  // +0x170
    virtual void w93(); virtual void w94(); virtual void w95();
    U4_403FC0(96) U4_403FC0(100) U4_403FC0(104) U4_403FC0(108) U4_403FC0(112)
    U4_403FC0(116) U4_403FC0(120) U4_403FC0(124) U4_403FC0(128) U4_403FC0(132)
    U4_403FC0(136) U4_403FC0(140) U4_403FC0(144) U4_403FC0(148) U4_403FC0(152)
    U4_403FC0(156) U4_403FC0(160) U4_403FC0(164) U4_403FC0(168) U4_403FC0(172)
    U4_403FC0(176) U4_403FC0(180)
    virtual void w184(); virtual void w185(); virtual void w186();
    virtual void V_2EC();                             // +0x2EC
    virtual char V_2F0(U403FC0* t, float a2, float a3);   // +0x2F0
    int field_04;                 // +0x04
    RGE_Master_Action_Object* master_08;           // +0x08
    P403FC0* owner_0c;            // +0x0C
    char pad_10[0x38 - 0x10];
    float x_38;                   // +0x38
    float y_3c;                   // +0x3C
    float z_40;                   // +0x40
    float field_44;               // +0x44 carried amount
    unsigned char state_48;       // +0x48
    char pad_49[3];
    short field_4c;               // +0x4C
    unsigned char pad_4e;
    unsigned char field_4f;       // +0x4F
    char pad_50[0x1c4 - 0x50];
    U403FC0* field_1c4;           // +0x1C4
    float Dist_52B460(U403FC0* t);    // 0x52B460
    I403FC0* AI_52BDA0();             // 0x52BDA0
};
#undef U4_403FC0
#include "sim/S589AF0.hpp"   // folded: D403FC0 (task record)
// Movement object at [action+0x34]: slot +0x10 reports the move result.
#include "app/C_vt61CAB4.hpp"   // folded: TActList, T628FE4Sub, T6280B4ActionList, T402AF0List, L403250, V403FC0, T61C800List, T6288B8List, T548870List, T530A20List, T5377F0Acts, Q4015F0, T621518Queue
#endif

#ifndef MATCHED_NATIVE
extern float g_61c584;
#endif

#ifndef MATCHED_NATIVE
// 0x404850 — type-5 (gather) action update (slot +0x28): drop dead targets,
// then run the state machine (3 search drop site, 4 approach, 6 start work,
// 7 gather, 8 return, 0xB/0xF/0xF2 move, 0xD done).
// WIP: case bodies match the original instruction for instruction; the diff
// is which `V_5C(k); return 0` copies cross-jumping merges, plus the round-
// robin register (eax/edx) of each copy's `mov r,[esi]`. Batch 46 (c2 tools):
// block layout is reverse postorder, so a goto label's source position never
// mattered; a goto-shared tail is laid out after its last pred, a per-site
// copy stays in place. Hence every tail is now a per-site copy (the original
// has in-place copies in the 0xB group that later cases cross-jump into) and
// idle/retry are written out per site: that puts idle after case 8 like the
// original and fixes the rotation through case 4 (each deleted copy still
// consumed its pick). Normalized diff 319 -> 269 lines. Still off: case 6 on
// (V_5C(7) eax vs edx, t-part 0xF2 merges into the !t copy), case 4's V_2EC /
// V_5C(4) copies stay separate (original: merged into case 8's), and the
// return-0 block sits after case 3's first V_170 (original: after case 7's
// final V_5C(8), which falls into it). Small extra: case 8 stores the resource
// type to [esp+0x10] in both arms of the -1 fallback (original once after).
// WIP: 190 instructions differ (was 238; permute: return->break in case 7 (switch ends with return 0), duplicated merged case 3/4/5 body for case 4; formatted case label line). Left: register/scheduling differences.
// logic-check 2026-12-16: imm 5, calls 83/87 = codegen: 5 is a jump-table byte (tables counted past ret); extra calls are per-site `V_5C(k); return` copies (v+0x5C 23/26, 0x48F970 4/5) the original cross-jumps
// W13: goto-shared L_f2 f2 tails from case0xb/case6/case8 -> 111; guided baseline no gain.
static inline int Active_404850(RGE_Action_Object* p) { return p->owner_0c->Get_48F970(); }
#endif

// 0x4053A0 / 0x4053F0 — the work-rate pickers called from the 0x4040D0
// slot (ecx = this): the target record's alternate value while the unit
// carries its resource, else the default (cf. TRIBE_Action_Off_Map_Trade 0x547EF0/0x547F20).
extern float g_61c584;
// Node at [this+0x30] used by the 0x4053A0/0x4053F0 guards.
#include "sim/S589AF0.hpp"   // folded: T4053A0Node (native: the include above is guest-only)
// Data at [this+0x08] used by the same guards.
#include "sim/C_vt627094.hpp"   // folded: R403FC0, T4053A0Data

// 0x4053F0 — same id/threshold guard, default value from the nested pointers.
class T4053F0Inner {
public:
    char pad_00[0x18];
    int field_18;                 // +0x18
};

#undef T5_FIELDS
#undef U4_403FC0

#ifndef MATCHED_NATIVE
// Matches only in this TU: compiled alone the >= 10.07 read branch shares
// one exit instead of getting its own EH epilogue (per-TU VC6 state).
MATCH_FUNC(0x54AFE0)
C_vt6291AC_54AFE0::C_vt6291AC_54AFE0(int file, int unit)
    : T54AFE0Action(file, unit, 1)
{
    code_04 = 0x6f;
    if (g_6611fc >= 10.04f) {
        sub_4BE980(file, &b48, 1);
        sub_4BE980(file, &f4c, 4);
        sub_4BE980(file, &f50, 4);
    } else {
        b48 = 0xff;
        f4c = 0;
        f50 = 0;
    }
    if (g_6611fc >= 10.07f) {
        sub_4BE980(file, &f40, 4);
        sub_4BE980(file, &f44, 4);
    } else {
        f40 = -1.0f;
        f44 = -1.0f;
    }
}
#endif

MATCH_FUNC(0x54B0D0)
TRIBE_Action_Trade* TRIBE_Action_Trade::D_54B0D0(int flags)
{
    Init_54B1F0();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x54B0F0)
C_vt6291AC_54B0F0::C_vt6291AC_54B0F0(T54AFE0Unit* unit, int target, T54AFE0Obj* obj)
    : T54AFE0Action(unit, 1)
{
    code_04 = 0x6f;
    target_30 = target;
    if (obj && obj->state_48 == 2) {
        if (obj->owner_0c == unit_08->owner_0c) {
            SetTarget2_409B50(obj);
            x_20 = -1.0f;
            y_24 = -1.0f;
            z_28 = -1.0f;
        } else {
            SetTarget_409AD0(obj);
            x_20 = obj->x_38;
            y_24 = obj->y_3c;
            z_28 = obj->z_40;
        }
    }
    f40 = -1.0f;
    f44 = -1.0f;
}
#endif

MATCH_FUNC(0x54B1A0)
TRIBE_Action_Trade* TRIBE_Action_Trade::Init_54B1A0(int a1, int a2, float a3, float a4, float a5)
{
    Init_409600(a1, 1);
    this->task_30 = (RGE_Task*)a2;
    *(void**)this = &g_vt_6291ACf;
    this->actionType_04 = 0x6f;
    this->targetX_20 = a3;
    this->targetY_24 = a4;
    this->world_x_40 = -1.0f;
    this->field_44 = -1.0f;
    this->targetZ_28 = a5;
    return this;
}

MATCH_FUNC(0x54B1F0)
void TRIBE_Action_Trade::Init_54B1F0()
{
    int* p = ((int *)this->actor_08);
    *(int*)((char*)this) = 0x6291ac;
    *(int*)((char*)p + 0x44) = 0;
    *(short*)((char*)(((void *)this->actor_08)) + 0x4c) = -1;
    Dtor_409630();
}

MATCH_FUNC(0x54B210)
void TRIBE_Action_Trade::Save_54B210(int file)
{
    Save_4098D0(file);
    sub_4BEBD0(file, &b48, 1);
    sub_4BEBD0(file, &f4c, 4);
    sub_4BEBD0(file, &f50, 4);
    sub_4BEBD0(file, &world_x_40, 4);
    sub_4BEBD0(file, &field_44, 4);
}

MATCH_FUNC(0x54B270)
void TRIBE_Action_Trade::Activate_54B270(char a)
{
    if (a) {
        if (target_10)
            SetState_4015F0(4);
        else if (((int)this->target2_14))
            SetState_4015F0(8);
        else
            SetState_4015F0(2);
    } else
        SetState_4015F0(3);
}

#ifndef MATCHED_NATIVE
#define T54B2B0_P4(p) virtual void p##_0(); virtual void p##_1(); virtual void p##_2(); virtual void p##_3();
#endif
#ifndef MATCHED_NATIVE
#define T54B2B0_P8(p) T54B2B0_P4(p##a) T54B2B0_P4(p##b)
#endif
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x54B2B0)
void TRIBE_Action_Trade::SetState_54B2B0(unsigned char s)
{
    subActions_34->Clear_4058C0();
    state_0c = s;
    switch (s) {
    case 3:
        actor_08->M_407BF0(actor_08->id_04, actor_08->id_04, 0x202, 0x267, 0, 0);
        actor_08->SetGraphic_52A380(Get_54BDE0());
        return;
    case 2:
        actor_08->SetGraphic_52A380(Get_54BDE0());
        SetTarget_402960(0);
        SetTarget2_409B50(0);
        targetX_20 = -1.0f;
        targetY_24 = -1.0f;
        targetZ_28 = -1.0f;
        return;
    case 11: {
        T54B2B0Move3* a = new T54B2B0Move3(actor_08, targetX_20, targetY_24, targetZ_28, 0, Get_54BDB0());
        if (!a) {
            SetState_4015F0(0xd);
            return;
        }
        a->SetByte_409E10(1);
        subActions_34->Prepend_405F00(a);
        return;
    }
    case 4: {
        if (!target_10) {
            SetState_4015F0(8);
            return;
        }
        targetX_20 = target_10->world_x_38;
        targetY_24 = ((RGE_Action_Object*)target_10)->world_y_3c;
        targetZ_28 = target_10->world_z_40;
        T54B2B0Move* a = new T54B2B0Move(actor_08, (RGE_Action_Object*)target_10, task_30->workRange_24, Get_54BDB0());
        if (!a) {
            SetState_4015F0(0xd);
            return;
        }
        subActions_34->Prepend_405F00(a);
        a->SetByte_409E10(1);
        return;
    }
    case 6:
        if (target_10 && ((RGE_Action_Object*)target_10)->owner_0c->player_id != actor_08->owner_0c->player_id) {
            actor_08->SetGraphic_52A380(Get_54BDB0());
            return;
        }
        SetTarget_402960(0);
        SetState_4015F0(8);
        return;
    case 100:
        world_x_40 = target_10->world_x_38;
        field_44 = ((RGE_Action_Object*)target_10)->world_y_3c;
        actor_08->SetGraphic_52A380(((int)task_30->procGfx_38));
        if (task_30->gatherSnd_44)
            task_30->gatherSnd_44->Play_51FF10(1, 0, 0, -1, -1);
        actor_08->attribute_type_held_4c = 3;
        actor_08->attribute_amount_held_44 = 1.0f;
        SetState_4015F0(8);
        return;
    case 8: {
        float x, y;
        if (!target2_14 || target2_14->master_08->id_10 != ((RGE_Master_Action_Object*)actor_08->master_08)->drop_site_108
            || ((RGE_Action_Object*)target2_14)->owner_0c != actor_08->owner_0c) {
            RGE_Action_Object* u = actor_08;
            short d = ((RGE_Master_Action_Object*)u->master_08)->drop_site_108;
            if (d != -1)
                SetTarget2_409B50(((T54B2B0Map*)u->owner_0c->list_78)->NearestReachable_49A6F0(d, ((RGE_Master_Action_Object*)u->master_08)->drop_site2_10A, u->world_x_38, u->world_y_3c, 1, 2, u));
            else
                SetTarget2_409B50(0);
        }
        if (target2_14) {
            T54B2B0Move* a = new T54B2B0Move(actor_08, (RGE_Action_Object*)target2_14, 0, Get_54BDB0());
            if (!a) {
                SetState_4015F0(0xd);
                return;
            }
            subActions_34->Prepend_405F00(a);
            a->SetByte_409E10(1);
            if (target_10 && (field_44 < 0.0f || world_x_40 < 0.0f)) {
                field_44 = ((RGE_Action_Object*)target_10)->world_y_3c;
                world_x_40 = target_10->world_x_38;
            }
            y = field_44;
            if (!(y < 0.0f)) {
                x = world_x_40;
                if (!(x < 0.0f)) {
                    if (actor_08->attribute_amount_held_44 > 0.0f) {
                        actor_08->attribute_amount_held_44 = target2_14->Get_41A0A0(x, y, ((RGE_Master_Action_Object*)actor_08->master_08)->work_rate_104, ((RGE_Master_Action_Object*)actor_08->master_08)->speed);
                        actor_08->attribute_type_held_4c = 3;
                    }
                    return;
                }
            }
            actor_08->attribute_amount_held_44 = 0;
            actor_08->attribute_type_held_4c = -1;
            return;
        }
        actor_08->M_407BF0(actor_08->id_04, actor_08->id_04, 0x203, 0x267, 0, 0);
        SetState_4015F0(0xd);
        return;
    }
    case 101: {
        RGE_Action_Object* u = actor_08;
        if (!(u->attribute_amount_held_44 > 0.0f))
            return;
        if (target_10 && (field_44 < 0.0f || world_x_40 < 0.0f)) {
            field_44 = ((RGE_Action_Object*)target_10)->world_y_3c;
            world_x_40 = target_10->world_x_38;
        }
        if (field_44 >= 0.0f && world_x_40 >= 0.0f) {
            RGE_Action_Object* t = (RGE_Action_Object*)target2_14;
            float dx = world_x_40 - t->world_x_38;
            float dy = field_44 - t->world_y_3c;
            if (dx < 0.0f)
                dx = -dx;
            if (dy < 0.0f)
                dy = -dy;
            dx = dx - t->master_08->radius_x_34 * 2.0f;
            dy = dy - t->master_08->radius_y_38 * 2.0f;
            if (dx < 0.0f)
                dx = 0.0f;
            if (dy < 0.0f)
                dy = 0.0f;
            float d = (float)sqrt(dy * dy + dx * dx);
            if (d < 0.1f)
                d = 0.1f;
            float v = (d / u->owner_0c->world_8c->map_34->width + 0.3f) * ((RGE_Master_Action_Object*)u->master_08)->work_rate_104 * d * 2.0f / ((RGE_Master_Action_Object*)u->master_08)->speed;
            f50 = v;
            u->owner_0c->AddAttr_4AC310(3, v, 1);
            actor_08->owner_0c->AddAttr_4AC310(0x65, f50, 0);
        }
        actor_08->attribute_amount_held_44 = 0;
        actor_08->attribute_type_held_4c = -1;
        return;
    }
    }
}
#endif
#undef T54B2B0_P4
#undef T54B2B0_P8

#ifndef MATCHED_NATIVE
WIP_FUNC(0x54B9D0)
unsigned char C_vt6291AC_54B9D0::Update_54B9D0()
{
    if (target_id_18 != -1) {
        RGE_Static_Object* o = unit_08->owner_0c->world_8c->GetObject_5EA420(target_id_18);
        if (!o)
            SetTarget_54(o);
    }
    if (target2_id_1c != -1) {
        RGE_Static_Object* o = unit_08->owner_0c->world_8c->GetObject_5EA420(target2_id_1c);
        if (!o)
            SetTarget2_58(o);
    }
    if (target_10 && target_10->object_state_48 >= 7)
        SetTarget_54(0);
    if (target2_14 && target2_14->object_state_48 >= 7)
        SetTarget2_58(0);
    RGE_Static_Object* t = target_10;
    if (t && unit_08->owner_0c->player_id == t->owner_0c->player_id) {
        SetTarget_54(0);
        SetTarget2_58(0);
        SetState_5C(1);
        if (!quiet_3c)
            unit_08->M_407BF0(unit_08->id_04, unit_08->id_04, 0x1fb, 0x267, target_id_18, 0);
        return 4;
    }
    switch (state_0c) {
    case 11:
        if (timer_2c < 0.0) {
            timer_2c += unit_08->owner_0c->world_8c->delta_sec_a8;
            if (timer_2c > 0.0) {
                timer_2c = 0;
                if (t) {
                    SetState_5C(4);
                    return 0;
                }
                SetState_5C(2);
                return 0;
            }
            return 0;
        }
        switch (actions_34->State_10()) {
        case 1:
        case 2:
        case 5:
            SetState_5C(2);
            return 0;
        case 3:
        case 4:
            timer_2c = -0.5f;
            return 0;
        }
        return 0;
    case 4:
        if (timer_2c < 0.0) {
            timer_2c += unit_08->owner_0c->world_8c->delta_sec_a8;
            if (timer_2c > 0.0) {
                timer_2c = 0;
                if (t) {
                    SetState_5C(4);
                    return 0;
                }
                SetState_5C(8);
                return 0;
            }
            return 0;
        }
        switch (actions_34->State_10()) {
        case 5:
            SetTarget_54(0);
            SetState_5C(8);
            return 0;
        case 1:
        case 2:
            SetState_5C(6);
            return 0;
        case 3:
        case 4:
            timer_2c = -0.5f;
            return 0;
        }
        return 0;
    case 6:
        if (!t) {
            SetState_5C(8);
            return 0;
        }
        if (((RGE_Action_Object*)unit_08)->Turn_48CC70((RGE_Action_Object*)(t), 0, 0))
            SetState_5C(0x64);
        return 0;
    case 8:
        if (timer_2c < 0.0) {
            timer_2c += unit_08->owner_0c->world_8c->delta_sec_a8;
            if (timer_2c > 0.0) {
                timer_2c = 0;
                SetState_5C(8);
                return 0;
            }
            return 0;
        }
        switch (actions_34->State_10()) {
        case 3:
        case 4:
        case 5:
            timer_2c = -0.5f;
            return 0;
        case 1:
        case 2:
            if (target2_14) {
                SetState_5C(0x65);
                return 0;
            }
            SetState_5C(8);
            return 0;
        }
        return 0;
    case 101:
        if (t) {
            SetState_5C(4);
            return 0;
        }
        SetState_5C(2);
        return 0;
    case 1:
        return 1;
    case 13:
        unit_08->M_407BF0(unit_08->id_04, unit_08->id_04, 0x1f9, 0x267, 0, 0);
        SetState_5C(2);
        return 3;
    }
    return 0;
}
#endif

// 0x54BDB0 — speed value with a zero-guarded fallback.
MATCH_FUNC(0x54BDB0)
int TRIBE_Action_Trade::Get_54BDB0()
{
    if (*(float*)((char*)((int*)this->actor_08) + 68) > 0.0f) {
        int result = *(int*)((char*)((int *)this->task_30) + 64);
        if (result)
            return result;
    }
    return *(int*)((char*)((int *)this->task_30) + 52);
}

// 0x54BDE0 — same value choice through the object's own member.
MATCH_FUNC(0x54BDE0)
int TRIBE_Action_Trade::Get_54BDE0()
{
    int* v1 = ((int*)this->actor_08);
    int* v2 = (*(int **)&this->task_30);
    if (*(float*)((char*)v1 + 68) > 0.0f) {
        int result = *(int*)((char*)v2 + 64);
        if (result)
            return result;
    }
    return *(int*)((char*)*(int*)((char*)v1 + 8) + 24);
}

#ifndef MATCHED_NATIVE
#define T5_FIELDS \
    short type_04;                /* +0x04 */ \
    char pad_06[2]; \
    U403DE0* unit_08;             /* +0x08 */ \
    char pad_0c[0x20 - 0x0c]; \
    float field_20;               /* +0x20 */ \
    float field_24;               /* +0x24 */ \
    float field_28;               /* +0x28 */ \
    char pad_2c[0x30 - 0x2c]; \
    RGE_Task* field_30;            /* +0x30 */ \
    char pad_34[0x40 - 0x34]; \
    int field_40;                 /* +0x40 */ \
    unsigned char field_44;       /* +0x44 */ \
    unsigned char field_45;       /* +0x45 */ \
    char pad_46[2]; \
    float field_48;               /* +0x48 */ \
    int field_4c;                 /* +0x4C */ \
    unsigned char field_50;       /* +0x50 */ \
    unsigned char field_51;       /* +0x51 */
#endif
MATCH_FUNC(0x54BE10)
int RGE_Action_Gather::M_54BE10()
{
    SetState_4015F0(2);
    return 1;
}
#undef T5_FIELDS

MATCH_FUNC(0x54BE20)
int TRIBE_Action_Trade::MoveTo_54BE20(U6291ACObj* o, float x, float y, float z)
{
    if (o) {
        U6291ACObj* u = (U6291ACObj*)actor_08;
        if (o->player_0c == u->player_0c && o->master_08->id_10 == u->master_08->drop_108) {
            if (o == (U6291ACObj*)target2_14 && state_0c == 8)
                return 1;
            SetTarget2_409B50((RGE_Action_Object*)o);
            SetState_4015F0(8);
            return 1;
        }
    }
    targetX_20 = x;
    targetY_24 = y;
    targetZ_28 = z;
    SetTarget_402960(0);
    SetState_4015F0(0xb);
    return 1;
}

MATCH_FUNC(0x54BEB0)
int TRIBE_Action_Trade::Work_54BEB0(U6291ACObj* o, float x, float y, float z)
{
    if (o && o->state_48 == 2) {
        if (o == (U6291ACObj*)target_10 && (state_0c == 4 || state_0c == 6 || state_0c == 7))
            return 1;
        U6291ACObj* u = (U6291ACObj*)actor_08;
        if (o->player_0c == u->player_0c && o->master_08->id_10 == u->master_08->drop_108) {
            SetTarget2_409B50((RGE_Action_Object*)o);
            SetState_4015F0(8);
            return 1;
        }
        SetTarget_402960((RGE_Action_Object*)o);
        SetState_4015F0(4);
        return 1;
    }
    targetX_20 = x;
    targetY_24 = y;
    targetZ_28 = z;
    SetTarget_402960(0);
    SetState_4015F0(0xb);
    return 1;
}
