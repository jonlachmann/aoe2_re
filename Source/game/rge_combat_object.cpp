// rge_combat_object.cpp: TU048 of the original link order (0x434740-0x436E30), low confidence; name: inferred: core vt:0x61E328 RGE_Combat_Object.
// Classes: vt:0x61E328; type-50 combat object (RGE_Combat_Object in Genie naming; not in the binary)
// Assembled by Scripts/tu_move.py from Source/game/C_vt61E328.cpp, Source/sim/C_vt627428.cpp, Source/ui/C_TRIBE_Screen_Options.cpp; functions in address order (docs/source_layout.md).

// ---- from Source/game/C_vt61E328.cpp
#include "C_vt61E328.hpp"
#include <math.h>

extern float g_61c598;
extern float g_61C584;
extern float g_61c5a8;
extern int __cdecl Rand_5FCA45();   // rand

// Helper views used by 0x435AD0 (visibility/conversion tick).
struct T435AD0Tbl { int count; int pad; int xy[1]; };
#include "ui/C_vt6213C0.hpp"   // folded: T435170Map, T435AD0Map
#include "ui/C_vt622368.hpp"   // folded: O4090D0, Ow403250, P403490, S417A40Player, S418930Player, SPlayer98, T4355E0Owner, T435E30Owner, T4866B0Player, T531BF0Owner, T542E00Player, T54B2B0Player, T570150Owner, T586570Player, TCmdObjOwner, TPathOwner_4A83B0, U544EA0Player, Owner529B90, T435AD0Player, T48F990Player, TUGPlayer_488930, TActPlayer, P61C524
#include "engine-late/C_vt62D238.hpp"   // folded: T435AD0World
struct T435EB0Tech { char pad[0x14c]; int a_14c; char pad_150[0x494 - 0x150]; int a_494; };
#include "ui/C_vt622368.hpp"   // folded: P405710, T407650Player, O4093F0, P416D50, T435AD0Owner, TrkGame45DB, DiamMapOwner, Info55FA40, Info569DD0, T582730Owner, T583930Info, Owner5685F0, Own52F480, Own52C930, T6280B4Player, T53D900Owner, T53ECA0Player, P53F200, T540E70Owner, T544AE0Owner, B544FD0, T5464C0Player, P5482B0, T628E24Player, T5485A0Player, T54B9D0Player, T54C3D0Player, T54C060Player, T54C850Player, O54CAB0, T54CC60Player, Info584AC0, Info584F20, TObOwner, POwner_4A7900, M6213Player, T621518Owner, C_vt621A28_Outer, TArrPlayer
struct S436B50Ent { short a; short v; };
struct T435AD0Type {
    char pad[4]; unsigned char kind_4; char pad5[0x10 - 5]; short w_10;
    char pad_12[0x16 - 0x12]; short w_16;
    int field_18;                 // +0x18
    char pad_1c[0x2a - 0x1c];
    short hp_2a;                  // +0x2A max hit points
    char pad_2c[0x4c - 0x2c];
    class RGE_Sound* snd_4c;     // +0x4C damage sound
    char pad_50[0xc8 - 0x50];
    int task_c8;                  // +0xC8
    int task_cc;                  // +0xCC
    char pad_d0[0x10c - 0xd0];
    unsigned char b_10c;          // +0x10C
    char pad_10d[0x11c - 0x10d];
    int field_11c;                // +0x11C
    unsigned char armor_kind_120; // +0x120 default armor class
    char pad_121;
    short narmor_122;             // +0x122 armor entries
    S436B50Ent* armor_124;        // +0x124 {class, amount}
    short count_128;              // +0x128
    short pad_12a;
    S436B50Ent* ents_12c;         // +0x12C
    short w_130;                  // +0x130 terrain modifier row (-1 none)
    char pad_132[0x134 - 0x132];
    float f134;                   // +0x134
    float f138;                   // +0x138
    char pad_13c[0x144 - 0x13c];
    short w_144;                  // +0x144
    short w_146;                  // +0x146
    char pad_148[0x14a - 0x148];
    short w_14a;                  // +0x14A
    char pad_14c[0x158 - 0x14c];
    float f158;                   // +0x158
    short w_15c;                  // +0x15C
    short w_15e;                  // +0x15E
};
class T435AD0Obj6c {
public:
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3(); virtual void s4();
    virtual int V_14(int a1, int a2, int a3, int a4, int a5, int a6);   // +0x14
    virtual void s6(); virtual void s7(); virtual void s8(); virtual void s9();
    virtual void s10(); virtual void s11(); virtual void s12(); virtual void s13();
    virtual void s14(); virtual void s15(); virtual void s16(); virtual void s17();
    virtual void s18(); virtual void s19(); virtual void s20();
    virtual void V_54(int a);                                          // +0x54
    void Update_412C30(int v);
    void F_416D20();
};
#include "engine-late/C_occgrid.hpp"   // g_occ_grid_772278 unit occupancy grid
class T435AD0Snd { public: void Flash_5D3AA0(int a, int b, int c, int d); };
#include "sim/C_vt62C1E0.hpp"   // game object g_game_6645c4
extern OccGrid* g_occ_grid_772278;
#include "globals.hpp"

// Views for the task queue at +0x130 and its current task (0x4363xx-0x436Cxx).
#include "game/C_vt61E328.hpp"   // folded: S436C70Res
// +0x04 result id
class T406170Task {
public:
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3();
    virtual void s4(); virtual void s5();
    virtual short Kind_18();                                           // +0x18
    virtual void s7(); virtual void s8(); virtual void s9(); virtual void s10(); virtual void s11();
    virtual int Retarget_30(RGE_Combat_Object* o, float x, float y, float z); // +0x30
    virtual void Move_34(int a, float x, float y, float c);              // +0x34
    virtual void s14(); virtual void s15(); virtual void s16(); virtual void s17();
    virtual void s18();
    virtual RGE_Combat_Object* V_4C();                                        // +0x4C
    float TargetX_409DE0();
    float Get_409DF0();
    float TargetZ_409E00();
};
class T4060A0Queue {
public:
    void Clear_4058C0();
    unsigned char M_4060A0();
    T406170Task* M_406170();
};
class T4073F0Task {
public:
    T4073F0Task(RGE_Combat_Object* o, float x, float y, float z, float a, int t);
    ~T4073F0Task();
    char body[0x44];
};
class T4039E0Task {
public:
    T4039E0Task(RGE_Combat_Object* o, int a, float x, float y, float c);
    ~T4039E0Task();
    char body[0x40];
};
// 0x61D1D8-vtable entry built by 0x408F00; kind word at +0x04 is 0xc.
class T408F00Task {
public:
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3();
    virtual void s4(); virtual void s5(); virtual void s6(); virtual void s7();
    virtual void s8(); virtual void s9(); virtual void s10(); virtual void s11();
    virtual void s12();
    virtual void Move_34(int a, float x, float y, float c);              // +0x34
    char pad_04[0x40 - 0x04];
    T408F00Task(RGE_Combat_Object* o, int a2, float x, float y, float c);
};
struct S436D50Spr { char pad[6]; unsigned char x_6; unsigned char y_7; };
#include "engine-late/C_visgrid.hpp"   // folded: E5DFMap88, Map5671F0, S47A080Visible, T436DD0Vis, T544AE0Vis, T5A02F0Vis, ZMap55F200, Zone55D580, Zone55E710
class T436DD0Player {
public:
    char pad_00[0x88]; VisGrid* vis_88;
    char pad_8c[0x120 - 0x8c]; unsigned int mask_120; unsigned int mask_124;
};

#ifndef MATCHED_NATIVE
// 0x434740 — ctor: base (0x407AA0) then the 0x61E328 vptr; a6 != 0 runs Init.
class T434740Base {
public:
    T434740Base(int a1, int a2, int a3, int a4, int a5, int a6);
    ~T434740Base();
    virtual void slot_000();
};
class C_vt61E328_434740 : public T434740Base {
public:
    C_vt61E328_434740(int a1, int a2, int a3, int a4, int a5, int a6);
    int Init_434970(int a1, int a2, int a3, int a4, int a5);
};

// 0x4347D0 — scalar deleting destructor: the 0x434860 dtor, then free when
// flags & 1 (raw-offset Sd4347D0 view).
extern void __cdecl sub_5F90B0(void* p);
class Td434860 {
public:
    void Other_434860();
};

// 0x4347F0 — stream ctor: base (0x407D50) then the 0x61E328 vptr; a3 != 0
// loads the rest (0x4349F0).
#include "game/C_vt61E328_4347F0.hpp"

// 0x434860 — dtor: move the attached sprites off the visibility map
// (0x5DCEF0, old mask vis_15c -> 0), then the base dtor (0x407DC0).
class C_vt61E328_434860 : public T4347F0Base {
public:
    int field_04;                 // +0x04, object id
    T435AD0Type* field_08;        // +0x08
    RGE_Player* owner_0c;       // +0x0C
    char pad_10[0x38 - 0x10];
    float x_38;                   // +0x38
    float y_3c;                   // +0x3C
    char pad_40[0x138 - 0x40];
    S436D50Spr* field_138[9];     // +0x138
    unsigned int vis_15c;         // +0x15C
    unsigned char radius_160;     // +0x160
    unsigned char field_161;      // +0x161
    ~C_vt61E328_434860();
};
#endif

// 0x434B20 — save: base record (0x407FD0), then the +0x16D.. state.
extern void __cdecl sub_4BEBD0(int fd, void* buf, int n);   // write

// 0x4349F0 — load (base 0x407ED0): clear the sprite slots and visibility,
// then read the +0x16D.. state by save version.
extern void __cdecl sub_4BE980(int fd, void* buf, int n);   // read
extern float g_6611fc;                                       // save-file version

// 0x434CB0 — vtable +0x330: area damage around (x, y) with the type's blast
// radius (+0x138): every other object on the map tiles under the circle
// (except `skip`, and below this type's +0x13C level) whose footprint edge is
// inside the radius gets this object's damage (slot +0x10C), scaled down
// linearly outside half the radius, through its slot +0x78. 0 when no radius.
#ifndef MATCHED_NATIVE
struct T434CB0Tile { char pad_00[0xd]; unsigned char n_0d; char pad_0e[6]; RGE_Combat_Object** objs_14; char pad_18[4]; };
struct T434CB0Map {
    char pad_00[8]; short w_08; short pad_0a; short h_0c;
    char pad_0e[0x8e8c - 0xe]; T434CB0Tile** rows_8e8c;
};
struct T434CB0Type { char pad_00[0x34]; float f34; float f38; char pad_3c[0x93 - 0x3c]; unsigned char b_93;
                     char pad_94[0x13c - 0x94]; unsigned char b_13c; };
class T434CB0Tgt {
public:
#define V4E(n) virtual void v##n##_0(); virtual void v##n##_1(); virtual void v##n##_2(); virtual void v##n##_3();
    V4E(0) V4E(1) V4E(2) V4E(3) V4E(4) V4E(5) V4E(6)
#undef V4E
    virtual void v28(); virtual void v29();
    virtual void V_78(int a1, int a2, int a3, void* a4, int a5, int a6); // +0x78
};
#endif

// 0x435170 — vtable +0x334: fire the type's projectile (+0x144 index into the
// owner's +0x74 prototypes; negative: none, returns 0) from the launch offset
// (+0x14C/+0x150 rotated by the facing +0xB8, +0x154 up), aimed at (x, y, z)
// (z = the tile's height when inside the map); with blast damage (+0x134 > 1
// and a radius +0x138) notify every human-player object under the circle (0x20F).
#ifndef MATCHED_NATIVE
struct T435170Type {
    char pad_00[0x2a]; short hp_2a; char pad_2c[0x34 - 0x2c]; float f34; float f38;
    char pad_3c[0x93 - 0x3c]; unsigned char b_93; char pad_94[0x134 - 0x94];
    float f134; float f138; unsigned char b_13c; char pad_13d[0x144 - 0x13d];
    short w_144; char pad_146[0x14c - 0x146]; float f14c; float f150; float f154;
};
struct T435170Tile { char pad_00[6]; unsigned char h_06; char pad_07[0xd - 7]; unsigned char n_0d;
                     char pad_0e[6]; RGE_Combat_Object** objs_14; char pad_18[4]; };
class T435170Proj { public: void TargetPoint_487D10(int a4, float x, float y, float z, float r, int a6, int a7); };
class T435170Proto {
public:
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3();
    virtual void s4(); virtual void s5(); virtual void s6();
    virtual T435170Proj* Make_1C(void* owner, float x, float y, float z); // +0x1C
};
class T435170Obj : public RGE_Combat_Object {
public:
    bool Fire_435170(float x, float y, float z, int a4);
};
#endif

// 0x4354E0 — base placement/target guard (6 args). The damage amount goes to
// slot +0x78 as int bits (fstp to the dead arg1 home, mov/push): the call site
// saw that parameter as int, hence the T4354E0Tgt view.
#ifndef MATCHED_NATIVE
class T4354E0Tgt {
public:
#define V4E(n) virtual void v##n##_0(); virtual void v##n##_1(); virtual void v##n##_2(); virtual void v##n##_3();
    V4E(0) V4E(1) V4E(2) V4E(3) V4E(4) V4E(5) V4E(6)
#undef V4E
    virtual void v28(); virtual void v29();
    virtual void V_78(int a1, int a2, int a3, void* a4, int a5, int a6); // +0x78
};
#endif

// 0x4355E0 — vtable +0x78: take damage. Hit points drop by the slot +0x7C
// amount; report it (slot +0x170, and to our owner's slot +0x11C when the
// attacker belongs to someone else), notify the owner (+0x120) on death,
// play the type's damage sound at the 0x52C240 spot.
#ifndef MATCHED_NATIVE
#include "ui/C_cluster_51FB60.hpp"   // folded: X403490, T4355E0Snd, T51FF10Snd541, T5464C0Snd, T6288B8Snd, T51FF10Snd53D, T543ED0Snd, T54B2B0Snd, T548870Ping, T542B80Ping, T53FB30Snd
class T4355E0Self {
public:
#define V4(n) virtual void v##n##_0(); virtual void v##n##_1(); virtual void v##n##_2(); virtual void v##n##_3();
    V4(0) V4(1) V4(2) V4(3) V4(4) V4(5) V4(6)
    virtual void v28(); virtual void v29(); virtual void v30();
    virtual float V_7C(int a1, int a2, float a3, void* a4, RGE_Combat_Object* a5); // +0x7C
#undef V4
    char M_52C240(int* x, int* y);
};
#endif

// 0x4356F0 — damage of n attack entries {class, amount} against this
// object's armor (+0x124 list, default +0x120), scaled by the terrain factor
// and mult; at least 1 when anything was passed (no atk list: 0, no clamp).
// W5-01 logic fix: the `n > 0 && dmg < 1` clamp is inside `if (atk)` (orig
// jumps from the atk test straight to the epilogue). The original reloads n
// into ebp after the loop (`mov ebp,[esp+0x24]; test ebp,ebp`): reading n
// through a pointer to its slot gives that piece (2026-12-21, blk 2 -> MATCH).
#ifndef MATCHED_NATIVE
struct T4356F0Tile { char pad_00[5]; unsigned char terrain_5; };
#endif

// sub_435830 (VA 0x435830, 0xF bytes) - member: copies the float at
// [+8]->+0x140 into this +0x168.

// 0x435840 — best attack amount: the highest class-4 entry, else the highest
// of the default class and every entry; *b = the type's +0x15C.
#define TY_435840 ((T435AD0Type*)master_08)

// 0x435EB0 — attack unit `id` with a missile task (0x401170, 0x68 bytes);
// a running kind-9 task on it is redirected. Kind-4 units first pick their
// projectile (slot +0x5C) from the owner's tech table.
class T401170Task {
public:
    T401170Task(RGE_Combat_Object* o, RGE_Combat_Object* target, int a, int b, int c,
                float r, float r2, short w, short w2);
    ~T401170Task();
    char body[0x68];
};

// 0x4360A0 — move to (x, y, z) (task 0x4012F0, 0x68 bytes) unless the
// current task already goes there as kind 9/7 (a4 = 0 only); 1 when queued.
// The original compares all three coordinates against 0x409DE0.
class T4012F0Task {
public:
    T4012F0Task(RGE_Combat_Object* o, float x, float y, float z, int a, int b, int c,
                float r, float r2, short w, short w2);
    ~T4012F0Task();
    char body[0x68];
};

// 0x436240 — attack unit `id` (task 0x407460, 0x44 bytes) unless that is
// already the current kind-1 task (a3 = 0 only); 1 when queued.
class T407460Task {
public:
    T407460Task(RGE_Combat_Object* o, RGE_Combat_Object* target, int a, int t);
    ~T407460Task();
    char body[0x44];
};

// 0x436500 — gather from unit `id` (task 0x403DE0, 0x54 bytes, with the
// object from slot +0x320); a running kind-5 task is just redirected.
class T403DE0Task {
public:
    T403DE0Task(RGE_Combat_Object* o, int r, RGE_Combat_Object* target);
    ~T403DE0Task();
    char body[0x54];
};

// 0x4367C0 — use unit `id` (task 0x402E10, 0x44 bytes, with the object
// from slot +0x320) unless that is the current kind-3 task (a2 = 0 only).
class T402E10Task {
public:
    T402E10Task(RGE_Combat_Object* o, int r, RGE_Combat_Object* target);
    ~T402E10Task();
    char body[0x44];
};

#undef TY_435840

// ---- from Source/sim/C_vt627428.cpp
#include "sim/C_vt627428.hpp"
#include "ui/C_vt6213C0.hpp"
#include "app/C_vt61CE24.hpp"
#include "sim/C_vt6289FC.hpp"
#include "ui/C_vt620E50.hpp"
#include <math.h>
#include <stdlib.h>

// 0x52C930 — constructor (7 args): base ctor 0x532CD0(a1..a5, 0), field
// defaults +0x1B4..+0x254, vtable 0x627428, optional Init_52D2E0(a1..a5)
// when a7, then a map-cell registration via owner->+0x90 (0x45DA00).
// Local base/derived view (the shared header has no base class); guest-only.
// WIP: only scheduling differs: the original materialises ecx=1 / eax=-1
// before the +0x1E0 stores and stores +0x240 after +0x238; ours stores +0x240
// right after +0x1E6. Hill-climbed all 43 store orders (scratch hc over
// ctor variants): plateau at 24 diff lines. Callees/branches all match.
// Rewritten as a mem-init list (b35: those stores precede the vptr): same plateau.
// (w4_08) C52CD90x/B52CD90x sub-objects fix the +0x240 position (13 -> 9 diff
// lines); left: ecx=1/eax=-1 load two stores early, loop `xor edx` after +0x244.
// (w5_09) +0x1DC/+0x1E6 plain, S52C930v{+0x1E0..+0x1E4}: 4 lines. Left: `or eax,-1`
// two stores late (sched.sh: prio 40.0 vs the sub-object's 40.1, it must win
// the cycle after ecx=1) and the loop `xor edx` (prio tie with +0x23C, lower node
// number wins). Brute-forced every grouping of +0x1DC..+0x1EE into sub-objects
// and B52CD90x orders/splits; f1c8 loop forms: no better.
// (close2) T52C930 sub-object for +0x20C/+0x210 fixes `or eax,-1` (4 -> 2).
// Left: loop `xor edx` (prio 32 tie with the B52CD90x +0x23C store, IL order).
// Tried: f1c8 via pointer/sub-object ctor, +0x1FC group via pointer or a
// sub-object, B52CD90x store orders, {f23c,f240}/{f240,f244}/One(f240) splits.
#ifndef MATCHED_NATIVE
extern char g_vt_627428;
#include "ui/C_vt620C7C.hpp"   // folded: TCmdObjType, Type563200, M403FC0, Kind52C930, T543ED0Master, T628B7CMaster, T548BC0Master, T628FE4Master, T6290C4Master, T54B2B0Master, C_vt621A28_Master
struct Map52C930 { int Add_45DA00(void* o, unsigned int* cell); };
#include "ui/C_vt622368.hpp"   // folded: P405710, T407650Player, O4093F0, P416D50, T435AD0Owner, TrkGame45DB, DiamMapOwner, Info55FA40, Info569DD0, T582730Owner, T583930Info, Owner5685F0, Own52F480, Own52C930, T6280B4Player, T53D900Owner, T53ECA0Player, P53F200, T540E70Owner, T544AE0Owner, B544FD0, T5464C0Player, P5482B0, T628E24Player, T5485A0Player, T54B9D0Player, T54C3D0Player, T54C060Player, T54C850Player, O54CAB0, T54CC60Player, Info584AC0, Info584F20, TObOwner, POwner_4A7900, M6213Player, T621518Owner, C_vt621A28_Outer, TArrPlayer
#include "ui/T49AD80List.hpp"
class B52C930 {
public:
    B52C930(int a1, int a2, int a3, int a4, int a5, int a6);
    ~B52C930();
    void* vptr_00;            // +0x00
    char pad_04[4];
    RGE_Master_Action_Object* field_08;     // +0x08
    RGE_Player* field_0c;      // +0x0C
    char pad_10[0x38 - 0x10];
    float f38;
    float f3c;
    char pad_40[0x1b4 - 0x40];
};
// Inline-ctor sub-objects shared by the three ctors (0x52C930/0x52CB90/0x52CD90):
// they keep the +0x240 = 1 store after +0x238 as in the original.
struct B52CD90x { int f23c, f240, f244; B52CD90x() { f240 = 1; f23c = 0; f244 = 0; } };
// (w5_09) +0x1E6 = 1 as a plain member init (not in the sub-object) fixes the
// ecx=1 position; 0x52C930/0x52CB90 also want +0x1DC plain and only the three
// shorts +0x1E0..+0x1E4 in a sub-object (S52C930v).
#pragma pack(push, 2)
struct C52CD90x { int f1dc; short f1e0, f1e2, f1e4; C52CD90x() { f1dc = 0; f1e0 = 0; f1e2 = 0; f1e4 = 0; } };
#pragma pack(pop)
// +0x20C/+0x210 (id, index) pair reset by an inline member: the stores go
// through the sub-object's base, which chains them behind the other field
// stores in C2's scheduler like the original (the -1 then loads right after
// ecx=1, before the +0x1E0 shorts).
struct T52C930 {
    int id_20c;
    short index_210;
    void Reset() { id_20c = -1; index_210 = -1; }
};
struct S52C930v { short f1e0, f1e2, f1e4; S52C930v() { f1e0 = 0; f1e2 = 0; f1e4 = 0; } };
class U_52C930 : public B52C930 {
public:
    unsigned char f1b4, f1b5; char p1b6[2];
    int f1b8, f1bc, f1c0, f1c4;
    int f1c8[4];
    int f1d8;
    int f1dc;
    S52C930v c1e0;
    unsigned char f1e6; char p1e7;
    int f1e8;
    unsigned char f1ec, f1ed; short f1ee;
    int f1f0, f1f4, f1f8, f1fc, f200, f204, f208;
    T52C930 t20c;
    int f214; int f218;
    unsigned char f21c, f21d; char p21e[2];
    int f220, f224, f228, f22c, f230, f234, f238;
    B52CD90x b23c;
    unsigned char f248, f249; char p24a[2];
    int f24c; int f250; int f254;
    U_52C930(int a1, int a2, int a3, int a4, int a5, int a6, int a7);
    void Init_52D2E0(int a1, int a2, int a3, int a4, int a5);
    void M_408770(short v);
};
#endif

#include "sim/C_vt62C1E0.hpp"   // game object g_game_6645c4

// 0x527A10 — vtable +0x18: game-screen gate. If the game object is in state
// 1 (or the +0x70 mode is 1) forward to 0x528BB0; mode 0 forwards through this
// vtable's +0x20 slot; modes 2/3 forward to 0x528570; else ignore.
class T527A10Base {
public:
    void DrawFrame3D_528BB0(int a1, int a2, int a3);
    void DrawFrameFront_528570(int a1, int a2, int a3);
    void DrawFrameBack_5283B0(int a1, int a2, int a3);
    void DrawFrame3DBack_5287F0(int a1, int a2, int a3);
};
#include "sim/C_vt627094.hpp"   // folded: B52AF50, T537510Call, T537590Call, Vt527A10Slots

struct Res531120 {
    float f[0x148 / 4];
};
#define VO531120(n) virtual void vo_##n();
class Obs531120 {
public:
    void Add_436F10(void* unit);
    void Remove_436FC0(void* unit);
};
class Master627428;
class Owner531120 {
public:
    VO531120(00) VO531120(01) VO531120(02) VO531120(03) VO531120(04) VO531120(05) VO531120(06)
    virtual int Vt_1c(int player);                                  // +0x1C
    VO531120(08) VO531120(09) VO531120(0a) VO531120(0b) VO531120(0c) VO531120(0d) VO531120(0e) VO531120(0f)
    VO531120(10) VO531120(11) VO531120(12) VO531120(13) VO531120(14) VO531120(15) VO531120(16) VO531120(17)
    VO531120(18) VO531120(19) VO531120(1a) VO531120(1b) VO531120(1c) VO531120(1d)
    virtual void Vt_78(short id, float v, int z);                   // +0x78
    VO531120(1f) VO531120(20) VO531120(21) VO531120(22) VO531120(23) VO531120(24) VO531120(25) VO531120(26)
    VO531120(27) VO531120(28)
    virtual void* Vt_A4(int a1, float x, float y, float z, int a5); // +0xA4
    VO531120(2a) VO531120(2b) VO531120(2c) VO531120(2d) VO531120(2e)
    VO531120(2f) VO531120(30) VO531120(31) VO531120(32) VO531120(33) VO531120(34) VO531120(35) VO531120(36)
    VO531120(37) VO531120(38) VO531120(39) VO531120(3a) VO531120(3b) VO531120(3c) VO531120(3d) VO531120(3e)
    VO531120(3f) VO531120(40) VO531120(41) VO531120(42) VO531120(43)
    virtual int Vt_110(void* unit, int a, int b);                   // +0x110
    virtual void Vt_114(void* unit, int a, int b, int c);           // +0x114
    int F_48F970();
    float Sum_5A5AD0(int id);
    void SelectRemove_4AD860(TRIBE_Building_Object* u);
    char pad_04[0x70 - 0x04];
    int f70;                   // +0x70
    class Master627428** types_74; // +0x74 master type table
    char pad_78[0x8c - 0x78];
    class Map531550* map_8c;   // +8C
    char pad_90[0x94 - 0x90];
    class Obs531120* obs_94;   // +94
    char pad_98[0x9c - 0x98];
    int id_9c;             // +9C
    char pad_a0[0xa1 - 0xa0];
    unsigned char fA1;     // +A1 busy flag
    char pad_a2[0xa8 - 0xa2];
    Res531120* res_a8;     // +A8
    char pad_ac[0x1674 - 0xac];
    class S538660* f1674;  // +0x1674 AI site tracker (0x52F8A0)
};

class Act531120 {
public:
    Act531120(void* unit, short id, int a, int b);
    char pad[0x50];
};

class Acts531120 {
public:
    virtual void v00(); virtual void v04();
    virtual class Act627428* Make_08(void* task, TRIBE_Building_Object* t, float x, float y, float z); // +0x08
    virtual void v0c();
    virtual char State_10();
    char pad_04[4];
    int f8;                // +8
    void Prepend_405F00(Act531120* a);
    char M_4060A0();
    void PopFront_405FD0();
    class Act627428* Top_406170();
    void Clear_4058C0();
    void* Task_4061B0();
    int Retarget_406140(TRIBE_Building_Object* t, float x, float y, float z);
};

#define VS531120(n) virtual void vs_##n();
#define V16_531120(p) VS531120(p##0) VS531120(p##1) VS531120(p##2) VS531120(p##3) VS531120(p##4) VS531120(p##5) VS531120(p##6) VS531120(p##7) VS531120(p##8) VS531120(p##9) VS531120(p##a) VS531120(p##b) VS531120(p##c) VS531120(p##d) VS531120(p##e) VS531120(p##f)
// Slot 0xDB (+0x36C) of the 0x627428 vtable.
class T548220;
class Vt531120 {
public:
    V16_531120(0)
    VS531120(10) VS531120(11) VS531120(12) VS531120(13) VS531120(14) VS531120(15) VS531120(16)
    virtual void V_5C(void* type);                                  // +0x5C
    VS531120(18) VS531120(19) VS531120(1a) VS531120(1b) VS531120(1c)
    virtual void V74();                                             // +0x74
    virtual void V78(int a1, int a2, float a3, void* a4, int a5, int a6); // +0x78
    VS531120(1f)
    VS531120(20) VS531120(21) VS531120(22)
    virtual void V8C(float v, char add, char clamp);                // +0x8C
    VS531120(24) VS531120(25) VS531120(26) VS531120(27) VS531120(28) VS531120(29) VS531120(2a) VS531120(2b)
    VS531120(2c) VS531120(2d) VS531120(2e) VS531120(2f)
    V16_531120(3)
    VS531120(40) VS531120(41) VS531120(42)
    virtual float V10C(TRIBE_Building_Object* a1);                             // +0x10C
    VS531120(44) VS531120(45) VS531120(46) VS531120(47) VS531120(48) VS531120(49) VS531120(4a) VS531120(4b)
    VS531120(4c) VS531120(4d) VS531120(4e) VS531120(4f)
    VS531120(50) VS531120(51) VS531120(52) VS531120(53) VS531120(54) VS531120(55) VS531120(56) VS531120(57)
    VS531120(58) VS531120(59) VS531120(5a) VS531120(5b)
    virtual void V170(int a1, int a2, int a3, int a4, int a5, int a6); // +0x170
    VS531120(5d) VS531120(5e) VS531120(5f)
    V16_531120(6)
    V16_531120(7) V16_531120(8) V16_531120(9) V16_531120(a) V16_531120(b)
    VS531120(c0) VS531120(c1)
    virtual void V_308(void* t, float x, float y, float z, int a5, int a6); // +0x308
    VS531120(c3) VS531120(c4) VS531120(c5)
    virtual void V_318(T548220* p);                                 // +0x318
    VS531120(c7)
    virtual TKey545850* V_320(TRIBE_Building_Object* t, float x, float y, float z, int a5); // +0x320
    VS531120(c9) VS531120(ca) VS531120(cb)
    virtual void V330(int a1, int a2, int a3, int a4, TRIBE_Building_Object* a5, int a6); // +0x330
    VS531120(cd) VS531120(ce)
    virtual void V_33C(void* target, int a2, float x, float y, float z, float f); // +0x33C
    VS531120(d0) VS531120(d1) VS531120(d2) VS531120(d3)
    virtual int Vt_350(void* a1, int* out);                        // +0x350
    VS531120(d5) VS531120(d6)
    VS531120(d7) VS531120(d8)
    virtual int Vt_364(TRIBE_Building_Object* from, int x, int y, float x0, float y0, float x1, float y1,
                       void* map, TRIBE_Building_Object* last, float* angle, int* count); // +0x364
    virtual int Vt_368(TRIBE_Building_Object* a1);

    virtual int Vt_36c(short* a, short* b, short* c, int d, int e);
    VS531120(dc)
    virtual void Vt_374();
};

// 0x52F020 — thiscall forwarder to 0x533A60.
#include "sim/C_vt627844.hpp"   // folded: T533A60, T534700Call, T536B20Call, T5370E0Call, T537710

// 0x532CC0 — thiscall forwarder to 0x537710.

class Td52cf70 {
public:
    void Other_52cf70();
};

// 0x52CB90 — constructor (6 args): the 0x52C930 body without the +0x24C
// argument (+0x24C = -1) and with Init_52D2E0 gated on a6.
// WIP: same scheduling plateau as 0x52C930: the original materialises
// ecx=1 / eax=-1 before the +0x1E0 stores and stores +0x240 next to +0x238;
// ours loads them at first use and stores +0x240 early. Brute-forced 98
// positions of the 1/-1 stores (+0x1E6/+0x1EE/+0x240/+0x24C): no change.
// Mem-init list form (b35): same plateau, 14 diff lines.
// (w4_08) C52CD90x/B52CD90x sub-objects fix the +0x240 position (11 -> 9 diff
// lines); left: ecx=1/eax=-1 load two stores early, loop `xor ecx` after +0x244.
// (w5_09) same layout as 0x52C930 (4 lines): `or eax,-1` late, loop `xor ecx` late.
// (close2) T52C930 fixes `or eax,-1` (4 -> 2); the loop `xor` is left, as in 0x52C930.
#ifndef MATCHED_NATIVE
class U_52CB90 : public B52C930 {
public:
    unsigned char f1b4, f1b5; char p1b6[2];
    int f1b8, f1bc, f1c0, f1c4;
    int f1c8[4];
    int f1d8;
    int f1dc;
    S52C930v c1e0;
    unsigned char f1e6; char p1e7;
    int f1e8;
    unsigned char f1ec, f1ed; short f1ee;
    int f1f0, f1f4, f1f8, f1fc, f200, f204, f208;
    T52C930 t20c;
    int f214; int f218;
    unsigned char f21c, f21d; char p21e[2];
    int f220, f224, f228, f22c, f230, f234, f238;
    B52CD90x b23c;
    unsigned char f248, f249; char p24a[2];
    int f24c; int f250; int f254;
    U_52CB90(int a1, int a2, int a3, int a4, int a5, int a6);
    void Init_52D2E0(int a1, int a2, int a3, int a4, int a5);
};
#endif

// 0x52CD90 — stream constructor (fd, a2, load): base 0x532DE0(fd, a2, 0),
// the 0x52CB90 defaults (no +0x24C), Load_52D630(fd, a2) when load, then the
// map-cell registration.
#ifndef MATCHED_NATIVE
class B52CD90 {
public:
    B52CD90(int a1, int a2, int a3);   // 0x532DE0
    ~B52CD90();                        // 0x532EB0
    void* vptr_00;            // +0x00
    char pad_04[4];
    RGE_Master_Action_Object* field_08;     // +0x08
    RGE_Player* field_0c;      // +0x0C
    char pad_10[0x38 - 0x10];
    float f38;
    float f3c;
    char pad_40[0x1b4 - 0x40];
};
class U_52CD90 : public B52CD90 {
public:
    unsigned char f1b4, f1b5; char p1b6[2];
    int f1b8, f1bc, f1c0, f1c4;
    int f1c8[4];
    int f1d8;
    C52CD90x c1dc;
    unsigned char f1e6; char p1e7;
    int f1e8;
    unsigned char f1ec, f1ed; short f1ee;
    int f1f0, f1f4, f1f8, f1fc, f200, f204, f208;
    T52C930 t20c;
    int f214; int f218;
    unsigned char f21c, f21d; char p21e[2];
    int f220, f224, f228, f22c, f230, f234, f238;
    B52CD90x b23c;
    unsigned char f248, f249; char p24a[2];
    int f24c; int f250; int f254;
    U_52CD90(int a1, int a2, int a3);
    int Load_52D630(int fd, int a2);
};
#endif

// 0x52CF70 — 0x627428 destructor: unregister from the map cell (0x45DAB0)
// and the owner's observer list, unlink the four +0x1C8 links and the
// +0x1C4 back link, delete the +0x1B8/+0x1BC children, clear the action
// lists (0x531050), delete +0x1E8, free +0x1DC, drop the +0x214 group entry,
// the type-0x165 notice (0x531470), re-place the footprint, then the
// 0x627844 destructor 0x532EB0.
#ifndef MATCHED_NATIVE
class T52CF70Del { public: virtual void Delete(int flags); };
struct T52CF70Group { TRIBE_Building_Object* Find_499E40(int id); void Remove_499DD0(void* u, int a2); };
struct T52CF70World {
    char pad_00[0x29]; char f29; char pad_2a[0x34 - 0x2a]; RGE_Map* map_34;
    char pad_38[0x2a0 - 0x38]; T52CF70Group* group_2a0;
};
struct T52CF70Cells { void Remove_45DAB0(void* u); };
struct T52CF70Obs { void Remove_436FC0(void* u); };
struct T52CF70Own { char pad_00[0x8c]; T52CF70World* world_8c; T52CF70Cells* cells_90; T52CF70Obs* obs_94; };
#include "ui/C_vt621200.hpp"   // folded: M403490, T4075D0Master, M4093F0, M408F90, S417A40Master, S418930Master, S413Master, TrkType45DB, TUGType_46FE80, T472970Master, T53Type, Type55D580, Type568DA0, Type569F40, T582730Type, T583930Type, Type5685F0, T52CF70Kind, T6280B4Proto, T6280B4TargetProto, T53E790Master, T540E70Master, U6286E8Master, T5464C0Master, T628D40Master, T5485A0Master, T54C850Master, Type56C0A0, T570150Type, T577D20Type, S57BAC0Type, T629C5CType, Type584AC0, T585060Type, Type62A1AC, T58AD40Type, T5B5D00Master, T5BD640Type, PProto_4A7900, TArrInfo, TPathMaster_4A83B0
class B52CF70 {
public:
    virtual void V00();
    ~B52CF70();               // 0x532EB0
    int field_04;             // +0x04
    RGE_Master_Static_Object* field_08;    // +0x08
    T52CF70Own* field_0c;     // +0x0C
    char pad_10[0x1c - 0x10];
    int field_1c;             // +0x1C
    char pad_20[0x38 - 0x20];
    float f38;                // +0x38
    float f3c;                // +0x3C
    char pad_40[0x7c - 0x40];
    char f7c;                 // +0x7C
    char pad_7d[0x1b4 - 0x7d];
};
class U_52CF70 : public B52CF70 {
public:
    unsigned char f1b4, f1b5; char p1b6[2];
    T52CF70Del* f1b8;         // +0x1B8
    T52CF70Del* f1bc;         // +0x1BC
    int f1c0;
    U_52CF70* f1c4;           // +0x1C4
    U_52CF70* f1c8[4];        // +0x1C8
    int f1d8;
    void* f1dc;               // +0x1DC
    char p1e0[0x1e8 - 0x1e0];
    T52CF70Del* f1e8;         // +0x1E8
    char p1ec[0x214 - 0x1ec];
    int f214;                 // +0x214
    char p218[0x249 - 0x218];
    unsigned char f249;       // +0x249
    ~U_52CF70();
    void DrainCarried_531050();
    void M_531470(char a1);
};
#endif

// 0x52D170 — reset on death/conversion: clear the three action lists and the
// carried list, drop the +0x214 group entry, the type-0x165 / blocked
// type-0x32 notice (0x531470), clear +0x224..+0x248, then base 0x407E30.
#ifndef MATCHED_NATIVE
#include "app/C_vt61CE24.hpp"
class T52D170List { public: void Clear_4058C0(); };
#endif

// 0x52D2E0 — vtable +0x384: init for master m, owner o at (x, y, z). Flags
// class 0x33/0x36 (walls/gates) in +0x251, runs the 0x532FB0 base init, then
// sets up a building: construction progress +0x218 (finished types get their
// full +0x17E build time; others start at 0 with the foundation 0x52F480),
// the +0x1C2 icon byte, the owner's +0xA1 flag in +0x250, the four annex
// units of master +0x1D0 at +0x1D8/+0x1E8 offsets (linked back via +0x1C4),
// three fresh action lists (slot +0x32C), the type-0x114 group entry, the
// +0x224.. defaults, and for AI-visible game modes the 0x532C60 mark on
// types 0x75/0x9B/0x46. Returns 1.
struct Ext52D2E0 {
    char pad_00[0x1ac];
    char f1ac; char p1ad[3];    // +0x1AC
    int f1b0;                   // +0x1B0
    char p1b4[0x1d8 - 0x1b4];
    int f1d8;                   // +0x1D8
    char p1dc[0x250 - 0x1dc];
    unsigned char f250;         // +0x250
};
struct Annex52D2E0 { char pad_00[0x1c4]; TRIBE_Building_Object* host_1c4; };
class Type52D2E0 {
public:
    virtual void t0(); virtual void t1(); virtual void t2(); virtual void t3();
    virtual void t4(); virtual void t5(); virtual void t6();
    virtual Annex52D2E0* Make_1C(Owner531120* o, float x, float y, float z);   // +0x1C
};
struct Master52D2E0 {
    char pad_00[0x10];
    short f10;                  // +0x10 type id
    char pad_12[0x16 - 0x12];
    short class_16;             // +0x16
    char pad_18[0x17e - 0x18];
    short build_17e;            // +0x17E build time
    char pad_180[0x1bc - 0x180];
    int f1bc;                   // +0x1BC
    char b1c0;                  // +0x1C0
    char pad_1c1;
    char b1c2;                  // +0x1C2
    char pad_1c3[0x1d0 - 0x1c3];
    short annex_1d0[4];         // +0x1D0 annex master types
    float ax_1d8[4];            // +0x1D8 annex x offsets
    float ay_1e8[4];            // +0x1E8 annex y offsets
    short f1f8;                 // +0x1F8
};
struct Group52D2E0 { int AddHead_499D90(TRIBE_Building_Object* u); };
struct World52D2E0 {
    char pad_00[0x29];
    char f29;                   // +0x29 game type
    char pad_2a[0x8c - 0x2a];
    char f8c;                   // +0x8C
    char pad_8d[0x2a0 - 0x8d];
    Group52D2E0* group_2a0;     // +0x2A0
    int ClearFootprint_5C9E10(short player, short type, float x, float y, int a5);
};
struct Cells52D2E0 { void Remove_45DAB0(void* u); };
#include "ui/C_vt622368.hpp"   // folded: Own52D2E0, T538150Own, Own5371A0, S537710Owner
class Base52D2E0 { public: int Setup_532FB0(Master52D2E0* m, Owner531120* o, float x, float y, float z); };
class Found52D2E0 { public: void Found_52F480(); };

struct Ext52D630 {
    char pad_00[0x1ac];
    char f1ac; char p1ad[3];    // +0x1AC
    int f1b0;                   // +0x1B0
    char p1b4;
    char f1b5; char p1b6[2];    // +0x1B5
    char p1b8[0x1d8 - 0x1b8];
    int f1d8;                   // +0x1D8
    char p1dc[0x208 - 0x1dc];
    int f208;                   // +0x208
    char p20c[4];
    short f210; char p212[2];   // +0x210
    char p214[0x220 - 0x214];
    int f220;                   // +0x220
    char p224[0x250 - 0x224];
    unsigned char f250;         // +0x250
};
// v10.64 dropped 3-float block: a zeroing ctor gives the original's immediate stores.
struct Vec52D630 { float v[3]; Vec52D630() { v[0] = 0; v[1] = 0; v[2] = 0; } };
class List52D630 { public: void Load_4057F0(int fd); };

// 0x530A20 — start researching: queue a 0x48 research action (ctor
// 0x54ABE0) as the only entry of the +0x1BC list; 0 when it cannot be built.
#include "app/C_vt61CAB4.hpp"   // folded: TActList, T628FE4Sub, T6280B4ActionList, T402AF0List, L403250, V403FC0, T61C800List, T6288B8List, T548870List, T530A20List, T5377F0Acts, Q4015F0, T621518Queue
class T530A20Act {
public:
    T530A20Act(TRIBE_Building_Object* unit, int tech, int a3);
    char pad_00[0x48];
};

// ---- batch 14 (q9) ----
class T545050 {
public:
    T545050(TRIBE_Building_Object* unit);
    char pad[0xc];
};
class Obj406170 {
public:
    char pad_00[4];
    short id_4;                // +4
    int Progress_54AFA0(short* b, short* c, int d, int e);
    int Progress_547130(short* b, short* c, int d, int e);
    void Progress_545000(short* c);
    void Percent_548550(short* c);
    void M_548550_alias(short* c);   // identical callee; case 0x7d keeps its own body
};
class T406170 {
public:
    Obj406170* M_406170();
    void IsBusy_4060F0();
    void Clear_4058C0();
};

// Master (unit type) view of field_08.
struct Cost627428 { short type; short amount; char flag; char pad; };
struct R534FB0 { short kind_0; short value_2; };
class Master627428 {
public:
    char pad_00[4];
    unsigned char kind_4;      // +4
    char pad_05[0x10 - 5];
    short f10;                 // +10
    char pad_12[0x16 - 0x12];
    short class_16;            // +16
    char pad_18[0x2a - 0x18];
    short hp_2a;               // +2A
    int f2c;                   // +0x2C
    unsigned char b_30;        // +0x30
    char pad_31[0x34 - 0x31];
    float f34;                 // +0x34 radius
    float f38;                 // +0x38 radius
    char pad_3c[0x44 - 0x3c];
    float f44;                 // +0x44
    char pad_48[0x64 - 0x48];
    float rx_64;               // +64
    float ry_68;               // +68
    char pad_6c;
    char f6d;                  // +0x6D
    char pad_6e[0xf8 - 0x6e];
    struct TaskList627428* tasks_f8; // +0xF8 task (work) list
    char pad_fc[0x10c - 0xfc];
    char f10c;                 // +0x10C
    char pad_10d[0x120 - 0x10d];
    unsigned char b_120;       // +0x120
    char pad_121;
    short n_122;               // +0x122
    R534FB0* arr_124;          // +0x124
    short field_128;           // +0x128
    char pad_12a[0x12c - 0x12a];
    int field_12c;             // +0x12C
    char pad_130[0x134 - 0x130];
    float field_134;           // +0x134
    float field_138;           // +0x138
    char pad_13c[0x140 - 0x13c];
    float f140;                // +0x140 work rate (0x5371A0)
    short f144;                // +0x144
    short field_146;           // +0x146
    char pad_148[0x14c - 0x148];
    float f14c;                // +0x14C
    float f150;                // +0x150
    float f154;                // +0x154
    char pad_158[0x15c - 0x158];
    short w_15c;               // +0x15C
    char pad_15e[0x16c - 0x15e];
    Cost627428 cost[3];        // +16C
    short f17e;                // +17E
    char pad_180[0x184 - 0x180];
    short w_184;               // +0x184
    char pad_186[0x198 - 0x186];
    unsigned char f198;        // +0x198 max count
    char pad_199[0x19c - 0x199];
    float f19c;                // +0x19C
    float f1a0;                // +0x1A0
    float f1a4;                // +0x1A4 launch speed divisor (0x534C10)
    int f1a8;                  // +0x1A8
    char pad_1ac[0x1b0 - 0x1ac];
    unsigned char f1b0;        // +0x1B0 stance/mode
    char pad_1b1[0x1bc - 0x1b1];
    int field_1bc;             // +0x1BC
    char field_1c0;            // +0x1C0
    char pad_1c1[0x200 - 0x1c1];
    unsigned char f200;        // +0x200 allowed target classes
};

#define VS627428(n) virtual void vs_##n();
class Vt627428 {
public:
    VS627428(00) VS627428(01) VS627428(02) VS627428(03) VS627428(04) VS627428(05) VS627428(06) VS627428(07)
    VS627428(08) VS627428(09) VS627428(0a) VS627428(0b) VS627428(0c) VS627428(0d) VS627428(0e) VS627428(0f)
    virtual void Vt_40(int a);                                      // +0x40
    VS627428(11) VS627428(12) VS627428(13) VS627428(14)
    VS627428(15) VS627428(16) VS627428(17) VS627428(18)
    virtual void Vt_64(int a);                                      // +0x64
};
// Deeper vtable views: +0xEC..+0xF4 (garrison / visibility) and +0x37C.
#define VS10_627428(p) VS627428(p##0) VS627428(p##1) VS627428(p##2) VS627428(p##3) VS627428(p##4) \
    VS627428(p##5) VS627428(p##6) VS627428(p##7) VS627428(p##8) VS627428(p##9)
#include "sim/C_vt627428.hpp"   // folded: Vt627428G

extern float g_61c588;  // 0.5f
extern float g_61c950;
extern float g_61d23c;  // distance threshold
extern float g_623e70;
extern float g_61e690;   // 0x434FB0 distance bias
extern float g_621494;
extern float g_6277c0;
extern float g_6277bc;

// 0x530460 — unload unit u from this holder at (x, y): find a free spot
// (0x532030), play the unload sound, place u there and redraw it. With no
// explicit target (x == -1) a rally point (+0x1FC/+0x200/+0x204) sends u on
// to the rally object +0x20C (garrison into a kind-0x50 building via the
// master handler, else move); an explicit (x, y) moves u there; otherwise its
// AI is reset and its stance re-applied. Returns 0 when no spot was found.
class AI530460 {
public:
    virtual void va_00(); virtual void va_01(); virtual void va_02(); virtual void va_03(); virtual void va_04(); virtual void va_05();
    virtual void va_06(); virtual void va_07(); virtual void va_08(); virtual void va_09(); virtual void va_0a(); virtual void va_0b();
    virtual void va_0c(); virtual void va_0d(); virtual void va_0e(); virtual void va_0f(); virtual void va_10(); virtual void va_11();
    virtual void va_12(); virtual void va_13(); virtual void va_14();
    virtual void Vt_54(int a1);  // +0x54
    char pad_04[0x169 - 4];
    unsigned char stance_169;     // +0x169
    void M_416D20();
    void SetStance_4174A0(unsigned char v);
};
class RGE_Action_Object;
class Handler530460 {
public:
    virtual void v00();
    virtual int Vt_04(RGE_Action_Object* u, class Master530460* m, RGE_Action_Object* t, float x, float y,
                      int a6, int a7, int a8);                     // +0x04
};
class Master530460 {
public:
    char pad_00[4];
    unsigned char kind_4;         // +0x04
    char pad_05[0xf8 - 5];
    Handler530460* f8;            // +0xF8
};
#include "engine-late/C_vt62D238.hpp"   // folded: S537710World, T52F030World, T5306A0Mid, T530770World, T5308World, T531F60World, T533170Tables, T538150World, World52E420, World530460, World531470, World531550, World533B00, World533FF0

// 0x5306A0 — if the unit's voice pan/volume resolves and the owner's world
// has a sound player, play sound mode 1 at that pan/volume.
#include "ui/C_cluster_51FB60.hpp"
class T5306A0Outer {
public:
    char pad_00[0x65C];
    RGE_Sound* snd_65C;      // +0x65C
};

// 0x530FA0 — remove the first carried resource entry: notify the owner's
// Vt_78 with id 0x50 and the negated 5A5AD0 value, decrement its amount and
// the carried total, advance the change counter, then drop the entry and
// compact the +0x1DC pair array.
struct P530FA0 { short type; short amount; };

// 0x531050 — drain the carried list: for each {type, amount} entry call the
// owner's 59FA00 `amount` times, notify Vt_78(0x50, -value*amount, 0), then
// clear the stance notify, the acts list, count/total, and bump the change
// counter.
class T531050Owner { public: void AddCost_59FA00(int type); };
class T531050Acts { public: void Clear_4058C0(); };

// 0x530CA0 — drop up to `amt` of carried resource `type`: find its entry in
// the +0x1DC {type, amount} pairs (from the back), call the owner's 59FA00
// once per unit, notify Vt_78(0x50, -value*n, 0), decrement the entry and the
// carried total, bump the change counter and compact the list when the entry
// empties; removing entry 0 also clears the stance notify and the acts list.
class T530CA0Owner { public: void AddCost_59FA00(short type); };

// 0x52F480 / 0x52F510 — swap to / back from the foundation (construction
// site) unit type: 0x52F480 clones the type (slot +0x20), zeroes its +0x3c /
// +0x93 and unregisters from the obstruction map; 0x52F510 deletes the clone,
// restores the owner's type (+0x74[id]) and re-registers the map cell.
// Local vptr-carrying view (the shared header has no vtable); guest-only.
#ifndef MATCHED_NATIVE
extern char g_655c58;
#define VF52F(n) virtual void vf_##n();
#define VF52F16(p) VF52F(p##0) VF52F(p##1) VF52F(p##2) VF52F(p##3) VF52F(p##4) VF52F(p##5) VF52F(p##6) VF52F(p##7) VF52F(p##8) VF52F(p##9) VF52F(p##a) VF52F(p##b) VF52F(p##c) VF52F(p##d) VF52F(p##e) VF52F(p##f)
class Kind52F480 {
public:
    VF52F(00) VF52F(01) VF52F(02) VF52F(03) VF52F(04) VF52F(05) VF52F(06) VF52F(07)
    virtual Kind52F480* Clone_20();                     // +0x20
    char pad_04[0x10 - 4];
    short f10;                                          // +0x10 type id
    char pad_12[0x16 - 0x12];
    short f16;                                          // +0x16 class
    char pad_18[0x3c - 0x18];
    float f3c;                                          // +0x3C
    char pad_40[0x93 - 0x40];
    unsigned char f93;                                  // +0x93
};
class KindDel52F510 { public: virtual ~KindDel52F510(); };
struct Map52F480 { int Add_45DA00(void* o, unsigned int* cell); void Remove_45DAB0(void* o); };
#include "ui/C_vt622368.hpp"   // folded: P405710, T407650Player, O4093F0, P416D50, T435AD0Owner, TrkGame45DB, DiamMapOwner, Info55FA40, Info569DD0, T582730Owner, T583930Info, Owner5685F0, Own52F480, Own52C930, T6280B4Player, T53D900Owner, T53ECA0Player, P53F200, T540E70Owner, T544AE0Owner, B544FD0, T5464C0Player, P5482B0, T628E24Player, T5485A0Player, T54B9D0Player, T54C3D0Player, T54C060Player, T54C850Player, O54CAB0, T54CC60Player, Info584AC0, Info584F20, TObOwner, POwner_4A7900, M6213Player, T621518Owner, C_vt621A28_Outer, TArrPlayer
class Obs52F480 { public: void Add_49B660(void* o); void Remove_49BBB0(void* o); };
extern Obs52F480* g_object_manager_66db74;
class C_vt627428_52F480 {
public:
    VF52F16(0) VF52F16(1) VF52F16(2) VF52F16(3) VF52F16(4)
    VF52F(50) VF52F(51) VF52F(52) VF52F(53) VF52F(54) VF52F(55) VF52F(56) VF52F(57) VF52F(58) VF52F(59)
    virtual void __cdecl Log_168(void* a);              // +0x168
    char pad_04[0x08 - 4];
    Kind52F480* field_08;         // +0x08
    RGE_Player* field_0c;          // +0x0C
    char pad_10[0x38 - 0x10];
    float field_38;                   // +0x38
    float field_3c;                   // +0x3C
    char pad_40[0x114 - 0x40];
    int field_114;                // +0x114
    char pad_118[0x195 - 0x118];
    char field_195;               // +0x195
    char pad_196[0x1c4 - 0x196];
    int field_1c4;                // +0x1C4
    char pad_1c8[0x218 - 0x1c8];
    float field_218;              // +0x218
    char pad_21c;
    char field_21d;               // +0x21D
    char pad_21e[0x254 - 0x21e];
    int field_254;                // +0x254
    void Found_52F480();
    void Unfound_52F510();
};
// 0x52F030 — wall neighbours: for the 8 tiles around this object (N, S, W, E,
// NW, NE, SW, SE) store an object of the same type (gates 0x75 and wall
// class 0x27 also connect to each other) owned by the same player; returns
// how many were found.
#include "sim/C_vt627094.hpp"

// 0x52F320 — cancel/destroy before completion: refund the cost resources
// (the not-yet-built fraction of an unfinished object, everything for a
// +0x21D object with hp), drop attached state, zero hp, an unfinished
// +0x21D object removes itself (slot +0x70), then notify the owner (+0x160).
// WIP: only block layout: the original places the `frac = 0` path out of line
// (after the +0x21D block, jumping back); ours stores 0 up front. Tried
// if/else, inverted condition, goto into the refund loop; (w4_08) a `zero:`
// label placed after the +0x21D block (VC6 still hoists it behind the
// compute block, 28 lines), `if (0) { zero: ... }`, ternary + inline helper.
class Vt52F320Owner {
public:
    VS10_627428(a) VS10_627428(b) VS10_627428(c) VS10_627428(d) VS10_627428(e)
    VS10_627428(f) VS10_627428(g) VS10_627428(h) VS627428(i0) VS627428(i1) VS627428(i2)
    VS627428(i3) VS627428(i4) VS627428(i5) VS627428(i6) VS627428(i7)
    virtual void Notify_160(int code, int a2, int a3, float x, float y, int a6, int a7);  // +0x160
};
class Vt52F320Self {
public:
    VS10_627428(a) VS10_627428(b) VS627428(c0) VS627428(c1) VS627428(c2) VS627428(c3)
    VS627428(c4) VS627428(c5) VS627428(c6) VS627428(c7)
    virtual void Remove_70();                                       // +0x70
};

#endif

// 0x52F8A0 — take damage (slot +0x78): forwarded to the +0x1C4 object when
// a6 is set; otherwise the RGE_Combat_Object base applies it (at least 1 hp), and a
// kill credits the attacking player a4 and this owner: kill/loss counters by
// target class and civ, plus the target's resource value. Then the hp is
// mirrored into the four attached objects.
#include "game/C_vt61E328.hpp"
#include "sim/S538660.hpp"
class Vt52F8A0Fwd {
public:
    VS10_627428(a) VS10_627428(b) VS10_627428(c)
    virtual void Damage_78(int a1, int a2, float a3, Owner531120* a4, RGE_Combat_Object* a5, int a6);  // +0x78
};
#define IS_SET_52F8A0(id) ((id) == 0x2a || (id) == 0x14b || (id) == 0x2aa || (id) == 0x2da || (id) == 0x2ab || (id) == 0x2d9)

// Map view for 0x531550 (tiles are 28 bytes, terrain id at +5).
struct Tile531550 {
    char pad_00[5];
    char terrain_5;            // +5
    char pad_06[0xd - 6];
    unsigned char count_d;     // +0xD objects on the tile
    char pad_0e[0x14 - 0xe];
    TRIBE_Building_Object** objs_14;      // +0x14
    char pad_18[0x1c - 0x18];
};
class Map531550 {
public:
    char pad_00[8];
    int width_8;               // +8
    int height_c;              // +C
    int f10;                   // +0x10
    char pad_14[0x8e8c - 0x14];
    Tile531550** rows;         // +8E8C
    void Paint_481BA0(int a, int b, int x0, int y0, int x1, int y1, char terrain, int c, int d);
    TRIBE_Building_Object* Get_5EA420(int id);
    int HasEntry_5CE6E0(int player, int type, int a3, int a4);
};
extern double g_61deb0;  // 0.001

// 0x534E10 — vtable +0x??; ...
extern float g_627c00;   // 0.99f
class T4354E0 {
public:
    char M_4354E0(TRIBE_Building_Object* a1, int a2, int a3, int a4, int a5, float a6);
};
// The int-typed +0x78 view gives the original's store-to-a6-home + push (a
// float param stores straight into the arg slot). The parenthesised +0x10C
// call adds a no-op node that delays the fmul past the owner/master loads
// (W7-6; without it the fmul is scheduled right after the call).
class V78I534E10 {
public:
    VS10_627428(a) VS10_627428(b) VS10_627428(c)
    virtual void V78(int a1, int a2, int a3, void* a4, int a5, int a6);  // +0x78
};

// 0x534580 — change owner (TRIBE_Combat_Object slot +0x4C): recolour the attached
// sprites, leave the old owner's tables, rejoin the new owner's, refresh the
// master copy fields and announce order 0x20B. Class 1 relays to 0x408960.
#include "types/app/C_cluster_416ED0.h"

// Helpers for 0x534940.
#include "ui/C_vt621200.hpp"   // folded: Unit627428, GarMaster52E420, Item537510Master, S534940Gfx, S537150Master, S537C90Kind, Master537610
struct S534940Obj { char pad_00[0x44]; float f44; };

class T434FB0Obj {
public:
    void TargetObj_487C50(int a2, RGE_Static_Object* target, float d, int counter);
};

// Master type object's +0x1C spawn slot (7 virtuals precede it).
class VtMFB0 {
public:
    virtual void m0(); virtual void m1(); virtual void m2(); virtual void m3();
    virtual void m4(); virtual void m5(); virtual void m6();
    virtual void* V_1C(Owner531120* o, float x, float y, float z);
};

extern float g_61cca0;
extern float g_61c584;

// 0x534C10 — launch one projectile: rotate the (fa, fb) offset by the +0xB8
// heading onto (x, y), lift z by dz; scale the master's +0x14C/+0x150/+0x154
// launch offsets by 1/+0x1A4 when it is positive, spawn through the owner's
// +0x74 type entry (+0x1A8 row if valid, else +0x144), hand it the point and
// counter (0x487D10), tag it with our id and report 0x200 unless 0x49/0x22F.
class T534C10Obj {
public:
    void TargetPoint_487D10(int a1, float x, float y, float z, float d, int ctr, RGE_Static_Object* t);
    char pad_00[0x178];
    int f178;
};

// 0x5350A0 — drop this unit on the nearest free tile around its container
// (+0x20) or itself: grow a square ring tile by tile, skip tiles whose
// terrain class (0x481740) is 1 or 2, ask the master's +0x24 placement test
// at each tile centre, and fall back to the start point when the ring covers
// the whole map; then move there (0x52B820, +0xE4, +0x38), re-home to the
// world's first player (+0x4C), announce +0xA8 and reset +0x30 to 1.
#define VP5350A0(n) virtual void vp_##n();
#include "ui/C_vt6213C0.hpp"
class Master5350A0 {
public:
    VP5350A0(0) VP5350A0(1) VP5350A0(2) VP5350A0(3) VP5350A0(4) VP5350A0(5) VP5350A0(6)
    VP5350A0(7) VP5350A0(8)
    virtual char V24(Owner531120* o, float x, float y, int a4, int a5, int a6, int a7,
                     int a8, int a9, int a10, int a11, int a12);   // +0x24
};

// 0x531BC0 — record mode a1; on mode 1 pull the +0x41C object's +0x10 value
// into +0x114.
struct S531BC0Lookup { char pad_00[0x10]; int f10; };

// 0x531BF0 / 0x531D80 — two-ended (gate/wall-pair) open/close logic: the two
// +0x1C8/+0x1CC end objects' positions are cached at +0x224/+0x230 when
// +0x240 is set; 0x531D80 scans the obstruction grid between the ends
// (skipping this and both ends, margin 0.4) for live units and counts those
// the owner treats as allied (vtable +0x1C == 1). Guest-only (g_object_manager_66db74 view).
#ifndef MATCHED_NATIVE
#include "sim/C_vt62B0A8.hpp"   // folded: M531BF0, M5482B0, M548440, T628E24Master, T54C3D0Master
#include "ui/C_vt622368.hpp"   // folded: O4090D0, Ow403250, P403490, S417A40Player, S418930Player, SPlayer98, T4355E0Owner, T435E30Owner, T4866B0Player, T531BF0Owner, T542E00Player, T54B2B0Player, T570150Owner, T586570Player, TCmdObjOwner, TPathOwner_4A83B0, U544EA0Player, Owner529B90, T435AD0Player, T48F990Player, TUGPlayer_488930, TActPlayer, P61C524
struct H531D80 { char pad_00[8]; RGE_Static_Object* unit_08; };
class T531D80Obs {
public:
    void SetSkip_49C270(unsigned char on, int* skip, int count);
    void Set_49C2F0(unsigned char on, float v);
    void Scan_49CF60(float x0, float y0, float x1, float y1, int flags, int* n,
                     H531D80** hits, int max, int p10, int p11, int p12);
};
extern float g_61d998;
extern int g_7408ec[3];
extern int g_7408fc[];

#endif

// 0x533170 — load (TRIBE_Combat_Object, called by the 0x532DE0 stream ctor): base
// load 0x4349F0, +0x4E = 0x46, then the version-gated +0x170.. state; the
// +0x195 own-master flag reads a private type-70 (0x597A40) or type-80
// (0x5961B0) master against the owner's tables, a set +0x6C flag re-inits
// the AI (slot +0x374) and loads it.
#ifndef MATCHED_NATIVE
extern float g_6611fc;                                         // save version
class T533170Master70 {           // local view kept: real load ctor (0x597A40) for the new-expression EH state
public:
    T533170Master70(int fd, void* t44, void* t3c, int load);
    char body_[0x1b8];
};
class T533170Master80 {           // local view kept: real load ctor (0x5961B0) for the new-expression EH state
public:
    T533170Master80(int fd, void* t44, void* t3c, int load);
    char body_[0x214];
};
class Load6C533170 { public: virtual void v0(); virtual void v1(); virtual void Load(int fd); };
#endif

class SaveV08 { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void Save(int fd); };
class SaveV6C { public: virtual void v0(); virtual void Save(int fd); };

// 0x5354D0..0x537DE0 — "work on unit `id`" orders (vtable +0x18C.. slots): skip
// when the current action already targets it (a2 = 0), retarget a current
// action of the same kind, else build the action (ctor(this, r, target),
// r from slot +0x320) and queue it through slot +0x318. 0x535980 (kind 0x6A)
// first upgrades the master through slot +0x5C.
// local view kept: the action base (0x409600 family) has no header yet.
class Act627428 {
public:
    virtual void v00(); virtual void v04(); virtual void v08(); virtual void v0c();
    virtual void v10(); virtual void v14();
    virtual short Kind_18();                                         // +0x18
    virtual void v1c(); virtual void v20(); virtual void v24(); virtual void v28();
    virtual void v2c(); virtual void v30();
    virtual void Retarget_34(TRIBE_Building_Object* t, float x, float y, float z); // +0x34
    virtual void v38(); virtual void v3c(); virtual void v40(); virtual void v44();
    virtual void v48();
    virtual TRIBE_Building_Object* Target_4C();                                 // +0x4C
    short id_4;                                                      // +0x04
};

// 0x535EE0 — (re)build the unit's AI object at +0x6C: delete the old one,
// then pick the AI class by the master's class (+0x16) and id (+0x10).
#ifndef MATCHED_NATIVE
class RGE_Action_Object;
struct T62A544Unit;
#define AI535EE0(cls, sz, ctor) class cls { public: ctor; char pad_00[sz]; };
AI535EE0(C_vt62A628_588330, 0x1a0, C_vt62A628_588330(int a, int b))
AI535EE0(C_vt62A0C0_584C90, 0x1a0, C_vt62A0C0_584C90(int a, int b))
AI535EE0(C_vt62A1AC_585DE0, 0x1a0, C_vt62A1AC_585DE0(int a, int b))
AI535EE0(C_vt629E10_583FA0, 0x1ac, C_vt629E10_583FA0(RGE_Action_Object* unit, int b))
AI535EE0(C_vt629EF4_584580, 0x1ac, C_vt629EF4_584580(RGE_Action_Object* unit, int b))
AI535EE0(C_vt629FD8_584870, 0x1a4, C_vt629FD8_584870(int a, int b))
AI535EE0(C_vt62A460_587300, 0x1a0, C_vt62A460_587300(int a, int b))
AI535EE0(C_vt62A298_586A00, 0x1a0, C_vt62A298_586A00(int a, int b))
AI535EE0(C_vt62A37C_586FC0, 0x1a0, C_vt62A37C_586FC0(int a, int b))
AI535EE0(C_vt62A70C_5888D0, 0x1a0, C_vt62A70C_5888D0(int a, int b))
AI535EE0(C_vt62A8D8_589520, 0x1a0, C_vt62A8D8_589520(int a, int b))
AI535EE0(C_vt62A544_5876D0, 0x1a0, C_vt62A544_5876D0(T62A544Unit* unit, int b))
AI535EE0(C_vt62A7F0_588CF0, 0x1a0, C_vt62A7F0_588CF0(RGE_Action_Object* a, int b))
class Del535EE0 { public: virtual ~Del535EE0(); };
#endif
// 0x536CE0 / 0x536E80 — start the master's task (kind 0x6A repair / 0x7A
// gather or 0x87 build, from the +0xF8 task list) on unit t: retarget the
// current action when it is that task (0x406140), else build it through the
// action list's slot +8 and queue it (slot +0x318); then tell the unit AI.
// 0x536CE0 first upgrades the master (slot +0x5C) unless it is 0x9C/0xDE.
struct Task627428 { char pad_00[6]; short w6; short w8; };
struct TaskList627428 { char pad_00[4]; Task627428** items_4; short count_8; };

// 0x537330 — vtable +0x260 (can unit type `type` of player p use this?):
// own or mutually allied players (a3 = 1) only; a kind-0x46 type at a class
// 0x14 building, or a kind-0x50 holder (or its +0x1C4 transport) that is
// healthy and has room and whose +0x200 class mask allows the type's class;
// then slot +0xDC must report 1.
// WIP: layout matches; registers only: the original loads +0x1C4 into eax
// then ebp (ours straight into ebp) and keeps the class mask in al with the
// switch value in ecx (ours cl/eax). An `int ok = mask & N` switch fixed both
// registers but not the per-case test/je; char/int mask, if/else u tried.
// W4-09: ralog shows the switch temp (prio 22) coloured before mask (21);
// `int mask` gets al but adds an xor; tried if(!u)/ternary/t-copy u forms, cls/
// types locals, um->f200 per case, permute 6x40: all 72 lines.
class VtDC627428 {
public:
    V16_531120(0) V16_531120(1) V16_531120(2)
    VS531120(30) VS531120(31) VS531120(32) VS531120(33) VS531120(34) VS531120(35) VS531120(36)
    virtual char V_DC();                                            // +0xDC
};

// 0x5362A0 — vtable +0x364: scan the objects on map tile (x, y) for a new
// class-0x22 object whose direction sector (table 0x655C70 by its +0x35
// byte) box overlaps (x0..y1); then count +1/-1 into *count depending on
// whether the angle to `from` lies in that sector's primary/secondary arc.
struct Dir655C70 { float a0, a1, b0, b1; float off[4]; };
extern Dir655C70 g_655c70[];
extern float g_62117c;  // 2*pi

// 0x536730 — splash damage around (x, y): walk the tiles within the master's
// +0x138 radius (plus a 6-tile margin), skip `skip`, this, units whose
// master +0x93 rank is below our +0x13C and (for a +0x134 of at most 1) our
// owner's allies; deal the +0x10C damage, scaled by distance falloff, through
// each victim's +0x78 slot and kill those left below 1 hp (+0x8C).
struct Master536730 {
    char pad_00[4];
    unsigned char kind_4;         // +0x04
    char pad_05[0x10 - 5];
    short f10;                    // +0x10
    char pad_12[0x34 - 0x12];
    float f34;                    // +0x34
    float f38;                    // +0x38
    char pad_3c[0x93 - 0x3c];
    unsigned char b93;            // +0x93
    char pad_94[0x128 - 0x94];
    short field_128;              // +0x128
    char pad_12a[0x12c - 0x12a];
    int field_12c;                // +0x12C
    char pad_130[0x134 - 0x130];
    float field_134;              // +0x134
    float field_138;              // +0x138 splash radius
    unsigned char b13c;           // +0x13C
    char pad_13d[0x144 - 0x13d];
    short f144;                   // +0x144
    short field_146;              // +0x146
};

// 0x5339E0 / 0x533A00 / 0x533A30 — slot +0x198 setters used by the +0x50
// dispatch: on id 0x66 replace / add / multiply the field by v, then forward
// (v, id) to 0x52A5A0 / 0x52A680 / 0x52A710.
class T5339Call {
public:
    void SetHp_52A5A0(int a1, char a2);
    void AddHp_52A680(float a1, char a2);
    void MulHp_52A710(float a1, char a2);
};

// ---- batch 17: further 0x627428 slots ----
extern unsigned char g_740960;
#include "ui/T49AD80List.hpp"   // folded: AttachList627428, GarList52E420, List537610, S52AE20A, S531B00Node, T53ECA0Group, T583930Units
struct AttachOwner627428 {
    char pad_00[0x9c];
    int id_9c;                    // +0x9C
};
#define V_AT(n) virtual void va_##n();
class AttachUnit627428 {
public:
    V_AT(00) V_AT(01) V_AT(02) V_AT(03) V_AT(04) V_AT(05) V_AT(06) V_AT(07)
    V_AT(08) V_AT(09) V_AT(0a) V_AT(0b) V_AT(0c) V_AT(0d) V_AT(0e) V_AT(0f)
    V_AT(10) V_AT(11) V_AT(12) V_AT(13) V_AT(14) V_AT(15) V_AT(16) V_AT(17)
    V_AT(18) V_AT(19) V_AT(1a) V_AT(1b)
    virtual void V70();                                        // +0x70
    V_AT(1d) V_AT(1e) V_AT(1f) V_AT(20) V_AT(21) V_AT(22) V_AT(23)
    V_AT(24) V_AT(25) V_AT(26) V_AT(27) V_AT(28) V_AT(29) V_AT(2a) V_AT(2b)
    V_AT(2c) V_AT(2d) V_AT(2e) V_AT(2f) V_AT(30) V_AT(31) V_AT(32) V_AT(33)
    V_AT(34) V_AT(35) V_AT(36) V_AT(37) V_AT(38)
    virtual void VE4();                                        // +0xE4
    char pad_04[0x0c - 4];
    AttachOwner627428* f0c;       // +0x0C
    char pad_10[0x20 - 0x10];
    int f20;                      // +0x20
};
class T530460Call { public: void M_530460(AttachUnit627428* p, float a, float b); };
class T41A3F0Call { public: void M_41A3F0(int a1, int a2, int a3); };
class T408200Call { public: void MoveTo_408200(int a1, int a2, int a3, int a4); };
class T48CE80Call { public: void Sync_48CE80(); };
class T52ExploreCall {
public:
    int Explore_52AFE0(void* p, char area, int r, int d);
    void Unexplore_52B110(void* p, char area, int r, int d);
};
#include "sim/C_cluster_525610.hpp"   // folded: E5DFAttr10, T48C330Gfx, T48CE80Gfx, T52F850Target, T53ECA0Task
class T52F850Sprite {
public:
    virtual void v00();
    virtual short GetNext(RGE_Sprite* t);                    // +0x04
    virtual void v08(); virtual void v0c(); virtual void v10();
    virtual void v14(); virtual void v18();
    virtual void Set(RGE_Sprite* t, short n);                // +0x1C
};
class T533A80Call { public: void SetType_533A80(void* src); };
#include "types/sim/C_cluster_52F030.h"
class T48E940Call { public: void M_48E940(int a1); };

struct Vt1cItem627428 {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06();
    virtual int Vt_1c(int a);                                  // +0x1C
};

// 0x52DD40 — vtable +0x64: set the build state st (also applied to the four
// annex units). Entering st >= 2 from 0 adds the type to the owner's count
// (0x4AEB80); leaving 0 un-founds (0x52F510); 0 -> 2 finishes construction:
// full progress, slot +0x380, first-time visibility switch, the +0x18 master
// graphic, the +0x1C2 icon, the +0x1C6 annex master (pathing block and map
// placement), the +0x1C8 terrain notice, the +0x1CC tech, the "building
// complete" sound / 0x69 notice, owner slot +0x164, the per-type attribute
// bumps (0x52 / 0x114 / 0x68) and the resource-cost totals; 2 -> 3 is the
// death path (slot +0x37C, map cell, attribute drops). Then the 0x533B00 base,
// the 0x49A920 count check on death, and slot +0x70 when a finished +0x1C4
// master is set. The pathing-block reads go through field_08 each time: a
// cached master local flips one x87 fadd operand order in the death block.
class Own52DD40 {
public:
    virtual void vo_00(); virtual void vo_01(); virtual void vo_02(); virtual void vo_03(); virtual void vo_04(); virtual void vo_05();
    virtual void vo_06(); virtual void vo_07(); virtual void vo_08(); virtual void vo_09(); virtual void vo_0a(); virtual void vo_0b();
    virtual void vo_0c(); virtual void vo_0d(); virtual void vo_0e(); virtual void vo_0f(); virtual void vo_10(); virtual void vo_11();
    virtual void vo_12(); virtual void vo_13(); virtual void vo_14(); virtual void vo_15(); virtual void vo_16(); virtual void vo_17();
    virtual void vo_18(); virtual void vo_19(); virtual void vo_1a(); virtual void vo_1b(); virtual void vo_1c();
    virtual void Vt_74(int id, int a2);  // +0x74
    virtual void Vt_78(short id, float v, int z);  // +0x78
    virtual void vo_1f(); virtual void vo_20(); virtual void vo_21(); virtual void vo_22(); virtual void vo_23(); virtual void vo_24();
    virtual void vo_25(); virtual void vo_26(); virtual void vo_27(); virtual void vo_28(); virtual void vo_29(); virtual void vo_2a();
    virtual void vo_2b(); virtual void vo_2c(); virtual void vo_2d(); virtual void vo_2e(); virtual void vo_2f(); virtual void vo_30();
    virtual void vo_31(); virtual void vo_32(); virtual void vo_33(); virtual void vo_34(); virtual void vo_35(); virtual void vo_36();
    virtual void vo_37(); virtual void vo_38(); virtual void vo_39(); virtual void vo_3a(); virtual void vo_3b(); virtual void vo_3c();
    virtual void vo_3d(); virtual void vo_3e(); virtual void vo_3f(); virtual void vo_40(); virtual void vo_41(); virtual void vo_42();
    virtual void vo_43(); virtual void vo_44(); virtual void vo_45(); virtual void vo_46(); virtual void vo_47(); virtual void vo_48();
    virtual void vo_49(); virtual void vo_4a(); virtual void vo_4b(); virtual void vo_4c(); virtual void vo_4d(); virtual void vo_4e();
    virtual void vo_4f(); virtual void vo_50(); virtual void vo_51(); virtual void vo_52(); virtual void vo_53(); virtual void vo_54();
    virtual void vo_55(); virtual void vo_56(); virtual void vo_57(); virtual void vo_58();
    virtual void Vt_164(void* u, int a2);  // +0x164
};
struct Cost52DD40 { short type; short amount; char flag; char pad; };
struct Master52DD40 {
    char pad_00[0x10];
    short f10;                  // +0x10 type id
    char pad_12[0x16 - 0x12];
    short class_16;             // +0x16
    int f18;                    // +0x18 graphic
    char pad_1c[0x34 - 0x1c];
    float f34;                  // +0x34 x radius
    float f38;                  // +0x38 y radius
    char pad_3c[0x16c - 0x3c];
    Cost52DD40 cost_16c[3];     // +0x16C
    short build_17e;            // +0x17E
    char pad_180[0x1b8 - 0x180];
    RGE_Sound* sound_1b8;    // +0x1B8 completion sound
    char pad_1bc[0x1c0 - 0x1bc];
    char b1c0;                  // +0x1C0
    char pad_1c1;
    char b1c2;                  // +0x1C2
    char pad_1c3;
    char b1c4;                  // +0x1C4
    char pad_1c5;
    short type_1c6;             // +0x1C6 annex master
    short f1c8;                 // +0x1C8 terrain notice
    char pad_1ca[2];
    short tech_1cc;             // +0x1CC
};
class Spr52DD40 {
public:
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3();
    virtual void s4(); virtual void s5(); virtual void s6();
    virtual void Vt_1C(void* a1, short a2);                         // +0x1C
};
class Type52DD40 {
public:
    virtual void t0(); virtual void t1(); virtual void t2(); virtual void t3();
    virtual void t4(); virtual void t5(); virtual void t6();
    virtual void* Make_1C(void* o, float x, float y, float z);       // +0x1C
};
struct Ext52DD40 {
    char pad_00[0x7c];
    char f7c;                   // +0x7C
    char pad_7d[0x21c - 0x7d];
    unsigned char f21c;         // +0x21C
};
struct Res52DD40 { char pad_00[0xa8]; float fa8; char pad_ac[0xd0 - 0xac]; float fd0; char pad_d4[0x218 - 0xd4]; float f218; };
struct Map52DD40 { void Place_47CB80(int x0, int y0, int x1, int y1); };
struct World52DD40 { char pad_00[0x34]; Map52DD40* map_34; char pad_38[0x94 - 0x38]; short f94; };
struct Count52DD40 { int M_49A920(int type, float x, float y, int a4, int a5, int a6); };
#include "types/sim/T59C600Tech.h"   // folded: EJ_List552, T449290Tree, T514980Tech, T514Tech, Tech52DD40
struct Site52DD40 { void AddSite_5397F0(int kind, float v, int a3, int a4); };
struct OwnF52DD40 {
    char pad_00[0x74];
    Type52DD40** types_74;      // +0x74
    Count52DD40* count_78;      // +0x78
    char pad_7c[0x8c - 0x7c];
    World52DD40* world_8c;      // +0x8C
    Cells52D2E0* cells_90;      // +0x90
    char pad_94[0x9c - 0x94];
    int id_9c;                  // +0x9C
    char pad_a0[0xa8 - 0xa0];
    Res52DD40* res_a8;          // +0xA8
    char pad_ac[0x102c - 0xac];
    T59C600Tech* tech_102c;      // +0x102C
    char pad_1030[0x1674 - 0x1030];
    Site52DD40* site_1674;      // +0x1674
};
#define M52DD40 ((Master52DD40*)master_08)
#define O52DD40 ((OwnF52DD40*)owner_0c)
#define VO52DD40 ((Own52DD40*)owner_0c)
#undef M52DD40
#undef O52DD40
#undef VO52DD40

// 0x52E380 — vtable +0x2C override: base 0x407FB0, then (game running) remap
// the +0x1C4/+0x1C8[4] table ids via 0x529B40 and re-register the map cell
// (non-class-0x27); finally clear the +0x1B8/+0x1BC/+0x1E8 action lists.
// 2026-12-17 MATCH: the named `id` (field_1c4 - 1) adds a live range to the
// first remap block, which raises this from 40 to 46 over the table pointer
// (44), so this takes esi as in the original (prio-hit study, usediff).
#include "sim/C_vt627094.hpp"

class Spr52E420 {
public:
    virtual void s0();
    virtual short Frame_04(void* t);                                // +0x04
    virtual void s2(); virtual void s3(); virtual void s4(); virtual void s5(); virtual void s6();
    virtual void SetFrame_1C(void* t, short f);                     // +0x1C
};
struct Tgt52E420 { char pad_00[0x5e]; short frames_5e; short icons_60; };
struct Master52E420 {
    char pad_00[0x10];
    short f10;                  // +0x10 type id
    char pad_12[0x16 - 0x12];
    short class_16;             // +0x16
    char pad_18[0x2a - 0x18];
    short hp_2a;                // +0x2A
    char pad_2c[0x34 - 0x2c];
    float f34;                  // +0x34 x radius
    float f38;                  // +0x38 y radius
    char pad_3c[0x17e - 0x3c];
    short build_17e;            // +0x17E
    char pad_180[0x204 - 0x180];
    float heal_204;             // +0x204
};
struct OwnA2_52E420 { char pad_00[0x8c]; RGE_Game_World* world_8c; char pad_90[0xa2 - 0x90]; char fA2; };
class List52E420 { public: char pad_00[8]; int f8; void Clear_4058C0(); char Purge_546180(); };
#define M52E420 ((Master52E420*)master_08)
#undef M52E420

// 0x52EAF0 — vtable +0x30: save. Base 0x533570, then the +0x1AC..+0x251
// state; the +0x1C4 and four +0x1C8 object links are written as their ids
// (+0x04, -1 when unset), the three action lists save themselves (0x405880),
// and the carried {type, amount} pairs follow their +0x1E0 count. The +0x224
// block is written twice (the original repeats the same address).
class List52EAF0 { public: void Save_405880(int fd); };
#include "sim/C_vt627428.hpp"
struct Save52EAF0 {
    char pad_00[0x1ac];
    char f1ac; char p1ad[3];
    int f1b0;                   // +0x1B0
    char p1b4;
    char f1b5; char p1b6[2];    // +0x1B5
    List52EAF0* list_1b8;       // +0x1B8
    List52EAF0* list_1bc;       // +0x1BC
    char p1c0[4];
    TRIBE_Building_Object* link_1c4;       // +0x1C4
    TRIBE_Building_Object* link_1c8[4];    // +0x1C8
    int f1d8;                   // +0x1D8
    char p1dc[4];               // +0x1DC pairs (this->id_1DC)
    short n_1e0;                // +0x1E0
    short f1e2;                 // +0x1E2
    short f1e4;                 // +0x1E4
    char f1e6; char p1e7;       // +0x1E6
    List52EAF0* list_1e8;       // +0x1E8
    char p1ec[4];
    int f1f0, f1f4;             // +0x1F0
    char p1f8[4];
    int f1fc, f200, f204, f208, f20c; // +0x1FC
    short f210; char p212[2];   // +0x210
    char p214[4];
    int f218;                   // +0x218
    char p21c;
    char f21d; char p21e[2];    // +0x21D
    int f220;                   // +0x220
    int f224[3];                // +0x224
    char p230[0x23c - 0x230];
    int f23c, f240, f244;       // +0x23C
    char f248;                  // +0x248
    char f249;                  // +0x249
    char p24a[2];
    int f24c;                   // +0x24C
    char f250;                  // +0x250
    char f251;                  // +0x251
};

// 0x52EDA0 — vtable +0x4C: change owner to p. A completed building (+0x48
// == 2) hands its master's stored resources (+0x72 ids, +0x78 amounts, +0x90
// modes >= 4) and its +0x44 pop slot back from the old owner; hidden units
// leave the old owner's view; the three action lists are cleared and the
// carried goods dropped (0x531050); then the 0x534580 base re-homes the unit,
// the new owner gains the storage, its +0x1C6 master type and +0x1CC tech,
// and every garrisoned unit is unloaded (0x530460) and redrawn.
struct Master52EDA0 {
    char pad_00[0x72];
    short res_72[3];           // +0x72 stored resource ids
    float amt_78[3];           // +0x78 stored amounts
    char pad_84[0x90 - 0x84];
    unsigned char mode_90[3];  // +0x90 storage modes
    char pad_93[0x1c6 - 0x93];
    short type_1c6;            // +0x1C6 owner master type to add
    char pad_1c8[0x1cc - 0x1c8];
    short tech_1cc;            // +0x1CC tech to grant
};
class Type52EDA0 {
public:
    VS627428(t0) VS627428(t1) VS627428(t2) VS627428(t3) VS627428(t4) VS627428(t5) VS627428(t6)
    virtual void Vt_1C(Owner531120* o, float x, float y, float z);   // +0x1C
};
#include "types/sim/T59C600Tech.h"
struct Own52EDA0 { char pad_00[0x102c]; T59C600Tech* tech_102c; };
class Clr52EDA0 { public: void Clear_4058C0(); };

// T532C10Proto — object type view: blocked test (slot +0x24), radii +0x34/+0x38.
class T532C10Proto {
public:
    VS627428(a0) VS627428(a1) VS627428(a2) VS627428(a3) VS627428(a4)
    VS627428(a5) VS627428(a6) VS627428(a7) VS627428(a8)
    virtual char Blocked_24(void* owner, float x, float y, int a4, int a5, int a6,
                            int a7, int a8, int a9, int a10, int a11, int a12);  // +0x24
    char pad_04[0x34 - 4];
    float f34;                    // +0x34 radius x (0x532030)
    float f38;                    // +0x38 radius y
};

// 0x532030 — find a free spot for type p next to this object: mark the four
// corners of the ring (this footprint grown by p's) that touch a wall (class
// 0x1B tile objects), then walk the free edges with 0x532B80 in steps of p's
// size, preferring the side facing *ox/*oy (or the +0x200 rally point) on
// the first pass; finally walk the tight ring (+0.5) tile by tile (0x532C10).
// WIP: structure complete, full size minus folds (2784 vs 2893 B). Left: (1) corner setup:
// the original keeps field_38, field_3c and (ry + py) on the x87 stack, (rx + px) in p's dead
// home, and computes y0 and y1 separately; ours CSEs y0 == y1 and uses memory operands
// (same in the +0.5 ring). (2) `rx * 0.25f + rx + x0` (orig fld rx; fmul .25; fadd rx;
// fadd x0): SP5 folds a*0.25+a to a*1.25 for every spelling tried (literal, / 4.0f,
// 0.25f * r, x0 + rx + rx*.25, an extern 0.25 global -> a*(g+1)); only the inline helper
// with a local keeps the three ops, but adds x0 before rx. (3) register roles: orig p=edi,
// ebx = 0 then ox, ebp = 1 then oy; ours p=ebp, edi = 0.
#include "engine-late/C_vt62D238.hpp"

// 0x533A60 — refresh the field_08 type pointer (0x537C90) then forward to the
// same object's 0x434BF0 with a1.
#include "game/C_vt61E328.hpp"

// 0x536B20 / 0x536BE0 — repair by amount (base 0x52B3A0) for building /
// ship classes only when the owner (0x536B20) or the payer (0x536BE0) can
// pay for the hit points actually restored (half the cost per full hp);
// 2 = cannot afford. 0x536B20 scales the amount by hp / build time.
struct M536B20 {
    char pad_00[0x10];
    short id_10;                  // +0x10
    char pad_12[0x16 - 0x12];
    short class_16;               // +0x16
    char pad_18[0x2a - 0x18];
    short hp_2a;                  // +0x2A
    char pad_2c[0x17e - 0x2c];
    short time_17e;               // +0x17E
};
class Own536B20 { public: char CanMake_59F980(short id, float n, int a3); };

// 0x536CA0 — can the owner afford repairing the missing hit points (half
// the type's cost scaled by the damaged fraction; owner 0x59F7F0)?
class Own536CA0 { public: char CanAfford_59F7F0(short id, int a2, float n, int a4, int a5, int a6); };

// 0x5371A0 — gather rate: the carried-resource amounts (kind 3; any kind for
// class 4) of the +0x1A8 master (own master for class 4 / no link: kinds 4
// and 3) divided by the +0x140 rate; class 4 without a link is 2.5.
extern float g_627c0c;  // 2.5f

// 0x537770 — ask the +0x130 action list for code 0x85.
class T537770Call { public: bool HasActionType_4060B0(int a); };

// 0x537880 — vtable +0x308 override: gate on master class/active action, then
// either publish a 0x48 0x548220 node (class 0x36) or a 0x4C 0x54C060 node
// (class 0x33) through slot +0x318, or raise the 0x1FE order; afterwards the
// stance/owner gates and the final six-argument relay to base 0x408370.
class T548220 {
public:
    T548220(TRIBE_Building_Object* owner, int a2);
    ~T548220();
    char pad_00[0x48];
};

// 0x537C90 — refresh field_08 from the owner's +0x74 type table indexed by the
// current type's +0x10 short, clear +0x195, and notify the old type vtable
// slot 0 with 1 when it was non-null.
class S537C90Vt {
public:
    virtual void Vt_00(int a);
};

// 0x5377F0 — kind-3 units guard a target: queue a 0x40 guard action (ctor
// 0x540790) as the only entry of the +0x130 list.
class T5377F0Act {
public:
    T5377F0Act(TRIBE_Building_Object* unit, void* target);
    char pad_00[0x40];
};
struct M5377F0 { char pad_00[0x1b0]; unsigned char kind_1b0; };

// 0x537CD0 — clear the acts list, allocate a 0x44 act (0x54C740) with
// (this, a1), and register it through the acts list's 0x405F00.
class T537CD0Acts {
public:
    void Clear_4058C0();
    void Prepend_405F00(int a1);
};
class T54C740 {
public:
    T54C740(TRIBE_Building_Object* unit, int a2);
    char pad_00[0x44];
};

// 0x538150 / 0x538200 — alert: remember the current target (slot +0xD8,
// else the AI's 0x419F60 object) or the unit's own position at +0x188..
// +0x190 under priority +0x184; resume: go back to it (slot +0x308).
class T538150Obj { public: char pad_00[4]; int id_04; char pad_08[0x38 - 8]; float field_38, field_3c; };
class T538150AI { public: int M_419F60(); };

// 0x537150 — class-0x28 stance: pick 2/1/0 from the +0x44 float vs the two
// 0x627C04/08 thresholds, then store at +0x35 when below the +0x10 target's
// +0x60 count and changed.
extern float g_627c08;
extern float g_627c04;
struct S537150Target {
    char pad_00[0x60];
    short count_60;               // +0x60
};

// 0x537710 — retarget the +0x10 target: when changed and +0x19D is set, pick
// the owner's +0x8C/+0x44 entry indexed by the master's +0x1AC, notify the
// +0x18 object (0x41A820), clear +0x19D, then refresh +0x35 around 0x48CAE0.
struct S537710Master {
    char pad_00[0x1ac];
    int f1ac;                     // +0x1AC
};
class T41A820Call { public: void Remove_41A820(void* p); };
class T48CAE0Call { public: void SetGraphic_48CAE0(int a1); };

// 0x52DBA0 — travel-time probe: convert master speed*amount/f17e into a
// distance, clamp around +0x30, ask the owner's 0x59F980 pick, then 0x536B20.
class T59F980Owner {
public:
    char M_59F980(short idx, float value, int zero);
};

// 0x52DA70 — withdraw the three attribute contributions (negated values)
// from the owner, plus attribute 4 (+0x44) when +0x4C is 4, then slot +0x88(-1, 0).
class Vt52DA70 {
public:
    VS10_627428(a) VS10_627428(b) VS10_627428(c) VS627428(d0) VS627428(d1)
    VS627428(d2) VS627428(d3)
    virtual void Set_88(int a, float b);                              // +0x88
};

// 0x532EB0 — 0x627844 destructor: vtable store, refresh type pointer
// (0x537C90), credit -1.0 (0x532F10), then base destructor 0x434860.
// Ownership fact: 0x532DC0 is the scalar deleting destructor that calls it.
#include "game/C_vt61E328.hpp"
#ifdef MATCHED_NATIVE
class U_532EB0 {
public:
    char pad_00[0x1AC];
    void M_537C90();
    ~U_532EB0();
};
#else
class B532EB0 {
public:
    virtual void v00();
    ~B532EB0();
};
extern void sub_ThrowDummy();
class U_532EB0 : public B532EB0 {
public:
    char pad_04[0x1AC - 4];
    void M_537C90();
    ~U_532EB0();
};
#endif

struct Pair627428 { short type; short amount; };
class Own530AD0 {
public:
    char M_59F980(short idx, float value, int one);
};

// 0x531380 — what the unit is carrying: a gather action's resource, else
// the first carried pair.
class Obj531380 {
public:
    char pad_00[4];
    short id_4;                // +4
    int Progress_547130(short* b, short* c, int d, int e);
};

// 0x531470 — change the terrain under the building now, or defer it to
// +0x248 while the tile is hidden from the viewing player.
// WIP: same size, only block order: the original places the shared
// M_531550 call (reached by the early tests) before the +0x248 store; VC6
// always emits the store first here. Tried: goto into the else-if block,
// goto defer/change labels, if/else chains, early returns, fused conditions.
// (w4_08) A plain if/else tree with three M_531550 calls and two stores gives
// the right [call1][call2][store] order, but the first-test call stays a third
// copy at the end: jumps.sh shows it never cross-jumps with call2 (their IL
// tails differ in push/mov-ecx order), and the two stores do merge.
#include "engine-late/C_visgrid.hpp"
#include "ui/C_vt622368.hpp"   // folded: T530770Player, Player531470

// 0x531960 — call 0x52F320 on every kind-0x50 object with +0x21D set whose
// footprint overlaps ours (tiles scanned with a 5-tile margin).
struct Tile531960 {
    char pad_00[0xd];
    unsigned char count_d;     // +0x0D
    char pad_0e[0x14 - 0xe];
    TRIBE_Building_Object** objs_14;      // +0x14
    char pad_18[0x1c - 0x18];
};

// 0x532CD0 — 0x627844 constructor: base 0x434740(a1..a5, 0), defaults for
// +0x17C..+0x1A0 (mem-init list: stored before the vptr), the +0x170 triple
// cleared in the body (intrinsic memset: `lea ecx` + fresh `xor eax,eax`
// after the vptr store), then Init 0x532FB0(a1..a5) when a6.
#ifndef MATCHED_NATIVE
class B532CD0 {
public:
    B532CD0(int a1, int a2, int a3, int a4, int a5, int a6);
    ~B532CD0();
    virtual void V00();
    char pad_04[0x170 - 4];
};
class U_532CD0 : public B532CD0 {
public:
    Vector3 f170;            // +0x170
    short f17c; char p17e[2];  // +0x17C
    int f180;                  // +0x180
    unsigned char f184; char p185[3];
    int f188;                  // +0x188
    float f18c, f190;          // +0x18C
    unsigned char f194, f195; char p196[2];
    int f198;                  // +0x198
    unsigned char f19c, f19d; char p19e[2];
    int f1a0;                  // +0x1A0
    U_532CD0(int a1, int a2, int a3, int a4, int a5, int a6);
    int Init_532FB0(int a1, int a2, int a3, int a4, int a5);
};
#endif

// 0x532DE0 — 0x627844 stream constructor (fd, a2, load): base 0x4347F0(fd,
// a2, 0), the 0x532CD0 defaults, then Load_533170(fd, a2) when load.
#ifndef MATCHED_NATIVE
class B532DE0 {
public:
    B532DE0(int a1, int a2, int a3);   // 0x4347F0
    ~B532DE0();                        // 0x434860
    virtual void V00();
    char pad_04[0x170 - 4];
};
class U_532DE0 : public B532DE0 {
public:
    Vector3 f170;            // +0x170
    short f17c; char p17e[2];  // +0x17C
    int f180;                  // +0x180
    unsigned char f184; char p185[3];
    int f188;                  // +0x188
    float f18c, f190;          // +0x18C
    unsigned char f194, f195; char p196[2];
    int f198;                  // +0x198
    unsigned char f19c, f19d; char p19e[2];
    int f1a0;                  // +0x1A0
    U_532DE0(int a1, int a2, int a3);
    int Load_533170(int fd, int a2);
};
#endif

// 0x532F10 — credit `f` to the owner's resource +0x94 or +0xA0 by the
// object's class (+0x16 of its master).
struct Res532F10 { char pad_00[0x94]; float f94; char pad_98[0xa0 - 0x98]; float fa0; };

// 0x533A80 / 0x537510 / 0x537590 — buildings with a looping work sound
// (type +0x1B4) and attached workers (+0x24 list): a type change swaps the
// running sound and drops the class-0x2F AI hook (then base 0x435DF0);
// attaching / detaching a kind-0x46 worker adds / removes its share of the
// work rate (+0x198) and starts / stops the sound with the first / last one.
class M533A80 {
public:
    char pad_00[0x16];
    short class_16;               // +0x16
    char pad_18[0x194 - 0x18];
    int rate_194;                 // +0x194
    char pad_198[0x1b4 - 0x198];
    int sound_1b4;                // +0x1B4
};
#include "app/C_vt61DDB0.hpp"   // folded: E5DFAttr18, Spr533A80, T5336C0Sprites
#include "ui/T49AD80List.hpp"   // folded: List533A80
#include "app/C_vt61D890.hpp"   // unit AI (stance 0x4174A0)
class B435DF0 { public: void SetType_435DF0(M533A80* t); };

// 0x533B00 — state change (TRIBE_Combat_Object slot +0x64): a dying unit of id 0x80
// with a positive +0x44 morphs into type 0xCC; in game types without +0x29 a
// class-1 unit is relocated (0x5350A0) instead; on death stop the +0x1B4 and
// +0x9C sounds, zero hp, spawn the class-0x2B wonder-like death effect on
// player 0, and on state 3 refund the +0x16C costs into resources 0x62 and
// 0xA4/0xA5; then the base 0x52AC50.
struct Cost533B00 { short type; short amount; unsigned char flag; char pad; };
#include "ui/S4781E0Entry.hpp"   // folded: Snd533B00
struct M533B00 {
    char pad_00[4];
    unsigned char kind_4;         // +0x04
    char pad_05[0x10 - 5];
    short f10;                    // +0x10
    char pad_12[0x16 - 0x12];
    short class_16;               // +0x16
    char pad_18[0x9b - 0x18];
    unsigned char nsnd_9b;        // +0x9B
    S4781E0Entry* snd_9c;            // +0x9C
    char pad_a0[0x16c - 0xa0];
    Cost533B00 cost[3];           // +0x16C
    char pad_17e[0x1b4 - 0x17e];
    int sound_1b4;                // +0x1B4
};

// 0x533FF0 — take damage (TRIBE_Combat_Object slot +0x78): a facing (0x48CBC0
// within +-1.2) defender of stance 1 takes a third less and plays its +0x1AC
// block sound; stance 2 units with a ready AI hit a weak attacker back
// first; then the base 0x4355E0. A kill credits the attacker a4 and this
// owner: kill/loss counters per civ slot and the resource value.
#ifndef MATCHED_NATIVE
struct M533FF0 {
    char pad_00[4];
    unsigned char kind_4;         // +0x04
    char pad_05[0x10 - 5];
    short f10;                    // +0x10
    char pad_12[0x16 - 0x12];
    short class_16;               // +0x16
    char pad_18[0x128 - 0x18];
    short field_128;              // +0x128
    char pad_12a[0x12c - 0x12a];
    int field_12c;                // +0x12C
    char pad_130[0x134 - 0x130];
    float field_134;              // +0x134
    char pad_138[0x16c - 0x138];
    Cost533B00 cost[3];           // +0x16C
    char pad_17e[0x1ac - 0x17e];
    int snd_1ac;                  // +0x1AC block sound
    unsigned char f1b0;           // +0x1B0 stance
};
class Spr533FF0 {
public:
    char Has_41AC30(void* snd);
    void Play_41A760(void* snd, int a2, int a3, int a4, short a5);
    void M_41AC00(void* snd, int a2);
};
class AI533FF0 { public: int M_4175B0(); };
#endif

// 0x5370E0 — vtable +0x9C (0x627844): base 0x408050, then leave the
// building we are garrisoned in when its owner is a1.
#include "ui/C_pnl_inp.hpp"

// 0x537C50 — swap in a private copy of the master (+0x195; 0x537C90 undoes it).
class MasterCopy537C50 {
public:
    virtual void Delete(int flags);
    virtual void v04(); virtual void v08(); virtual void v0c(); virtual void v10();
    virtual void v14(); virtual void v18(); virtual void v1c();
    virtual MasterCopy537C50* Copy();                          // +0x20
    char pad_04[0x10 - 4];
    short f10;                 // +0x10
};

// 0x530770 — leave the master's corpse object (+0x20C type of the gaia
// player, created at the unit's position into g_object_74098c) holding 30% (+0.5)
// of each cost resource; with nothing to hold it is removed again (slot
// +0x70). Then the 0x538140 base step.
// WIP: the original keeps the world in eax and reloads world->list[0] for the
// Make_1c owner argument (ours caches the gaia player), and its cost loop
// uses a 0-based i*6 induction with +0x16C/+0x16E displacements and r in bx
// (ours CSEs field_08 + i). Tried: Master cost[i], short[9] view, inline getter;
// (w4_08) *(int*)/`*list` arg, direct types_74 lookup, re-reading g_game_6645c4,
// (i + 0x16C) grouping, Cost627428 cast. Fixed: Done_360 was declared at +0x364.
class T530770Type {
public:
    VS627428(a0) VS627428(a1) VS627428(a2) VS627428(a3) VS627428(a4) VS627428(a5) VS627428(a6)
    virtual RGE_Action_Object* Make_1c(void* owner, float x, float y, float z);  // +0x1C
};
struct T530770Game { char pad_00[0x41c]; RGE_Game_World* world_41c; };
extern RGE_Action_Object* g_object_74098c;
class T538140Call { public: void M_538140(); };

// 0x5308A0 — vtable +0x38: when footprint-active (+0x1C) and not cleared
// (+0x1C4), clear the map cells in the master's radius footprint; run the
// three-argument 0x436D50 move and, when the footprint guard still holds,
// stamp and intern the same footprint around the unit tile, store the extent
// and the 0x160/0x161 nearest-tile bytes, then return the move result.
// Master and map are re-read inside each guard (no hoist). The radius byte is
// `* 0.5f + g_61c588`: the same constant twice lets VC6 fold x*c + c into
// (x + 1)*c (fadd before fmul), the literal/global pair keeps fmul, fadd.
class T436D50Call { public: float M_436D50(float a1, float a2, float a3); };

// 0x5382B0 — vtable +0x180 (use unit `id`): for kinds 0x36/0x33 with no
// active 0x7C/0x7D action, kind 0x36 moves to the unit through slot +0x308;
// otherwise (owner flag 0x48F970 set) slot +0x350 picks a 0x548220 node
// (kind 0x36) or a 0x54C060 node (kind 0x33) for slot +0x318. Else base 0x435EB0.
#include "game/C_vt61E328.hpp"

// 0x538470 — vtable +0x184: same kind 0x36/0x33 gate as 0x538560, then relays
// (a1, a2) to base 0x436220.
class T436220Call { public: int M_436220(int a1, int a2); };

// 0x538560 — vtable +0x17C: for unit kinds 0x36/0x33 an active action whose
// object kind is 0x7C/0x7D cancels; kind 0x36 creates the 0x48-byte 0x628E24
// node (ctor 0x548220(this,-1)) through operator new and hands it to slot
// +0x318; other kinds relay the six move args to 0x436370.
#include "game/C_vt61E328.hpp"

#undef VO531120
#undef VS531120
#undef V16_531120
#undef VS627428
#undef VS10_627428
#undef VF52F
#undef VF52F16
#undef IS_SET_52F8A0
#undef VP5350A0
#undef AI535EE0
#undef V_AT
#undef M52DD40
#undef O52DD40
#undef VO52DD40
#undef M52E420

// ---- from Source/ui/C_TRIBE_Screen_Options.cpp
#include "globals.hpp"   // structure pass 2: named guest data
#include "gfx/C_vt6203EC.hpp"
#include "gfx/C_vt61FB64.hpp"
#include "gfx/C_vt61F900.hpp"
#include "gfx/C_vt61F5B8.hpp"
#include "gfx/C_vt61EEA0.hpp"
#include "gfx/C_vt61EAD8.hpp"
#include "gfx/C_TribeTechHelpScreen.hpp"
#include "gfx/C_vt61FEAC.hpp"
#include "gfx/C_vt61FD48.hpp"
#include "gfx/C_vt61F71C.hpp"
#include "gfx/C_vt61F268.hpp"
#include "gfx/C_vt61F084.hpp"
#include "ui/C_TRIBE_Screen_Options.hpp"
#include "matched_mem.h"
#include "ui/C_pnl_lst.hpp"
#include "game/C_global_6645C4.hpp"
#pragma intrinsic(strcpy)
#pragma intrinsic(strlen)

extern void __cdecl Free_5F90B0(void* p);
extern void* __cdecl sub_5F8F80(int size);

extern void (__stdcall *g_61C06C)(void* a1, int a2);
extern int (__stdcall *g_61C098)(void* a1);
extern int (__stdcall *g_61C088)(int a1, int a2, int a3, int a4);

extern void __cdecl sub_5F90B0(void* p);

#ifndef MATCHED_NATIVE
#include "sim/C_vt62C1E0.hpp"   // game object g_game_6645c4
extern char g_662be0[];
// 0x503350 — options screen default constructor ("Options", "scr6"): the
// title, the 0x3EA back button, four numbered tab buttons (+0x800..+0x80C)
// and the hotkey info text (+0x7F0), the hotkey group list (+0x81C, with
// scroll bar) and key list (+0x828, with scroll bar) with their labels, the
// "waiting for key" note (+0x830, hidden); help ids, hotkeys loaded
// (0x5047A0), tab ring. Address-suffixed EH ctor view over the screen base
// (0x4B9B30 / 0x4B9B50), like 0x500940.
class T503350Ctl {
public:
    int SetTextId_4AF720(short state, int stringId);
    void SetTextColors_4BBA80(int color, int shadow);
    void M_4BBA40(int v);
    void M_4BBA00(int v);
    void M_4BD680(int v);
};
extern "C" __declspec(dllimport) unsigned int __stdcall GetCaretBlinkTime();
#define CTL503350(p) ((T503350Ctl*)(p))

// 0x446EA0 — TRIBE_Dialog_About constructor ("About Dialog"): a 580x502 frame with
// the parent's picture, two background text panels (+0x824/+0x828), the title,
// the version line, the product-id block (registry "PID", circle picture
// +0x834 when the 0x2424 string is empty), the copyright text, the logos
// picture (+0x838) and the Credits / OK buttons (Esc on OK) in a tab ring.
// local view kept: an EH ctor needs a real base class with the 0x4B0F30 ctor.
#include <stdio.h>
#include <string.h>
#include "ui/S4AGetBulk.hpp"
#include "ui/T4A5920Ctl.hpp"
#include "sim/C_vt62C1E0.hpp"   // game object g_game_6645c4
extern int g_64d4b0;
extern int g_64d4b4;
extern unsigned char g_64d4ac;
extern void* g_66451c;
#include "gfx/TRect.hpp"   // folded: DARect460180, DARect460880, E5E0_Rect, R446EA0Rect, R6251Rect, Rect445E70, S4B6AARect, S4B75E0Rect, S59A0Rect, S5AC4Rect, SGOvRect_4DA4B0, T45DFRect, T4B3950Rect, T4B4030Rect, T5AC2E0Rect, T5B4590Rect, TMousePtrRect, TObRect, TPanelRect, TRect41D6A0, V5D_Rect, ViewRect, tagRECT_
#include "types/game/C_cluster_421880.h"
#endif

#ifndef MATCHED_NATIVE
#include "ui/C_cluster_49F630.hpp"
#include "ui/C_cluster_498F00.hpp"
#include "sim/C_vt62C1E0.hpp"   // game object g_game_6645c4
#endif
#ifndef MATCHED_NATIVE
#include "sim/C_vt62C1E0.hpp"
#include "engine-late/C_vt62D238.hpp"
#include "ui/C_pnl_scbr.hpp"
#include "ui/C_vt621F6C_views.hpp"
#include "gfx/C_cluster_45DF20.hpp"
#include "app/ProgInfo.hpp"   // folded: S447E00Cfg, E5DF_Cfg, E5DF_KCfg, T459400Cfg, T451A60Cfg, V62CEE8_Cfg, S421FSub, SGOpts, T4ECF80Deep, T4EE340Cfg, T4EF220Cfg, T41C330Cfg, CfgE2D0
#endif
#ifndef MATCHED_NATIVE
// 0x448960 — TRIBE_Dialog_Config destructor body: drop every child panel group
// (0x4A2120), then the screen base dtor 0x4B11A0.
// local view kept: an EH dtor needs a real base class with the 0x4B11A0 dtor.
class B448960_4B11A0 {
public:
    virtual void vslot_00();
    ~B448960_4B11A0();            // 0x4B11A0
    void Destroy_4A2120(void* slot);
    char pad_04[0x804 - 4];
};
class C_vt61EEA0_448960 : public B448960_4B11A0 {
public:
    void* f_804;
    void* a_808[4];
    void* a_818[3];
    void* a_824[4];
    void* a_834[3];
    void* a_840[3];
    void* f_84c;
    void* a_850[3];
    void* f_85c;
    void* a_860[3];
    void* f_86c;
    void* a_870[5];
    void* a_884[4];
    void* a_894[3];
    void* a_8a0[2];
    void* f_8a8;
    void* f_8ac;
    void* a_8b0[4];
    void* a_8c0[3];
    void* f_8cc;
    void* f_8d0;
    void* f_8d4;
    virtual void vslot_00();
    ~C_vt61EEA0_448960();
};
#ifndef MATCHED_NATIVE
C_vt61EEA0_448960::~C_vt61EEA0_448960();   // moved to Source/ui/tribe_dialog_config.cpp
#endif
#endif
#ifndef MATCHED_NATIVE
// 0x448B70 — Config Dialog notify (slot +0xC4): OK applies hotkeys, the
// check box, game speed, mouse buttons, volumes and the screen size, then
// returns to the game screen (or the main menu); the sliders apply volume
// and scroll speed live; Cancel restores the values saved on open; Help
// opens the options (hotkey) screen. The radio-button checks are six
// separate `return 1` ifs: one || condition makes a single return block
// with six jumps, which cross-jumping merges into Help's return instead of
// the music slider's.
#include "ui/S498DC0.hpp"
#include "game/C_global_66451C.hpp"
#include "ui/C_cluster_4BDE90.hpp"
#include "sim/C_cluster_5200F0.hpp"
#include "sim/C_vt62AAE0.hpp"
#include "ui/C_vt6213C0.hpp"
#include <stdio.h>
extern int g_6542c0;
extern unsigned char g_6645d8;
#endif
#ifndef MATCHED_NATIVE
// 0x44BD30 — TRIBE_Dialog_Menu constructor ("Menu Dialog", dlg_men.sin): pick the
// optional rows from the game state (multiplayer / scenario / host flags),
// centre the 316x326 frame, then one 220x30 button per row from y (0x18,
// shrunk per hidden row), Esc on the last one, focus the first, tab ring,
// 0x4A38F0(0).
// WIP: register choice only: the original keeps all four flags on the stack and 0 in
// ebx (cmp byte [..], bl; push ebx); ours puts the mp flag in ebx and pushes immediate 0.
// Tried struct/array flags, init orders, if/else for the ternary, short n.
// local view kept: an EH ctor needs a real base class with the 0x4B0F30 ctor.
#include "sim/C_vt62C1E0.hpp"
#include "game/C_global_66451C.hpp"
#include "game/C_cluster_423AC0.hpp"
#include "engine-late/C_vt62D238.hpp"
#endif
#ifndef MATCHED_NATIVE
// 0x44C170 — TRIBE_Dialog_Menu destructor body: drop the eleven child panels at
// +0x800 (0x4A2120), then the screen base dtor 0x4B11A0.
// local view kept: an EH dtor needs a real base class with the 0x4B11A0 dtor.
class B44C170_4B11A0 {
public:
    virtual void vslot_00();
    ~B44C170_4B11A0();            // 0x4B11A0
    void Destroy_4A2120(void* slot);
    char pad_04[0x800 - 4];
};
class C_vt61F5B8_44C170 : public B44C170_4B11A0 {
public:
    void* f_800[11];
    virtual void vslot_00();
    ~C_vt61F5B8_44C170();
};
#ifndef MATCHED_NATIVE
C_vt61F5B8_44C170::~C_vt61F5B8_44C170();   // moved to Source/ui/tribe_dialog_menu.cpp
#endif
#endif

#ifndef MATCHED_NATIVE
// 0x44C1E0 — menu button handler: save (1, 13 = save and quit; the
// multiplayer save screen outside 0x4217B0 mode), load (2), quit-and-load
// (3), back to the game (8), quit (4), options (5, 0x447E00), achievements
// (7), help (10, 0x446EA0), restart (11), resume (6), resign (12); every
// screen built with new (EH states 0..7).
#include "ui/C_cluster_49F630.hpp"
#include "ui/C_scr_game.hpp"
extern int g_74067C;
#endif

extern "C" __declspec(dllimport) int __stdcall ValidateRect(void* hwnd, int* rect);

#include "sim/C_vt62C1E0.hpp"   // game object g_game_6645c4

// 0x4A0460 — seven-argument init: store the +0x40 subobject pointer, conditionally
// seed the +0xA0..+0xBC block only when +0x34 is clear, set +0x20 and dispatch
// slot +0x50 with the +0x20 subobject's (field_18, field_1C) pair (or zeros),
// notify slot +0x04 with a7, clear +0x68, and lazily allocate the +0x54
// 0xC-byte node through 0x5F8FF0(1,0xC); on success set node->this/0/0 and run
// the +0x40 object's 0x4A0530(node,0,0) when +0x40 is set. Returns 1, or 0 when
// the node allocation fails.
extern void* __cdecl sub_5F8FF0(unsigned int a1, int a2);
#include "ui/C_cluster_49F630.hpp"
// 0x48F970 (return +0x04) is COMDAT-folded; not a RGE_Action_Object view here.
extern "C" __declspec(dllimport) short __stdcall GetKeyState(int vk);

// ---- 0x4A4010 / 0x4A4270 / 0x4A4600 / 0x4A5230: scaled child-panel creators.
// Each scales the (x, y, w, h) design rectangle by +0x14/+0xF8 and
// +0x18/+0xFC, news the child panel into *out and configures it from the
// screen's colour/font fields (+0x320..+0x350, +0x45C). Any failure sets the
// +0xDC error flag and returns 0.
extern char g_653680[];           // 0x653680

extern int __cdecl sub_5FF460(char* a1, char* a2);
extern char* __cdecl sub_5FEE50(char* a1, int a2);
extern int __cdecl sub_5FCE14(char* dst, char* fmt, ...);

// 0x1C8-byte scrollbar panel (ctor 0x4B8730) and its 0x1D0-byte siblings
// (ctors 0x4B9D20 / 0x4B9E20) sharing the 0x4B8C30 shape / 0x4B8C70 bevel setters.
#include "ui/T4A57B0Scroll.hpp"   // T4A5480Scroll, T4A57B0Scroll

// 0x1D0-byte scroll panel created by 0x4A57B0 (ctor 0x4B9E20, setup 0x4B9E70):
// T4A57B0Scroll, ui/T4A57B0Scroll.hpp.

// 0x244-byte value control created by 0x4A5920/0x4A5A60 (ctor 0x4B7F20).
#include "ui/T4A5920Ctl.hpp"

#ifndef MATCHED_NATIVE

extern "C" __declspec(dllimport) void* __stdcall LoadCursorA(void* inst, const char* name);

#endif  // MATCHED_NATIVE

extern "C" __declspec(dllimport) unsigned long __stdcall timeGetTime();
extern "C" __declspec(dllimport) void* __stdcall SetCapture(void* hwnd);
extern "C" int __cdecl abs(int v);
#pragma intrinsic(abs)

extern "C" __declspec(dllimport) int __stdcall SelectObject(int dc, int obj);

#include "gfx/TDrawArea.hpp"   // folded: T503FE0Area, S5AC4Effect, S4B6AAEffect, S461CA0, T45EDE0Sub, S5AC4Draw, S4B69C0Draw, S4B6AADraw

#ifndef MATCHED_NATIVE
#include "globals.hpp"
#include "ui/C_pnl_btn.hpp"

#endif

#ifndef MATCHED_NATIVE
#include "ui/C_cluster_472E50.hpp"
#include "ui/C_vt621F6C_views.hpp"
// 0x504110 — slot +0xC4 (child notify): a click on the key list starts
// waiting for a key, a group-list pick refills the key list, "YesNoDialog"
// yes (0) restores all default hotkeys; the screen's buttons (type 3, code 1)
// by id: 0 quit (0x41F5F0), 1 reset the selected key to its default (clearing
// the line that already uses it), 2 back to the Game Screen (re-opening the
// Config Dialog) or the Main Menu, 3 wait for a key, 4 ask to reset all.
// Id 1 writes the default key back with the OLD ctrl/alt/shift flags (as
// the original does). Case bodies are in original body-address order.
class T504110Hk {                 // 0x472EF0 with byte flags (pushed as dwords)
public:
    void SetHotkey_472EF0(int row, int col, int key, unsigned char ctrl,
                          unsigned char alt, unsigned char shift, int id);
};
#define Hk504110(p) ((T504110Hk*)(p))
#endif

// 0x504560 — fill the selected-line list (+0x828) with the hotkeys of a
// group: one line per named entry, value (group << 16) + index, text the key
// name (with the ctrl/alt/shift bits cleared) or "???" when unbound; keep the
// selection.
class T504560Hk {
public:
    int Count_4731E0(int group);
    int Key_472E50(int row, int col, unsigned char* a, unsigned char* b,
                   unsigned char* c);
};
#define Lst504560(p) ((TListPanel*)(p))
#define Hk504560(p) ((T504560Hk*)(p))

#ifdef MATCHED_NATIVE
#define TRACE_NOP_504970
#else
#define TRACE_NOP_504970 __asm nop
#endif

// 0x5049E0 — bind the key to the selected hotkey line: clear the hotkey
// that already uses it (and blank its line), store it, rewrite the selected
// line with the key name, stop waiting and redraw.
// WIP: 45 diff lines. Original keeps `col` (sel & 0xFF) memory-only (computed
// in eax) with spill slots line=+4, col=+8; ours computes col via edi and
// swaps the two slots. Tried hit[3]/hit[2] arrays, sel reuse as line,
// in-place row/col, declaration order, permute.py; w6: separate v/row/col
// locals (45 lines). w6 also fixed `#ifndef MATCHED_NATIVE#pragma intrinsic`
// on one line (the strcpy pragma was swallowed; strcpy is now inline).
#ifndef MATCHED_NATIVE
#pragma intrinsic(strcpy)
#define Lst5049E0(p) ((TListPanel*)(p))
#endif

// 0x504BB0 — slot +0x58 (key): Enter starts waiting for a key; while
// waiting, Esc, an unnamed key, F10 and 0..9 cancel, Ctrl/Alt/Shift pass to
// the base handler, any other key is bound to the selected hotkey line (as
// 0x5049E0 does) and returns -1.

// 0x505380 — "commandlog - <day>.<month>.<year> - <hour>.<min>" for now.
struct T505380Tm {
    int sec, min, hour, mday, mon, year;
};
extern int __cdecl sub_5FD3A5(int* t);                    // time
extern T505380Tm* __cdecl sub_5FD245(int* t);             // localtime
extern int __cdecl sub_5FCE14_5d(char* dst, char* fmt, int a, int b, int c, int d, int e);

#undef CTL503350
#undef Hk504110
#undef Lst504560
#undef Hk504560
#undef TRACE_NOP_504970
#undef Lst5049E0
#pragma intrinsic(abs)
#pragma intrinsic(strcpy)
#pragma intrinsic(strlen)

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x434740)
C_vt61E328_434740::C_vt61E328_434740(int a1, int a2, int a3, int a4, int a5, int a6)
    : T434740Base(a1, a2, a3, a4, a5, 0)
{
    if (a6)
        Init_434970(a1, a2, a3, a4, a5);
}
#endif

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x4347D0)
RGE_Combat_Object* RGE_Combat_Object::D_4347D0(int flags)
{
    ((Td434860*)this)->Other_434860();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}
#endif

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x4347F0)
C_vt61E328_4347F0::C_vt61E328_4347F0(int a1, int a2, int a3)
    : T4347F0Base(a1, a2, 0)
{
    if (a3)
        Load_4349F0(a1, a2);
}
#endif

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x434860)
C_vt61E328_434860::~C_vt61E328_434860()
{
    if (field_04 >= 0)
        g_occ_grid_772278->Update_5DCEF0(field_04, owner_0c->player_id, (int)x_38, (int)y_3c, field_161,
                           field_08->w_16, vis_15c, 0, (OccEntry**)field_138);
}
#endif

// 0x434900 — init variant (base 0x407E50): clear the sprite slots and the
// visibility state.
MATCH_FUNC(0x434900)
void RGE_Combat_Object::Init_434900(int a1, int a2, int a3, int a4, int a5)
{
#ifndef MATCHED_NATIVE
    for (int i = 0; i < 9; i++)
        field_138[i] = 0;
    radius_160 = 0;
    vis_15c = 0;
    field_161 = 0;
    field_16d = 0;
    field_16e = 0;
    field_16f = 0;
    Init_407E50(a1, a2, a3, a4, a5);
    field_168 = 0;
#endif
}

MATCH_FUNC(0x434970)
int RGE_Combat_Object::Init_434970(int a1, int a2, int a3, int a4, int a5)
{
#ifndef MATCHED_NATIVE
    for (int i = 0; i < 9; i++)
        field_138[i] = 0;
    radius_160 = 0;
    vis_15c = 0;
    field_161 = 0;
    field_16d = 0;
    field_16e = 0;
    field_16f = 0;
    field_164 = 0;
    Init_407E80(a1, a2, a3, a4, a5);
    field_4e = 0x32;
    field_168 = 0;
    field_16c = 0;
#endif
    return 1;
}

MATCH_FUNC(0x4349F0)
int RGE_Combat_Object::Load_4349F0(int fd, int a2)
{
#ifndef MATCHED_NATIVE
    for (int i = 0; i < 9; i++)
        field_138[i] = 0;
    radius_160 = 0;
    vis_15c = 0;
    field_161 = 0;
    Load_407ED0(fd, a2);
    field_4e = 0x32;
    if (g_6611fc >= 9.05f) {
        sub_4BE980(fd, &field_16d, 1);
        sub_4BE980(fd, &field_16e, 1);
        sub_4BE980(fd, &field_16f, 1);
    } else {
        field_16d = 0;
        field_16e = 0;
        field_16f = 0;
    }
    sub_4BE980(fd, &field_168, 4);
    if (g_6611fc >= 2.01f)
        sub_4BE980(fd, &field_16c, 1);
    if (g_6611fc >= 9.09f) {
        sub_4BE980(fd, &radius_160, 1);
        sub_4BE980(fd, &field_161, 1);
    }
    if (g_6611fc >= 10.02f)
        sub_4BE980(fd, &field_164, 4);
#endif
    return 1;
}

MATCH_FUNC(0x434B20)
void RGE_Combat_Object::Save_434B20(int fd)
{
#ifndef MATCHED_NATIVE
    Save_407FD0(fd);
    sub_4BEBD0(fd, &field_16d, 1);
    sub_4BEBD0(fd, &field_16e, 1);
    sub_4BEBD0(fd, &field_16f, 1);
    sub_4BEBD0(fd, &field_168, 4);
    sub_4BEBD0(fd, &field_16c, 1);
    sub_4BEBD0(fd, &radius_160, 1);
    sub_4BEBD0(fd, &field_161, 1);
    sub_4BEBD0(fd, &field_164, 4);
#endif
}

MATCH_FUNC(0x434BC0)
void RGE_Combat_Object::M_434BC0()
{
#ifndef MATCHED_NATIVE
    StopActions_4088A0();
    if (field_6c) {
        field_6c->V_54(0);
        field_6c->F_416D20();
    }
#endif
}

MATCH_FUNC(0x434BE0)
float RGE_Combat_Object::Get_434BE0(int unused)
{
    (void)unused;
    return g_61c598;
}

MATCH_FUNC(0x434BF0)
void RGE_Combat_Object::M_434BF0(int a)
{
#ifndef MATCHED_NATIVE
    if (id_04 >= 0)
        g_occ_grid_772278->Update_5DCEF0(id_04, owner_0c->player_id, (int)x_38, (int)y_3c, field_161,
                           master_08->w_16, vis_15c, 0, (OccEntry**)field_138);
    SetType_408010(a);
    if (id_04 >= 0)
        g_occ_grid_772278->Update_5DCEF0(id_04, owner_0c->player_id, (int)x_38, (int)y_3c, field_161,
                           master_08->w_16, 0, vis_15c, (OccEntry**)field_138);
#endif
}

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x434CB0)
bool RGE_Combat_Object::Area_434CB0(float x, float y, float z, int a4, RGE_Combat_Object* skip, RGE_Combat_Object* a6)
{
    T434CB0Map* map = (T434CB0Map*)owner_0c->world_8c->map_34;
    float r = master_08->f138;
    float half = r * 0.5f;
    short wm = map->w_08 - 1;
    short hm = map->h_0c - 1;
    float r2 = r * r;
    if (r <= 0.0)
        return false;
    short x0 = (short)((int)(x - r) - 2);
    short x1 = (short)((int)(r + x) + 2);
    short y0 = (short)((int)(y - r) - 2);
    short y1 = (short)((int)(r + y) + 2);
    if (x0 < 0)
        x0 = 0;
    if (x1 > wm + 1)
        x1 = wm + 1;
    if (y0 < 0)
        y0 = 0;
    if (y1 > hm + 1)
        y1 = hm + 1;
    for (short j = y0; j < y1; j++) {
        for (short i = x0; i < x1; i++) {
            T434CB0Tile* tile = &map->rows_8e8c[j][i];
            if (tile->n_0d == 0)
                continue;
            for (int k = 0; k < tile->n_0d; k++) {
                RGE_Combat_Object* o = tile->objs_14[k];
                if (o == this)
                    continue;
                if (((T434CB0Type*)o->master_08)->b_93 < ((T434CB0Type*)master_08)->b_13c)
                    continue;
                if (o == skip)
                    continue;
                float dx = o->x_38 - x;
                float dy = o->y_3c - y;
                if (dx < 0.0f)
                    dx = -dx;
                if (dy < 0.0f)
                    dy = -dy;
                T434CB0Type* ot = (T434CB0Type*)o->master_08;
                float fx = ot->f34;
                float fy = ot->f38;
                float ex, ey;
                if (dx > fx)
                    ex = dx - fx;
                else
                    ex = 0.0f;
                if (dy > fy)
                    ey = dy - fy;
                else
                    ey = 0.0f;
                float d2 = ey * ey + ex * ex;
                if (r2 > d2) {
                    short q = (short)(Rand_5FCA45() * 100 / 32767);
                    if (q > master_08->w_146)
                        continue;
                    float f = V_10C(o);
                    float s = (float)sqrt(d2);
                    if (s > half)
                        f = (half - (s - half)) / half * f;
                    T435AD0Type* g = master_08;
                    ((T434CB0Tgt*)o)->V_78(g->count_128, (int)g->ents_12c, *(int*)&f, owner_0c, a4, 1);
                }
            }
        }
    }
    return true;
}
#endif

#define VO531120(n) virtual void vo_##n();
#define VS531120(n) virtual void vs_##n();
#define V16_531120(p) VS531120(p##0) VS531120(p##1) VS531120(p##2) VS531120(p##3) VS531120(p##4) VS531120(p##5) VS531120(p##6) VS531120(p##7) VS531120(p##8) VS531120(p##9) VS531120(p##a) VS531120(p##b) VS531120(p##c) VS531120(p##d) VS531120(p##e) VS531120(p##f)
#define VS627428(n) virtual void vs_##n();
#define VS10_627428(p) VS627428(p##0) VS627428(p##1) VS627428(p##2) VS627428(p##3) VS627428(p##4) \
    VS627428(p##5) VS627428(p##6) VS627428(p##7) VS627428(p##8) VS627428(p##9)
#ifndef MATCHED_NATIVE
#define VF52F(n) virtual void vf_##n();
#endif
#ifndef MATCHED_NATIVE
#define VF52F16(p) VF52F(p##0) VF52F(p##1) VF52F(p##2) VF52F(p##3) VF52F(p##4) VF52F(p##5) VF52F(p##6) VF52F(p##7) VF52F(p##8) VF52F(p##9) VF52F(p##a) VF52F(p##b) VF52F(p##c) VF52F(p##d) VF52F(p##e) VF52F(p##f)
#endif
#define IS_SET_52F8A0(id) ((id) == 0x2a || (id) == 0x14b || (id) == 0x2aa || (id) == 0x2da || (id) == 0x2ab || (id) == 0x2d9)
// 0x434FB0 — stance update of a target command: for a master with a negative
// +0x144 row, call this's +0x33C slot with the order record and return; else
// compute the rotated spawn position/radius from the master's +0x14C/+0x150/
// +0x154/+0x34/+0x38/+0x134 vectors, spawn via the owner's +0x74 type entry
// (+0x1C), hand it the counter/order (0x487C50), and report the target's
// +0x170; when the master's +0x134 is positive and the target's player check
// passes, report damage at 0x20F.
MATCH_FUNC(0x434FB0)
bool TRIBE_Building_Object::sub_434FB0(RGE_Static_Object* target, int a2)
{
    if (!target)
        return false;
    field_164 = field_164 + 1;
    Master627428* m = (Master627428*)master_08;
    short w = m->f144;
    if (w >= 0) {
        float c = cos(angle_B8);
        float s = sin(angle_B8);
        float x = (-s) * m->f14c + c * m->f150 + world_x_38;
        float y = s * m->f150 + c * m->f14c + world_y_3c;
        float z = m->f154 + world_z_40;
        float b = m->f38;
        float a = m->f34;
        float sq = a * a + b * b;
        float r = sqrt(sq);
        float d = r + m->field_134 + g_61e690;
        Owner531120* o = owner_0C;
        Master627428* t = o->types_74[w];
        if (!t)
            return false;
        void* ob = ((VtMFB0*)t)->V_1C(o, x, y, z);
        if (!ob)
            return false;
        ((T434FB0Obj*)ob)->TargetObj_487C50(a2, target, d, field_164);
        if (master_08->id_10 != 0x49
            && master_08->id_10 != 0x22f)
            this->M_407BF0(id_04, id_04, 0x200, 0x258, target->id_04, 0);
        if (((Master627428*)master_08)->field_134 > g_61c598) {
            if (target->owner_0C->F_48F970() == 1) {
                short maxhp = target->master_08->hit_points_2a;
                target->M_407BF0(id_04, target->id_04, 0x20f, id_04,
                                          (int)target->hp_30, maxhp);
                return true;
            }
        }
    } else {
        ((Vt531120*)this)->V_33C(target, a2, world_x_38, world_y_3c, world_z_40, 1.0f);
    }
    return true;
}
#undef VO531120
#undef VS531120
#undef V16_531120
#undef VS627428
#undef VS10_627428
#undef VF52F
#undef VF52F16
#undef IS_SET_52F8A0

#ifndef MATCHED_NATIVE
// W10: matched with parentheses on the first square, `(w * w) + h * h` (the no-op
// node delays the faddp past the pz push, as in 0x46DEF0).
MATCH_FUNC(0x435170)
bool T435170Obj::Fire_435170(float x, float y, float z, int a4)
{
    T435170Type* t = (T435170Type*)master_08;
    short k = t->w_144;
    if (k >= 0) {
    float c = (float)cos(this->f_b8);
    float s = (float)sin(this->f_b8);
    float ns = -s;
    float px = ns * t->f14c + c * t->f150 + x_38;
    float py = c * t->f14c + s * t->f150 + y_3c;
    float pz = t->f154 + field_40;
    float h = t->f38;
    float w = t->f34;
    float r = (float)sqrt((w * w) + h * h) + t->f134 + 0.5f;
    T435170Proj* p = ((T435170Proto**)owner_0c->masters_74)[k]->Make_1C(owner_0c, px, py, pz);
    RGE_Map* map = owner_0c->world_8c->map_34;
    if (y >= 0.0f && x >= 0.0f && map->width > x && map->height > y)
        z = ((T435170Tile**)map->rows)[(int)y][(int)x].h_06;
    p->TargetPoint_487D10(a4, x, y, z, r, field_164, 0);
    t = (T435170Type*)master_08;
    if (t->f134 > 1.0f && t->f138 > 0.0f) {
        short x0 = (short)((int)(x - t->f138) - 2);
        short x1 = (short)((int)(x + t->f138) + 2);
        short y0 = (short)((int)(y - t->f138) - 2);
        short y1 = (short)((int)(y + t->f138) + 2);
        if (x0 < 0)
            x0 = 0;
        RGE_Map* m = owner_0c->world_8c->map_34;
        if (x1 > m->width + 1)
            x1 = m->width + 1;
        if (y0 < 0)
            y0 = 0;
        if (y1 > m->height + 1)
            y1 = m->height + 1;
        for (int j = y0; j < y1; j++) {
            for (int i = x0; i < x1; i++) {
                T435170Tile* tile = &((T435170Tile**)owner_0c->world_8c->map_34->rows)[j][i];
                if (tile->n_0d == 0)
                    continue;
                for (int n = 0; n < tile->n_0d; n++) {
                    RGE_Combat_Object* o = tile->objs_14[n];
                    if (o == this)
                        continue;
                    if (((T435170Type*)o->master_08)->b_93 < ((T435170Type*)master_08)->b_13c)
                        continue;
                    if (o->owner_0c->Get_48F970() != 1)
                        continue;
                    o->V_170(id_04, o->id_04, 0x20f, id_04, (int)o->hp_30,
                             o->master_08->hp_2a);
                }
            }
        }
    }
    V_170(id_04, id_04, 0x200, 0x258, -1, 0);
    return true;
    }
    return false;
}
#endif

MATCH_FUNC(0x4354E0)
#ifndef MATCHED_NATIVE
bool RGE_Combat_Object::M_4354E0(RGE_Combat_Object* target, int a2, int a3, int a4, int a5, float a6)
{
    if (!target)
        return false;
    if (master_08->f138 > g_61C584) {
        V_330(a3, a4, a5, a2, 0, target);
        return true;
    }
    if (master_08->w_10 != 0x49 &&
        master_08->w_10 != 0x22f)
        V_170(id_04, id_04, 0x200, 0x258,
              target->id_04, 0);
    int q = Rand_5FCA45() * 100 / 32767;
    if (q > master_08->w_146 &&
        master_08->w_144 < 0)
        return true;
    float f = V_10C(target);
    f *= a6;
    T435AD0Type* g = master_08;
    ((T4354E0Tgt*)target)->V_78(g->count_128, (int)g->ents_12c, *(int*)&f, owner_0c, a2, 1);
    return true;
}
#endif

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x4355E0)
void RGE_Combat_Object::Damage_4355E0(int a1, int a2, float a3, void* a4, RGE_Combat_Object* a5, int a6)
{
    hp_30 = hp_30 - ((T4355E0Self*)this)->V_7C(a1, a2, a3, a4, a5);
    int who = -1;
    if (a5) {
        if (a5->master_08->kind_4 == 0x3c)
            who = a5->field_178;
        else
            who = a5->id_04;
        V_170(who, id_04, 0x1f4, a5->id_04, (int)hp_30, master_08->hp_2a);
        if (a5->owner_0c != owner_0c)
            owner_0c->Notify_4AE900(id_04, who, 0x212, a5->id_04, (int)hp_30,
                                             master_08->hp_2a);
    }
    if (hp_30 < 1.0) {
        hp_30 = 0;
        owner_0c->Slot_120(id_04, who);
    }
    if (master_08->snd_4c) {
        int x, y;
        if (((T4355E0Self*)this)->M_52C240(&x, &y))
            master_08->snd_4c->Play_51FF10(1, x, y, -1, -1);
    }
}
#endif

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x4356F0)
float RGE_Combat_Object::Armor_4356F0(int n, S436B50Ent* atk, float mult, int a4, int a5)
{
    T435AD0Type* t = master_08;
    short row = t->w_130;
    int narm = t->narmor_122;
    S436B50Ent* arm = t->armor_124;
    float terr = 1.0f;
    if (row >= 0) {
        T4356F0Tile* tile = (T4356F0Tile*)tile_1c;
        if (tile) {
            terr = ((float**)owner_0c->world_8c->tbl_60)[row][tile->terrain_5];
            if (terr == 0.0f)
                terr = 1.0f;
        }
    }
    float dmg = 0.0f;
    if (atk) {
        for (int i = 0; i < n; i++) {
            int def = t->armor_kind_120;
            int armor = def;
            if (arm && narm > 0) {
                for (int j = 0; j < narm; j++)
                    if (arm[j].a == atk[i].a)
                        armor = arm[j].v;
            }
            float fa = armor;
            float d = (atk[i].v - fa) * terr * mult;
            if (d > 0.0)
                dmg += d;
        }
        int* pn = &n;
        if (*pn > 0 && dmg < 1.0f)
            dmg = 1.0f;
    }
    return dmg;
}
#endif

MATCH_FUNC(0x435810)
unsigned char RGE_Combat_Object::M_435810()
{
    if (field_168 > g_61C584)
        return 0;
    else
        return 1;
}

MATCH_FUNC(0x435830)
void RGE_Combat_Object::M_435830()
{
    float* src = ((float *)this->master_08);
    float t = *(float*)((char*)src + 0x140);
    this->field_168 = t;
}

#define TY_435840 ((T435AD0Type*)master_08)
MATCH_FUNC(0x435840)
void RGE_Combat_Object::Attack_435840(short* a, short* b)
{
    int i;
    *a = -1;
    if (TY_435840->armor_124) {
        for (i = 0; i < TY_435840->narmor_122; i++) {
            if (TY_435840->armor_124[i].a == 4 && TY_435840->armor_124[i].v > *a)
                *a = TY_435840->armor_124[i].v;
        }
    }
    if (*a == -1) {
        *a = TY_435840->armor_kind_120;
        if (TY_435840->armor_124) {
            for (i = 0; i < TY_435840->narmor_122; i++) {
                if (TY_435840->armor_124[i].v > *a)
                    *a = TY_435840->armor_124[i].v;
            }
        }
    }
    *b = TY_435840->w_15c;
}
#undef TY_435840

#define TY_435840 ((T435AD0Type*)master_08)
// 0x435900 — best armor amount: the highest class-4/3 entry, else the
// highest entry; *b = the type's +0x15E.
MATCH_FUNC(0x435900)
void RGE_Combat_Object::Armor_435900(short* a, short* b)
{
    int i;
    *a = 0;
    if (TY_435840->ents_12c) {
        for (i = 0; i < TY_435840->count_128; i++) {
            if ((TY_435840->ents_12c[i].a == 4 || TY_435840->ents_12c[i].a == 3)
                && TY_435840->ents_12c[i].v > *a)
                *a = TY_435840->ents_12c[i].v;
        }
    }
    if (*a == 0) {
        if (TY_435840->ents_12c) {
            for (i = 0; i < TY_435840->count_128; i++) {
                if (TY_435840->ents_12c[i].v > *a)
                    *a = TY_435840->ents_12c[i].v;
            }
        }
    }
    *b = TY_435840->w_15e;
}
#undef TY_435840

#define TY_435840 ((T435AD0Type*)master_08)
MATCH_FUNC(0x4359B0)
void RGE_Combat_Object::M_4359B0(int* a, int* b)
{
    *a = *(int*)&master_08->f134;
    *b = *(int*)((char*)master_08 + 0x160);
}
#undef TY_435840

#define TY_435840 ((T435AD0Type*)master_08)
MATCH_FUNC(0x4359E0)
void RGE_Combat_Object::M_4359E0(int* a, int* b)
{
    *a = *(int*)((char*)master_08 + 0x140);
    *b = *(int*)((char*)master_08 + 0x164);
}
#undef TY_435840

#define TY_435840 ((T435AD0Type*)master_08)
MATCH_FUNC(0x435A10)
void RGE_Combat_Object::M_435A10(RGE_Combat_Object* o)
{
#ifndef MATCHED_NATIVE
    M_41A410(o);
    if (o->id_04 >= 0)
        V_170(o->id_04, id_04, 0x2bb, o->master_08->w_16, 0, 0);
#endif
}
#undef TY_435840

#define TY_435840 ((T435AD0Type*)master_08)
// 0x435A50 — update the attached object (`persist` via 52AE50), then if the
// object is alive move its sprites off the visibility map and clear the mask.
MATCH_FUNC(0x435A50)
void RGE_Combat_Object::M_435A50(int a1, int a2)
{
#ifndef MATCHED_NATIVE
    M_52AE50(a1, a2);
    if (inside_obj_20 && id_04 >= 0) {
        g_occ_grid_772278->Update_5DCEF0(id_04, owner_0c->player_id, (int)x_38, (int)y_3c, field_161,
                           master_08->w_16, vis_15c, 0, (OccEntry**)field_138);
        vis_15c = 0;
    }
#endif
}
#undef TY_435840

#define TY_435840 ((T435AD0Type*)master_08)
MATCH_FUNC(0x435AD0)
unsigned char RGE_Combat_Object::Update_435AD0()
{
#ifndef MATCHED_NATIVE
    if (field_168 > g_61C584) {
        field_168 -= owner_0c->world_8c->delta_sec_a8;
        if (field_168 < g_61C584)
            field_168 = 0;
    }
    unsigned char r = M_4088C0();
    if (id_04 >= 0 && tile_1c != 0) {
        int x, y;
        unsigned int old;
        RGE_Combat_Object* p;
        if (master_08->kind_4 == 0x50 && (p = field_1c4) != 0) {
            x = (int)p->x_38;
            y = (int)p->y_3c;
            old = vis_15c;
            vis_15c = g_77227c[y][x];
            if (p->radius_160 > 0) {
                T435AD0Tbl* t = ((T435AD0Tbl**)owner_0c->world_8c->map_34->pairs_8edc)[p->radius_160 - 1];
                int n = t->count;
                if (n >= 1) {
                    int* q = t->xy;
                    do {
                        vis_15c |= g_77227c[q[1] + y][q[0] + x];
                        q += 2;
                    } while (--n);
                }
            }
        } else {
            x = (int)x_38;
            y = (int)y_3c;
            old = vis_15c;
            vis_15c = g_77227c[y][x];
            if (radius_160 > 0) {
                T435AD0Tbl* t = ((T435AD0Tbl**)owner_0c->world_8c->map_34->pairs_8edc)[radius_160 - 1];
                int n = t->count;
                if (n >= 1) {
                    int* q = t->xy;
                    do {
                        vis_15c |= g_77227c[q[1] + y][q[0] + x];
                        q += 2;
                    } while (--n);
                }
            }
        }
        unsigned int nv = vis_15c;
        if (nv != old) {
            g_occ_grid_772278->Update_5DCEF0(id_04, owner_0c->player_id, x, y, field_161,
                               master_08->w_16, old, nv, (OccEntry**)field_138);
            if (field_16c) {
                RGE_Game_World* w = owner_0c->world_8c;
                int found = -1;
                int i;
                for (i = 1; i < w->player_count_48; i++) {
                    if (i != owner_0c->player_id && (nv & (1 << i)) > 0) {
                        found = i;
                        break;
                    }
                }
                if (found >= 0 && !w->players_4c[found]->Get_48F970()) {
                    RGE_Player* pl = owner_0c->world_8c->players_4c[found];
                    SetOwner_4c(pl);
                    if (pl == (RGE_Player*)g_game_6645c4->CurrentPlayer_41F840()) {
                        if (master_08->kind_4 != 0x50 || field_1c4 == 0) {
                            g_game_6645c4->PlaySound_4222C0(0x26, 0, 0);
                            T435AD0Snd* s = (T435AD0Snd*)g_game_6645c4->slot_011();
                            if (s)
                                s->Flash_5D3AA0(id_04, 0x5dc, 2, 4);
                        }
                    }
                    if (field_16c == 1)
                        field_16c = 0;
                }
            }
        }
    }
    if (field_6c && owner_0c->world_8c->IsTurn_5E68A0(owner_0c->player_id))
        field_6c->Update_412C30(owner_0c->world_8c->PlayerTime_5E68C0(owner_0c->player_id));
    return r;
#else
    return 0;
#endif
}
#undef TY_435840

// 0x435DF0 — re-target gate: when this's +0x10 matches the subobject's +0x11C,
// forward a non-null target +0x11C through slot +0x40, then run the base update 408990.
MATCH_FUNC(0x435DF0)
void RGE_Combat_Object::M_435DF0(RGE_Combat_Object* a1)
{
#ifndef MATCHED_NATIVE
    if (sprite_10 == master_08->field_11c) {
        int v = a1->f_11c;
        if (v)
            Vat_40(v);
    }
    Retype_408990(a1);
#endif
}

#define TY_435840 ((T435AD0Type*)master_08)
MATCH_FUNC(0x435E30)
void RGE_Combat_Object::M_435E30(int a1, int a2, int a3, int a4, int a5, int a6)
{
    if (state_48 == 2 || (state_48 == 0 && a3 == 0x1f4)) {
        if (field_6c == 0 || !field_6c->V_14(a1, a2, a3, a4, a5, a6)) {
            if (a3 != 0x2bb)
                owner_0c->Notify_4AE900(a1, a2, a3, a4, a5, a6);
        }
    }
}
#undef TY_435840

#define TY_435840 ((T435AD0Type*)master_08)
MATCH_FUNC(0x435EB0)
int RGE_Combat_Object::M_435EB0(int id, int a2)
{
#ifndef MATCHED_NATIVE
    RGE_Combat_Object* target = ((RGE_Combat_Object*)owner_0c->world_8c->GetObject_5EA420(id));
    if (!target)
        return 0;
    if (!a2 && field_130->M_4060A0() == 1 &&
        field_130->M_406170()->V_4C() == target &&
        (field_130->M_406170()->Kind_18() == 9 || field_130->M_406170()->Kind_18() == 7))
        return 1;
    if (field_130->M_4060A0() == 1 &&
        field_130->M_406170()->V_4C() == target &&
        field_130->M_406170()->Kind_18() == 9) {
        field_130->M_406170()->Move_34((int)target, target->x_38, target->y_3c, target->field_40);
        return 1;
    }
    if (master_08->w_16 == 4) {
        int p;
        if (master_08->b_10c == 1) {
            p = ((T435EB0Tech*)owner_0c->masters_74)->a_14c;
            if (p)
                V_5C(p);
        } else {
            p = ((T435EB0Tech*)owner_0c->masters_74)->a_494;
            if (p)
                V_5C(p);
        }
    }
    T401170Task* task = new T401170Task(this, target, 0, 0, 0,
        master_08->f134, master_08->f158,
        master_08->w_144, master_08->w_14a);
    if (!task)
        return 0;
    field_130->Clear_4058C0();
    V_318(task);
#endif
    return 1;
}
#undef TY_435840

#define TY_435840 ((T435AD0Type*)master_08)
MATCH_FUNC(0x4360A0)
int RGE_Combat_Object::MoveTo_4360A0(float x, float y, float z, int a4)
{
#ifndef MATCHED_NATIVE
    if (!a4 && field_130->M_4060A0() == 1 &&
        field_130->M_406170()->TargetX_409DE0() == x &&
        field_130->M_406170()->TargetX_409DE0() == y &&
        field_130->M_406170()->TargetX_409DE0() == z &&
        (field_130->M_406170()->Kind_18() == 9 || field_130->M_406170()->Kind_18() == 7))
        return 1;
    T4012F0Task* task = new T4012F0Task(this, x, y, z, 0, 0, 0,
        master_08->f134, master_08->f158,
        master_08->w_144, master_08->w_14a);
    if (!task)
        return 0;
    field_130->Clear_4058C0();
    V_318(task);
#endif
    return 1;
}
#undef TY_435840

#define TY_435840 ((T435AD0Type*)master_08)
MATCH_FUNC(0x436220)
void RGE_Combat_Object::M_436220(int a, int b)
{
    Vat_180(a, 1.0f, b);
}
#undef TY_435840

#define TY_435840 ((T435AD0Type*)master_08)
MATCH_FUNC(0x436240)
int RGE_Combat_Object::Attack_436240(int id, int a2, int a3)
{
#ifndef MATCHED_NATIVE
    RGE_Combat_Object* target = ((RGE_Combat_Object*)owner_0c->world_8c->GetObject_5EA420(id));
    if (!target)
        return 0;
    if (!a3 && field_130->M_4060A0() == 1 &&
        field_130->M_406170()->V_4C() == target &&
        field_130->M_406170()->Kind_18() == 1)
        return 1;
    T435AD0Type* ty = master_08;
    int t = ty->task_cc ? ty->task_cc : ty->task_c8;
    T407460Task* task = new T407460Task(this, target, a2, t);
    if (!task)
        return 0;
    field_130->Clear_4058C0();
    V_318(task);
#endif
    return 1;
}
#undef TY_435840

#define TY_435840 ((T435AD0Type*)master_08)
MATCH_FUNC(0x436370)
int RGE_Combat_Object::AttackPoint_436370(float a1, float a2, float a3, float a4, int a5, int a6)
{
#ifndef MATCHED_NATIVE
    if (!a5 && field_130->M_4060A0() == 1 &&
        field_130->M_406170()->TargetX_409DE0() == a1 &&
        field_130->M_406170()->Get_409DF0() == a2 &&
        field_130->M_406170()->TargetZ_409E00() == a3 &&
        field_130->M_406170()->Kind_18() == 1)
        return 1;
    if (field_130->M_4060A0() == 1 &&
        field_130->M_406170()->Retarget_30(this, a1, a2, a3) == 1)
        return 1;
    int t;
    if (a6) {
        t = master_08->task_c8;
    } else {
        t = master_08->task_cc;
        if (!t)
            t = master_08->task_c8;
    }
    T4073F0Task* task = new T4073F0Task(this, a1, a2, a3, a4, t);
    if (!task)
        return 0;
    field_130->Clear_4058C0();
    V_318(task);
#endif
    return 1;
}
#undef TY_435840

#ifndef MATCHED_NATIVE
#define CTL503350(p) ((T503350Ctl*)(p))
#endif
MATCH_FUNC(0x4364F0)
int TRIBE_Screen_Options::Nop_4364F0(int a, int b)
{
    (void)a; (void)b;
    return 0;
}
#undef CTL503350

#define TY_435840 ((T435AD0Type*)master_08)
MATCH_FUNC(0x436500)
int RGE_Combat_Object::M_436500(int id, int a2)
{
#ifndef MATCHED_NATIVE
    RGE_Combat_Object* target = ((RGE_Combat_Object*)owner_0c->world_8c->GetObject_5EA420(id));
    if (!target)
        return 0;
    if (!a2 && field_130->M_4060A0() == 1 &&
        field_130->M_406170()->V_4C() == target &&
        field_130->M_406170()->Kind_18() == 5)
        return 1;
    if (field_130->M_4060A0() == 1 && field_130->M_406170()->Kind_18() == 5) {
        field_130->M_406170()->Move_34((int)target, target->x_38, target->y_3c, target->field_40);
        return 1;
    }
    int r = V_320(target, target->x_38, target->y_3c, target->field_40, -1);
    if (!r)
        return 0;
    T403DE0Task* task = new T403DE0Task(this, r, target);
    if (!task)
        return 0;
    field_130->Clear_4058C0();
    V_318(task);
#endif
    return 1;
}
#undef TY_435840

#define TY_435840 ((T435AD0Type*)master_08)
MATCH_FUNC(0x436690)
int RGE_Combat_Object::M_436690(int a1, int a2, int a3)
{
#ifndef MATCHED_NATIVE
    if (!a3 && field_130->M_4060A0() == 1 && field_130->M_406170()->Kind_18() == 4)
        return 1;
    if (field_130->M_4060A0() == 1 && field_130->M_406170()->Kind_18() == 4) {
        field_130->M_406170()->Move_34(0, (float)a1, (float)a2, field_40);
        return 1;
    }
    T4039E0Task* task = new T4039E0Task(this, 0, (float)a1, (float)a2, field_40);
    if (!task)
        return 0;
    field_130->Clear_4058C0();
    V_318(task);
#endif
    return 1;
}
#undef TY_435840

#define TY_435840 ((T435AD0Type*)master_08)
MATCH_FUNC(0x4367C0)
int RGE_Combat_Object::M_4367C0(int id, int a2)
{
#ifndef MATCHED_NATIVE
    RGE_Combat_Object* target = ((RGE_Combat_Object*)owner_0c->world_8c->GetObject_5EA420(id));
    if (!target)
        return 0;
    if (!a2 && field_130->M_4060A0() == 1 &&
        field_130->M_406170()->V_4C() == target &&
        field_130->M_406170()->Kind_18() == 3)
        return 1;
    int r = V_320(target, target->x_38, target->y_3c, target->field_40, -1);
    if (!r)
        return 0;
    T402E10Task* task = new T402E10Task(this, r, target);
    if (!task)
        return 0;
    field_130->Clear_4058C0();
    V_318(task);
#endif
    return 1;
}
#undef TY_435840

#define TY_435840 ((T435AD0Type*)master_08)
// 0x436900 — existing kind-0xC task moves to the caller's position; otherwise
// build a 0x61D1D8 kind-0xC entry and move that instead.
MATCH_FUNC(0x436900)
int RGE_Combat_Object::M_436900(float x, float y, float c, int d)
{
#ifndef MATCHED_NATIVE
    if (field_130->M_4060A0() == 1) {
        T406170Task* t = field_130->M_406170();
        if (t->Kind_18() == 0xc) {
            t = field_130->M_406170();
            t->Move_34(0, x, y, c);
            return 1;
        }
    }
    T408F00Task* task = new T408F00Task(this, 0, x, y, c);
    if (!task)
        return 0;
    field_130->Clear_4058C0();
    V_318(task);
    ((T406170Task*)task)->Move_34((int)this, x, y, c);
    return 1;
#else
    return 0;
#endif
}
#undef TY_435840

#define TY_435840 ((T435AD0Type*)master_08)
// 0x4369F0 — same kind-0xC move, but the new entry uses this's stored x/y/c and
// the existing-task arm moves to this's stored x/y/c.
MATCH_FUNC(0x4369F0)
int RGE_Combat_Object::M_4369F0(int a1, float x, float y, float c)
{
#ifndef MATCHED_NATIVE
    if (field_130->M_4060A0() == 1) {
        T406170Task* t = field_130->M_406170();
        if (t->Kind_18() == 0xc) {
            t = field_130->M_406170();
            t->Move_34((int)this, x_38, y_3c, field_40);
            return 1;
        }
    }
    T408F00Task* task = new T408F00Task(this, 0, x_38, y_3c, field_40);
    if (!task)
        return 0;
    field_130->Clear_4058C0();
    V_318(task);
    ((T406170Task*)task)->Move_34((int)this, x, y, c);
    return 1;
#else
    return 0;
#endif
}
#undef TY_435840

#define TY_435840 ((T435AD0Type*)master_08)
MATCH_FUNC(0x436AF0)
int RGE_Combat_Object::M_436AF0()
{
#ifndef MATCHED_NATIVE
    field_130->Clear_4058C0();
    if (state_48 == 2)
        Vat_40(master_08->field_18);
#endif
    return 1;
}
#undef TY_435840

#define TY_435840 ((T435AD0Type*)master_08)
MATCH_FUNC(0x436B20)
int RGE_Combat_Object::M_436B20()
{
    Vat_40(master_08->field_18);
    return 1;
}
#undef TY_435840

#define TY_435840 ((T435AD0Type*)master_08)
MATCH_FUNC(0x436B40)
float RGE_Combat_Object::Get_436B40()
{
    return *(float*)((char*)master_08 + 0x140);
}
#undef TY_435840

#define TY_435840 ((T435AD0Type*)master_08)
MATCH_FUNC(0x436B50)
float RGE_Combat_Object::Sum_436B50()
{
    float r = g_61C584;
    T435AD0Type* t = master_08;
    S436B50Ent* e = t->ents_12c;
    int n;
    if (e && (n = t->count_128) > 0) {
        for (int i = 0; i < n; i++) {
            float v = (float)e[i].v;
            if (v > g_61C584)
                r += v;
        }
    }
    return r;
}
#undef TY_435840

#define TY_435840 ((T435AD0Type*)master_08)
// 0x436BA0 — project a target's entry list into this's +0x7C slot with the
// target's V_10C(this) distance scaled by the target's master list.
MATCH_FUNC(0x436BA0)
void RGE_Combat_Object::M_436BA0(RGE_Combat_Object* target)
{
    float f = target->V_10C(this);
    T435AD0Type* g = target->master_08;
    V_7C(g->count_128, (int)g->ents_12c, f, target->owner_0c, target);
}
#undef TY_435840

#define TY_435840 ((T435AD0Type*)master_08)
MATCH_FUNC(0x436BE0)
int RGE_Combat_Object::M_436BE0(int a, int* out)
{
#ifndef MATCHED_NATIVE
    float d = Dist_52B460(a);
    *out = Get_12C() > d;
    if (Get_128() >= d && *out == 0)
        return 1;
#endif
    return 0;
}
#undef TY_435840

#define TY_435840 ((T435AD0Type*)master_08)
MATCH_FUNC(0x436C50)
float RGE_Combat_Object::Get_436C50()
{
    return master_08->f134;
}
#undef TY_435840

#define TY_435840 ((T435AD0Type*)master_08)
MATCH_FUNC(0x436C60)
float RGE_Combat_Object::Get_436C60()
{
    return master_08->f158;
}
#undef TY_435840

#define TY_435840 ((T435AD0Type*)master_08)
// 0x436C70 — current-task id: queue must be active, task +0x4C must be non-null.
MATCH_FUNC(0x436C70)
int RGE_Combat_Object::TargetId_436C70()
{
#ifndef MATCHED_NATIVE
    if (field_130->M_4060A0() == 1) {
        T406170Task* t = field_130->M_406170();
        if (t->V_4C()) {
            t = field_130->M_406170();
            return t->V_4C()->id_04;
        }
    }
    return -1;
#else
    return 0;
#endif
}
#undef TY_435840

#define TY_435840 ((T435AD0Type*)master_08)
MATCH_FUNC(0x436CC0)
float RGE_Combat_Object::Get_436CC0()
{
#ifndef MATCHED_NATIVE
    if (field_130->M_4060A0() == 1)
        return field_130->M_406170()->TargetX_409DE0();
    return g_61c5a8;
#else
    return 0;
#endif
}
#undef TY_435840

#define TY_435840 ((T435AD0Type*)master_08)
// 0x436CF0 — current task's 409DF0 value, or the 0x61C5A8 default.
MATCH_FUNC(0x436CF0)
float RGE_Combat_Object::Get_436CF0()
{
#ifndef MATCHED_NATIVE
    if (field_130->M_4060A0() == 1)
        return field_130->M_406170()->Get_409DF0();
    return g_61c5a8;
#else
    return 0;
#endif
}
#undef TY_435840

#define TY_435840 ((T435AD0Type*)master_08)
// 0x436D20 — current task's 409E00 value, or the 0x61C5A8 default.
MATCH_FUNC(0x436D20)
float RGE_Combat_Object::Get_436D20()
{
#ifndef MATCHED_NATIVE
    if (field_130->M_4060A0() == 1)
        return field_130->M_406170()->TargetZ_409E00();
    return g_61c5a8;
#else
    return 0;
#endif
}
#undef TY_435840

#define TY_435840 ((T435AD0Type*)master_08)
MATCH_FUNC(0x436D50)
void RGE_Combat_Object::SetLocation_436D50(float a, float b, float c)
{
#ifndef MATCHED_NATIVE
    int ox = (int)x_38;
    int oy = (int)y_3c;
    SetLocation_48CF00(a, b, c);
    if (id_04 >= 0) {
        int nx = (int)x_38;
        int ny = (int)y_3c;
        if (nx != ox || ny != oy) {
            for (int i = 0; i < 9; i++) {
                S436D50Spr* sp = field_138[i];
                if (sp) {
                    sp->x_6 = nx;
                    sp->y_7 = ny;
                }
            }
        }
    }
#endif
}
#undef TY_435840

#define TY_435840 ((T435AD0Type*)master_08)
MATCH_FUNC(0x436DD0)
char RGE_Combat_Object::GetVisibility_436DD0(T436DD0Player* p)
{
#ifndef MATCHED_NATIVE
    char v = p->vis_88->Get_5DDB50((int)x_38, (int)y_3c);
    if (v != 0xf && radius_160) {
        if (vis_15c & p->mask_124)
            return 0xf;
        if (p->mask_120 & vis_15c)
            return (char)0x80;
    }
    return v;
#else
    return 0;
#endif
}
#undef TY_435840
