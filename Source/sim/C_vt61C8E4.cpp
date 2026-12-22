#include "C_vt61C8E4.hpp"

// 0x403CF0 / 0x403DE0 — the type-5 action ctors (real C++ ctors over the
// BActApp view of the 0x409600 action base; formerly app/free_app.cpp).
#ifndef MATCHED_NATIVE
void __cdecl sub_4BE980(int fd, void* buf, int n);
extern float g_6611fc;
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
extern void __cdecl sub_4BEBD0(int a1, void* a2, int a3);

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

MATCH_FUNC(0x54BE10)
int RGE_Action_Gather::M_54BE10()
{
    SetState_4015F0(2);
    return 1;
}
