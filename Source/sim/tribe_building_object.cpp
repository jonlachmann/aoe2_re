// tribe_building_object.cpp: TU194 of the original link order (0x52C930-0x532CD0), low confidence; name: inferred: core vt:0x627428 TRIBE_Building_Object.
// Classes: vt:0x627428 nv:0x52F030 nv:0x531550; TRIBE_Building_Object
// Assembled by Scripts/tu_move.py from Source/sim/C_vt627428.cpp; functions in address order (docs/source_layout.md).

// ---- from Source/sim/C_vt627428.cpp
#include "C_vt627428.hpp"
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
extern int* g_77227c[];
extern char g_vt_627428;
#include "ui/C_vt620C7C.hpp"   // folded: TCmdObjType, Type563200, M403FC0, Kind52C930, T543ED0Master, T628B7CMaster, T548BC0Master, T628FE4Master, T6290C4Master, T54B2B0Master, C_vt621A28_Master
struct Map52C930 { int Add_45DA00(void* o, int* cell); };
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

extern float g_61C584;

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

// Scalar deleting destructor wrappers.
extern void __cdecl sub_5F90B0(void* p);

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

// 0x52D630 — vtable +0x22C: load (fd, a2). Base 0x533170, then the state
// 0x52EAF0 saves, gated on the save version g_6611fc: the +0x1C4/+0x1C8
// links come back as id + 1 (0 = none) for a later fix-up, the three action
// lists are rebuilt (slot +0x32C) and load themselves (0x4057F0), the carried
// pairs are reallocated; v10.64 has an extra block that is read and dropped.
extern float g_6611fc;                                         // save version
extern void __cdecl sub_4BE980(int fd, void* buf, int n);      // read
extern "C" void* __cdecl sub_5F8FF0(int n, int size);          // calloc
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

extern float g_61c598;  // 1.0f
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
struct Map52F480 { int Add_45DA00(void* o, int* cell); void Remove_45DAB0(void* o); };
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
extern void __cdecl sub_5CF9B0(int* x0, int* y0, int* x1, int* y1, int minx, int miny, int maxx, int maxy);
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
extern void __cdecl sub_4BE980(int fd, void* buf, int n);      // read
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

// 0x533570 — save (TRIBE_Combat_Object slot +0x30): base 0x434B20, then the +0x170..
// state; the +0x195 own-master flag saves the master, +0x6C AI saves itself.
extern void __cdecl sub_4BEBD0(int fd, void* buf, int n);   // write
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
extern unsigned char g_664544;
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
static inline int Cnt52E420(T49AD80List* l) { if (!l) return 0; return l->count_4; }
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
static inline int Cnt52EDA0(T49AD80List* l) { if (!l) return 0; return l->count_4; }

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
static inline float Ext_532030(float r) { float q = r * 0.25f; return q + r; }
// WIP: 294 instructions differ (was 481; permute: temps tmp1/tmp2/tmp3 chained x2/y3 assignments, comm swaps tx==-1.0f, paren remove ty cond, paren px*2, paren e, compound expand s-=px, split reassigned s into s_s1/s_s2; cleaned pads, dead split init/restores, e paren; kept temps and px paren for gain). Left: register/scheduling differences.
// logic-check 2026-12-16: imms 1/1 = codegen: frame size (0x54 vs ours 0x64)
// WIP: 278 instructions differ (was 294; permute: parens around rx*2 and world_y_3c+ry, split reassigned s->s_s4 in loop, swapped y0/x1 end assignments kept for gain; cleaned neutral fp1/tmp4, pad1, s_s3 split, comm swaps py*2, i==2 paren, restored cond paren). Left: register/scheduling differences.
// WIP: 274 instructions differ (was 278; permute: parens around ry*2 kept for gain; cleaned neutral pads, tmp4, tx paren removal, comm swap). Left: register/scheduling differences.
// WIP 2026-12-18 (blk 279 -> 114): frame now 0x54 like the original. The permuter's s_s1/s_s2/s_s4
// loop splits were 3 extra slots (the original runs every loop on s, in p's dead home), and
// unparenthesised `ry * 2 + py * 2` let C1 fold it into the (ry + py) CSE temp, a long-lived 4th
// extra slot; `(ry * 2) + py * 2` / `(rx * 2) + px * 2` keep the original's two fadd st,st.
// Left: (1) setup and +0.5 ring: the original keeps wx, wy, (ry + py) on the x87 stack, recomputes
// x0/x3 and y0/y1 separately and shares only x1=x2, y2=y3; every spelling tried CSEs or copy-propagates
// differently, which also moves slots (orig list: ry y0 rx i x0 x3 y2 y1 x1 x2 .. y3; ours rx y0 ry
// i y2 x3 x0 ..: x0 needs +2 refs, y2 -1). (2) Ext_532030 operand order (x0 added before rx).
static inline float AcG532030_15(TRIBE_Building_Object* p) { return p->world_x_38; }
static inline float AcG532030_16(TRIBE_Building_Object* p) { return p->world_y_3c; }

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

#ifndef MATCHED_NATIVE
WIP_FUNC(0x52C930)
U_52C930::U_52C930(int a1, int a2, int a3, int a4, int a5, int a6, int a7)
    : B52C930(a1, a2, a3, a4, a5, 0),
      f1b4(0), f1b5(0), f1b8(0), f1bc(0), f1c0(0), f1c4(0),
      f1dc(0), f1e6(1), f1e8(0), f1ec(0), f1ed(0), f1ee(-1),
      f1f0(0), f1f4(0), f1f8(0), f214(0), f21c(0), f21d(0),
      f220(0), f224(0), f228(0), f22c(0), f230(0), f234(0), f238(0),
      f248(0xff), f249(0), f24c(a6), f254(0)
{
    vptr_00 = &g_vt_627428;
    for (int i = 0; i < 4; i++) f1c8[i] = 0;
    t20c.Reset();
    f1fc = 0; f208 = 0; f204 = 0; f200 = 0;
    if (a7)
        Init_52D2E0(a1, a2, a3, a4, a5);
    if (field_08->id_10 == 0x114)
        M_408770(field_08->default_task_FC);
    short k = field_08->cls_16;
    if (k != 0x33 && k != 0x36 && !f21d && !f1c4) {
        int y = (int)f3c;
        int x = (int)f38;
        f254 = ((Map52C930*)field_0c->field_90)->Add_45DA00(this, &g_77227c[y][x]);
    }
}
#endif

MATCH_FUNC(0x52CB50)
int TRIBE_Building_Object::Get_52CB50()
{
    return this->field_1A0;
}

MATCH_FUNC(0x52CB60)
int TRIBE_Building_Object::Get_52CB60()
{
    return this->field_23C;
}

#define VO531120(n) virtual void vo_##n();
#define VS531120(n) virtual void vs_##n();
#define V16_531120(p) VS531120(p##0) VS531120(p##1) VS531120(p##2) VS531120(p##3) VS531120(p##4) VS531120(p##5) VS531120(p##6) VS531120(p##7) VS531120(p##8) VS531120(p##9) VS531120(p##a) VS531120(p##b) VS531120(p##c) VS531120(p##d) VS531120(p##e) VS531120(p##f)
MATCH_FUNC(0x52CB70)
TRIBE_Building_Object* TRIBE_Building_Object::D_52CB70(int flags)
{
    ((Td52cf70*)this)->Other_52cf70();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}
#undef VO531120
#undef VS531120
#undef V16_531120

#define VO531120(n) virtual void vo_##n();
#define VS531120(n) virtual void vs_##n();
#define V16_531120(p) VS531120(p##0) VS531120(p##1) VS531120(p##2) VS531120(p##3) VS531120(p##4) VS531120(p##5) VS531120(p##6) VS531120(p##7) VS531120(p##8) VS531120(p##9) VS531120(p##a) VS531120(p##b) VS531120(p##c) VS531120(p##d) VS531120(p##e) VS531120(p##f)
#ifndef MATCHED_NATIVE
WIP_FUNC(0x52CB90)
U_52CB90::U_52CB90(int a1, int a2, int a3, int a4, int a5, int a6)
    : B52C930(a1, a2, a3, a4, a5, 0),
      f1b4(0), f1b5(0), f1b8(0), f1bc(0), f1c0(0), f1c4(0),
      f1dc(0), f1e6(1), f1e8(0), f1ec(0), f1ed(0), f1ee(-1),
      f1f0(0), f1f4(0), f1f8(0), f214(0), f21c(0), f21d(0),
      f220(0), f224(0), f228(0), f22c(0), f230(0), f234(0), f238(0),
      f248(0xff), f249(0), f24c(-1), f254(0)
{
    vptr_00 = &g_vt_627428;
    for (int i = 0; i < 4; i++) f1c8[i] = 0;
    t20c.Reset();
    f1fc = 0; f208 = 0; f204 = 0; f200 = 0;
    if (a6)
        Init_52D2E0(a1, a2, a3, a4, a5);
    short k = field_08->cls_16;
    if (k != 0x33 && k != 0x36 && !f21d && (!f1c4 || k == 0x27)) {
        int y = (int)f3c;
        int x = (int)f38;
        f254 = ((Map52C930*)field_0c->field_90)->Add_45DA00(this, &g_77227c[y][x]);
    }
}
#endif
#undef VO531120
#undef VS531120
#undef V16_531120

#define VO531120(n) virtual void vo_##n();
#define VS531120(n) virtual void vs_##n();
#define V16_531120(p) VS531120(p##0) VS531120(p##1) VS531120(p##2) VS531120(p##3) VS531120(p##4) VS531120(p##5) VS531120(p##6) VS531120(p##7) VS531120(p##8) VS531120(p##9) VS531120(p##a) VS531120(p##b) VS531120(p##c) VS531120(p##d) VS531120(p##e) VS531120(p##f)
#ifndef MATCHED_NATIVE
// WIP: the 0x52CB90 scheduling plateau. (w4_08) Inline-ctor sub-objects at
// +0x1DC (C52CD90x) and +0x23C (B52CD90x, f240 set first) put the +0x240 store
// after +0x238 and eax=-1 where the original loads it (20 -> 5 diff lines).
// Left: ecx=1 loads one store early (before +0x1C4, original after) and the
// loop's `xor ecx,ecx` comes after +0x244 (original right after +0x240). A
// +0x1B4 or +0x1E8 sub-object, other ctor store orders: no better.
// (w5_09) +0x1E6 as a plain member init fixes ecx=1 (2 lines left): only the
// loop `xor ecx,ecx` comes after +0x23C/+0x244 (sched: prio 30 ties with the
// B52CD90x stores, which win on node number); B splits/orders, loop forms: no.
// W7-6: SymPad scan (0..65 enumerators above the function, and above the
// helper structs): no change, so not the C1 symbol counter. f1c8 as an
// inline-ctor sub-object (stores move into the mem-init block), the loop before
// the vptr store, (int)0 / pointer / count-down loop forms: the xor stays late.
// W10 sched.sh: Pentium pairing. Orig pairs 240+xor at cycle 23; ours pairs
// 240+23c because 23c/244 (B52CD90x stores, p30) tie xor (p30) and win on node
// number. Plain f23c/f244 + one-int sub-object for f240: xor right, but 23c
// goes before 240 (7 lines); Two{f23c,f240} + plain f244: 23c still p30 (7).
// Needs 23c after 240 in IL without a sub-object store's +2 priority.
WIP_FUNC(0x52CD90)
U_52CD90::U_52CD90(int a1, int a2, int a3)
    : B52CD90(a1, a2, 0),
      f1b4(0), f1b5(0), f1b8(0), f1bc(0), f1c0(0), f1c4(0),
      f1e6(1), f1e8(0), f1ec(0), f1ed(0), f1ee(-1),
      f1f0(0), f1f4(0), f1f8(0), f214(0), f21c(0), f21d(0),
      f220(0), f224(0), f228(0), f22c(0), f230(0), f234(0), f238(0),
      f248(0xff), f249(0), f254(0)
{
    vptr_00 = &g_vt_627428;
    for (int i = 0; i < 4; i++) f1c8[i] = 0;
    t20c.Reset();
    f1fc = 0; f208 = 0; f204 = 0; f200 = 0;
    if (a3)
        Load_52D630(a1, a2);
    short k = field_08->cls_16;
    if (k != 0x33 && k != 0x36 && !f21d && (!f1c4 || k == 0x27)) {
        int y = (int)f3c;
        int x = (int)f38;
        f254 = ((Map52C930*)field_0c->field_90)->Add_45DA00(this, &g_77227c[y][x]);
    }
}
#endif
#undef VO531120
#undef VS531120
#undef V16_531120

#define VO531120(n) virtual void vo_##n();
#define VS531120(n) virtual void vs_##n();
#define V16_531120(p) VS531120(p##0) VS531120(p##1) VS531120(p##2) VS531120(p##3) VS531120(p##4) VS531120(p##5) VS531120(p##6) VS531120(p##7) VS531120(p##8) VS531120(p##9) VS531120(p##a) VS531120(p##b) VS531120(p##c) VS531120(p##d) VS531120(p##e) VS531120(p##f)
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x52CF70)
U_52CF70::~U_52CF70()
{
    field_0c->cells_90->Remove_45DAB0(this);
    if (f249) {
        field_0c->obs_94->Remove_436FC0(this);
        f249 = 0;
    }
    for (int i = 0; i < 4; i++)
        if (f1c8[i])
            f1c8[i]->f1c4 = 0;
    U_52CF70* p = f1c4;
    if (p) {
        for (int j = 0; j < 4; j++) {
            if (p->f1c8[j] == this) {
                p->f1c8[j] = 0;
                break;
            }
        }
    }
    if (f1b8) {
        f1b8->Delete(1);
        f1b8 = 0;
    }
    if (f1bc) {
        f1bc->Delete(1);
        f1bc = 0;
    }
    DrainCarried_531050();
    if (f1e8) {
        f1e8->Delete(1);
        f1e8 = 0;
    }
    if (f1dc) {
        sub_5F90B0(f1dc);
        f1dc = 0;
    }
    if (f214) {
        if (field_0c->world_8c->group_2a0 && field_0c->world_8c->group_2a0->Find_499E40(field_04) == (TRIBE_Building_Object*)this)
            field_0c->world_8c->group_2a0->Remove_499DD0(this, 0);
        f214 = 0;
    }
    if (field_08->id_10 == 0x165 && !field_0c->world_8c->f29)
        M_531470(0x1b);
    if (!f7c && field_1c && !f1c4) {
        RGE_Master_Static_Object* m = field_08;
        int x0 = (int)(f38 - m->radius_x_34);
        int y0 = (int)(f3c - m->radius_y_38);
        int x1 = (int)(m->radius_x_34 + f38 - 0.01f);
        int y1 = (int)(m->radius_y_38 + f3c - 0.01f);
        field_0c->world_8c->map_34->Place_47CB80(x0, y0, x1, y1);
    }
}
#endif
#undef VO531120
#undef VS531120
#undef V16_531120

#define VO531120(n) virtual void vo_##n();
#define VS531120(n) virtual void vs_##n();
#define V16_531120(p) VS531120(p##0) VS531120(p##1) VS531120(p##2) VS531120(p##3) VS531120(p##4) VS531120(p##5) VS531120(p##6) VS531120(p##7) VS531120(p##8) VS531120(p##9) VS531120(p##a) VS531120(p##b) VS531120(p##c) VS531120(p##d) VS531120(p##e) VS531120(p##f)
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x52D170)
void TRIBE_Building_Object::Reset_52D170()
{
    if (actions_1B8)
        ((T52D170List*)actions_1B8)->Clear_4058C0();
    if (action_list_1bc)
        ((T52D170List*)action_list_1bc)->Clear_4058C0();
    DrainCarried_531050();
    if (acts_1E8)
        acts_1E8->Clear_4058C0();
    if (id_1DC) {
        sub_5F90B0(id_1DC);
        id_1DC = 0;
        carriedCap_1E0 = 0;
        carriedCount_1E2 = 0;
        carriedTotal_1E4 = 0;
        field_1E6 = 1;
        carriedChanges_1EC = 0;
        field_1ED = 0;
        field_1EE = -1;
    }
    if (group_214) {
        if (((T52CF70World*)owner_0C->map_8c)->group_2a0
            && ((T52CF70World*)owner_0C->map_8c)->group_2a0->Find_499E40(id_04) == this)
            ((T52CF70World*)owner_0C->map_8c)->group_2a0->Remove_499DD0(this, 0);
        group_214 = 0;
    }
    if ((master_08->id_10 == 0x165 && !((T52CF70World*)owner_0C->map_8c)->f29)
        || (master_08->id_10 == 0x32 && !((T52CF70World*)owner_0C->map_8c)->f29
            && ((T52CF70World*)owner_0C->map_8c)->map_34->TerrainAt_481740((int)world_x_38, (int)world_y_3c) != 8))
        M_531470(0x1b);
    int* p = field_224;
    p[0] = 0;
    p[1] = 0;
    p[2] = 0;
    p[3] = 0;
    p[4] = 0;
    p[5] = 0;
    field_23C = 0;
    field_240 = 1;
    field_244 = 0;
    field_248 = (char)0xff;
    Destroy_407E30();
}
#endif
#undef VO531120
#undef VS531120
#undef V16_531120

#define VO531120(n) virtual void vo_##n();
#define VS531120(n) virtual void vs_##n();
#define V16_531120(p) VS531120(p##0) VS531120(p##1) VS531120(p##2) VS531120(p##3) VS531120(p##4) VS531120(p##5) VS531120(p##6) VS531120(p##7) VS531120(p##8) VS531120(p##9) VS531120(p##a) VS531120(p##b) VS531120(p##c) VS531120(p##d) VS531120(p##e) VS531120(p##f)
MATCH_FUNC(0x52D2E0)
int TRIBE_Building_Object::Init_52D2E0(Master52D2E0* m, Owner531120* o, float x, float y, float z)
{
    field_251 = 0;
    if (m->class_16 == 0x33 || m->class_16 == 0x36)
        field_251 = 1;
    ((Base52D2E0*)this)->Setup_532FB0(m, o, x, y, z);
    byte_4e = 0x50;
    object_state_48 = 0;
    this->SetState_52AC50(0);
    owner_0c->Count_4AEB80(master_08->id_10, -1);
    if (master_08->cls_16 != 0x33 && master_08->id_10 != 0x165
        && ((Master52D2E0*)master_08)->f1f8 == -1) {
        if (((Master52D2E0*)master_08)->build_17e > 0) {
            this->SetGraphic_52A380(((Master52D2E0*)master_08)->f1bc);
            if (((Master52D2E0*)master_08)->b1c0)
                Connect_52F210(1);
            if (master_08->id_10 == 0x32)
                M_531470(0x1d);
            if (master_08->cls_16 != 0x33)
                hp_30 = 1.0f;
        }
        build_218 = 0.0f;
    } else {
        build_218 = (float)((Master52D2E0*)master_08)->build_17e;
    }
    if (((Master52D2E0*)master_08)->build_17e > 0 && master_08->cls_16 != 0x33
        && master_08->cls_16 != 0x36)
        ((Found52D2E0*)this)->Found_52F480();
    if (!((Master52D2E0*)master_08)->b1c0 && master_08->cls_16 != 0x33
        && master_08->cls_16 != 0x36)
        facet_35 = ((Master52D2E0*)master_08)->b1c2;
    ((Ext52D2E0*)this)->f250 = o->fA1;
    ((Ext52D2E0*)this)->f1ac = 0;
    ((Ext52D2E0*)this)->f1b0 = 0;
    field_1c4 = 0;
    int i;
    for (i = 0; i < 4; i++)
        table[i] = 0;
    ((Ext52D2E0*)this)->f1d8 = 0;
    ((World52D2E0*)owner_0c->world_8c)->ClearFootprint_5C9E10((short)owner_0C->id_9c,
                                               master_08->id_10, world_x_38, world_y_3c, 0);
    ((World52D2E0*)owner_0c->world_8c)->f8c = 0;
    for (i = 0; i < 4; i++) {
        if (m->annex_1d0[i] != -1) {
            Annex52D2E0* a = ((Type52D2E0*)o->types_74[m->annex_1d0[i]])
                                 ->Make_1C(o, x + m->ax_1d8[i], y + m->ay_1e8[i], z);
            table[i] = (int*)a;
            if (a) {
                a->host_1c4 = this;
                if (master_08->cls_16 != 0x27)
                    ((Cells52D2E0*)owner_0c->field_90)->Remove_45DAB0(table[i]);
            }
        }
    }
    actions_1B8 = this->Make_407F50();
    action_list_1bc = (T406170*)this->Make_407F50();
    acts_1E8 = (Acts531120*)this->Make_407F50();
    if (master_08->id_10 == 0x114) {
        Group52D2E0* g = ((World52D2E0*)owner_0c->world_8c)->group_2a0;
        if (g)
            group_214 = g->AddHead_499D90(this);
    }
    int* p = field_224;
    p[0] = 0;
    p[1] = 0;
    p[2] = 0;
    p[3] = 0;
    p[4] = 0;
    p[5] = 0;
    field_23C = 0;
    field_240 = 1;
    field_244 = 0;
    if (owner_0C->id_9c && owner_0c->world_8c->game_state_29 == 3
        && g_game_6645c4->Get928_421760() && g_game_6645c4->Get9A9_4217B0() && g_game_6645c4->gameMode_1D8 != 7) {
        int t = master_08->id_10;
        if (t == 0x75 || t == 0x9b || t == 0x46)
            M_532C60(1);
    }
    return 1;
}
#undef VO531120
#undef VS531120
#undef V16_531120

#define VO531120(n) virtual void vo_##n();
#define VS531120(n) virtual void vs_##n();
#define V16_531120(p) VS531120(p##0) VS531120(p##1) VS531120(p##2) VS531120(p##3) VS531120(p##4) VS531120(p##5) VS531120(p##6) VS531120(p##7) VS531120(p##8) VS531120(p##9) VS531120(p##a) VS531120(p##b) VS531120(p##c) VS531120(p##d) VS531120(p##e) VS531120(p##f)
MATCH_FUNC(0x52D630)
int TRIBE_Building_Object::Load_52D630(int fd, int a2)
{
    Ext52D630* s = (Ext52D630*)this;
    Load_533170(fd, a2);
    byte_4e = 0x50;
    sub_4BE980(fd, &field_251, 1);
    sub_4BE980(fd, &build_218, 4);
    sub_4BE980(fd, &field_24C, 4);
    sub_4BE980(fd, &s->f250, 1);
    sub_4BE980(fd, &s->f1ac, 1);
    sub_4BE980(fd, &s->f1b0, 4);
    sub_4BE980(fd, &s->f1d8, 4);
    sub_4BE980(fd, &field_1F0, 4);
    sub_4BE980(fd, &field_1F4, 4);
    sub_4BE980(fd, &rallySet_1FC, 4);
    sub_4BE980(fd, &rallyX_200, 4);
    sub_4BE980(fd, &rallyY_204, 4);
    sub_4BE980(fd, &s->f208, 4);
    sub_4BE980(fd, &field_20C, 4);
    sub_4BE980(fd, &s->f210, 2);
    sub_4BE980(fd, &field_21D, 1);
    if (g_6611fc >= 10.54f)
        sub_4BE980(fd, &s->f220, 4);
    int id;
    sub_4BE980(fd, &id, 4);
    if (id == -1)
        field_1c4 = 0;
    else
        field_1c4 = (TRIBE_Building_Object*)(id + 1);
    int i;
    for (i = 0; i < 4; i++) {
        sub_4BE980(fd, &id, 4);
        if (id == -1)
            table[i] = 0;
        else
            table[i] = (int*)(id + 1);
    }
    actions_1B8 = this->Make_407F50();
    action_list_1bc = (T406170*)this->Make_407F50();
    acts_1E8 = (Acts531120*)this->Make_407F50();
    sub_4BE980(fd, &s->f1b5, 1);
    ((List52D630*)actions_1B8)->Load_4057F0(fd);
    ((List52D630*)action_list_1bc)->Load_4057F0(fd);
    sub_4BE980(fd, &carriedCap_1E0, 2);
    if (carriedCap_1E0 > 0) {
        id_1DC = (short*)sub_5F8FF0(carriedCap_1E0, 4);
        for (short k = 0; k < carriedCap_1E0; k++) {
            sub_4BE980(fd, &id_1DC[k * 2], 2);
            sub_4BE980(fd, &id_1DC[k * 2 + 1], 2);
        }
    }
    sub_4BE980(fd, &carriedCount_1E2, 2);
    sub_4BE980(fd, &carriedTotal_1E4, 2);
    sub_4BE980(fd, &field_1E6, 1);
    ((List52D630*)acts_1E8)->Load_4057F0(fd);
    if (master_08->id_10 == 0x114) {
        Group52D2E0* g = ((World52D2E0*)owner_0c->world_8c)->group_2a0;
        if (g)
            group_214 = g->AddHead_499D90(this);
    }
    if (g_6611fc == 10.64f) {
        int n = 0;
        int skip;
        sub_4BE980(fd, &n, 4);
        for (i = 0; i < n; i++)
            sub_4BE980(fd, &skip, 4);
        Vec52D630 old;
        sub_4BE980(fd, &old, 12);
        sub_4BE980(fd, &old, 12);
    }
    if (g_6611fc >= 10.65f) {
        sub_4BE980(fd, field_224, 12);
        sub_4BE980(fd, field_224, 12);
        sub_4BE980(fd, &field_23C, 4);
        sub_4BE980(fd, &field_240, 4);
    }
    if (g_6611fc >= 10.65f)
        sub_4BE980(fd, &field_244, 4);
    else
        field_244 = 0;
    if (g_6611fc >= 10.67f)
        sub_4BE980(fd, &field_248, 1);
    else
        field_248 = (char)0xff;
    unsigned char flag;
    if (g_6611fc >= 11.43f)
        sub_4BE980(fd, &flag, 1);
    else
        flag = 0;
    M_532C60(flag);
    return 1;
}
#undef VO531120
#undef VS531120
#undef V16_531120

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
#define VP5350A0(n) virtual void vp_##n();
#ifndef MATCHED_NATIVE
#define AI535EE0(cls, sz, ctor) class cls { public: ctor; char pad_00[sz]; };
#endif
#define V_AT(n) virtual void va_##n();
MATCH_FUNC(0x52DA70)
void TRIBE_Building_Object::M_52DA70()
{
    for (int i = 0; i < 3; i++) {
        unsigned char* u = (unsigned char*)master_08;
        if (u[0x90 + i] >= 4 && *(short*)(u + 0x72 + i * 2) >= 0)
            owner_0C->Vt_78(*(short*)(u + 0x72 + i * 2), -*(float*)(u + 0x78 + i * 4), 0);
    }
    if (attribute_type_held_4c == 4) {
        owner_0C->Vt_78(4, -attribute_amount_held_44, 0);
        ((Vt52DA70*)this)->Set_88(-1, 0);
    }
}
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
#define VP5350A0(n) virtual void vp_##n();
#ifndef MATCHED_NATIVE
#define AI535EE0(cls, sz, ctor) class cls { public: ctor; char pad_00[sz]; };
#endif
#define V_AT(n) virtual void va_##n();
// 0x52DB00 — vtable +0x380: notify the owner of the three attribute ids.
// WIP: original drives three parallel pointers (edi index, ebp +0x72, esi
// +0x78) and re-reads [this+8] each iteration; ours uses i<3 with a cached
// unit base. Tried: array fields, pointer loop, re-read unit.
MATCH_FUNC(0x52DB00)
void TRIBE_Building_Object::NotifyAttrs_52DB00()
{
    for (int i = 0; i < 3; i++) {
        unsigned char* u = (unsigned char*)master_08;
        if (u[0x90 + i] >= 4 && *(short*)(u + 0x72 + i * 2) >= 0)
            owner_0C->Vt_78(*(short*)(u + 0x72 + i * 2), *(float*)(u + 0x78 + i * 4), 0);
    }
}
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
#define VP5350A0(n) virtual void vp_##n();
#ifndef MATCHED_NATIVE
#define AI535EE0(cls, sz, ctor) class cls { public: ctor; char pad_00[sz]; };
#endif
#define V_AT(n) virtual void va_##n();
// 0x52DB60 — vtable +0x37C when alive, base 0x408030, then drop the
// map-cell registration (owner +0x90, 0x45DAB0).
MATCH_FUNC(0x52DB60)
void TRIBE_Building_Object::Kill_52DB60()
{
#ifndef MATCHED_NATIVE
    if (object_state_48 == 2)
        this->Slot_37C();
    RGE_Action_Object::Kill_408030();
    ((Map52F480*)owner_0c->field_90)->Remove_45DAB0(this);
    field_254 = 0;
#endif
}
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
#define VP5350A0(n) virtual void vp_##n();
#ifndef MATCHED_NATIVE
#define AI535EE0(cls, sz, ctor) class cls { public: ctor; char pad_00[sz]; };
#endif
#define V_AT(n) virtual void va_##n();
MATCH_FUNC(0x52DBA0)
char TRIBE_Building_Object::M_52DBA0(float a1)
{
    Master627428* m = (Master627428*)master_08;
    int hp = m->hp_2a;
    float fhp = (float)hp;
    a1 = fhp * a1 / m->f17e;
    if (a1 + hp_30 > fhp)
        a1 = fhp - hp_30;
    if (((T59F980Owner*)owner_0c)->M_59F980(m->f10, a1 / (hp + hp), 0))
        return this->Repair_536B20(a1);
    return 2;
}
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
#define VP5350A0(n) virtual void vp_##n();
#ifndef MATCHED_NATIVE
#define AI535EE0(cls, sz, ctor) class cls { public: ctor; char pad_00[sz]; };
#endif
#define V_AT(n) virtual void va_##n();
// 0x52DC20 — vtable +0x370 repair override: walls/gates (0x33/0x36) repair
// directly; a linked part (+0x1C4) forwards to its parent, otherwise the
// four +0x1C8 parts are repaired too, then the payer pays for the hit
// points actually restored (2 = cannot afford).
MATCH_FUNC(0x52DC20)
char TRIBE_Building_Object::Repair_52DC20(float amount, Own536B20* payer, int a3)
{
    Master627428* m = (Master627428*)master_08;
    short c = m->class_16;
    if (c == 0x33 || c == 0x36)
        return Repair_536BE0(amount, payer, a3);
    int id = m->f10;
    if (a3 && field_1c4)
        return field_1c4->Slot_370(amount, payer, 1);
    for (int i = 0; i < 4; i++)
        if (table[i])
            ((TRIBE_Combat_Object*)table[i])->Slot_370(amount, payer, 0);
    int hp = master_08->hit_points_2a;
    float fhp = (float)hp;
    if (amount + hp_30 > fhp)
        amount = fhp - hp_30;
    if (payer->CanMake_59F980(id, amount / (hp + hp), 1))
        return Repair_536BE0(amount, payer, 1);
    return 2;
}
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
#define VP5350A0(n) virtual void vp_##n();
#ifndef MATCHED_NATIVE
#define AI535EE0(cls, sz, ctor) class cls { public: ctor; char pad_00[sz]; };
#endif
#define V_AT(n) virtual void va_##n();
#define M52DD40 ((Master52DD40*)master_08)
#define O52DD40 ((OwnF52DD40*)owner_0c)
#define VO52DD40 ((Own52DD40*)owner_0c)
MATCH_FUNC(0x52DD40)
void TRIBE_Building_Object::SetState_52DD40(unsigned char st)
{
#ifndef MATCHED_NATIVE
    char built = 0;
    char died = 0;
    for (int i = 0; i < 4; i++)
        if (table[i])
            ((RGE_Action_Object*)table[i])->SetState_52AC50(st);
    if (object_state_48 == 0 && st >= 2)
        owner_0c->Count_4AEB80(M52DD40->f10, 1);
    if (object_state_48 == 0 && st > 0)
        Unfound_52F510();
    if (st == 0 && M52DD40->b1c0)
        Connect_52F210(1);
    if (object_state_48 == 0 && st == 2) {
        built = 1;
        build_218 = (float)M52DD40->build_17e;
        this->Slot_380();
        if (!field_251) {
            field_251 = 1;
            this->Unexplore_F4(owner_0c, 1, -1, 0);
            this->Explore_F0(owner_0c, 0, -1, 0);
        }
        this->SetGraphic_52A380(M52DD40->f18);
        if (!M52DD40->b1c0 && M52DD40->class_16 != 0x33 && M52DD40->class_16 != 0x36)
            facet_35 = M52DD40->b1c2;
        ((Spr52DD40*)sprite_list_18)->Vt_1C(sprite_10, ((Ext52DD40*)this)->f21c);
        if (M52DD40->b1c0)
            Connect_52F210(1);
        if (M52DD40->type_1c6 > -1) {
            g_object_manager_66db74->Remove_49BBB0(this);
            if (tile_1c && !field_1c4) {
                int x0 = (int)(world_x_38 - M52DD40->f34);
                int y0 = (int)(world_y_3c - M52DD40->f38);
                int x1 = (int)(M52DD40->f34 + world_x_38 - g_61c950);
                int y1 = (int)(M52DD40->f38 + world_y_3c - g_61c950);
                O52DD40->world_8c->map_34->Place_47CB80(x0, y0, x1, y1);
            }
            O52DD40->types_74[M52DD40->type_1c6]->Make_1C(owner_0C, world_x_38, world_y_3c, world_z_40);
            ((Ext52DD40*)this)->f7c = 1;
        }
        if (M52DD40->f1c8 > -1)
            M_531470((char)M52DD40->f1c8);
        short tech = M52DD40->tech_1cc;
        if (tech > -1)
            O52DD40->tech_102c->Research_5904DD(tech);
        if (!g_664544) {
            if (M52DD40->sound_1b8 && O52DD40->id_9c == O52DD40->world_8c->f94)
                M52DD40->sound_1b8->Play_51FF10(1, 0, 0, -1, -1);
            if (M52DD40->class_16 != 0x33 && !field_1c4 && M52DD40->type_1c6 == -1)
                g_game_6645c4->Notify_40(0x69, O52DD40->id_9c, M52DD40->f10, id_04, 0);
        }
        VO52DD40->Vt_164(this, field_24C);
        Master52DD40* m = M52DD40;
        int sum = 0;
        for (int k = 0; k < 3; k++)
            if (m->cost_16c[k].type >= 0 && m->cost_16c[k].flag == 1)
                sum += m->cost_16c[k].amount;
        if (M52DD40->f10 == 0x52)
            O52DD40->site_1674->AddSite_5397F0(6, (float)O52DD40->id_9c, 0, 0);
        if (M52DD40->f10 == 0x114)
            O52DD40->site_1674->AddSite_5397F0(4, (float)O52DD40->id_9c, 0, 0);
        if (M52DD40->f10 == 0x68)
            VO52DD40->Vt_78(0x34, 1.0f, 0);
        if (M52DD40->f10 == 0x114) {
            VO52DD40->Vt_78(0x2a, 1.0f, 0);
            VO52DD40->Vt_78(0xae, 1.0f, 0);
        }
        if (M52DD40->f10 == 0x52) {
            VO52DD40->Vt_78(0x86, 1.0f, 0);
            VO52DD40->Vt_78(0xad, 1.0f, 0);
        }
        if (M52DD40->f10 == 0x52 || M52DD40->f10 == 0x114) {
            VO52DD40->Vt_78(0xb8, (float)sum, 0);
        } else if (!field_1c4 && M52DD40->type_1c6 == -1) {
            float f = (float)sum;
            VO52DD40->Vt_78(0x62, f, 0);
            VO52DD40->Vt_78(0xa5, f, 0);
        }
    } else if (st == 3 && object_state_48 == 2) {
        died = 1;
        this->Slot_37C();
        O52DD40->cells_90->Remove_45DAB0(this);
        field_254 = 0;
        if (tile_1c && !field_1c4) {
            int x0 = (int)(world_x_38 - M52DD40->f34);
            int y0 = (int)(world_y_3c - M52DD40->f38);
            int x1 = (int)(M52DD40->f34 + world_x_38 - g_61c950);
            int y1 = (int)(M52DD40->f38 + world_y_3c - g_61c950);
            O52DD40->world_8c->map_34->Place_47CB80(x0, y0, x1, y1);
        }
        if (M52DD40->f10 == 0x68) {
            VO52DD40->Vt_78(0x34, -1.0f, 0);
            if (O52DD40->res_a8->fd0 < g_61C584)
                VO52DD40->Vt_74(0x34, 0);
        }
        if (M52DD40->f10 == 0x114) {
            VO52DD40->Vt_78(0x2a, -1.0f, 0);
            if (O52DD40->res_a8->fa8 < g_61C584)
                VO52DD40->Vt_74(0x2a, 0);
        }
        if (M52DD40->f10 == 0x52) {
            VO52DD40->Vt_78(0x86, -1.0f, 0);
            if (O52DD40->res_a8->f218 < g_61C584)
                VO52DD40->Vt_74(0x86, 0);
        }
        if (M52DD40->f1c8 == 0x1c)
            M_531470(1);
    }
    SetState_533B00(st);
    if (died) {
        if (!O52DD40->count_78->M_49A920(M52DD40->f10, -1.0f, -1.0f, 1, 2, 0)) {
            short tech = M52DD40->tech_1cc;
            if (tech > -1)
                O52DD40->tech_102c->ClearStatus_5903E6(tech);
        }
    }
    if (built && M52DD40->b1c4)
        this->Kill_408030();
#endif
}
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
#define VP5350A0(n) virtual void vp_##n();
#ifndef MATCHED_NATIVE
#define AI535EE0(cls, sz, ctor) class cls { public: ctor; char pad_00[sz]; };
#endif
#define V_AT(n) virtual void va_##n();
MATCH_FUNC(0x52E380)
void TRIBE_Building_Object::Relink_52E380()
{
#ifndef MATCHED_NATIVE
    RGE_Action_Object::Relink_407FB0();
    if (g_game_6645c4->Get9D8_421790()) {
        if (field_1c4) {
            int id = (int)field_1c4 - 1;
            field_1c4 = (TRIBE_Building_Object*)GetObject_529B40(id);
            if (master_08->cls_16 != 0x27)
                ((Map52F480*)owner_0c->field_90)->Remove_45DAB0(this);
        }
        for (int i = 0; i < 4; i++) {
            if (table[i])
                table[i] = (int*)GetObject_529B40((int)table[i] - 1);
        }
    }
    ((T4058C0Target*)actions_1B8)->Clear_405860();
    ((T4058C0Target*)action_list_1bc)->Clear_405860();
    ((T4058C0Target*)acts_1E8)->Clear_405860();
#endif
}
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
#define VP5350A0(n) virtual void vp_##n();
#ifndef MATCHED_NATIVE
#define AI535EE0(cls, sz, ctor) class cls { public: ctor; char pad_00[sz]; };
#endif
#define V_AT(n) virtual void va_##n();
#define M52E420 ((Master52E420*)master_08)
MATCH_FUNC(0x52E420)
char TRIBE_Building_Object::Update_52E420()
{
    if (field_249) {
        if (goto_sleep_flag_4b) {
            goto_sleep_flag_4b = 0;
            sleep_flag_49 = 1;
            owner_0C->Vt_114(this, 0, dopple_flag_4a, owner_node_58);
            owner_node_58 = owner_0C->Vt_110(this, 1, dopple_flag_4a);
        }
        return 0;
    }
    if (M52E420->class_16 == 0x1b || M52E420->f10 == 0x46) {
        if (object_state_48 == 0) {
            short build = M52E420->build_17e;
            if (build > 0 && sprite_list_18 && sprite_10) {
                short frames = sprite_10->count_5e;
                short f = (unsigned char)(int)(frames * build_218 / build);
                if (f < frames && f != ((Spr52E420*)sprite_list_18)->Frame_04(sprite_10)) {
                    ((Spr52E420*)sprite_list_18)->SetFrame_1C(sprite_10, f);
                    int x0 = (int)(world_x_38 - M52E420->f34 - g_61c598);
                    int y0 = (int)(world_y_3c - M52E420->f38 - g_61c598);
                    int x1 = (int)(M52E420->f34 + world_x_38);
                    int y1 = (int)(M52E420->f38 + world_y_3c);
                    owner_0c->world_8c->map_34->Fill_47C740(x0, y0, x1, y1, 0);
                }
            }
        }
        if (M52E420->build_17e <= build_218)
            this->SetState_52AC50(2);
        return this->Update_5336C0();
    }
    if (field_1c4 && (unsigned char)field_1c4->object_state_48 >= 7)
        field_1c4 = 0;
    for (int i = 0; i < 4; i++)
        if (table[i] && (unsigned char)((TRIBE_Building_Object*)table[i])->object_state_48 >= 7)
            table[i] = 0;
    if (M52E420->class_16 == 0x27)
        this->M_531BF0();
    switch ((unsigned char)object_state_48) {
    case 0: {
        short build = M52E420->build_17e;
        if (build > 0) {
            if (M52E420->class_16 == 0x1b) {
                if (sprite_list_18 && sprite_10) {
                    short frames = sprite_10->count_5e;
                    short f = (unsigned char)(int)(frames * build_218 / build);
                    if (f < frames && f != ((Spr52E420*)sprite_list_18)->Frame_04(sprite_10)) {
                        ((Spr52E420*)sprite_list_18)->SetFrame_1C(sprite_10, f);
                        int x0 = (int)(world_x_38 - M52E420->f34 - g_61c598);
                        int y0 = (int)(world_y_3c - M52E420->f38 - g_61c598);
                        int x1 = (int)(M52E420->f34 + world_x_38);
                        int y1 = (int)(M52E420->f38 + world_y_3c);
                        owner_0c->world_8c->map_34->Fill_47C740(x0, y0, x1, y1, 0);
                    }
                }
            } else if (M52E420->f10 == 0x32) {
                unsigned char n = (unsigned char)(int)(build_218 * 3.0f / build);
                if (n > 2)
                    n = 2;
                M_531470(n + 0x1d);
            } else {
                short icons = sprite_10->count_60;
                unsigned char n = (unsigned char)(int)(icons * build_218 / build);
                if ((short)n < icons && n != facet_35) {
                    facet_35 = n;
                    int x0 = (int)(world_x_38 - M52E420->f34 - g_61c598);
                    int y0 = (int)(world_y_3c - M52E420->f38 - g_61c598);
                    int x1 = (int)(M52E420->f34 + world_x_38);
                    int y1 = (int)(M52E420->f38 + world_y_3c);
                    owner_0c->world_8c->map_34->Fill_47C740(x0, y0, x1, y1, 0);
                }
            }
        }
        if (M52E420->build_17e <= build_218)
            this->SetState_52AC50(2);
        break;
    }
    case 2: {
        int k;
        if (M52E420->hp_2a * 0.2f >= hp_30 && objects_24) {
            for (k = objects_24->count_4 - 1; k >= 0; k--)
                M_530460(((RGE_Action_Object**)objects_24->data_0)[k], -1.0f, -1.0f);
            for (k = objects_24->count_4 - 1; k >= 0; k--) {
                RGE_Action_Object* u = ((RGE_Action_Object**)objects_24->data_0)[k];
                u->M_52AF30();
                u->Kill_408030();
            }
        }
        int ticks = (unsigned int)(owner_0c->world_8c->world_time_10 - ((Ext52D630*)this)->f1d8) / 1000;
        if (ticks > 0) {
            ((Ext52D630*)this)->f1d8 += ticks * 1000;
            if (field_68 > 0)
                field_68--;
            if (M52E420->f10 == 0x68 && !owner_0c->b_a2) {
                float v = (float)(field_1F0 + field_1F4 * 2) * ticks * 0.25f;
                owner_0C->Vt_78(3, v, 1);
                owner_0C->Vt_78(0x64, v, 1);
            }
            for (k = Cnt52E420(objects_24) - 1; k >= 0; k--) {
                RGE_Action_Object* u = ((RGE_Action_Object**)objects_24->data_0)[k];
                if (u->master_08->type_04 == 0x46 && ((TRIBE_Combat_Object*)u)->field_180 > 0) {
                    if (((TRIBE_Combat_Object*)u)->field_180 <= 1) {
                        if (u->AI_52BDA0())
                            ((AI530460*)u->AI_52BDA0())->Vt_54(1);
                        M_530460(u, -1.0f, -1.0f);
                    } else {
                        ((TRIBE_Combat_Object*)u)->field_180--;
                    }
                }
            }
            if (objects_24 && objects_24->count_4 > 0) {
                int heal = M52E420->heal_204 > 0.0f ? 1 : 0;
                for (int j = 0; j < objects_24->count_4; j++) {
                    RGE_Action_Object* u = ((RGE_Action_Object**)objects_24->data_0)[j];
                    if (heal && u->master_08->hit_points_2a > u->hp_30)
                        u->Heal_94(M52E420->heal_204);
                }
            }
        }
        break;
    }
    }
    char r = this->Update_5336C0();
    if ((unsigned char)object_state_48 > 2) {
        if (((List52E420*)actions_1B8)->f8)
            ((List52E420*)actions_1B8)->Clear_4058C0();
        if (((List52E420*)action_list_1bc)->f8)
            action_list_1bc->Clear_4058C0();
        DrainCarried_531050();
        return r;
    }
    ((Ext52D630*)this)->f1b5 = ((List52E420*)actions_1B8)->Purge_546180();
    ((List52E420*)action_list_1bc)->Purge_546180();
    StatusCheck_531120();
    return r;
}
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
#undef M52E420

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
#define VP5350A0(n) virtual void vp_##n();
#ifndef MATCHED_NATIVE
#define AI535EE0(cls, sz, ctor) class cls { public: ctor; char pad_00[sz]; };
#endif
#define V_AT(n) virtual void va_##n();
// 0x52EA20 — vtable +0xF0: reveal around this object. The `!(..) ? 1 : a4`
// ternary gives the original's `mov eax,1; je` (an if/assign keeps x in edi).
MATCH_FUNC(0x52EA20)
void TRIBE_Building_Object::Reveal_52EA20(void* p, char area, int a3, int a4)
{
    if (field_251) {
        RGE_Master_Static_Object* u = master_08;
        int x = !((int)(u->radius_y_38 + u->radius_x_34) & 1) ? 1 : a4;
        if (g_740960)
            x = 0;
        ((T52ExploreCall*)this)->Explore_52AFE0(p, area, a3, x);
    } else {
        ((T52ExploreCall*)this)->Explore_52AFE0(p, 1, a3, a4);
    }
}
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
#define VP5350A0(n) virtual void vp_##n();
#ifndef MATCHED_NATIVE
#define AI535EE0(cls, sz, ctor) class cls { public: ctor; char pad_00[sz]; };
#endif
#define V_AT(n) virtual void va_##n();
// 0x52EA90 — vtable +0xF4: drop this object's visibility.
MATCH_FUNC(0x52EA90)
void TRIBE_Building_Object::Unreveal_52EA90(void* p, char area, int a3, int a4)
{
    int x;
    if (field_251) {
        RGE_Master_Static_Object* u = master_08;
        x = !((int)(u->radius_y_38 + u->radius_x_34) & 1) ? 1 : a4;
        if (g_740960)
            x = 0;
    } else {
        x = a4;
    }
    ((T52ExploreCall*)this)->Unexplore_52B110(p, area, a3, x);
}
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
#define VP5350A0(n) virtual void vp_##n();
#ifndef MATCHED_NATIVE
#define AI535EE0(cls, sz, ctor) class cls { public: ctor; char pad_00[sz]; };
#endif
#define V_AT(n) virtual void va_##n();
MATCH_FUNC(0x52EAF0)
void TRIBE_Building_Object::Save_52EAF0(int fd)
{
    Save52EAF0* s = (Save52EAF0*)this;
    Save_533570(fd);
    sub_4BEBD0(fd, &s->f251, 1);
    sub_4BEBD0(fd, &s->f218, 4);
    sub_4BEBD0(fd, &s->f24c, 4);
    sub_4BEBD0(fd, &s->f250, 1);
    sub_4BEBD0(fd, &s->f1ac, 1);
    sub_4BEBD0(fd, &s->f1b0, 4);
    sub_4BEBD0(fd, &s->f1d8, 4);
    sub_4BEBD0(fd, &s->f1f0, 4);
    sub_4BEBD0(fd, &s->f1f4, 4);
    sub_4BEBD0(fd, &s->f1fc, 4);
    sub_4BEBD0(fd, &s->f200, 4);
    sub_4BEBD0(fd, &s->f204, 4);
    sub_4BEBD0(fd, &s->f208, 4);
    sub_4BEBD0(fd, &s->f20c, 4);
    sub_4BEBD0(fd, &s->f210, 2);
    sub_4BEBD0(fd, &s->f21d, 1);
    sub_4BEBD0(fd, &s->f220, 4);
    int id;
    if (!s->link_1c4)
        id = -1;
    else
        id = s->link_1c4->id_04;
    sub_4BEBD0(fd, &id, 4);
    for (int i = 0; i < 4; i++) {
        if (!s->link_1c8[i])
            id = -1;
        else
            id = s->link_1c8[i]->id_04;
        sub_4BEBD0(fd, &id, 4);
    }
    sub_4BEBD0(fd, &s->f1b5, 1);
    s->list_1b8->Save_405880(fd);
    s->list_1bc->Save_405880(fd);
    sub_4BEBD0(fd, &s->n_1e0, 2);
    if (s->n_1e0 > 0) {
        for (short k = 0; k < s->n_1e0; k++) {
            sub_4BEBD0(fd, &id_1DC[k * 2], 2);
            sub_4BEBD0(fd, &id_1DC[k * 2 + 1], 2);
        }
    }
    sub_4BEBD0(fd, &s->f1e2, 2);
    sub_4BEBD0(fd, &s->f1e4, 2);
    sub_4BEBD0(fd, &s->f1e6, 1);
    s->list_1e8->Save_405880(fd);
    sub_4BEBD0(fd, s->f224, 12);
    sub_4BEBD0(fd, s->f224, 12);
    sub_4BEBD0(fd, &s->f23c, 4);
    sub_4BEBD0(fd, &s->f240, 4);
    sub_4BEBD0(fd, &s->f244, 4);
    sub_4BEBD0(fd, &s->f248, 1);
    sub_4BEBD0(fd, &s->f249, 1);
}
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
#define VP5350A0(n) virtual void vp_##n();
#ifndef MATCHED_NATIVE
#define AI535EE0(cls, sz, ctor) class cls { public: ctor; char pad_00[sz]; };
#endif
#define V_AT(n) virtual void va_##n();
MATCH_FUNC(0x52EDA0)
void TRIBE_Building_Object::SetOwner_52EDA0(Owner531120* p)
{
    int i;
    if (object_state_48 == 2) {
        for (i = 0; i < 3; i++) {
            if (master_08->resource_mode_90[i] >= 4
                && master_08->resource_type_72[i] >= 0)
                owner_0C->Vt_78(master_08->resource_type_72[i],
                                -master_08->resource_amount_78[i], 0);
        }
        if (attribute_type_held_4c == 4)
            owner_0C->Vt_78(4, -attribute_amount_held_44, 0);
    }
    if (object_state_48 == 0)
        this->Unexplore_F4((RGE_Player*)(owner_0C), 1, -1, 0);
    acts_130->Clear_4058C0();
    ((Clr52EDA0*)actions_1B8)->Clear_4058C0();
    action_list_1bc->Clear_4058C0();
    DrainCarried_531050();
    if (field_249)
        owner_0C->obs_94->Remove_436FC0(this);
    SetOwner_534580(p);
    if (field_249)
        p->obs_94->Add_436F10(this);
    if (object_state_48 == 0)
        this->Explore_F0((RGE_Player*)(owner_0C), 1, -1, 0);
    if (object_state_48 == 2) {
        short t = ((Master52EDA0*)master_08)->type_1c6;
        if (t > -1)
            ((Type52EDA0*)owner_0C->types_74[t])->Vt_1C(owner_0C, world_x_38, world_y_3c, world_z_40);
        short tech = ((Master52EDA0*)master_08)->tech_1cc;
        if (tech > -1)
            ((Own52EDA0*)owner_0c)->tech_102c->Research_5904DD(tech);
        if (object_state_48 == 2) {
            for (i = 0; i < 3; i++) {
                if (master_08->resource_mode_90[i] >= 4
                    && master_08->resource_type_72[i] >= 0)
                    owner_0C->Vt_78(master_08->resource_type_72[i],
                                    master_08->resource_amount_78[i], 0);
            }
            if (attribute_type_held_4c == 4)
                owner_0C->Vt_78(4, attribute_amount_held_44, 0);
        }
    }
    int n;
    if (!objects_24)
        n = 0;
    else
        n = objects_24->count_4;
    for (i = n - 1; i >= 0; i--)
        M_530460((RGE_Action_Object*)((void**)objects_24->data_0)[i], -1.0f, -1.0f);
    for (i = Cnt52EDA0(objects_24) - 1; i >= 0; i--) {
        AttachUnit627428* u = (AttachUnit627428*)((void**)objects_24->data_0)[i];
        u->VE4();
        u->V70();
    }
}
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
#define VP5350A0(n) virtual void vp_##n();
#ifndef MATCHED_NATIVE
#define AI535EE0(cls, sz, ctor) class cls { public: ctor; char pad_00[sz]; };
#endif
#define V_AT(n) virtual void va_##n();
// 0x52EFF0 — vtable +0x50: id 0x11 casts the float value to the +0x35 byte,
// otherwise dispatch both args to 0x5339E0.
MATCH_FUNC(0x52EFF0)
void TRIBE_Building_Object::SetHp_52EFF0(float v, char id)
{
    if (id != 0x11) {
        M_5339E0(*(int*)&v, id);
        return;
    }
    facet_35 = (char)(int)v;
}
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

#define VO531120(n) virtual void vo_##n();
#define VS531120(n) virtual void vs_##n();
#define V16_531120(p) VS531120(p##0) VS531120(p##1) VS531120(p##2) VS531120(p##3) VS531120(p##4) VS531120(p##5) VS531120(p##6) VS531120(p##7) VS531120(p##8) VS531120(p##9) VS531120(p##a) VS531120(p##b) VS531120(p##c) VS531120(p##d) VS531120(p##e) VS531120(p##f)
MATCH_FUNC(0x52F020)
void TRIBE_Building_Object::M_52F020(int a1)
{
    this->M_533A60(a1);
}
#undef VO531120
#undef VS531120
#undef V16_531120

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
#ifndef MATCHED_NATIVE
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x52F030)
int TRIBE_Building_Object::Neighbours_52F030(TRIBE_Building_Object** out)
{
    RGE_Map* map = ((RGE_Game_World*)owner_0C->map_8c)->map_34;
    int x = (int)world_x_38;
    int y = (int)world_y_3c;
    short maxx = map->width - 1;
    short maxy = map->height - 1;
    short nx = 0;
    short ny = 0;
    int count = 0;
    for (int i = 0; i < 8; i++) {
        out[i] = 0;
        switch (i) {
        case 0: nx = x; ny = y - 1; break;
        case 1: nx = x; ny = y + 1; break;
        case 2: nx = x - 1; ny = y; break;
        case 3: nx = x + 1; ny = y; break;
        case 4: nx = x - 1; ny = y - 1; break;
        case 5: nx = x + 1; ny = y - 1; break;
        case 6: nx = x - 1; ny = y + 1; break;
        case 7: nx = x + 1; ny = y + 1; break;
        }
        if (nx < 0 || nx > maxx || ny < 0 || ny > maxy)
            continue;
        M6213Unit* o = map->Nearest_4829F0((M6213List*)&map->rows[ny][nx], master_08->id_10, -1.0f, -1.0f, 0, 0, 0);
        if (!o) {
            Master627428* m = (Master627428*)master_08;
            if (m->f10 == 0x75)
                o = map->Find_482B60((M6213List*)&map->rows[ny][nx], 0x27);
            else if (m->class_16 == 0x27)
                o = map->Nearest_4829F0((M6213List*)&map->rows[ny][nx], 0x75, -1.0f, -1.0f, 0, 0, 0);
            else
                continue;
            if (!o)
                continue;
        }
        if ((void*)o->owner == (void*)owner_0c) {
            out[i] = (TRIBE_Building_Object*)o;
            count++;
        }
    }
    return count;
}
#endif
#endif
#undef VO531120
#undef VS531120
#undef V16_531120
#undef VS627428
#undef VS10_627428
#undef VF52F
#undef VF52F16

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
#ifndef MATCHED_NATIVE
// 0x52F210 — wall/gate facing from the connected neighbours (N+S -> 1,
// W+E -> 0, NW+SE -> 3, NE+SW -> 4, else 2); with `recurse`, refresh the
// neighbours too.
MATCH_FUNC(0x52F210)
void TRIBE_Building_Object::Connect_52F210(int recurse)
{
    TRIBE_Building_Object* n[8];
    if (!sprite_10)
        return;
    Neighbours_52F030(n);
    if (master_08->cls_16 != 0x27) {
        this->SyncFacing_48CE80();
        if (n[0] && n[1] && !n[2] && !n[3])
            SetFacing_52C200(1);
        else if (n[2] && n[3] && !n[0] && !n[1])
            SetFacing_52C200(0);
        else if (n[4] && n[7] && !n[5] && !n[6])
            SetFacing_52C200(3);
        else if (n[5] && n[6] && !n[4] && !n[7])
            SetFacing_52C200(4);
        else
            SetFacing_52C200(2);
    }
    if (recurse) {
        for (int i = 0; i < 8; i++)
            if (n[i])
                n[i]->Connect_52F210(0);
    }
}
#endif
#undef VO531120
#undef VS531120
#undef V16_531120
#undef VS627428
#undef VS10_627428
#undef VF52F
#undef VF52F16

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
#ifndef MATCHED_NATIVE
// 0x52F300 — remember the facing (+0x34) in +0x1B4, flag +0x1A4, then 0x52F320.
MATCH_FUNC(0x52F300)
void TRIBE_Building_Object::SaveFacing_52F300()
{
    char f = curr_damage_percent_34;
    field_1A4 = 1;
    facing_1B4 = f;
    Cancel_52F320();
}
#endif
#undef VO531120
#undef VS531120
#undef V16_531120
#undef VS627428
#undef VS10_627428
#undef VF52F
#undef VF52F16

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
#ifndef MATCHED_NATIVE
// W7-6: `frac = 0` as the else arm (18 -> 8 lines): the block now sits after
// the compute block; the original puts it after the +0x21D block (a goto to an
// `if (0) { zero: ...; goto back; }` after it lays out the same as the else).
// W10: nested ifs with two `frac = 0` else arms (13), an inline helper with an
// early `return 0` (43): no.
WIP_FUNC(0x52F320)
void TRIBE_Building_Object::Cancel_52F320()
{
    float frac;
    SetSleep_52C190(0);
    if (selected_36 & 1)
        owner_0C->SelectRemove_4AD860(this);
    if ((unsigned char)object_state_48 < 2 && hp_30 >= 1.0f) {
        float t = (float)((Master627428*)master_08)->f17e;
        frac = (t - build_218) / t;
        if (frac > 1.0f)
            frac = 1.0f;
    } else
        frac = 0.0f;
    if (field_21D && hp_30 > 0.0f)
        frac = 1.0f;
    if (frac > 0.0f) {
        for (int i = 0; i < 3; i++) {
            short type = ((Master627428*)master_08)->cost[i].type;
            if (type >= 0 && ((Master627428*)master_08)->cost[i].flag)
                owner_0C->Vt_78(type, ((Master627428*)master_08)->cost[i].amount * frac, 0);
        }
    }
    if (field_249)
        M_532C60(0);
    hp_30 = 0.0f;
    if ((unsigned char)object_state_48 < 2 && field_21D)
        this->Kill_408030();
    ((Vt52F320Owner*)owner_0c)->Notify_160(6, -1, 0, world_x_38, world_y_3c, field_24C, -1);
}
#endif
#undef VO531120
#undef VS531120
#undef V16_531120
#undef VS627428
#undef VS10_627428
#undef VF52F
#undef VF52F16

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
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x52F480)
void C_vt627428_52F480::Found_52F480()
{
    if (!field_195 && field_218 == g_61C584 && !field_21d) {
        Log_168(&g_655c58);
        g_object_manager_66db74->Remove_49BBB0(this);
        field_08 = field_08->Clone_20();
        field_195 = 1;
        field_08->f3c = 0;
        field_08->f93 = 0;
        ((Map52F480*)field_0c->field_90)->Remove_45DAB0(this);
        field_254 = 0;
        field_21d = 1;
    }
}
#endif
#undef VO531120
#undef VS531120
#undef V16_531120
#undef VS627428
#undef VS10_627428
#undef VF52F
#undef VF52F16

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
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x52F510)
void C_vt627428_52F480::Unfound_52F510()
{
    if (field_195 && field_21d) {
        int id = field_08->f10;
        if (field_08)
            delete (KindDel52F510*)field_08;
        field_08 = ((Kind52F480**)field_0c->masters_74)[id];
        field_195 = 0;
        field_21d = 0;
        short k = field_08->f16;
        if (k != 0x33 && k != 0x36 && (!field_1c4 || k == 0x27)) {
            int y = (int)field_3c;
            int x = (int)field_38;
            field_254 = ((Map52F480*)field_0c->field_90)->Add_45DA00(this, &g_77227c[y][x]);
        }
        g_object_manager_66db74->Add_49B660(this);
        field_114 = field_0c->world_8c->world_time_10;
    }
}
#endif
#undef VO531120
#undef VS531120
#undef V16_531120
#undef VS627428
#undef VS10_627428
#undef VF52F
#undef VF52F16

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
MATCH_FUNC(0x52F5D0)
char TRIBE_Building_Object::M_52F5D0(float amt)
{
    for (int i = 0; i < 4; i++)
        if (table[i])
            ((TRIBE_Building_Object*)table[i])->M_52F5D0(amt);
    if (object_state_48 || hp_30 < g_61c598)
        return 1;
    if (field_21D) {
        Unfound_52F510();
        M_531960();
    }
    Master627428* m = (Master627428*)master_08;
    float maxv = (float)m->f17e;
    if (amt + build_218 > maxv)
        amt = maxv - build_218;
    if (maxv < g_61c598)
        hp_30 = (float)m->hp_2a;
    else
        hp_30 += (float)m->hp_2a * amt / maxv;
    if ((float)m->hp_2a < hp_30)
        hp_30 = (float)m->hp_2a;
    build_218 += amt;
    if (build_218 >= (float)m->f17e) {
        this->SetState_52AC50(2);
        return 1;
    }
    return 0;
}
#undef VO531120
#undef VS531120
#undef V16_531120
#undef VS627428
#undef VS10_627428
#undef VF52F
#undef VF52F16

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
MATCH_FUNC(0x52F700)
int TRIBE_Building_Object::Vt_52F700(short* a, short* b, short* c, char* d, int e)
{
    Obj406170* o = action_list_1bc->M_406170();
    if (o) {
        *b = -1;
        *c = 0;
        short id = o->id_4;
        *a = id;
        if (id == 0x67) {
            o->Progress_54AFA0(b, c, 0, 0);
            return 1;
        }
    }
    if (owner_0C->F_48F970() && M_531380(b, c)) {
        *a = 0x66;
        if (d)
            *d = 0;
        return 1;
    }
    return M_537B60(a, b, c, 0, 0);
}
#undef VO531120
#undef VS531120
#undef V16_531120
#undef VS627428
#undef VS10_627428
#undef VF52F
#undef VF52F16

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
#define VP5350A0(n) virtual void vp_##n();
#ifndef MATCHED_NATIVE
#define AI535EE0(cls, sz, ctor) class cls { public: ctor; char pad_00[sz]; };
#endif
#define V_AT(n) virtual void va_##n();
// 0x52F7A0 — percent complete: 100 unless under construction (state 0)
// with a nonzero build time (+0x17E).
MATCH_FUNC(0x52F7A0)
short TRIBE_Building_Object::PercentDone_52F7A0()
{
    if (object_state_48)
        return 100;
    short t = ((Master627428*)master_08)->f17e;
    if (!t)
        return 100;
    return (short)(build_218 / t * 100.0f);
}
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
#define VP5350A0(n) virtual void vp_##n();
#ifndef MATCHED_NATIVE
#define AI535EE0(cls, sz, ctor) class cls { public: ctor; char pad_00[sz]; };
#endif
#define V_AT(n) virtual void va_##n();
// 0x52F7F0 — vtable +0x60: when the target matches the type's id set the
// +0x40 slot, copy via 0x533A80, then bump 0x52F210 when +0x1C0 is set.
MATCH_FUNC(0x52F7F0)
void TRIBE_Building_Object::Retype_52F7F0(void* src)
{
    Master627428* m = (Master627428*)master_08;
    if (sprite_10 == ((void*)m->field_1bc)) {
        int a = *(int*)((char*)src + 0x1bc);
        this->SetGraphic_52A380(a);
    }
    ((T533A80Call*)this)->SetType_533A80(src);
    if (((Master627428*)master_08)->field_1c0)
        Connect_52F210(1);
}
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
#define VP5350A0(n) virtual void vp_##n();
#ifndef MATCHED_NATIVE
#define AI535EE0(cls, sz, ctor) class cls { public: ctor; char pad_00[sz]; };
#endif
#define V_AT(n) virtual void va_##n();
// 0x52F840 — vtable +0x2F4: facing sync unless the subtype excludes it.
MATCH_FUNC(0x52F840)
void TRIBE_Building_Object::M_52F840()
{
    if (master_08->cls_16 == 0x1b)
        return;
    ((T48CE80Call*)this)->Sync_48CE80();
}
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
#define VP5350A0(n) virtual void vp_##n();
#ifndef MATCHED_NATIVE
#define AI535EE0(cls, sz, ctor) class cls { public: ctor; char pad_00[sz]; };
#endif
#define V_AT(n) virtual void va_##n();
// 0x52F850 — vtable +0x80: type id 0x46 with a target cycles the target's
// next animation frame through the +0x18 sprite slots, then base 0x48E940.
MATCH_FUNC(0x52F850)
void TRIBE_Building_Object::Turn_52F850(int a1)
{
    if (master_08->id_10 == 0x46 && sprite_10) {
        short n = ((T52F850Sprite*)sprite_list_18)->GetNext(sprite_10) + 1;
        if (n >= sprite_10->count_5e)
            n = 0;
        ((T52F850Sprite*)sprite_list_18)->Set(sprite_10, n);
    }
    ((T48E940Call*)this)->M_48E940(a1);
}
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
MATCH_FUNC(0x52F8A0)
void TRIBE_Building_Object::Damage_52F8A0(int a1, int a2, float a3, Owner531120* a4, RGE_Combat_Object* a5, int a6)
{
    float old = hp_30;
    if (field_249)
        M_532C60(0);
    if (a6 && field_1c4) {
        ((Vt52F8A0Fwd*)field_1c4)->Damage_78(a1, a2, a3, a4, a5, 1);
        return;
    }
    if (hp_30 <= g_61C584)
        return;
    ((RGE_Combat_Object*)this)->Damage_4355E0(a1, a2, a3, a4, a5, 1);
    if (old - hp_30 < 1.0)
        hp_30 = old - g_61c598;
    int n = owner_0C->id_9c;
    if (n > 0 && hp_30 < 1.0) {
        if (master_08->id_10 == 0x52)
            a4->f1674->AddSite_5397F0(7, (float)n, 0, 0);
        if (master_08->id_10 == 0x114)
            a4->f1674->AddSite_5397F0(5, (float)owner_0C->id_9c, 0, 0);
        if (!field_1c4) {
            short id = master_08->id_10;
            if (id != 0x48 && id != 0x75 && id != 0x9b) {
                float sum = g_61C584;
                for (int i = 0; i < 3; i++) {
                    if (((Master627428*)master_08)->cost[i].type >= 0 && ((Master627428*)master_08)->cost[i].flag == 1)
                        sum += ((Master627428*)master_08)->cost[i].amount;
                }
                if (!IS_SET_52F8A0(id)) {
                    a4->Vt_78(0x2b, 1.0f, 0);
                    a4->Vt_78(0xaa, sum, 0);
                    owner_0C->Vt_78(0x98, sum, 0);
                    owner_0C->Vt_78(0x9b, 1.0f, 0);
                } else {
                    a4->Vt_78(0x14, 1.0f, 0);
                    a4->Vt_78(0xaa, sum, 0);
                    owner_0C->Vt_78(0x9a, 1.0f, 0);
                    owner_0C->Vt_78(0x98, sum, 0);
                }
                switch (owner_0C->id_9c) {
#define C1(k, a, b) case k: \
                    if (!IS_SET_52F8A0(((Master627428*)master_08)->f10)) a4->Vt_78(a, 1.0f, 0); \
                    else a4->Vt_78(b, 1.0f, 0); \
                    break;
                C1(1, 0x76, 0x45) C1(2, 0x77, 0x46) C1(3, 0x78, 0x47) C1(4, 0x79, 0x48)
                C1(5, 0x7a, 0x49) C1(6, 0x7b, 0x4a) C1(7, 0x7c, 0x4b) C1(8, 0x7d, 0x4c)
#undef C1
                }
                switch (a4->id_9c) {
#define C2(k, a, b) case k: \
                    if (!IS_SET_52F8A0(((Master627428*)master_08)->f10)) owner_0C->Vt_78(a, 1.0f, 0); \
                    else owner_0C->Vt_78(b, 1.0f, 0); \
                    break;
                C2(1, 0x90, 0x88) C2(2, 0x91, 0x89) C2(3, 0x92, 0x8a) C2(4, 0x93, 0x8b)
                C2(5, 0x94, 0x8c) C2(6, 0x95, 0x8d) C2(7, 0x96, 0x8e) C2(8, 0x97, 0x8f)
#undef C2
                }
                a4->Vt_78(0xac, sum, 0);
                owner_0C->Vt_78(0x99, sum, 0);
                switch (owner_0C->id_9c) {
#define C3(k, a, b) case k: \
                    if (!IS_SET_52F8A0(((Master627428*)master_08)->f10)) a4->Vt_78(a, sum, 0); \
                    else a4->Vt_78(b, sum, 0); \
                    break;
                C3(1, 0x7e, 0x6e) C3(2, 0x7f, 0x6f) C3(3, 0x80, 0x70) C3(4, 0x81, 0x71)
                C3(5, 0x82, 0x72) C3(6, 0x83, 0x73) C3(7, 0x84, 0x74) C3(8, 0x85, 0x75)
#undef C3
                }
            }
        }
    }
    field_68 = 0x3c;
    for (int i = 0; i < 4; i++)
        if (table[i])
            ((TRIBE_Building_Object*)table[i])->hp_30 = hp_30;
}
#undef VO531120
#undef VS531120
#undef V16_531120
#undef VS627428
#undef VS10_627428
#undef VF52F
#undef VF52F16
#undef IS_SET_52F8A0

#define VO531120(n) virtual void vo_##n();
#define VS531120(n) virtual void vs_##n();
#define V16_531120(p) VS531120(p##0) VS531120(p##1) VS531120(p##2) VS531120(p##3) VS531120(p##4) VS531120(p##5) VS531120(p##6) VS531120(p##7) VS531120(p##8) VS531120(p##9) VS531120(p##a) VS531120(p##b) VS531120(p##c) VS531120(p##d) VS531120(p##e) VS531120(p##f)
#define VS627428(n) virtual void vs_##n();
#define VS10_627428(p) VS627428(p##0) VS627428(p##1) VS627428(p##2) VS627428(p##3) VS627428(p##4) \
    VS627428(p##5) VS627428(p##6) VS627428(p##7) VS627428(p##8) VS627428(p##9)
// 0x530360 — count a1: class-4 adds +0x1C0, kind-0x46 with +0x180 adds
// +0x1F8, class-0x2A with the owner busy flag adds +0x1F0 and +1.0 to the
// resource's +0x1C float.
MATCH_FUNC(0x530360)
void TRIBE_Building_Object::Attach_530360(TRIBE_Building_Object* a1)
{
    this->Attach_537510(a1);
    if (a1->master_08->cls_16 == 4)
        field_1C0++;
    if (a1->master_08->type_04 == 0x46 && a1->field_180 != 0)
        field_1F8++;
    if (a1->master_08->cls_16 == 0x2a) {
        Owner531120* o = owner_0C;
        if (o->fA1) {
            field_1F0++;
            float t = o->res_a8->f[0x1c / 4];
            t += g_61c598;
            o->res_a8->f[0x1c / 4] = t;
        }
    }
}
#undef VO531120
#undef VS531120
#undef V16_531120
#undef VS627428
#undef VS10_627428

#define VO531120(n) virtual void vo_##n();
#define VS531120(n) virtual void vs_##n();
#define V16_531120(p) VS531120(p##0) VS531120(p##1) VS531120(p##2) VS531120(p##3) VS531120(p##4) VS531120(p##5) VS531120(p##6) VS531120(p##7) VS531120(p##8) VS531120(p##9) VS531120(p##a) VS531120(p##b) VS531120(p##c) VS531120(p##d) VS531120(p##e) VS531120(p##f)
#define VS627428(n) virtual void vs_##n();
#define VS10_627428(p) VS627428(p##0) VS627428(p##1) VS627428(p##2) VS627428(p##3) VS627428(p##4) \
    VS627428(p##5) VS627428(p##6) VS627428(p##7) VS627428(p##8) VS627428(p##9)
// 0x5303E0 — the subtract counterpart of 0x530360.
MATCH_FUNC(0x5303E0)
void TRIBE_Building_Object::Detach_5303E0(TRIBE_Building_Object* a1)
{
    this->Detach_537590(a1);
    if (a1->master_08->cls_16 == 4)
        field_1C0--;
    if (a1->master_08->type_04 == 0x46 && a1->field_180 != 0)
        field_1F8--;
    if (a1->master_08->cls_16 == 0x2a) {
        Owner531120* o = owner_0C;
        if (o->fA1) {
            field_1F0--;
            float t = o->res_a8->f[0x1c / 4];
            t -= g_61c598;
            o->res_a8->f[0x1c / 4] = t;
        }
    }
}
#undef VO531120
#undef VS531120
#undef V16_531120
#undef VS627428
#undef VS10_627428

#define VO531120(n) virtual void vo_##n();
#define VS531120(n) virtual void vs_##n();
#define V16_531120(p) VS531120(p##0) VS531120(p##1) VS531120(p##2) VS531120(p##3) VS531120(p##4) VS531120(p##5) VS531120(p##6) VS531120(p##7) VS531120(p##8) VS531120(p##9) VS531120(p##a) VS531120(p##b) VS531120(p##c) VS531120(p##d) VS531120(p##e) VS531120(p##f)
#define VS627428(n) virtual void vs_##n();
#define VS10_627428(p) VS627428(p##0) VS627428(p##1) VS627428(p##2) VS627428(p##3) VS627428(p##4) \
    VS627428(p##5) VS627428(p##6) VS627428(p##7) VS627428(p##8) VS627428(p##9)
MATCH_FUNC(0x530460)
int TRIBE_Building_Object::M_530460(RGE_Action_Object* u, float x, float y)
{
    float ox = x;
    float oy = y;
    if (FindSpot_532030((T532C10Proto*)u->master_08, &ox, &oy)) {
        M_5306A0();
        u->SetPos_52B820(ox, oy, world_z_40);
        u->M_52AF30();
        u->SetLocation_48CF00(ox, oy, world_z_40);
        if (x == -1.0f) {
            if (rallySet_1FC && field_20C != id_04) {
                x = rallyX_200;
                y = rallyY_204;
                if (field_20C != -1) {
                    RGE_Action_Object* t = ((RGE_Game_World*)owner_0C->map_8c)->GetObject_5EA420(field_20C);
                    if (t) {
                        ((AI530460*)u->AI_52BDA0())->M_416D20();
                        u->SetByte_48E330(1);
                        if (t->master_08->type_04 == 0x50
                            && ((Master530460*)u->master_08)->f8->Vt_04(u, ((Master530460*)u->master_08), t, x, y, 0, 3, 0)) {
                            u->Order_408370(t, x, y, 0, 0, 3);
                            return 1;
                        }
                        u->OrderTask_408060(t, x, y, 0);
                        return 1;
                    }
                }
            }
        }
        if (x != -1.0f && y != -1.0f) {
            if (u->AI_52BDA0())
                ((AI530460*)u->AI_52BDA0())->M_416D20();
            u->SetByte_48E330(1);
            u->OrderTask_408060(0, x, y, 0);
            return 1;
        }
        if (u->AI_52BDA0()) {
            ((AI530460*)u->AI_52BDA0())->Vt_54(1);
            ((AI530460*)u->AI_52BDA0())->M_416D20();
            unsigned char st = ((AI530460*)u->AI_52BDA0())->stance_169;
            u->AI_52BDA0()->SetStance_4174A0(st);
        }
        return 1;
    }
    return 0;
}
#undef VO531120
#undef VS531120
#undef V16_531120
#undef VS627428
#undef VS10_627428

#define VO531120(n) virtual void vo_##n();
#define VS531120(n) virtual void vs_##n();
#define V16_531120(p) VS531120(p##0) VS531120(p##1) VS531120(p##2) VS531120(p##3) VS531120(p##4) VS531120(p##5) VS531120(p##6) VS531120(p##7) VS531120(p##8) VS531120(p##9) VS531120(p##a) VS531120(p##b) VS531120(p##c) VS531120(p##d) VS531120(p##e) VS531120(p##f)
#define VS627428(n) virtual void vs_##n();
#define VS10_627428(p) VS627428(p##0) VS627428(p##1) VS627428(p##2) VS627428(p##3) VS627428(p##4) \
    VS627428(p##5) VS627428(p##6) VS627428(p##7) VS627428(p##8) VS627428(p##9)
MATCH_FUNC(0x5306A0)
void TRIBE_Building_Object::M_5306A0()
{
    int volume;
    int pan;
    if (SoundPos_52C240(&pan, &volume)) {
        T5306A0Outer* o = ((T5306A0Outer*)((RGE_Game_World*)owner_0C->map_8c)->sounds_3c);
        RGE_Sound* s = o->snd_65C;
        if (s != 0)
            s->Play_51FF10(1, pan, volume, -1, -1);
    }
}
#undef VO531120
#undef VS531120
#undef V16_531120
#undef VS627428
#undef VS10_627428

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
#define VP5350A0(n) virtual void vp_##n();
#ifndef MATCHED_NATIVE
#define AI535EE0(cls, sz, ctor) class cls { public: ctor; char pad_00[sz]; };
#endif
#define V_AT(n) virtual void va_##n();
// 0x5306F0 — vtable +0x9C: unload attached units whose owner is a1 (0x530460)
// and redraw the ones still in a building. Re-reading +0x24 each iteration and
// the 0x52EDA0 count helper give the original's list/register shape.
MATCH_FUNC(0x5306F0)
void TRIBE_Building_Object::M_5306F0(int a1, int a2)
{
    this->LeaveBuilding_5370E0(a1, a2);
    if ((unsigned char)a2) {
        for (int i = Cnt52EDA0(objects_24) - 1; i >= 0; i--) {
            AttachUnit627428* p = (AttachUnit627428*)((void**)objects_24->data_0)[i];
            if (p->f0c->id_9c == a1) {
                M_530460((RGE_Action_Object*)p, -1.0f, -1.0f);
                if (p->f20) {
                    p->VE4();
                    p->V70();
                }
            }
        }
    }
}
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
#define VP5350A0(n) virtual void vp_##n();
#ifndef MATCHED_NATIVE
#define AI535EE0(cls, sz, ctor) class cls { public: ctor; char pad_00[sz]; };
#endif
#define V_AT(n) virtual void va_##n();
// W10: typed cost[i] with .type read twice (no r local) gives the original
// loop shape; computing t directly from g_game_6645c4 while keeping the local w for
// Make_1c's first arg stops the list_4c[0] CSE and gives the original reload.
MATCH_FUNC(0x530770)
void TRIBE_Building_Object::Corpse_530770()
{
    short id = *(short*)((char*)master_08 + 0x20c);
    if (id != -1 && !field_1A4) {
        RGE_Game_World* w = g_game_6645c4->world_41C;
        T530770Type* t = ((T530770Type**)g_game_6645c4->world_41C->players_4c[0]->masters_74)[id];
        if (t) {
            g_object_74098c = t->Make_1c(w->players_4c[0], world_x_38, world_y_3c, world_z_40);
            if (g_object_74098c) {
                short total = 0;
                for (int i = 0; i < 3; i++) {
                    if (((Master627428*)master_08)->cost[i].type != -1 && ((Master627428*)master_08)->cost[i].amount > 0) {
                        int k = GroupId_536FF0(((Master627428*)master_08)->cost[i].type);
                        if (k != -1) {
                            short v = (short)(((Master627428*)master_08)->cost[i].amount * 0.3f + 0.5f);
                            total += v;
                            ((TRIBE_Combat_Object*)g_object_74098c)->carried_170[k] = v;
                        }
                    }
                }
                if (total > 0) {
                    g_object_74098c->Set_52B330(12, (float)total);
                    ((TRIBE_Combat_Object*)g_object_74098c)->Slot_360();
                    ((T538140Call*)this)->M_538140();
                    return;
                }
                g_object_74098c->Kill_408030();
            }
        }
    }
    ((T538140Call*)this)->M_538140();
}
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
#define VP5350A0(n) virtual void vp_##n();
#ifndef MATCHED_NATIVE
#define AI535EE0(cls, sz, ctor) class cls { public: ctor; char pad_00[sz]; };
#endif
#define V_AT(n) virtual void va_##n();
MATCH_FUNC(0x5308A0)
float TRIBE_Building_Object::SetLocation_5308A0(float a1, float a2, float a3)
{
    if (tile_1c != 0 && field_1c4 == 0) {
        ((RGE_Game_World*)owner_0C->map_8c)->map_34->Place_47CB80(
            (int)(world_x_38 - master_08->radius_x_34),
            (int)(world_y_3c - master_08->radius_y_38),
            (int)(world_x_38 + master_08->radius_x_34 - g_61c950),
            (int)(master_08->radius_y_38 + world_y_3c - g_61c950));
    }
    float r = ((T436D50Call*)this)->M_436D50(a1, a2, a3);
    if (tile_1c != 0 && field_1c4 == 0) {
        int cx = (int)world_x_38;
        int cy = (int)world_y_3c;
        int x0 = (int)(world_x_38 - master_08->radius_x_34);
        int y0 = (int)(world_y_3c - master_08->radius_y_38);
        int x1 = (int)(world_x_38 + master_08->radius_x_34 - g_61c950);
        int y1 = (int)(master_08->radius_y_38 + world_y_3c - g_61c950);
        ((RGE_Game_World*)owner_0C->map_8c)->map_34->Place_47C990(cx, cy, x0, y0, x1, y1);
        field_160 = (char)((RGE_Game_World*)owner_0C->map_8c)->map_34->AddExtent_47CDF0(cx, cy, x0, y0, x1, y1);
        field_161 = (char)((master_08->radius_y_38 + master_08->radius_x_34) * 0.5f + g_61c588);
    }
    return r;
}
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

#define VO531120(n) virtual void vo_##n();
#define VS531120(n) virtual void vs_##n();
#define V16_531120(p) VS531120(p##0) VS531120(p##1) VS531120(p##2) VS531120(p##3) VS531120(p##4) VS531120(p##5) VS531120(p##6) VS531120(p##7) VS531120(p##8) VS531120(p##9) VS531120(p##a) VS531120(p##b) VS531120(p##c) VS531120(p##d) VS531120(p##e) VS531120(p##f)
MATCH_FUNC(0x530A20)
char TRIBE_Building_Object::Research_530A20(int tech, int a2)
{
    T530A20Act* a = new T530A20Act(this, tech, a2);
    if (a) {
        ((RGE_Action_List*)action_list_1bc)->Clear_4058C0();
        ((RGE_Action_List*)action_list_1bc)->Prepend_405F00(a);
        return 1;
    }
    return 0;
}
#undef VO531120
#undef VS531120
#undef V16_531120

#define VO531120(n) virtual void vo_##n();
#define VS531120(n) virtual void vs_##n();
#define V16_531120(p) VS531120(p##0) VS531120(p##1) VS531120(p##2) VS531120(p##3) VS531120(p##4) VS531120(p##5) VS531120(p##6) VS531120(p##7) VS531120(p##8) VS531120(p##9) VS531120(p##a) VS531120(p##b) VS531120(p##c) VS531120(p##d) VS531120(p##e) VS531120(p##f)
MATCH_FUNC(0x530AC0)
void TRIBE_Building_Object::M_530AC0()
{
    M_537150();
}
#undef VO531120
#undef VS531120
#undef V16_531120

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
#define VP5350A0(n) virtual void vp_##n();
#ifndef MATCHED_NATIVE
#define AI535EE0(cls, sz, ctor) class cls { public: ctor; char pad_00[sz]; };
#endif
#define V_AT(n) virtual void va_##n();
// 0x530AD0 — add `amt` of resource `type` to the carried list at +0x1DC
// (capacity +0x1E0, count +0x1E2, total +0x1E4, capped at 15).
// Copy loop SIB order ([index+base]): a named field pointer `pp` with
// id 8 (3 dead pads) keys the load below the index temp (SIB rule).
MATCH_FUNC(0x530AD0)
void TRIBE_Building_Object::AddCarried_530AD0(short type, short amt)
{
    if (carriedTotal_1E4 >= 15) {
        g_game_6645c4->Notify_40(0x84, owner_0C->id_9c, type, 0, 0);
        return;
    }
    if (carriedTotal_1E4 + amt > 15)
        amt = 15 - carriedTotal_1E4;
    if (!((Own530AD0*)owner_0c)->M_59F980(type, (float)amt, 1)) {
        do {
            if (amt <= 1)
                return;
            amt--;
        } while (!((Own530AD0*)owner_0c)->M_59F980(type, (float)amt, 1));
    }
    owner_0C->Vt_78(0x50, owner_0C->Sum_5A5AD0(type) * amt, 0);
    if (carriedCount_1E2 > 0 && ((Pair627428*)id_1DC)[carriedCount_1E2 - 1].type == type) {
        ((Pair627428*)id_1DC)[carriedCount_1E2 - 1].amount += amt;
        carriedTotal_1E4 += amt;
    } else {
        if (carriedCount_1E2 == carriedCap_1E0) {
            Pair627428* p = (Pair627428*)sub_5F8FF0(carriedCap_1E0 + 10, 4);
            if (!p)
                return;
            if (id_1DC) {
                int pad0 = 0, pad1 = 0, pad2 = 0;
                Pair627428** pp = (Pair627428**)&id_1DC;
                for (short i = 0; i < carriedCap_1E0; i++) {
                    p[i].type = (*pp)[i].type;
                    p[i].amount = (*pp)[i].amount;
                }
                sub_5F90B0(id_1DC);
            }
            carriedCap_1E0 += 10;
            id_1DC = (short*)p;
        }
        ((Pair627428*)id_1DC)[carriedCount_1E2].type = type;
        ((Pair627428*)id_1DC)[carriedCount_1E2].amount = amt;
        carriedTotal_1E4 += amt;
        carriedCount_1E2++;
    }
    carriedChanges_1EC++;
}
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

#define VO531120(n) virtual void vo_##n();
#define VS531120(n) virtual void vs_##n();
#define V16_531120(p) VS531120(p##0) VS531120(p##1) VS531120(p##2) VS531120(p##3) VS531120(p##4) VS531120(p##5) VS531120(p##6) VS531120(p##7) VS531120(p##8) VS531120(p##9) VS531120(p##a) VS531120(p##b) VS531120(p##c) VS531120(p##d) VS531120(p##e) VS531120(p##f)
#define VS627428(n) virtual void vs_##n();
#define VS10_627428(p) VS627428(p##0) VS627428(p##1) VS627428(p##2) VS627428(p##3) VS627428(p##4) \
    VS627428(p##5) VS627428(p##6) VS627428(p##7) VS627428(p##8) VS627428(p##9)
MATCH_FUNC(0x530CA0)
void TRIBE_Building_Object::DropCarried_530CA0(short type, short amt)
{
    short count = carriedCount_1E2;
    if (count == 0)
        return;
    int i;
    for (i = count - 1; i >= 0; i--) {
        if (((P530FA0*)id_1DC)[i].type == type)
            goto found;
    }
    return;
found:
    if (amt > ((P530FA0*)id_1DC)[i].amount)
        amt = ((P530FA0*)id_1DC)[i].amount;
    int n = amt;
    if (n > 0) {
        for (int c = n; c != 0; c--)
            ((T530CA0Owner*)owner_0c)->AddCost_59FA00(type);
    }
    owner_0C->Vt_78(0x50,
        -(owner_0C->Sum_5A5AD0(type) * n), 0);
    ((P530FA0*)id_1DC)[i].amount -= amt;
    unsigned char change = this->carriedChanges_1EC;
    this->carriedTotal_1E4 -= amt;
    change++;
    this->carriedChanges_1EC = change;
    if (((P530FA0*)id_1DC)[i].amount > 0)
        return;
    carriedCount_1E2--;
    for (short k = i; k < carriedCount_1E2; k++) {
        ((P530FA0*)id_1DC)[k].type = ((P530FA0*)id_1DC)[k + 1].type;
        ((P530FA0*)id_1DC)[k].amount = ((P530FA0*)id_1DC)[k + 1].amount;
    }
    if (i == 0) {
        if (field_1EE != -1) {
            g_game_6645c4->Notify_40(0x7d, owner_0C->id_9c, field_1EE, 0, 0);
            field_1EE = -1;
        }
        acts_1E8->Clear_4058C0();
    }
}
#undef VO531120
#undef VS531120
#undef V16_531120
#undef VS627428
#undef VS10_627428

#define VO531120(n) virtual void vo_##n();
#define VS531120(n) virtual void vs_##n();
#define V16_531120(p) VS531120(p##0) VS531120(p##1) VS531120(p##2) VS531120(p##3) VS531120(p##4) VS531120(p##5) VS531120(p##6) VS531120(p##7) VS531120(p##8) VS531120(p##9) VS531120(p##a) VS531120(p##b) VS531120(p##c) VS531120(p##d) VS531120(p##e) VS531120(p##f)
#define VS627428(n) virtual void vs_##n();
#define VS10_627428(p) VS627428(p##0) VS627428(p##1) VS627428(p##2) VS627428(p##3) VS627428(p##4) \
    VS627428(p##5) VS627428(p##6) VS627428(p##7) VS627428(p##8) VS627428(p##9)
// 0x530E00 — drop one unit of the carried item at flat index `index`
// (walking the {type, amount} pairs, same loop shape as 0x530F40), as
// 0x530CA0 with a count of one.
MATCH_FUNC(0x530E00)
void TRIBE_Building_Object::DropCarriedAt_530E00(int index)
{
    short count = carriedCount_1E2;
    if (count == 0)
        return;
    int k = 0;
    int j = 0;
    int n = 0;
    for (;;) {
        for (;;) {
            if (index == k)
                goto found;
            n++;
            if (n < id_1DC[j * 2 + 1])
                goto next;
            break;
        }
        j++;
        if (j >= count)
            return;
        n = 0;
    next:
        k++;
    }
found:
    short type = ((P530FA0*)id_1DC)[j].type;
    ((T530CA0Owner*)owner_0c)->AddCost_59FA00(type);
    owner_0C->Vt_78(0x50, -owner_0C->Sum_5A5AD0(type), 0);
    ((P530FA0*)id_1DC)[j].amount--;
    unsigned char change = this->carriedChanges_1EC;
    this->carriedTotal_1E4 -= 1;
    change++;
    this->carriedChanges_1EC = change;
    if (((P530FA0*)id_1DC)[j].amount <= 0) {
        carriedCount_1E2--;
        for (short m = j; m < carriedCount_1E2; m++) {
            ((P530FA0*)id_1DC)[m].type = ((P530FA0*)id_1DC)[m + 1].type;
            ((P530FA0*)id_1DC)[m].amount = ((P530FA0*)id_1DC)[m + 1].amount;
        }
    }
    if (index == 0) {
        if (field_1EE != -1) {
            g_game_6645c4->Notify_40(0x7d, owner_0C->id_9c, field_1EE, 0, 0);
            field_1EE = -1;
        }
        acts_1E8->Clear_4058C0();
    }
}
#undef VO531120
#undef VS531120
#undef V16_531120
#undef VS627428
#undef VS10_627428

#define VO531120(n) virtual void vo_##n();
#define VS531120(n) virtual void vs_##n();
#define V16_531120(p) VS531120(p##0) VS531120(p##1) VS531120(p##2) VS531120(p##3) VS531120(p##4) VS531120(p##5) VS531120(p##6) VS531120(p##7) VS531120(p##8) VS531120(p##9) VS531120(p##a) VS531120(p##b) VS531120(p##c) VS531120(p##d) VS531120(p##e) VS531120(p##f)
#define VS627428(n) virtual void vs_##n();
#define VS10_627428(p) VS627428(p##0) VS627428(p##1) VS627428(p##2) VS627428(p##3) VS627428(p##4) \
    VS627428(p##5) VS627428(p##6) VS627428(p##7) VS627428(p##8) VS627428(p##9)
// 0x530F40 — return the resource type at item index a1 by walking the
// +0x1DC {type, amount} pairs; -1 when out of range.
// The nested for(;;) pair with `goto next` to the shared k++ keeps the
// original's top-tested, non-strength-reduced walk (a single loop rotates).
MATCH_FUNC(0x530F40)
short TRIBE_Building_Object::CarriedType_530F40(int a1)
{
    short count = carriedCount_1E2;
    if (count == 0)
        return -1;
    int k = 0;
    int j = 0;
    int n = 0;
    for (;;) {
        for (;;) {
            if (a1 == k)
                return id_1DC[j * 2];
            n++;
            if (n < id_1DC[j * 2 + 1])
                goto next;
            break;
        }
        j++;
        if (j >= count)
            return -1;
        n = 0;
    next:
        k++;
    }
}
#undef VO531120
#undef VS531120
#undef V16_531120
#undef VS627428
#undef VS10_627428

#define VO531120(n) virtual void vo_##n();
#define VS531120(n) virtual void vs_##n();
#define V16_531120(p) VS531120(p##0) VS531120(p##1) VS531120(p##2) VS531120(p##3) VS531120(p##4) VS531120(p##5) VS531120(p##6) VS531120(p##7) VS531120(p##8) VS531120(p##9) VS531120(p##a) VS531120(p##b) VS531120(p##c) VS531120(p##d) VS531120(p##e) VS531120(p##f)
#define VS627428(n) virtual void vs_##n();
#define VS10_627428(p) VS627428(p##0) VS627428(p##1) VS627428(p##2) VS627428(p##3) VS627428(p##4) \
    VS627428(p##5) VS627428(p##6) VS627428(p##7) VS627428(p##8) VS627428(p##9)
MATCH_FUNC(0x530FA0)
void TRIBE_Building_Object::DropFirstCarried_530FA0()
{
    if (carriedCount_1E2 == 0)
        return;
    owner_0C->Vt_78(
        0x50, -owner_0C->Sum_5A5AD0(((P530FA0*)id_1DC)->type), 0);
    ((P530FA0*)id_1DC)->amount--;
    unsigned char change = this->carriedChanges_1EC;
    this->carriedTotal_1E4 -= 1;
    change++;
    this->carriedChanges_1EC = change;
    if (((P530FA0*)id_1DC)->amount > 0)
        return;
    carriedCount_1E2--;
    for (int i = 0; i < carriedCount_1E2; i++) {
        ((P530FA0*)id_1DC)[i].type = ((P530FA0*)id_1DC)[i + 1].type;
        ((P530FA0*)id_1DC)[i].amount = ((P530FA0*)id_1DC)[i + 1].amount;
    }
}
#undef VO531120
#undef VS531120
#undef V16_531120
#undef VS627428
#undef VS10_627428

#define VO531120(n) virtual void vo_##n();
#define VS531120(n) virtual void vs_##n();
#define V16_531120(p) VS531120(p##0) VS531120(p##1) VS531120(p##2) VS531120(p##3) VS531120(p##4) VS531120(p##5) VS531120(p##6) VS531120(p##7) VS531120(p##8) VS531120(p##9) VS531120(p##a) VS531120(p##b) VS531120(p##c) VS531120(p##d) VS531120(p##e) VS531120(p##f)
#define VS627428(n) virtual void vs_##n();
#define VS10_627428(p) VS627428(p##0) VS627428(p##1) VS627428(p##2) VS627428(p##3) VS627428(p##4) \
    VS627428(p##5) VS627428(p##6) VS627428(p##7) VS627428(p##8) VS627428(p##9)
MATCH_FUNC(0x531050)
void TRIBE_Building_Object::DrainCarried_531050()
{
    for (int i = 0; i < carriedCount_1E2; i++) {
        int type = ((P530FA0*)id_1DC)[i].type;
        int amount = ((P530FA0*)id_1DC)[i].amount;
        if (amount > 0) {
            for (int n = amount; n != 0; n--)
                ((T531050Owner*)owner_0c)->AddCost_59FA00(type);
        }
        owner_0C->Vt_78(0x50,
            -owner_0C->Sum_5A5AD0(type) * amount, 0);
    }
    if (field_1EE != -1) {
        g_game_6645c4->Notify_40(0x7d, owner_0C->id_9c, field_1EE, 0, 0);
        field_1EE = -1;
    }
    carriedCount_1E2 = 0;
    acts_1E8->Clear_4058C0();
    unsigned char change = this->carriedChanges_1EC;
    this->carriedTotal_1E4 = 0;
    change++;
    this->carriedChanges_1EC = change;
}
#undef VO531120
#undef VS531120
#undef V16_531120
#undef VS627428
#undef VS10_627428

#define VO531120(n) virtual void vo_##n();
#define VS531120(n) virtual void vs_##n();
#define V16_531120(p) VS531120(p##0) VS531120(p##1) VS531120(p##2) VS531120(p##3) VS531120(p##4) VS531120(p##5) VS531120(p##6) VS531120(p##7) VS531120(p##8) VS531120(p##9) VS531120(p##a) VS531120(p##b) VS531120(p##c) VS531120(p##d) VS531120(p##e) VS531120(p##f)
// Per-tick resource/garrison status check: raise or clear the 0x7c/0x7d
// notifications, or queue a 0x546850 action on the action list at +0x1E8.
MATCH_FUNC(0x531120)
void TRIBE_Building_Object::StatusCheck_531120()
{
    short a, c, b;
    if (!field_1E6 || !carriedCount_1E2)
        return;
    if (this->Slot_36C(&a, &b, &c, 0, 0)) {
        if ((a == 0x66 && !owner_0C->F_48F970()) || a == 0x67 || a == 0x7b || a == 0x7c || a == 0x7d) {
            field_1ED = 1;
            return;
        }
    }
    field_1ED = 0;
    if (acts_1E8->f8 == 0) {
        float r = owner_0C->Sum_5A5AD0(*id_1DC);
        Res531120* res = owner_0C->res_a8;
        short mode;
        if (res->f[0x2c / 4] + res->f[0x144 / 4] + r > res->f[0x80 / 4])
            mode = 0x20;
        else if (res->f[0x10 / 4] - res->f[0x144 / 4] - r < g_61C584)
            mode = 4;
        else
            mode = -1;
        if (mode != -1) {
            if (owner_0C->F_48F970()) {
                DrainCarried_531050();
                return;
            }
            if (field_1EE == mode)
                return;
            if (field_1EE != -1)
                g_game_6645c4->Notify_40(0x7d, owner_0C->id_9c, field_1EE, 0, 0);
            field_1EE = mode;
            g_game_6645c4->Notify_40(0x7c, owner_0C->id_9c, mode, 0, 0);
            return;
        }
        if (field_1EE != -1) {
            g_game_6645c4->Notify_40(0x7d, owner_0C->id_9c, field_1EE, 0, 0);
            field_1EE = -1;
        }
        Act531120* n = new Act531120(this, *id_1DC, -1, 0);
        if (n)
            acts_1E8->Prepend_405F00(n);
    }
    char s = acts_1E8->State_10();
    if (s == 3 || s == 2 || s == 1) {
        acts_1E8->PopFront_405FD0();
        DropFirstCarried_530FA0();
    }
}
#undef VO531120
#undef VS531120
#undef V16_531120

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
#define VP5350A0(n) virtual void vp_##n();
#ifndef MATCHED_NATIVE
#define AI535EE0(cls, sz, ctor) class cls { public: ctor; char pad_00[sz]; };
#endif
#define V_AT(n) virtual void va_##n();
MATCH_FUNC(0x531380)
int TRIBE_Building_Object::M_531380(short* b, short* c)
{
    *b = -1;
    *c = 0;
    Obj531380* o = (Obj531380*)((T406170*)acts_1E8)->M_406170();
    if (o && o->id_4 == 0x66) {
        o->Progress_547130(b, c, 0, 0);
        return 1;
    }
    if (carriedCount_1E2 > 0) {
        *b = *id_1DC;
        *c = 0;
        return 1;
    }
    return 0;
}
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
// 0x531400 — travel factor: 534700(a1) then scale by this's +0x1F4/+0x1F0
// and, when a1's master is kind 0x50, by a1's +0x1F4/+0x1F0.
MATCH_FUNC(0x531400)
float TRIBE_Building_Object::TravelFactor_531400(TRIBE_Building_Object* a1)
{
    float t = this->TravelFactor_534700(a1);
    if (field_1F4 > 0)
        t *= g_623e70;
    else if (field_1F0 > 0)
        t *= g_621494;
    if (a1->master_08->type_04 == 0x50) {
        if (a1->field_1F4 > 0)
            t *= g_6277c0;
        else if (a1->field_1F0 > 0)
            t *= g_6277bc;
    }
    return t;
}
#undef VO531120
#undef VS531120
#undef V16_531120
#undef VS627428
#undef VS10_627428
#undef VF52F
#undef VF52F16
#undef IS_SET_52F8A0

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
#define VP5350A0(n) virtual void vp_##n();
#ifndef MATCHED_NATIVE
#define AI535EE0(cls, sz, ctor) class cls { public: ctor; char pad_00[sz]; };
#endif
#define V_AT(n) virtual void va_##n();
// W7-6: goto store/change labels with the store last, split e/v tests: 15.
// W10: `if (e) goto defer; call; return;` / `if (e || v != 0x80) goto defer;
// change: call; return; defer: store;` (call before store in source): VC6
// still inverts the 0x80 test so the store falls through (18).
// 2026-12-20: the original lays out [f8ecd call+ret][0x80 test][change call+ret][store] with
// the store falling into the exit shared with the first return; goto store/change orderings,
// `? :` condition, explicit returns: 17 (or 21); if/else arms with three calls: 16 (other layout).
WIP_FUNC(0x531470)
void TRIBE_Building_Object::M_531470(char terrain)
{
    if (g_game_6645c4->gameMode_1D8 == 7 && master_08->id_10 != 0x32)
        return;
    RGE_Game_World* w = (RGE_Game_World*)owner_0C->map_8c;
    RGE_Player* p = w->players_4c[w->curr_player_94];
    if (terrain == 8 && p != owner_0c)
        terrain = 0x1b;
    unsigned char v;
    RGE_Map* m;
    unsigned char e;
    if (p == owner_0c || terrain == 1 || terrain == 0x1c || terrain == 0xe
        || (v = ((VisGrid*)p->visible_88)->Get_5DDB50((int)world_x_38, (int)world_y_3c)) == 0xf)
        goto change;
    m = p->world_8c->map_34;
    e = m->no_fog_8ece;
    if (m->all_visible_8ecd) {
        if (!e) {
            M_531550(terrain);
            return;
        }
    } else if (!e && v == 0x80) {
    change:
        M_531550(terrain);
        return;
    }
    field_248 = terrain;
}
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
#define VP5350A0(n) virtual void vp_##n();
MATCH_FUNC(0x531550)
void TRIBE_Building_Object::M_531550(char terrain)
{
    Map531550* map = ((Map531550*)((RGE_Game_World*)owner_0C->map_8c)->map_34);
    Master627428* m = (Master627428*)master_08;
    float rx = m->rx_64;
    float ry = m->ry_68;
    int x0 = (int)(world_x_38 - rx);
    int y0 = (int)(world_y_3c - ry);
    int x1 = (int)(world_x_38 + rx - g_61deb0);
    int y1 = (int)(world_y_3c + ry - g_61deb0);
    sub_5CF9B0(&x0, &y0, &x1, &y1, 0, 0, map->width_8 - 1, map->height_c - 1);
    int changed = 0;
    int count = 0;
    int ex[4];
    int ey[4];
    if (master_08->id_10 == 0x6d) {
        count = 4;
        ex[0] = x0;
        ey[0] = y0 + 2;
        ex[1] = x0;
        ey[1] = y0 + 3;
        ex[2] = x0 + 1;
        ey[2] = y0 + 2;
        ex[3] = x0 + 1;
        ey[3] = y0 + 3;
    }
    for (int y = y0; y <= y1; y++) {
        Tile531550* t = &map->rows[y][x0];
        for (int x = x0; x <= x1; x++, t++) {
            char c = t->terrain_5;
            if ((terrain != 0x1b && terrain != c)
                || (terrain == 0x1b && (c == 0 || c == 0xc || c == 9 || c == 3 || c == 7 || c == 8
                   || ((unsigned char)c >= 0x1d && (unsigned char)c <= 0x1f)))) {
                for (int i = 0; i < count; i++)
                    if (x == ex[i] && y == ey[i])
                        goto skip;
                t->terrain_5 = terrain;
                changed = 1;
            }
        skip:;
        }
    }
    if (changed)
        map->Paint_481BA0(0, 0, x0, y0, x1, y1, terrain, 0, 0);
}
#undef VO531120
#undef VS531120
#undef V16_531120
#undef VS627428
#undef VS10_627428
#undef VF52F
#undef VF52F16
#undef IS_SET_52F8A0
#undef VP5350A0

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
#define VP5350A0(n) virtual void vp_##n();
MATCH_FUNC(0x531720)
void TRIBE_Building_Object::M_531720()
{
    if (field_248 != -1) {
        M_531550(field_248);
        field_248 = -1;
    }
}
#undef VO531120
#undef VS531120
#undef V16_531120
#undef VS627428
#undef VS10_627428
#undef VF52F
#undef VF52F16
#undef IS_SET_52F8A0
#undef VP5350A0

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
#define VP5350A0(n) virtual void vp_##n();
// 0x531740 — clamp the +0x198 float to the master's +0x198 byte, then
// decrement if positive.
MATCH_FUNC(0x531740)
int TRIBE_Building_Object::M_531740()
{
    int v = (int)field_198;
    int m = ((Master627428*)master_08)->f198;
    if (v > m)
        v = m;
    if (v > 0)
        v--;
    return v;
}
#undef VO531120
#undef VS531120
#undef V16_531120
#undef VS627428
#undef VS10_627428
#undef VF52F
#undef VF52F16
#undef IS_SET_52F8A0
#undef VP5350A0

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
#define VP5350A0(n) virtual void vp_##n();
// 0x531770 — except for classes 0x32 / 0xC7 / 0x114: base 0x434BC0, then
// advance the +0x1BC queue (0x4060F0 / 0x4058C0) or, when empty, 0x531050.
MATCH_FUNC(0x531770)
void TRIBE_Building_Object::M_531770()
{
    short c = master_08->id_10;
    if (c == 0x32 || c == 0xc7 || c == 0x114)
        return;
    Base_434BC0();
    if (action_list_1bc->M_406170()) {
        action_list_1bc->IsBusy_4060F0();
        action_list_1bc->Clear_4058C0();
        return;
    }
    DrainCarried_531050();
}
#undef VO531120
#undef VS531120
#undef V16_531120
#undef VS627428
#undef VS10_627428
#undef VF52F
#undef VF52F16
#undef IS_SET_52F8A0
#undef VP5350A0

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
#define VP5350A0(n) virtual void vp_##n();
MATCH_FUNC(0x5317D0)
void TRIBE_Building_Object::Draw_5317D0(int a1, int a2, int a3, int a4)
{
    if (object_state_48 || build_218 != g_61C584
        || (owner_0C->Vt_1c(((Owner531120*)g_game_6645c4->CurrentPlayer_41F840())->id_9c)
            && ((Owner531120*)g_game_6645c4->CurrentPlayer_41F840())->Vt_1c(owner_0C->id_9c))) {
        M_531720();
        Draw_5276E0(a1, (short)a2, (short)a3, a4);
    }
}
#undef VO531120
#undef VS531120
#undef V16_531120
#undef VS627428
#undef VS10_627428
#undef VF52F
#undef VF52F16
#undef IS_SET_52F8A0
#undef VP5350A0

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
#define VP5350A0(n) virtual void vp_##n();
MATCH_FUNC(0x531860)
void TRIBE_Building_Object::Draw_531860(int a1, int a2, int a3, int a4)
{
    if (object_state_48 || build_218 != g_61C584
        || (owner_0C->Vt_1c(((Owner531120*)g_game_6645c4->CurrentPlayer_41F840())->id_9c)
            && ((Owner531120*)g_game_6645c4->CurrentPlayer_41F840())->Vt_1c(owner_0C->id_9c)))
        Draw_5278A0(a1, a2, a3, a4);
}
#undef VO531120
#undef VS531120
#undef V16_531120
#undef VS627428
#undef VS10_627428
#undef VF52F
#undef VF52F16
#undef IS_SET_52F8A0
#undef VP5350A0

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
#define VP5350A0(n) virtual void vp_##n();
MATCH_FUNC(0x5318E0)
void TRIBE_Building_Object::Draw_5318E0(int a1, int a2, int a3)
{
    if (object_state_48 || build_218 != g_61C584
        || (owner_0C->Vt_1c(((Owner531120*)g_game_6645c4->CurrentPlayer_41F840())->id_9c)
            && ((Owner531120*)g_game_6645c4->CurrentPlayer_41F840())->Vt_1c(owner_0C->id_9c)))
        Draw_527940(a1, a2, a3);
}
#undef VO531120
#undef VS531120
#undef V16_531120
#undef VS627428
#undef VS10_627428
#undef VF52F
#undef VF52F16
#undef IS_SET_52F8A0
#undef VP5350A0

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
#define VP5350A0(n) virtual void vp_##n();
#ifndef MATCHED_NATIVE
#define AI535EE0(cls, sz, ctor) class cls { public: ctor; char pad_00[sz]; };
#endif
#define V_AT(n) virtual void va_##n();
MATCH_FUNC(0x531960)
void TRIBE_Building_Object::M_531960()
{
    RGE_Master_Static_Object* m = master_08;
    int x0 = (int)(world_x_38 - m->radius_x_34) - 5;
    int y0 = (int)(world_y_3c - m->radius_y_38) - 5;
    float fx = m->radius_x_34;
    fx += world_x_38;
    int x1 = (int)fx + 5;
    int y1 = (int)(m->radius_y_38 + world_y_3c) + 5;
    RGE_Map* map = ((RGE_Game_World*)owner_0C->map_8c)->map_34;
    int w = map->width;
    int h = map->height;
    Tile531960** rows = ((Tile531960**)map->rows);
    if (x0 < 0)
        x0 = 0;
    if (y0 < 0)
        y0 = 0;
    if (x1 >= w)
        x1 = w - 1;
    if (y1 >= h)
        y1 = h - 1;
    for (int y = y0; y <= y1; y++) {
        for (int x = x0; x <= x1; x++) {
            Tile531960* t = &rows[y][x];
            for (int i = 0; i < t->count_d; i++) {
                TRIBE_Building_Object* u = t->objs_14[i];
                Master627428* um = (Master627428*)u->master_08;
                if (um->kind_4 == 0x50 && u->field_21D) {
                    float dx = u->world_x_38 - world_x_38;
                    float dy = u->world_y_3c - world_y_3c;
                    if (dx < g_61C584)
                        dx = -dx;
                    if (dy < g_61C584)
                        dy = -dy;
                    float r = master_08->radius_x_34;
                    r += um->f34;
                    if (dx < r && dy < r)
                        u->Cancel_52F320();
                }
            }
        }
    }
}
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

#define VO531120(n) virtual void vo_##n();
#define VS531120(n) virtual void vs_##n();
#define V16_531120(p) VS531120(p##0) VS531120(p##1) VS531120(p##2) VS531120(p##3) VS531120(p##4) VS531120(p##5) VS531120(p##6) VS531120(p##7) VS531120(p##8) VS531120(p##9) VS531120(p##a) VS531120(p##b) VS531120(p##c) VS531120(p##d) VS531120(p##e) VS531120(p##f)
MATCH_FUNC(0x531B00)
int TRIBE_Building_Object::Diff_531B00()
{
    if (objects_24 == 0)
        return 0;
    return objects_24->count_4 - field_1F8;
}
#undef VO531120
#undef VS531120
#undef V16_531120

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
#define VP5350A0(n) virtual void vp_##n();
MATCH_FUNC(0x531B20)
bool TRIBE_Building_Object::HasAction_531B20()
{
    if (acts_130->M_4060A0())
        return 1;
    if (acts_1E8->M_4060A0())
        return 1;
    return 0;
}
#undef VO531120
#undef VS531120
#undef V16_531120
#undef VS627428
#undef VS10_627428
#undef VF52F
#undef VF52F16
#undef IS_SET_52F8A0
#undef VP5350A0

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
#define VP5350A0(n) virtual void vp_##n();
#ifndef MATCHED_NATIVE
#define AI535EE0(cls, sz, ctor) class cls { public: ctor; char pad_00[sz]; };
#endif
#define V_AT(n) virtual void va_##n();
// 0x531B50 — vtable +0x2E0: is a1 a live player whose object is visible?
MATCH_FUNC(0x531B50)
int TRIBE_Building_Object::IsVisiblePlayer_531B50(int a1)
{
    if (master_08->cls_16 == 0x27
        && ((S535EC0Sub*)master_08)->field_1fa != -1
        && field_23C != 1
        && owner_0C->Vt_1c(a1)
        && ((Vt1cItem627428*)((void**)((RGE_Game_World*)owner_0C->map_8c)->players_4c)[a1])
               ->Vt_1c(owner_0C->id_9c))
        return 1;
    return 0;
}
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
#define VP5350A0(n) virtual void vp_##n();
MATCH_FUNC(0x531BC0)
void TRIBE_Building_Object::M_531BC0(int a1)
{
    field_23C = a1;
    if (a1 == 1)
        moveTime_114 = ((S531BC0Lookup*)g_game_6645c4->world_41C)->f10;
}
#undef VO531120
#undef VS531120
#undef V16_531120
#undef VS627428
#undef VS10_627428
#undef VF52F
#undef VF52F16
#undef IS_SET_52F8A0
#undef VP5350A0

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
#define VP5350A0(n) virtual void vp_##n();
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x531BF0)
void TRIBE_Building_Object::M_531BF0()
{
    if (((TRIBE_Master_Building_Object*)master_08)->f1fa == -1)
        return;
    if (object_state_48 != 2)
        return;
    if (field_240 == 1) {
        *(Vector3*)&field_224[0] = ((RGE_Static_Object*)table[0])->Position_407CB0();
        *(Vector3*)&field_224[3] = ((RGE_Static_Object*)table[1])->Position_407CB0();
        field_240 = 0;
    }
    if (field_23C == 1 && master_08->height_3c > g_61d998)
        return;
    int allied, count;
    Scan_531D80(g_7408fc, &count, 0x19, &allied);
    if (master_08->height_3c > g_61d998 && allied > 0 && field_23C == 0) {
        owner_0c->Slot_148(id_04);
        field_244 = 0;
        return;
    }
    if (master_08->height_3c < g_61d998 && count == 0) {
        if (field_244 > g_61C584) {
            RGE_Player* o = owner_0c;
            field_244 -= o->world_8c->delta_sec_a8;
            if (field_244 < g_61C584) {
                field_244 = 0;
                o->Slot_144(id_04);
            }
        } else {
            field_244 = 0.5f;
        }
    }
}
#endif
#undef VO531120
#undef VS531120
#undef V16_531120
#undef VS627428
#undef VS10_627428
#undef VF52F
#undef VF52F16
#undef IS_SET_52F8A0
#undef VP5350A0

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
#define VP5350A0(n) virtual void vp_##n();
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x531D80)
void TRIBE_Building_Object::Scan_531D80(int* ids, int* count, int max, int* allied)
{
    g_7408ec[0] = id_04;
    g_7408ec[1] = ((RGE_Static_Object*)table[0])->id_04;
    g_7408ec[2] = ((RGE_Static_Object*)table[1])->id_04;
    ((T531D80Obs*)g_object_manager_66db74)->SetSkip_49C270(1, g_7408ec, 3);
    ((T531D80Obs*)g_object_manager_66db74)->Set_49C2F0(1, 0.4f);
    int n;
    H531D80* hits[10];
    ((T531D80Obs*)g_object_manager_66db74)->Scan_49CF60(((RGE_Static_Object*)table[0])->world_x_38, ((RGE_Static_Object*)table[0])->world_y_3c,
        ((RGE_Static_Object*)table[1])->world_x_38, ((RGE_Static_Object*)table[1])->world_y_3c, 0x10, &n, hits, 10, -2, 0, 0);
    *count = 0;
    *allied = 0;
    if (n > 0) {
        for (int i = 0; i < n; i++) {
            if (*count >= max)
                break;
            if (hits[i]->unit_08) {
                short c = hits[i]->unit_08->master_08->cls_16;
                if (c != 0x1b && c != 3 && c != 0x27 && c != 0x34) {
                    if (hits[i]->unit_08->Get_48E2D0() >= g_61d998
                        || hits[i]->unit_08->owner_0c->player_id != 0) {
                        ids[*count] = hits[i]->unit_08->id_04;
                        (*count)++;
                        if (owner_0C->Vt_1c(hits[i]->unit_08->owner_0c->player_id) == 1)
                            (*allied)++;
                    }
                }
            }
        }
    }
    ((T531D80Obs*)g_object_manager_66db74)->Set_49C2F0(0, 0);
}
#endif
#undef VO531120
#undef VS531120
#undef V16_531120
#undef VS627428
#undef VS10_627428
#undef VF52F
#undef VF52F16
#undef IS_SET_52F8A0
#undef VP5350A0

#define VO531120(n) virtual void vo_##n();
#define VS531120(n) virtual void vs_##n();
#define V16_531120(p) VS531120(p##0) VS531120(p##1) VS531120(p##2) VS531120(p##3) VS531120(p##4) VS531120(p##5) VS531120(p##6) VS531120(p##7) VS531120(p##8) VS531120(p##9) VS531120(p##a) VS531120(p##b) VS531120(p##c) VS531120(p##d) VS531120(p##e) VS531120(p##f)
MATCH_FUNC(0x531F00)
int TRIBE_Building_Object::Get_531F00(int index)
{
    int* v2;
    if (index >= 0 && index < 4 && (v2 = this->table[index]) != 0)
        return *(int*)((char*)v2 + 4);
    else
        return -1;
}
#undef VO531120
#undef VS531120
#undef V16_531120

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
#define VP5350A0(n) virtual void vp_##n();
#ifndef MATCHED_NATIVE
#define AI535EE0(cls, sz, ctor) class cls { public: ctor; char pad_00[sz]; };
#endif
#define V_AT(n) virtual void va_##n();
// 0x531F30 — vtable +0xCC: base init then clear attached state when set.
MATCH_FUNC(0x531F30)
void TRIBE_Building_Object::M_531F30(int a1, int a2, int a3)
{
    ((T41A3F0Call*)this)->M_41A3F0(a1, a2, a3);
    if (field_249)
        M_532C60(0);
}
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
#define VP5350A0(n) virtual void vp_##n();
#ifndef MATCHED_NATIVE
#define AI535EE0(cls, sz, ctor) class cls { public: ctor; char pad_00[sz]; };
#endif
#define V_AT(n) virtual void va_##n();
// 0x531F60 — cost of reaching (x, y): the gap between the point and this
// object's footprint (2 * master radii), at least 0.1, scaled by
// (gap / map width + 0.3) * a3 * 2 / a4.
MATCH_FUNC(0x531F60)
float TRIBE_Building_Object::Cost_531F60(float x, float y, float a3, float a4)
{
    Master627428* m;
    float dx = x - world_x_38;
    float dy = y - world_y_3c;
    if (dx < 0.0f)
        dx = -dx;
    if (dy < 0.0f)
        dy = -dy;
    m = (Master627428*)master_08;
    dx -= m->f34 + m->f34;
    dy -= m->f38 + m->f38;
    if (dx < 0.0f)
        dx = 0.0f;
    if (dy < 0.0f)
        dy = 0.0f;
    float d = (float)sqrt(dy * dy + dx * dx);
    if (d < 0.1f)
        d = 0.1f;
    return (d / (float)((RGE_Game_World*)owner_0C->map_8c)->map_34->width + 0.3f) * d * a3 * 2.0f / a4;
}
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
#define VP5350A0(n) virtual void vp_##n();
#ifndef MATCHED_NATIVE
#define AI535EE0(cls, sz, ctor) class cls { public: ctor; char pad_00[sz]; };
#endif
#define V_AT(n) virtual void va_##n();
// 2026-12-21 wave 6 (114 -> 101: three world_x_38/world_y_3c reads through inline accessors; E5's accgreedy).
WIP_FUNC(0x532030)
char TRIBE_Building_Object::FindSpot_532030(T532C10Proto* p, float* ox, float* oy)
{
    int f0 = 0, f1 = 0, f2 = 0, f3 = 0;
    int cnt;
    Master627428* m = (Master627428*)master_08;
    float rx = m->f34;
    float ry = m->f38;
    float px = p->f34 + p->f34 + 0.1f;
    float py = p->f38 + p->f38 + 0.1f;
    float x0, y0, x1, y1, x2, y2, x3, y3;
    x0 = world_x_38 - (rx + px);
    y0 = AcG532030_16(this) + (ry + py);
    float tmp1 = x2 = rx + px + world_x_38;
    x1 = tmp1;
    y1 = world_y_3c + (ry + py);
    float tmp2 = y3 = world_y_3c - (ry + py);
    y2 = tmp2;
    x3 = world_x_38 - (rx + px);
#define W_532030 ((RGE_Game_World*)owner_0C->map_8c)
    if (W_532030->FindObj_5EA2C0(-1, 0x1b, (int)x0, (int)(y0 - 1.0f), &cnt, 0) != -1
        && W_532030->FindObj_5EA2C0(-1, 0x1b, (int)(x0 + 1.0f), (int)y0, &cnt, 0) != -1)
        f0 = 1;
    if (W_532030->FindObj_5EA2C0(-1, 0x1b, (int)(x1 - 1.0f), (int)y1, &cnt, 0) != -1
        && W_532030->FindObj_5EA2C0(-1, 0x1b, (int)x1, (int)(y1 - 1.0f), &cnt, 0) != -1)
        f1 = 1;
    if (W_532030->FindObj_5EA2C0(-1, 0x1b, (int)x2, (int)(y2 + 1.0f), &cnt, 0) != -1
        && W_532030->FindObj_5EA2C0(-1, 0x1b, (int)(x2 - 1.0f), (int)y2, &cnt, 0) != -1)
        f2 = 1;
    if (W_532030->FindObj_5EA2C0(-1, 0x1b, (int)(x3 + 1.0f), (int)y3, &cnt, 0) != -1
        && W_532030->FindObj_5EA2C0(-1, 0x1b, (int)x3, (int)(y3 + 1.0f), &cnt, 0) != -1)
        f3 = 1;
#undef W_532030
    float tx = *ox;
    float ty = *oy;
    if (tx == -1.0f && rallySet_1FC && field_20C != id_04) {
        tx = rallyX_200;
        ty = rallyY_204;
    }
    float s, e;
    int i = 1;
    float dx = (float)fabs(world_x_38 - tx);
    float dy = (float)fabs(world_y_3c - ty);
    do {
        if (!f0) {
            if (ty == -1.0f || i == 2 || ty > world_y_3c && dy >= dx && (tx == -1.0f || tx < world_x_38)) {
                e = x0 + Ext_532030(rx);
                for (s = x0; s < e; s += px)
                    if (FindSpot_532B80(p, s, y0, px, py, ox, oy))
                        return 1;
            }
            if (tx == -1.0f || i == 2 || (tx < world_x_38 && dx > dy && (ty == -1.0f || ty > world_y_3c))) {
                e = y0 - Ext_532030(ry);
                for (s = y0; s > e; s -= py)
                    if (FindSpot_532B80(p, x0, s, px, py, ox, oy))
                        return 1;
            }
            if (!f1) {
                if (ty == -1.0f || i == 2 || (ty > world_y_3c && dy >= dx)) {
                    e = (rx * 2) + px * 2 + x0;
                    for (s = x0 + Ext_532030(rx); s < e; s += px)
                        if (FindSpot_532B80(p, s, y0, px, py, ox, oy))
                            return 1;
                }
            }
            if (!f3) {
                if (tx == -1.0f || i == 2 || (tx < world_x_38 && dx > dy)) {
                    e = y0 - ((ry * 2) + py * 2);
                    for (s = y0 - Ext_532030(ry); s > e; s -= py)
                        if (FindSpot_532B80(p, x0, s, px, py, ox, oy))
                            return 1;
                }
            }
        }
        if (!f1 && (tx == -1.0f || i == 2 || (tx > world_x_38 && dx > dy))) {
            if (ty == -1.0f || i == 2 || ty > world_y_3c) {
                e = y1 - ry;
                for (s = y1; s > e; s -= py)
                    if (FindSpot_532B80(p, x1, s, px, py, ox, oy))
                        return 1;
            }
            if (!f2) {
                e = y1 - ((ry * 2) + py * 2);
                for (s = y1 - ry; s > e; s -= py)
                    if (FindSpot_532B80(p, x1, s, px, py, ox, oy))
                        return 1;
            }
        }
        if (!f3 && (ty == -1.0f || i == 2 || (ty < world_y_3c && dy >= dx))) {
            if (tx == -1.0f || i == 2 || tx < world_x_38) {
                e = x3 + rx;
                for (s = x3; s < e; s += px)
                    if (FindSpot_532B80(p, s, y3, px, py, ox, oy))
                        return 1;
            }
            if (!f2) {
                e = (rx * 2) + px * 2 + x3;
                for (s = x3 + rx; s < e; s += px)
                    if (FindSpot_532B80(p, s, y3, px, py, ox, oy))
                        return 1;
            }
        }
        if (!f2 && f1 && f3 && i == 2) {
            e = x2 - rx;
            for (s = x2; s > e; s -= px)
                if (FindSpot_532B80(p, s, y2, px, py, ox, oy))
                    return 1;
            e = y2 + ry;
            for (s = y2; s < e; s += py)
                if (FindSpot_532B80(p, x2, s, px, py, ox, oy))
                    return 1;
        }
    } while (tx != -1.0f && ++i <= 2);
    x0 = AcG532030_15(this) - (rx + 0.5f);
    float tmp4 = x1 = AcG532030_15(this) + rx + 0.5f;
    x2 = tmp4;
    y0 = world_y_3c + ry + 0.5f;
    y1 = (world_y_3c + ry) + 0.5f;
    y3 = y2 = world_y_3c - (ry + 0.5f);
    x3 = world_x_38 - (rx + 0.5f);
    for (s = x0 + 1.0f; s < x1; s += 1.0f)
        if (SpotFree_532C10(p, s, y0, ox, oy))
            return 1;
    for (s = y1 - 1.0f; s > y2; s -= 1.0f)
        if (SpotFree_532C10(p, x1, s, ox, oy))
            return 1;
    for (s = x2 - 1.0f; s > x3; s -= 1.0f)
        if (SpotFree_532C10(p, s, y2, ox, oy))
            return 1;
    for (s = y3 + 1.0f; s < y0; s += 1.0f)
        if (SpotFree_532C10(p, x3, s, ox, oy))
            return 1;
    return 0;
}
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
#define VP5350A0(n) virtual void vp_##n();
#ifndef MATCHED_NATIVE
#define AI535EE0(cls, sz, ctor) class cls { public: ctor; char pad_00[sz]; };
#endif
#define V_AT(n) virtual void va_##n();
// 0x532B80 — try (x, y), then y-dy, x+dx, y+dy (cumulative) for a free spot of type p.
MATCH_FUNC(0x532B80)
char TRIBE_Building_Object::FindSpot_532B80(T532C10Proto* p, float x, float y, float dx, float dy, float* ox, float* oy)
{
    for (int i = 0; i < 4; i++) {
        switch (i) {
        case 3:
            y += dy;
            break;
        case 2:
            x += dx;
            break;
        case 1:
            y -= dy;
            break;
        }
        if (!p->Blocked_24(owner_0C, x, y, 0, 1, 1, 1, 0, 0, 1, 0, 0)) {
            *ox = x;
            *oy = y;
            return 1;
        }
    }
    return 0;
}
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
#define VP5350A0(n) virtual void vp_##n();
#ifndef MATCHED_NATIVE
#define AI535EE0(cls, sz, ctor) class cls { public: ctor; char pad_00[sz]; };
#endif
#define V_AT(n) virtual void va_##n();
// 0x532C10 — (x, y) is free for type p (its +0x24 blocked test): copy it out.
MATCH_FUNC(0x532C10)
char TRIBE_Building_Object::SpotFree_532C10(T532C10Proto* p, float x, float y, float* ox, float* oy)
{
    if (!p->Blocked_24(owner_0C, x, y, 0, 1, 1, 1, 0, 0, 1, 0, 0)) {
        *ox = x;
        *oy = y;
        return 1;
    }
    return 0;
}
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
#define VP5350A0(n) virtual void vp_##n();
#ifndef MATCHED_NATIVE
#define AI535EE0(cls, sz, ctor) class cls { public: ctor; char pad_00[sz]; };
#endif
#define V_AT(n) virtual void va_##n();
// 0x532C60 — set the +0x249 flag and notify the owner's list.
MATCH_FUNC(0x532C60)
void TRIBE_Building_Object::M_532C60(unsigned char v)
{
    if (v == field_249)
        return;
    field_249 = v;
    if (v) {
        SetSleep_52C190(1);
        owner_0C->obs_94->Add_436F10(this);
    } else {
        SetSleep_52C190(0);
        owner_0C->obs_94->Remove_436FC0(this);
    }
}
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

#define VO531120(n) virtual void vo_##n();
#define VS531120(n) virtual void vs_##n();
#define V16_531120(p) VS531120(p##0) VS531120(p##1) VS531120(p##2) VS531120(p##3) VS531120(p##4) VS531120(p##5) VS531120(p##6) VS531120(p##7) VS531120(p##8) VS531120(p##9) VS531120(p##a) VS531120(p##b) VS531120(p##c) VS531120(p##d) VS531120(p##e) VS531120(p##f)
MATCH_FUNC(0x532CC0)
void TRIBE_Building_Object::SetGraphic_532CC0(int a1)
{
    this->M_537710(a1);
}
#undef VO531120
#undef VS531120
#undef V16_531120
