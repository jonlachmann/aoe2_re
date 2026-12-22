#include "C_vt627428.hpp"
#include "crt/crt_callees.hpp"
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
void __cdecl sub_532F10(TRIBE_Building_Object* u, float f);   // defined below
extern void __cdecl sub_532F10(TRIBE_Building_Object* u, float f);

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
extern int __cdecl sub_5532F0(float x0, float y0, float x1, float y1,
                              float bx0, float by0, float bx1, float by1);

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
B532EB0::~B532EB0() { sub_ThrowDummy(); }
class U_532EB0 : public B532EB0 {
public:
    char pad_04[0x1AC - 4];
    void M_537C90();
    ~U_532EB0();
};
#endif

// ---- batch 18 (u1): 0x627428 / 0x627844 bodies ----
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
static inline T530770Type* Type530770(RGE_Game_World* w, short id) { return ((T530770Type**)w->players_4c[0]->masters_74)[id]; }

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

MATCH_FUNC(0x527A10)
void TRIBE_Building_Object::DrawFrame_527A10(int a1, int a2, int a3)
{
    if (g_game_6645c4->field_1DC == 1) {
        ((T527A10Base*)this)->DrawFrame3D_528BB0(a1, a2, a3);
        return;
    }
    switch ((unsigned char)g_game_6645c4->field_70) {
    case 0:
        this->DrawBox_20(a1, a2, a3);
        return;
    case 1:
        ((T527A10Base*)this)->DrawFrame3D_528BB0(a1, a2, a3);
        return;
    case 2:
    case 3:
        ((T527A10Base*)this)->DrawFrameFront_528570(a1, a2, a3);
        return;
    }
}

// 0x527A90 — vtable +0x1C: same game-screen gate family. State 1 or mode 1
// forwards to 0x5287F0; modes 2/3 forward to 0x5283B0; else ignore.
// Same switch shape as 0x527A10 (the two 0x5287F0 calls are tail-merged).
MATCH_FUNC(0x527A90)
void TRIBE_Building_Object::DrawFrame2_527A90(int a1, int a2, int a3)
{
    if (g_game_6645c4->field_1DC == 1) {
        ((T527A10Base*)this)->DrawFrame3DBack_5287F0(a1, a2, a3);
        return;
    }
    switch ((unsigned char)g_game_6645c4->field_70) {
    case 1:
        ((T527A10Base*)this)->DrawFrame3DBack_5287F0(a1, a2, a3);
        return;
    case 2:
    case 3:
        ((T527A10Base*)this)->DrawFrameBack_5283B0(a1, a2, a3);
        return;
    }
}

#define VO531120(n) virtual void vo_##n();
#define VS531120(n) virtual void vs_##n();
#define V16_531120(p) VS531120(p##0) VS531120(p##1) VS531120(p##2) VS531120(p##3) VS531120(p##4) VS531120(p##5) VS531120(p##6) VS531120(p##7) VS531120(p##8) VS531120(p##9) VS531120(p##a) VS531120(p##b) VS531120(p##c) VS531120(p##d) VS531120(p##e) VS531120(p##f)
#define VS627428(n) virtual void vs_##n();
#define VS10_627428(p) VS627428(p##0) VS627428(p##1) VS627428(p##2) VS627428(p##3) VS627428(p##4) \
    VS627428(p##5) VS627428(p##6) VS627428(p##7) VS627428(p##8) VS627428(p##9)
MATCH_FUNC(0x52C190)
void RGE_Static_Object::SetSleep_52C190(unsigned char v)
{
    if (sleep_flag_49 == v)
        return;
    if (v == 0) {
        if (goto_sleep_flag_4b) {
            sleep_flag_49 = 0;
            goto_sleep_flag_4b = 0;
            return;
        }
        owner_0C->Vt_114(this, sleep_flag_49, dopple_flag_4a, owner_node_58);
        sleep_flag_49 = 0;
        owner_node_58 = owner_0C->Vt_110(this, 0, dopple_flag_4a);
        return;
    }
    goto_sleep_flag_4b = 1;
    sleep_flag_49 = v;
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
#ifndef MATCHED_NATIVE
#pragma intrinsic(memset)
MATCH_FUNC(0x532CD0)
U_532CD0::U_532CD0(int a1, int a2, int a3, int a4, int a5, int a6)
    : B532CD0(a1, a2, a3, a4, a5, 0), f17c(0), f180(0), f184(0), f188(-1), f18c(-1.0f), f190(-1.0f),
      f194(0), f195(0), f198(0), f19c(0), f19d(0), f1a0(0)
{
    memset(&f170, 0, sizeof(f170));
    if (a6)
        Init_532FB0(a1, a2, a3, a4, a5);
}
#pragma function(memset)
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
#undef AI535EE0
#undef V_AT
#pragma function(memset)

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
#ifndef MATCHED_NATIVE
#pragma intrinsic(memset)
MATCH_FUNC(0x532DE0)
U_532DE0::U_532DE0(int a1, int a2, int a3)
    : B532DE0(a1, a2, 0), f17c(0), f180(0), f184(0), f188(-1), f18c(-1.0f), f190(-1.0f),
      f194(0), f195(0), f198(0), f19c(0), f19d(0), f1a0(0)
{
    memset(&f170, 0, sizeof(f170));
    if (a3)
        Load_533170(a1, a2);
}
#pragma function(memset)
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
#undef AI535EE0
#undef V_AT
#pragma function(memset)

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
MATCH_FUNC(0x532EB0)
U_532EB0::~U_532EB0()
{
    M_537C90();
    sub_532F10((TRIBE_Building_Object*)this, -1.0f);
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
MATCH_FUNC(0x532F10)
void __cdecl sub_532F10(TRIBE_Building_Object* u, float f)
{
    switch (u->master_08->cls_16) {
    case 2: case 4: case 19: case 20: case 21:
        ((Res532F10*)u->owner_0c->attrs)->f94 += f;
        break;
    case 0: case 6: case 12: case 13: case 22: case 23: case 24: case 26: case 28:
    case 35: case 36: case 44: case 45: case 46: case 47: case 50: case 51: case 53:
    case 54: case 55: case 56: case 57:
        ((Res532F10*)u->owner_0c->attrs)->fa0 += f;
        break;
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
// Slot +0x378 init override. The +0x170 triple is an (unrolled) 3-step loop:
// that is what gives the original's fresh `xor eax,eax` stores.
MATCH_FUNC(0x532FB0)
int TRIBE_Building_Object::Setup_532FB0(int a1, int a2, int a3, int a4, int a5)
{
    ai_int_6c = 0;
    field_1A0 = 0;
    field_1A4 = 0;
    regenCarry_1A8 = 0.0f;
    Init_434970(a1, a2, a3, a4, a5);
    if (owner_0C->id_9c == 0) {
        short k = master_08->cls_16;
        if (k != 0x28 && k != 0x2a && k != 0x3a && k != 0xe && k != 0xb && k != 1
            && k != 0x26 && k != 0x29 && k != 9 && k != 10)
            field_16C = 1;
    }
    byte_4e = 0x46;
    field_180 = 0;
    this->Slot_374();
    field_195 = 0;
    field_198 = *(float*)((char*)master_08 + 0x194);
    field_19C = 0;
    overlayShown_19D = 0;
    sub_532F10(this, 1.0f);
    short k2 = master_08->cls_16;
    if (k2 == 0x12 || k2 == 0x35) {
        attribute_amount_held_44 = 100.0f;
        attribute_type_held_4c = 0x22;
    }
    for (int i = 0; i < 3; i++)
        carried_170f[i] = 0.0f;
    decayTimer_17C = (short)(owner_0C->res_a8->f[0x104 / 4] * 1000.0f);
    field_18C = -1.0f;
    field_190 = -1.0f;
    field_184 = 0;
    id_188 = -1;
    if (master_08->type_04 != 0x50) {
        Master627428* m = (Master627428*)master_08;
        int sum = 0;
        for (int i = 0; i < 3; i++)
            if (m->cost[i].type >= 0 && m->cost[i].flag == 1)
                sum += m->cost[i].amount;
        float f = (float)sum;
        owner_0C->Vt_78(0x62, f, 0);
        owner_0C->Vt_78(0xa4, f, 0);
    }
    return 1;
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
MATCH_FUNC(0x533170)
int TRIBE_Building_Object::Load_533170(int fd, int a2)
{
    ai_int_6c = 0;
    field_1A4 = 0;
    Load_4349F0(fd, a2);
    byte_4e = 0x46;
    field_198 = *(float*)((char*)master_08 + 0x194);
    if (g_6611fc >= 9.07f)
        sub_4BE980(fd, &field_19C, 1);
    else
        field_19C = 0;
    if (g_6611fc >= 9.25f)
        sub_4BE980(fd, &overlayShown_19D, 1);
    else
        overlayShown_19D = 0;
    sub_4BE980(fd, &field_195, 1);
    if (field_195) {
        char type;
        sub_4BE980(fd, &type, 1);
        if (type == 0x46)
            master_08 = (RGE_Master_Static_Object*)new T533170Master70(fd, ((void*)((RGE_Game_World*)owner_0C->map_8c)->sprites_44),
                                           ((void*)((RGE_Game_World*)owner_0C->map_8c)->sounds_3c), 1);
        else if (type == 0x50)
            master_08 = (RGE_Master_Static_Object*)new T533170Master80(fd, ((void*)((RGE_Game_World*)owner_0C->map_8c)->sprites_44),
                                           ((void*)((RGE_Game_World*)owner_0C->map_8c)->sounds_3c), 1);
    }
    if (g_6611fc >= 9.26f) {
        for (int i = 0; i < 6; i++)
            sub_4BE980(fd, (short*)&carried_170 + i, 2);
    } else if (g_6611fc >= 9.06f) {
        for (int i = 0; i < 5; i++)
            sub_4BE980(fd, (short*)&carried_170 + i, 2);
        ((short*)&carried_170)[5] = 0;
    } else {
        for (int i = 0; i < 3; i++)
            ((int*)&carried_170)[i] = 0;
    }
    if (g_6611fc >= 9.16f)
        sub_4BE980(fd, &decayTimer_17C, 2);
    else
        decayTimer_17C = (short)(owner_0C->res_a8->f[0x104 / 4] * 1000.0f);
    if (g_6611fc >= 9.61f)
        sub_4BE980(fd, &field_180, 4);
    else
        field_180 = 0;
    if (g_6611fc >= 9.65f)
        sub_4BE980(fd, &field_1A0, 4);
    else
        field_1A0 = 0;
    int has;
    sub_4BE980(fd, &has, 4);
    if (has == 1) {
        this->Slot_374();
        if (ai_int_6c)
            ((Load6C533170*)unit_ai_6c)->Load(fd);
    }
    if (g_6611fc >= 10.30f) {
        sub_4BE980(fd, &field_184, 1);
        sub_4BE980(fd, &id_188, 4);
        sub_4BE980(fd, &field_18C, 4);
        sub_4BE980(fd, &field_190, 4);
    } else {
        field_184 = 0;
        id_188 = -1;
        field_18C = -1.0f;
        field_190 = -1.0f;
    }
    if (g_6611fc >= 10.42f)
        sub_4BE980(fd, &regenCarry_1A8, 4);
    else
        regenCarry_1A8 = 0.0f;
    if (g_6611fc >= 10.46f)
        sub_4BE980(fd, &field_194, 1);
    else
        field_194 = 0;
    return 1;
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
MATCH_FUNC(0x533510)
T545050* TRIBE_Building_Object::Make_533510()
{
    return new T545050(this);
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
MATCH_FUNC(0x533570)
void TRIBE_Building_Object::Save_533570(int fd)
{
    Save_434B20(fd);
    sub_4BEBD0(fd, &field_19C, 1);
    sub_4BEBD0(fd, &overlayShown_19D, 1);
    sub_4BEBD0(fd, &field_195, 1);
    if (field_195)
        ((SaveV08*)master_08)->Save(fd);
    for (int i = 0; i < 6; i++)
        sub_4BEBD0(fd, (short*)&carried_170 + i, 2);
    sub_4BEBD0(fd, &decayTimer_17C, 2);
    sub_4BEBD0(fd, &field_180, 4);
    sub_4BEBD0(fd, &field_1A0, 4);
    int has;
    if (ai_int_6c) {
        has = 1;
        sub_4BEBD0(fd, &has, 4);
        ((SaveV6C*)unit_ai_6c)->Save(fd);
    } else {
        has = 0;
        sub_4BEBD0(fd, &has, 4);
    }
    sub_4BEBD0(fd, &field_184, 1);
    sub_4BEBD0(fd, &id_188, 4);
    sub_4BEBD0(fd, &field_18C, 4);
    sub_4BEBD0(fd, &field_190, 4);
    sub_4BEBD0(fd, &regenCarry_1A8, 4);
    sub_4BEBD0(fd, &field_194, 1);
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
// WIP: same size/shape; VC6 hoists `mov edx,[esp+4]` before the 0x66 compare
// and pushes that edx, while the original loads inside the branch and
// reloads arg1 into eax. Tried float/int arg, int/float bit forms.
MATCH_FUNC(0x5339E0)
void TRIBE_Building_Object::M_5339E0(int a1, char a2)
{
    if (a2 == 0x66)
        *(int*)&field_198 = *(volatile int*)&a1;
    ((T5339Call*)this)->SetHp_52A5A0(a1, a2);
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
MATCH_FUNC(0x533A00)
void TRIBE_Building_Object::AddHp_533A00(float a1, char a2)
{
    if (a2 == 0x66) {
        float* p = &field_198;
        *p += a1;
    }
    ((T5339Call*)this)->AddHp_52A680(a1, a2);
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
MATCH_FUNC(0x533A30)
void TRIBE_Building_Object::MulHp_533A30(float a1, char a2)
{
    if (a2 == 0x66) {
        float* p = &field_198;
        *p *= a1;
    }
    ((T5339Call*)this)->MulHp_52A710(a1, a2);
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
MATCH_FUNC(0x533A60)
void TRIBE_Building_Object::M_533A60(int a1)
{
    this->M_537C90();
    ((RGE_Combat_Object*)this)->M_434BF0(a1);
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
MATCH_FUNC(0x533A80)
void TRIBE_Building_Object::SetType_533A80(M533A80* t)
{
    int snd = ((M533A80*)master_08)->sound_1b4;
    if (snd && objects_24 && objects_24->count_4 > 0) {
        sprite_list_18->Remove_41A820(snd);
        void* old = master_08;
        master_08 = (RGE_Master_Static_Object*)t;
        sprite_list_18->Add_41A760(((M533A80*)master_08)->sound_1b4, 0x5a, 0, 0, 0);
        master_08 = (RGE_Master_Static_Object*)old;
    }
    if (master_08->cls_16 == 0x2f && t->class_16 != 0x2f && ai_int_6c)
        unit_ai_6c->SetStance_4174A0(0);
    ((B435DF0*)this)->SetType_435DF0(t);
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
MATCH_FUNC(0x533B00)
void TRIBE_Building_Object::SetState_533B00(unsigned char state)
{
    if (master_08->id_10 == 0x80 && attribute_amount_held_44 > g_61c584 && state >= 3 && (unsigned char)object_state_48 <= 2)
        ((Vt531120*)this)->V_5C(owner_0C->types_74[0xcc]);
    if (!((RGE_Game_World*)owner_0C->map_8c)->game_state_29) {
        if (state < 3)
            goto base;
        if ((unsigned char)object_state_48 <= 2 && master_08->cls_16 == 1) {
            M_5350A0();
            return;
        }
    }
    if (state < 3)
        goto base;
    if ((unsigned char)object_state_48 <= 2) {
        int snd = ((M533B00*)master_08)->sound_1b4;
        if (snd && objects_24 && objects_24->count_4 > 0)
            sprite_list_18->Remove_41A820(snd);
        if (sprite_list_18) {
            for (int i = 0; i < master_08->damage_graphic_count_9b; i++)
                sprite_list_18->Remove_41A820(((int)(void*)master_08->damage_graphics_9c[i].graphic_00));
        }
        hp_30 = 0.0f;
        if (master_08->cls_16 == 0x2b) {
            switch (master_08->id_10) {
            case 0x11e:
                ((Owner531120**)((RGE_Game_World*)owner_0C->map_8c)->players_4c)[0]->Vt_A4(0x11d, world_x_38, world_y_3c, world_z_40, 0);
                break;
            case 0x12c:
                ((Owner531120**)((RGE_Game_World*)owner_0C->map_8c)->players_4c)[0]->Vt_A4(0x11f, world_x_38, world_y_3c, world_z_40, 0);
                break;
            case 0x12d:
                ((Owner531120**)((RGE_Game_World*)owner_0C->map_8c)->players_4c)[0]->Vt_A4(0x120, world_x_38, world_y_3c, world_z_40, 0);
                break;
            case 0x12e:
                ((Owner531120**)((RGE_Game_World*)owner_0C->map_8c)->players_4c)[0]->Vt_A4(0x121, world_x_38, world_y_3c, world_z_40, 0);
                break;
            case 0x12f:
                ((Owner531120**)((RGE_Game_World*)owner_0C->map_8c)->players_4c)[0]->Vt_A4(0x122, world_x_38, world_y_3c, world_z_40, 0);
                break;
            case 0x130:
                ((Owner531120**)((RGE_Game_World*)owner_0C->map_8c)->players_4c)[0]->Vt_A4(0x124, world_x_38, world_y_3c, world_z_40, 0);
                break;
            case 0x131:
                ((Owner531120**)((RGE_Game_World*)owner_0C->map_8c)->players_4c)[0]->Vt_A4(0x126, world_x_38, world_y_3c, world_z_40, 0);
                break;
            case 0x132:
                ((Owner531120**)((RGE_Game_World*)owner_0C->map_8c)->players_4c)[0]->Vt_A4(0x127, world_x_38, world_y_3c, world_z_40, 0);
                break;
            case 0x133:
                ((Owner531120**)((RGE_Game_World*)owner_0C->map_8c)->players_4c)[0]->Vt_A4(0x128, world_x_38, world_y_3c, world_z_40, 0);
                break;
            case 0x134:
                ((Owner531120**)((RGE_Game_World*)owner_0C->map_8c)->players_4c)[0]->Vt_A4(0x129, world_x_38, world_y_3c, world_z_40, 0);
                break;
            case 0x135:
                ((Owner531120**)((RGE_Game_World*)owner_0C->map_8c)->players_4c)[0]->Vt_A4(0x12a, world_x_38, world_y_3c, world_z_40, 0);
                break;
            }
        }
    }
    if (state == 3 && object_state_48 == 2) {
        M533B00* m = (M533B00*)master_08;
        float sum = g_61c584;
        for (int i = 0; i < 3; i++) {
            if (m->cost[i].type >= 0 && m->cost[i].flag == 1)
                sum += m->cost[i].amount;
        }
        if (m->kind_4 == 0x50) {
            if (!field_1c4) {
                float neg = -sum;
                owner_0C->Vt_78(0x62, neg, 0);
                if (owner_0C->res_a8->f[0x188 / 4] < g_61c584)
                    ((Own52DD40*)owner_0c)->Vt_74(0x62, 0);
                if (master_08->id_10 != 0x52 && master_08->id_10 != 0x114) {
                    owner_0C->Vt_78(0xa5, neg, 0);
                    if (owner_0C->res_a8->f[0x294 / 4] < g_61c584)
                        ((Own52DD40*)owner_0c)->Vt_74(0xa5, 0);
                }
            }
        } else {
            float neg = -sum;
            owner_0C->Vt_78(0x62, neg, 0);
            if (owner_0C->res_a8->f[0x188 / 4] < g_61c584)
                ((Own52DD40*)owner_0c)->Vt_74(0x62, 0);
            owner_0C->Vt_78(0xa4, neg, 0);
            if (owner_0C->res_a8->f[0x290 / 4] < g_61c584)
                ((Own52DD40*)owner_0c)->Vt_74(0xa4, 0);
        }
    }
base:
    this->RGE_Static_Object::SetState_52AC50(state);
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
// 0x533FC0 — vtable +0x358: units of master class 0x3A/1/0x2A skip the
// +0x74 refresh; the others set the +0x1A4 flag and tail-jump to slot +0x74.
MATCH_FUNC(0x533FC0)
void TRIBE_Building_Object::M_533FC0()
{
    short cls = master_08->cls_16;
    if (cls != 0x3a && cls != 1 && cls != 0x2a) {
        field_1A4 = 1;
        this->ZeroHp_74();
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
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x533FF0)
void TRIBE_Building_Object::Damage_533FF0(int a1, int a2, float a3, Owner531120* a4, RGE_Combat_Object* a5, int a6)
{
    float sum = 0.0f;
    float old = hp_30;
    if (hp_30 < 1.0)
        return;
    TRIBE_Building_Object* att = (TRIBE_Building_Object*)a5;
    if (((M533FF0*)master_08)->f1b0 == 1 && !acts_130->M_4060A0()) {
        float d = this->Diff_48CBC0((RGE_Action_Object*)a5, 0, 0);
        if (d > -1.2 && d < 1.2) {
            a3 = a3 * 0.66f;
            int s = ((M533FF0*)master_08)->snd_1ac;
            if (s >= 0) {
                void* snd = ((void**)((RGE_Game_World*)owner_0C->map_8c)->sprites_44)[s];
                if (snd) {
                    if (!((Spr533FF0*)sprite_list_18)->Has_41AC30(snd)) {
                        ((Spr533FF0*)sprite_list_18)->Play_41A760(snd, 0x3c, 0, 0, facet_35);
                        ((Spr533FF0*)sprite_list_18)->M_41AC00(snd, 3);
                    }
                    overlayShown_19D = 1;
                }
            }
        }
    }
    if (((M533FF0*)master_08)->f1b0 == 2 && ai_int_6c && ((AI533FF0*)unit_ai_6c)->M_4175B0() &&
        !acts_130->M_4060A0() && ((M533FF0*)att->master_08)->field_134 < 0.2f) {
        float d = this->Diff_48CBC0((RGE_Action_Object*)a5, 0, 0);
        if (d > -1.2 && d < 1.2) {
            float dmg = ((Vt531120*)this)->V10C(att);
            if (att->master_08->type_04 == 0x46 && att->M_537770())
                dmg = dmg * 4.0f;
            M533FF0* m = (M533FF0*)master_08;
            ((Vt531120*)att)->V78(m->field_128, m->field_12c, dmg, owner_0C, (int)this, 1);
            if (att->hp_30 <= 1.0)
                a3 = 0.0f;
        }
    }
    ((RGE_Combat_Object*)this)->Damage_4355E0(a1, a2, a3, a4, a5, 1);
    if (hp_30 < 1.0) {
        if (!this->M_407BD0(att->master_08->cls_16))
            this->SetAttr_52B350(0.0f, 0, 1);
        if (master_08->id_10 == 0x252 && owner_0C->id_9c)
            this->ChangeOwner_408960((RGE_Player*)(((Owner531120**)((RGE_Game_World*)owner_0C->map_8c)->players_4c)[0]));
    }
    if (old - hp_30 < 1.0)
        hp_30 = old - g_61c598;
    if (owner_0C->id_9c <= 0 || !(hp_30 < g_61c598))
        return;
    a4->Vt_78(0x14, 1.0f, 0);
    owner_0C->Vt_78(0x9a, 1.0f, 0);
    switch (owner_0C->id_9c) {
    case 1: a4->Vt_78(0x45, 1.0f, 0); break;
    case 2: a4->Vt_78(0x46, 1.0f, 0); break;
    case 3: a4->Vt_78(0x47, 1.0f, 0); break;
    case 4: a4->Vt_78(0x48, 1.0f, 0); break;
    case 5: a4->Vt_78(0x49, 1.0f, 0); break;
    case 6: a4->Vt_78(0x4a, 1.0f, 0); break;
    case 7: a4->Vt_78(0x4b, 1.0f, 0); break;
    case 8: a4->Vt_78(0x4c, 1.0f, 0); break;
    }
    switch (a4->id_9c) {
    case 1: owner_0C->Vt_78(0x88, 1.0f, 0); break;
    case 2: owner_0C->Vt_78(0x89, 1.0f, 0); break;
    case 3: owner_0C->Vt_78(0x8a, 1.0f, 0); break;
    case 4: owner_0C->Vt_78(0x8b, 1.0f, 0); break;
    case 5: owner_0C->Vt_78(0x8c, 1.0f, 0); break;
    case 6: owner_0C->Vt_78(0x8d, 1.0f, 0); break;
    case 7: owner_0C->Vt_78(0x8e, 1.0f, 0); break;
    case 8: owner_0C->Vt_78(0x8f, 1.0f, 0); break;
    }
    for (int i = 0; i < 3; i++) {
        if (((M533FF0*)master_08)->cost[i].type >= 0 && ((M533FF0*)master_08)->cost[i].flag == 1)
            sum += ((M533FF0*)master_08)->cost[i].amount;
    }
    a4->Vt_78(0xaa, sum, 0);
    owner_0C->Vt_78(0x98, sum, 0);
    switch (owner_0C->id_9c) {
    case 1: a4->Vt_78(0x6e, sum, 0); break;
    case 2: a4->Vt_78(0x6f, sum, 0); break;
    case 3: a4->Vt_78(0x70, sum, 0); break;
    case 4: a4->Vt_78(0x71, sum, 0); break;
    case 5: a4->Vt_78(0x72, sum, 0); break;
    case 6: a4->Vt_78(0x73, sum, 0); break;
    case 7: a4->Vt_78(0x74, sum, 0); break;
    case 8: a4->Vt_78(0x75, sum, 0); break;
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
MATCH_FUNC(0x534580)
void TRIBE_Building_Object::SetOwner_534580(Owner531120* p)
{
    if (id_04 >= 0) {
        for (int i = 0; i < 9; i++)
            if (sprites_138[i])
                sprites_138[i]->color_5 = (unsigned char)p->id_9c;
    }
    if (master_08->cls_16 == 1) {
        RGE_Action_Object::ChangeOwner_408960((RGE_Player*)p);
        return;
    }
    if (!p->types_74[master_08->id_10])
        return;
    if (selected_36 & 1)
        owner_0C->SelectRemove_4AD860(this);
    TakeMode2Attrs_527680();
    owner_0C->Vt_114(this, sleep_flag_49, dopple_flag_4a, owner_node_58);
    owner_node_58 = p->Vt_110(this, sleep_flag_49, dopple_flag_4a);
    if (object_state_48 == 2)
        this->Unexplore_F4((RGE_Player*)(owner_0C), 0, -1, 0);
    sub_532F10(this, -1.0f);
    owner_0C = p;
    sub_532F10(this, 1.0f);
    if (M_537C50()) {
        ((Master627428*)master_08)->f6d = p->types_74[master_08->id_10]->f6d;
        if (master_08->id_10 == 0x252)
            ((Master627428*)master_08)->f2c = p->types_74[0x252]->f2c;
    }
    if (object_state_48 == 2)
        this->Explore_F0((RGE_Player*)(owner_0C), 0, -1, 0);
    GiveAttrs_5275B0();
    if (ai_int_6c)
        ((C_cluster_416ED0*)unit_ai_6c)->M_419700(owner_0C->map_8c->f10);
    this->M_407BF0(id_04, id_04, 0x20b, p->id_9c, 0, 0);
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
// 0x534700 — travel factor: 1.25 when the +0x368 slot accepts a1, else 0.75
// when this's +0x40 is below a1's, else 1.0; doubled when the master is kind 3
// and the +0x130 action list has code 0x85.
MATCH_FUNC(0x534700)
float TRIBE_Building_Object::TravelFactor_534700(TRIBE_Building_Object* a1)
{
    float v = 1.0f;
    if (this->Slot_368(a1))
        v = 1.25f;
    else if (world_z_40 < a1->world_z_40)
        v = 0.75f;
    if (((Master627428*)master_08)->f1b0 == 3 && M_537770())
        return v + v;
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
// 0x534770 — spawn (vtable +0x334): units with a +0x198 batch size emit
// up to that many (minus the +0x19C pending count) through 0x534C10, each at
// a random offset in the master's +0x19C/+0x1A0 box; the first spawn of a
// batch (or no batch) then goes through base 0x435170.
// 2026-12-20 cleaned-types wave: MATCH. The batch size is the master's
// unsigned char +0x198 read twice (no int local: mov bl/test bl/jbe), the
// count lives in one variable with the random k (no k local), and the
// "no random step" block sits between the two tests (class 0xD jumps into it).
MATCH_FUNC(0x534770)
char TRIBE_Building_Object::Spawn_534770(float x, float y, float z, int a4)
{
    char first = 0;
    Master627428* m = (Master627428*)master_08;
    if (m->f144 < 0 && (m->f1a8 < 0 || m->f1a8 >= owner_0C->f70))
        return 0;
    if (m->f198 > 0) {
        int v = (int)field_198;
        if (!field_19C)
            first = 1;
        if (v > m->f198)
            v = m->f198;
        int n = v - (unsigned char)field_19C;
        int count;
        if (m->class_16 == 0xd)
            goto ELSE;
        if (m->f19c <= 0.0f && m->f1a0 <= 0.0f)
            count = 1;
        else
            count = rand() * 2 / 0x7fff + 1;
        if (count >= n) {
        ELSE:
            count = n;
            field_19C = 0;
        } else {
            field_168 = 0.05f;
            field_19C += count;
        }
        if (first)
            count--;
        for (int i = 0; i < count; i++) {
            m = (Master627428*)master_08;
            float dx = rand() * m->f19c * 3.0518509e-05f - m->f19c * 0.5f;
            m = (Master627428*)master_08;
            float dy = rand() * m->f1a0 * 3.0518509e-05f - m->f1a0 * 0.5f;
            sub_534C10(x, y, z, a4, dx, dy, 0, 0);
        }
        if (!first)
            return 0;
    }
    if (((Master627428*)master_08)->f144 >= 0)
        return Fire_435170(x, y, z, a4);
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
// 0x534940 — vtable +0x338: stance upkeep for a target command. Random
// wander increments, posture timer, and a per-unit summon loop.
// WIP: 736 vs 719 bytes. Decoded structure now correct: initial gate on master
// f10 (+0x10), 0xd/0x36 gates on class_16 (+0x16), 0x49/0x22f also on f10;
// f19c/f1a0 random arm is `> g_61c584` (r=1 only when both <= 0); mb==0 jumps
// past the n=k/changed block to the f144 gate; d reuses target's dead arg home
// [e+4]; fail block shared at 0x53499e. Remaining diff is register allocation:
// original caches target in ebp (early push ebp) and keeps this in esi, while
// ours puts target in edi, this in esi, and saves ebp/ebx for late temporaries
// (push ebx then mov ebp,[esp+0x20]); our frame also uses extra spill slots for
// mb/tb/d. Tried master-no-cache and const target-local variants; both 736.
// WIP: 111 instructions differ (was 131; permute: comm swaps, inlined f1a8/f198 reads, reordered r2/fa declarations, parens around f1a0/f3c; rejected candidate moving tb=field_19C after tb==0 check (uninitialized tb), used valid variant moving k=t before tb read; cleaned blank/outer condition parens). Left: register/scheduling differences.
// logic-check 2026-12-16: imms 0/1, call pushes = bug fixed: field_198 went through ftol_5FCA14(float) (= __ftol, which converts ST0) with the float pushed on the stack, so ST0 was garbage; now a plain (int) cast like the original's fld+ftol (111 -> 102)
// 2026-12-17 big-WIP wave: 102 -> 95. The count/stance middle is plain
// if/else now (no goto lower), the master's byte count is a local tested
// `mb <= 0` (original `test bl,bl; ja`). Left: registers. The original keeps
// target in ebp, the CSE'd master_08 in edi, mb in bl (ebx pushed late, only on
// this path) and spills d into target's dead home; ours gives ebx to the
// master, edi to target, ebp to d and spills mb/tb. The k < d "lower" arm is
// still laid out inline (original: after the V170 block); else-first and
// `||` spellings give the same layout.
WIP_FUNC(0x534940)
bool TRIBE_Building_Object::M_534940(RGE_Static_Object* target, int a2)
{
    int n = 0;
    char changed = 0;
    unsigned char tb;
    int t, k, d;
    RGE_Static_Object* const tg = target;
    if (tg) {
        if (master_08->id_10 == 0x20f
            || 0x210 == master_08->id_10
            || 0x2c2 == master_08->id_10) {
            if (object_state_48 == 2) {
                owner_0C->Vt_A4(0x70, world_x_38, world_y_3c, world_z_40, 0);
                this->ZeroHp_74();
                goto fail;
            }
        }
        if (((Master627428*)master_08)->f144 < 0) {
            
            if (((Master627428*)master_08)->f1a8 < 0 || ((Master627428*)master_08)->f1a8 >= owner_0C->f70)
                return sub_434FB0(tg, a2);
        }
        unsigned char mb = ((Master627428*)master_08)->f198;
        if (mb <= 0) {
            changed = 1;
            goto gate;
        }
        k = (int)field_198;
        tb = field_19C;
        if (tb == 0)
            changed = 1;
        if (k > mb)
            k = mb;
        d = k - tb;
        if (0xd != master_08->cls_16) {
            if (((Master627428*)master_08)->f19c > g_61c584 || ((Master627428*)master_08)->f1a0 > g_61c584)
                k = rand_5FCA45() * 2 / 32767 + 1;
            else
                k = 1;
        } else
            k = d;
        if (k < d) {
            field_168 = 0.05f;
            field_19C = (char)(field_19C + (char)k);
        } else {
            k = d;
            field_19C = 0;
            if (master_08->id_10 == 0x49 || master_08->id_10 == 0x22f)
                this->M_407BF0(id_04, id_04, 0x200, 0x258, -1, 0);
        }
after_n:
        n = k;
        if (changed) {
            k--;
            n = k;
        }
gate:
        if (((Master627428*)master_08)->f144 >= 0 || n > 0) {
            Owner531120* o = tg->owner_0C;
            if (o->id_9c > 0) {
                S534940Obj* ob = (S534940Obj*)o->Vt_A4(0x70, tg->world_x_38, tg->world_y_3c, tg->world_z_40, 0);
                if (ob && master_08->cls_16 == 0x36)
                    ob->f44 = ob->f44 + ob->f44;
            }
            if (n > 0) {
                do {
                    int r1 = rand_5FCA45();
                    int r2 = rand_5FCA45();
                    float fa = (float)((float)r1 * ((Master627428*)master_08)->f19c * g_61cca0
                                       - ((Master627428*)master_08)->f19c * g_61c588);
                    float fb = (float)((float)r2 * ((Master627428*)master_08)->f1a0 * g_61cca0
                                       - (((Master627428*)master_08)->f1a0) * g_61c588);
                    RGE_Master_Static_Object* g = tg->master_08;
                    float f3 = (g->height_3c) * g_61c588 + tg->world_z_40;
                    sub_534C10(tg->world_x_38, tg->world_y_3c, f3, a2, fa, fb, 0, tg);
                    k--;
                } while (k != 0);
            }
        }
        if (changed && ((Master627428*)master_08)->f144 >= 0)
            return sub_434FB0(tg, a2);
    }
fail:
    return false;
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
MATCH_FUNC(0x534C10)
bool TRIBE_Building_Object::sub_534C10(float x, float y, float z, int a4, float fa, float fb, float dz, RGE_Static_Object* target)
{
    float c = cos(angle_B8);
    float s = sin(angle_B8);
    float ns = -s;
    x = ns * fa + c * fb + x;
    y = c * fa + s * fb + y;
    z += dz;
    Master627428* m = (Master627428*)master_08;
    if (m->f1a4 <= g_61c584) {
        fa = m->f14c;
        fb = m->f150;
        dz = m->f154;
    } else {
        fa = fa / m->f1a4 + m->f14c;
        fb = fb / m->f1a4 + m->f150;
        dz = dz / m->f1a4 + m->f154;
    }
    float X = ns * fa + c * fb + world_x_38;
    float Y = c * fa + s * fb + world_y_3c;
    float Z = dz + world_z_40;
    float b = m->f38;
    float a = m->f34;
    float r = sqrt(a * a + b * b);
    float d = r + m->field_134 + g_61e690;
    T534C10Obj* ob;
    int w = m->f1a8;
    if (w >= 0 && w < owner_0C->f70) {
        ob = (T534C10Obj*)((VtMFB0*)owner_0C->types_74[w])->V_1C(owner_0C, X, Y, Z);
        if (ob) {
            ob->TargetPoint_487D10(0, x, y, z, d, field_164, target);
            goto tag;
        }
    }
    ob = (T534C10Obj*)((VtMFB0*)owner_0C->types_74[((Master627428*)master_08)->f144])->V_1C(owner_0C, X, Y, Z);
    if (!ob)
        goto done;
    ob->TargetPoint_487D10(a4, x, y, z, d, field_164, target);
tag:
    ob->f178 = id_04;
done:
    if (master_08->id_10 != 0x49
        && master_08->id_10 != 0x22f)
        this->M_407BF0(id_04, id_04, 0x200, 0x258, -1, 0);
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
MATCH_FUNC(0x534E10)
char TRIBE_Building_Object::M_534E10(TRIBE_Building_Object* a1, int a2, int a3, int a4, int a5, float a6)
{
    if (!a1)
        return false;
    if (g_game_6645c4->field_9DC != 0) {
        if (master_08->id_10 == 0x7a ||
            master_08->id_10 == 0x7b) {
            this->M_407BF0(id_04, id_04, 0x200, 0x258, a1->id_04, 0);
            a1->ZeroHp_74();
            return true;
        }
    }
    if (((Master627428*)master_08)->field_138 > g_61C584 &&
        ((Master627428*)master_08)->field_134 < g_627c00) {
        ((Vt531120*)this)->V330(a3, a4, a5, a2, a1, 0);
        this->M_407BF0(id_04, id_04, 0x200, 0x258, a1->id_04, 0);
        int n = rand_5FCA45() * 100;
        int q = n / 32767;
        if (q <= ((Master627428*)master_08)->field_146) {
            float f = (((Vt531120*)this)->V10C(a1));
            void* own = owner_0C;
            Master627428* g = (Master627428*)master_08;
            float r = f * a6;
            ((V78I534E10*)a1)->V78(g->field_128, g->field_12c, *(int*)&r, own, a2, 1);
        }
        return true;
    }
    char res = ((T4354E0*)this)->M_4354E0(a1, a2, a3, a4, a5, a6);
    if (a1->hp_30 < g_61c598 && master_08->id_10 == 0x2a)
        a1->SetAttr_52B350(0.0f, 0, 1);
    return res;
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
// kind 4 and report the last one's +2 value as the out a, else the +0x120 byte;
// the out b is the master's +0x15C word.
// No `n > 0` guard (VC6 tests the bound in memory against i = 0) and a
// record pointer `&arr[i]`.
MATCH_FUNC(0x534FB0)
void TRIBE_Building_Object::Attack_534FB0(short* a, short* b)
{
    *a = (short)((Master627428*)master_08)->b_120;
    if (((Master627428*)master_08)->arr_124 != 0) {
        for (int i = 0; i < ((Master627428*)master_08)->n_122; i++) {
            R534FB0* r = &((Master627428*)master_08)->arr_124[i];
            if (r->kind_0 == 4)
                *a = r->value_2;
        }
    }
    *b = ((Master627428*)master_08)->w_15c;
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
// 0x535020 — vtable +0x35C: sibling of 534FB0 for kind 3; the out a starts at
// -1 and falls back to the master's +0x120 byte when no record matched; the
// out b is the master's +0x184 word.
MATCH_FUNC(0x535020)
void TRIBE_Building_Object::M_535020(short* a, short* b)
{
    *a = -1;
    if (((Master627428*)master_08)->arr_124 != 0) {
        for (int i = 0; i < ((Master627428*)master_08)->n_122; i++) {
            R534FB0* r = &((Master627428*)master_08)->arr_124[i];
            if (r->kind_0 == 3)
                *a = r->value_2;
        }
    }
    if (*a == -1)
        *a = (short)((Master627428*)master_08)->b_120;
    *b = ((Master627428*)master_08)->w_184;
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
// WIP: 37 diff lines, loop rotation only: the original reloads y0 in loop 1's
// latch and x0 at loop 2's head (entry jumps over it); ours does the reverse.
// Tried reversed/lt conditions, short casts, decl orders, permute 6x40.
// W10: SymPad scan 0..65: flat (not the symbol counter).
// 2026-12-21 wave 6 (12 -> 5): the post-loop inside_obj_20 x/y reads through `RGE_Static_Object** pp =
// &inside_obj_20;` (E5's slotcombo sweep: sites 3 and 4 of 4). Left: the loop rotation above; slot pointers
// to y0/x0 at their loop uses are copy-propagated (all 25 subsets 5), loopx/swap2 no gain.
WIP_FUNC(0x5350A0)
void TRIBE_Building_Object::M_5350A0()
{
    RGE_Static_Object** pp = &inside_obj_20;
    int x0, y0;
    float fx, fy;
    if (inside_obj_20) {
        x0 = (int)inside_obj_20->world_x_38;
        y0 = (int)inside_obj_20->world_y_3c;
    } else {
        x0 = (int)world_x_38;
        y0 = (int)world_y_3c;
    }
    int x1 = x0;
    int y1 = y0;
    RGE_Map* map = ((RGE_Game_World*)owner_0C->map_8c)->map_34;
    int maxx = map->width - 1;
    int maxy = map->height - 1;
    for (;;) {
        for (int i = x0; i <= x1; i++) {
            unsigned char t = map->TerrainAt_481740(i, y0);
            if (t != 1 && t != 2) {
                fx = i + g_61c588;
                fy = y0 + g_61c588;
                if (!((Master5350A0*)master_08)->V24(owner_0C, fx, fy, 0, 1, 1, 1, 0, 1, 1, 0, 0))
                    goto place;
            }
            t = map->TerrainAt_481740(i, y1);
            if (t != 1 && t != 2) {
                fx = i + g_61c588;
                fy = y1 + g_61c588;
                if (!((Master5350A0*)master_08)->V24(owner_0C, fx, fy, 0, 1, 1, 1, 0, 1, 1, 0, 0))
                    goto place;
            }
        }
        for (int j = y0 + 1; j <= y1 - 1; j++) {
            unsigned char t = map->TerrainAt_481740(x0, j);
            if (t != 1 && t != 2) {
                fx = x0 + g_61c588;
                fy = j + g_61c588;
                if (!((Master5350A0*)master_08)->V24(owner_0C, fx, fy, 0, 1, 1, 1, 0, 1, 1, 0, 0))
                    goto place;
            }
            t = map->TerrainAt_481740(x1, j);
            if (t != 1 && t != 2) {
                fx = x1 + g_61c588;
                fy = j + g_61c588;
                if (!((Master5350A0*)master_08)->V24(owner_0C, fx, fy, 0, 0, 1, 1, 0, 1, 1, 0, 0))
                    goto place;
            }
        }
        if (x0 == 0 && x1 == maxx && y0 == 0 && y1 == maxy)
            break;
        if (x0 > 0)
            x0--;
        if (y0 > 0)
            y0--;
        if (x1 < maxx)
            x1++;
        if (y1 < maxy)
            y1++;
    }
    if (inside_obj_20) {
        fx = (*pp)->world_x_38;
        fy = (*pp)->world_y_3c;
    } else {
        fx = world_x_38;
        fy = world_y_3c;
    }
place:
    SetPos_52B820(fx, fy, world_z_40);
    if (inside_obj_20)
        this->M_52AF30();
    this->SetLocation_48CF00(fx, fy, world_z_40);
    this->ChangeOwner_408960((RGE_Player*)(((void**)((RGE_Game_World*)owner_0C->map_8c)->players_4c)[0]));
    this->MoveTo_408200(0, fx, fy, world_z_40);
    hp_30 = 1.0f;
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
// 0x5353E0 — can take more: 0x52AE20 passes and, for a class-9 resource
// holder that is not type 0x50, carried + amount stays below the cap (+0x30).
MATCH_FUNC(0x5353E0)
bool TRIBE_Building_Object::CanTakeMore_5353E0()
{
    if (!Less_52AE20())
        return 0;
    if (attribute_type_held_4c == 9) {
        Master627428* m = (Master627428*)master_08;
        if (m->kind_4 != 0x50) {
            int n = 0;
            if (objects_24)
                n = *(int*)((char*)objects_24 + 4);
            int c = (int)(n + attribute_amount_held_44);
            unsigned char cap = *((unsigned char*)m + 0x30);
            bool r = c < cap;
            return r;
        }
    }
    return 1;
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
// 0x535440 / 0x535480 — garrison into / out of +0x20: a type-0x50 holder
// also gets the owner's visibility (vtable +0xF0 / +0xF4, kind 5).
MATCH_FUNC(0x535440)
void TRIBE_Building_Object::Garrison_535440(TRIBE_Building_Object* o, int a2)
{
    Base_435A50(o, a2);
    if (inside_obj_20 == o && o->master_08->type_04 == 0x50)
        o->Explore_F0((RGE_Player*)(owner_0C), 0, 5, 0);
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
MATCH_FUNC(0x535480)
void TRIBE_Building_Object::Ungarrison_535480()
{
    TRIBE_Building_Object* g = (TRIBE_Building_Object*)inside_obj_20;
    if (!g)
        return;
    g->Detach_EC(this);
    if (inside_obj_20 == g)
        return;
    if (g->master_08->type_04 == 0x50)
        g->Unexplore_F4((RGE_Player*)(owner_0C), 0, 5, 0);
    if (inside_obj_20 != g)
        field_180 = 0;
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
MATCH_FUNC(0x5354D0)
int TRIBE_Building_Object::Task_5354D0(int id, int a2)
{
    TRIBE_Building_Object* target = owner_0C->map_8c->Get_5EA420(id);
    if (!target)
        return 0;
    if (!a2 && acts_130->M_4060A0() == 1 && acts_130->Top_406170()->Target_4C() == target &&
        acts_130->Top_406170()->Kind_18() == 0x6e)
        return 1;
    if (acts_130->M_4060A0() == 1 && acts_130->Top_406170()->Kind_18() == 0x6e) {
        acts_130->Top_406170()->Retarget_34(target, target->world_x_38, target->world_y_3c, target->world_z_40);
        return 1;
    }
    TKey545850* r = ((Vt531120*)this)->V_320(target, target->world_x_38, target->world_y_3c, target->world_z_40, -1);
    if (!r)
        return 0;
    T543310* task = new T543310((int)this, r, (int)target);
    if (!task)
        return 0;
    acts_130->Clear_4058C0();
    this->SetAction_408850(task);
    return 1;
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
MATCH_FUNC(0x535660)
int TRIBE_Building_Object::Task_535660(int id, int a2)
{
    TRIBE_Building_Object* target = owner_0C->map_8c->Get_5EA420(id);
    if (!target)
        return 0;
    if (!a2 && acts_130->M_4060A0() == 1 && acts_130->Top_406170()->Target_4C() == target &&
        acts_130->Top_406170()->Kind_18() == 0x68)
        return 1;
    if (acts_130->M_4060A0() == 1 && acts_130->Top_406170()->Kind_18() == 0x68) {
        acts_130->Top_406170()->Retarget_34(target, target->world_x_38, target->world_y_3c, target->world_z_40);
        return 1;
    }
    TKey545850* r = ((Vt531120*)this)->V_320(target, target->world_x_38, target->world_y_3c, target->world_z_40, -1);
    if (!r)
        return 0;
    T53F470* task = new T53F470((int)this, r, (int)target);
    if (!task)
        return 0;
    acts_130->Clear_4058C0();
    this->SetAction_408850(task);
    return 1;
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
MATCH_FUNC(0x5357F0)
int TRIBE_Building_Object::Task_5357F0(int id, int a2)
{
    TRIBE_Building_Object* target = owner_0C->map_8c->Get_5EA420(id);
    if (!target)
        return 0;
    if (!a2 && acts_130->M_4060A0() == 1 && acts_130->Top_406170()->Target_4C() == target &&
        acts_130->Top_406170()->Kind_18() == 0x69)
        return 1;
    if (acts_130->M_4060A0() == 1 && acts_130->Top_406170()->Kind_18() == 0x69) {
        acts_130->Top_406170()->Retarget_34(target, target->world_x_38, target->world_y_3c, target->world_z_40);
        return 1;
    }
    TKey545850* r = ((Vt531120*)this)->V_320(target, target->world_x_38, target->world_y_3c, target->world_z_40, -1);
    if (!r)
        return 0;
    T542A80* task = new T542A80((int)this, r, (int)target);
    if (!task)
        return 0;
    acts_130->Clear_4058C0();
    this->SetAction_408850(task);
    return 1;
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
MATCH_FUNC(0x535980)
int TRIBE_Building_Object::Task_535980(int id, int a2)
{
    TRIBE_Building_Object* target = owner_0C->map_8c->Get_5EA420(id);
    if (!target)
        return 0;
    if (!a2 && acts_130->M_4060A0() == 1 && acts_130->Top_406170()->Target_4C() == target &&
        acts_130->Top_406170()->Kind_18() == 0x6a)
        return 1;
    if (acts_130->M_4060A0() == 1 && acts_130->Top_406170()->Kind_18() == 0x6a) {
        acts_130->Top_406170()->Retarget_34(target, target->world_x_38, target->world_y_3c, target->world_z_40);
        return 1;
    }
    void* t;
    if (((Master627428*)master_08)->f10c == 1 && (t = owner_0C->types_74[0x9c]) != 0 ||
        ((Master627428*)master_08)->f10c == 2 && (t = owner_0C->types_74[0xde]) != 0)
        ((Vt531120*)this)->V_5C(t);
    TKey545850* r = ((Vt531120*)this)->V_320(target, target->world_x_38, target->world_y_3c, target->world_z_40, 0x6a);
    if (!r)
        return 0;
    T548640* task = new T548640((int)this, r, (int)target);
    if (!task)
        return 0;
    acts_130->Clear_4058C0();
    this->SetAction_408850(task);
    return 1;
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
MATCH_FUNC(0x535B50)
int TRIBE_Building_Object::Task_535B50(int id, int a2)
{
    TRIBE_Building_Object* target = owner_0C->map_8c->Get_5EA420(id);
    if (!target)
        return 0;
    if (!a2 && acts_130->M_4060A0() == 1 && acts_130->Top_406170()->Target_4C() == target &&
        acts_130->Top_406170()->Kind_18() == 0x65)
        return 1;
    if (acts_130->M_4060A0() == 1 && acts_130->Top_406170()->Kind_18() == 0x65) {
        acts_130->Top_406170()->Retarget_34(target, target->world_x_38, target->world_y_3c, target->world_z_40);
        return 1;
    }
    TKey545850* r = ((Vt531120*)this)->V_320(target, target->world_x_38, target->world_y_3c, target->world_z_40, -1);
    if (!r)
        return 0;
    T53D900* task = new T53D900((int)this, r, (int)target);
    if (!task)
        return 0;
    acts_130->Clear_4058C0();
    this->SetAction_408850(task);
    return 1;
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
MATCH_FUNC(0x535CE0)
int TRIBE_Building_Object::Task_535CE0(int id, int a2)
{
    TRIBE_Building_Object* target = owner_0C->map_8c->Get_5EA420(id);
    if (!target)
        return 0;
    if (!a2 && acts_130->M_4060A0() == 1 && acts_130->Top_406170()->Target_4C() == target &&
        acts_130->Top_406170()->Kind_18() == 0x6f)
        return 1;
    if (acts_130->M_4060A0() == 1 && acts_130->Top_406170()->Kind_18() == 0x6f) {
        acts_130->Top_406170()->Retarget_34(target, target->world_x_38, target->world_y_3c, target->world_z_40);
        return 1;
    }
    TKey545850* r = ((Vt531120*)this)->V_320(target, target->world_x_38, target->world_y_3c, target->world_z_40, -1);
    if (!r)
        return 0;
    T54B0F0* task = new T54B0F0((int)this, r, (int)target);
    if (!task)
        return 0;
    acts_130->Clear_4058C0();
    this->SetAction_408850(task);
    return 1;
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
MATCH_FUNC(0x535E70)
bool __stdcall TRIBE_Building_Object::M_535E70(int id)
{
    if (id == 0x32 || id == 0x2d)
        return true;
    return false;
}
#undef VO531120
#undef VS531120
#undef V16_531120

#define VO531120(n) virtual void vo_##n();
#define VS531120(n) virtual void vs_##n();
#define V16_531120(p) VS531120(p##0) VS531120(p##1) VS531120(p##2) VS531120(p##3) VS531120(p##4) VS531120(p##5) VS531120(p##6) VS531120(p##7) VS531120(p##8) VS531120(p##9) VS531120(p##a) VS531120(p##b) VS531120(p##c) VS531120(p##d) VS531120(p##e) VS531120(p##f)
MATCH_FUNC(0x535E90)
char TRIBE_Building_Object::Check_535E90(int a2)
{
    int* v2 = (int*)this->master_08;
    int v3 = *(__int16*)((char*)v2 + 22);
    char result;
    if (v3 != 9 && v3 != 10 && v3 != 58 || a2 == 4 ||
        *(unsigned char*)((char*)v2 + 4) == 60)
        result = 1;
    else
        result = 0;
    return result;
}
#undef VO531120
#undef VS531120
#undef V16_531120

#define VO531120(n) virtual void vo_##n();
#define VS531120(n) virtual void vs_##n();
#define V16_531120(p) VS531120(p##0) VS531120(p##1) VS531120(p##2) VS531120(p##3) VS531120(p##4) VS531120(p##5) VS531120(p##6) VS531120(p##7) VS531120(p##8) VS531120(p##9) VS531120(p##a) VS531120(p##b) VS531120(p##c) VS531120(p##d) VS531120(p##e) VS531120(p##f)
MATCH_FUNC(0x535EC0)
unsigned char TRIBE_Building_Object::IsOther_535EC0()
{
    int v = master_08->cls_16;
    if (v == 0x15 || v == 2)
        return 0;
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
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x535EE0)
void TRIBE_Building_Object::MakeAI_535EE0()
{
    if (ai_int_6c) {
        delete (Del535EE0*)unit_ai_6c;
        ai_int_6c = 0;
    }
    Master627428* m = (Master627428*)master_08;
    short cls = m->class_16;
    if (cls == 0x36 || cls == 0x33 || m->f10 == 0x23 || m->f10 == 0x1a6 || m->f10 == 0x224 ||
        m->f10 == 0x118 || m->f10 == 0x226 || m->f10 == 0x24c || m->f10 == 0x24 ||
        m->f10 == 0x117 || m->f10 == 0x21e) {
        ai_int_6c = (int)new C_vt62A7F0_588CF0((RGE_Action_Object*)this, 10);
    } else {
        switch (cls) {
        case 1:
            ai_int_6c = (int)new C_vt62A628_588330((int)this, 5);
            break;
        case 4:
            ai_int_6c = (int)new C_vt62A0C0_584C90((int)this, 10);
            break;
        case 0x12:
        case 0x2b:
        case 0x35:
            ai_int_6c = (int)new C_vt62A1AC_585DE0((int)this, 10);
            break;
        case 9:
        case 0x3b:
            ai_int_6c = (int)new C_vt629E10_583FA0(this, 10);
            break;
        case 0xa:
            if (m->f10 == 0x30)
                ai_int_6c = (int)new C_vt629EF4_584580(this, 10);
            else
                ai_int_6c = (int)new C_vt629FD8_584870((int)this, 10);
            break;
        case 0x15:
            ai_int_6c = (int)new C_vt62A460_587300((int)this, 10);
            break;
        case 2:
        case 0x13:
            ai_int_6c = (int)new C_vt62A298_586A00((int)this, 10);
            break;
        case 0x14:
            ai_int_6c = (int)new C_vt62A37C_586FC0((int)this, 10);
            break;
        case 3:
        case 0x1b:
        case 0x27:
        case 0x31:
        case 0x33:
        case 0x34:
            if (cls == 0x34 || m->f1a8 >= 0)
                ai_int_6c = (int)new C_vt62A70C_5888D0((int)this, 10);
            else
                ai_int_6c = (int)new C_vt62A8D8_589520((int)this, 10);
            break;
        case 5: case 7: case 8: case 0xb: case 0xe: case 0xf: case 0x10:
        case 0x1d: case 0x1e: case 0x1f: case 0x20: case 0x21: case 0x22: case 0x3a:
            break;
        default:
            ai_int_6c = (int)new C_vt62A544_5876D0((T62A544Unit*)this, 10);
            break;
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
#undef AI535EE0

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
MATCH_FUNC(0x5362A0)
int TRIBE_Building_Object::Scan_5362A0(TRIBE_Building_Object* from, int x, int y, float x0, float y0,
                            float x1, float y1, Map531550* map, TRIBE_Building_Object* last,
                            float* angle, int* count)
{
    if (y < 0 || y >= map->height_c || x < 0 || x >= map->width_8)
        return 0;
    Tile531550* t = &map->rows[y][x];
    for (int i = 0; i < t->count_d; i++) {
        TRIBE_Building_Object* o = t->objs_14[i];
        if (o->master_08->cls_16 != 0x22 || o == last)
            continue;
        last = o;
        if (*(int*)angle == 0xbf800000) {
            *angle = (float)atan2(from->world_y_3c - world_y_3c, from->world_x_38 - world_x_38);
            if (*angle < 0.0f)
                *angle += g_62117c;
        }
        int k = o->facet_35;
        if (sub_5532F0(x0, y0, x1, y1, x0 + g_655c70[k].off[0], y0 + g_655c70[k].off[1],
                       x1 + g_655c70[k].off[2], y1 + g_655c70[k].off[3])) {
            if (k < 0x19 && *angle >= g_655c70[k].a0 && *angle <= g_655c70[k].a1 ||
                *angle >= g_655c70[k].b0 && *angle <= g_655c70[k].b1) {
                (*count)++;
                return 1;
            }
            (*count)--;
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
// 0x536450 — line of sight from this to `from` when this is not higher:
// step the segment in half-tile increments and, on each new tile, ask slot
// +0x364 (0x5362A0) about that tile and, failing that, its two neighbours
// across the major axis; true when the signed wall count ends positive.
// WIP: only the fild temp of steps differs: ours reuses the loop counter's
// slot [esp+0x44], the original the ay/angle slot [esp+0x28] (tried float temp,
// steps/n reuse, loop forms, decl orders, permute 6x40).
// W7-6: SymPad scan 0..63, fs/(float) casts, an int copy of steps, explicit
// counter forms (steps..0, 1..steps, function-scope i): no change.
WIP_FUNC(0x536450)
int TRIBE_Building_Object::LineOfSight_536450(TRIBE_Building_Object* from)
{
    if (world_z_40 > from->world_z_40)
        return 1;
    float x0 = world_x_38;
    float y0 = world_y_3c;
    float x1 = from->world_x_38;
    float y1 = from->world_y_3c;
    float dx = x1 - x0;
    float dy = y1 - y0;
    if (dx == 0.0f && dy == 0.0f)
        return 0;
    int n = (int)(fabs(dy) > fabs(dx) ? dy : dx);
    int steps = abs(n) * 2;
    float sx = dx / steps;
    float sy = dy / steps;
    float ax = sx;
    float ay = sy;
    if (sx < 0.0f)
        ax = -sx;
    if (sy < 0.0f)
        ay = -sy;
    int ox1, oy1, ox2, oy2;
    if (ax > ay) {
        oy1 = -1;
        ox1 = 0;
        ox2 = 0;
        oy2 = 1;
    } else {
        ox1 = -1;
        oy1 = 0;
        ox2 = 1;
        oy2 = 0;
    }
    float cx = x0;
    float cy = y0;
    int lastx = -999;
    int lasty = -999;
    void* map = ((RGE_Game_World*)owner_0C->map_8c)->map_34;
    int count = 0;
    float angle = -1.0f;
    for (int i = 0; i < steps; i++) {
        cx += sx;
        cy += sy;
        int tx = (int)cx;
        int ty = (int)cy;
        if (tx != lastx || ty != lasty) {
            lastx = tx;
            lasty = ty;
            if (!this->Slot_364(from, tx, ty, x0, y0, x1, y1, map, 0, &angle, &count) &&
                !this->Slot_364(from, tx + ox1, ty + oy1, x0, y0, x1, y1, map, 0, &angle, &count))
                this->Slot_364(from, tx + ox2, ty + oy2, x0, y0, x1, y1, map, 0, &angle, &count);
        }
    }
    if (count < 1)
        count = 0;
    else if (count > 0)
        count = 1;
    return count > 0;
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
MATCH_FUNC(0x536730)
char TRIBE_Building_Object::Splash_536730(float x, float y, float z, int a4, TRIBE_Building_Object* skip,
                               TRIBE_Building_Object* target)
{
    Map531550* map = ((Map531550*)((RGE_Game_World*)owner_0C->map_8c)->map_34);
    short maxx = (short)map->width_8 - 1;
    short maxy = (short)map->height_c - 1;
    float r = ((Master536730*)master_08)->field_138;
    float r2 = r * r;
    if (r <= g_61c584)
        return 0;
    short x0 = (short)(x - r) - 6;
    short x1 = (short)(r + x) + 6;
    short y0 = (short)(y - r) - 6;
    short y1 = (short)(r + y) + 6;
    if (x0 < 0)
        x0 = 0;
    if (x1 > maxx + 1)
        x1 = maxx + 1;
    if (y0 < 0)
        y0 = 0;
    if (y1 > maxy + 1)
        y1 = maxy + 1;
    for (short ty = y0; ty < y1; ty++) {
        for (short tx = x0; tx < x1; tx++) {
            for (int i = 0; i < map->rows[ty][tx].count_d; i++) {
                TRIBE_Building_Object* o = map->rows[ty][tx].objs_14[i];
                if (o == skip || o == this)
                    continue;
                Master536730* om = (Master536730*)o->master_08;
                Master536730* m = (Master536730*)master_08;
                if (om->b93 < m->b13c)
                    continue;
                if (om->kind_4 == 0x50 && o->field_1c4)
                    continue;
                if (!(m->field_134 > g_61c598) && owner_0C->Vt_1c(o->owner_0C->id_9c))
                    continue;
                short id = master_08->id_10;
                if ((id == 0x23 || id == 0x1a6 || id == 0x224) &&
                    o->master_08->type_04 != 0x50 && o != target)
                    continue;
                float dx = o->world_x_38 - x;
                float dy = o->world_y_3c - y;
                if (dx < g_61c584)
                    dx = -dx;
                if (dy < g_61c584)
                    dy = -dy;
                float rx = o->master_08->radius_x_34;
                float ry = o->master_08->radius_y_38;
                float ex = dx > rx ? dx - rx : g_61c584;
                float ey = dy > ry ? dy - ry : g_61c584;
                float d2 = ex * ex + ey * ey;
                if (!(r2 > d2))
                    continue;
                if ((short)(rand() * 100 / 32767) > ((Master536730*)master_08)->field_146)
                    continue;
                float dmg = ((Vt531120*)this)->V10C(o);
                m = (Master536730*)master_08;
                float dist;
                if (m->f144 < 0) {
                    if ((m->f10 == 0x20f || m->f10 == 0x210) && o != target) {
                    sq:
                        dist = sqrt(d2);
                    fall:
                        dmg = (r - dist) / r * dmg;
                    }
                } else {
                    if (o != target || target->master_08->type_04 != 0x50)
                        goto sq;
                    dist = g_61c584;
                    goto fall;
                }
                if (m->f10 == 0xef || m->f10 == 0x22e)
                    dmg = dmg * 0.5f;
                ((Vt531120*)o)->V78(m->field_128, m->field_12c, dmg, owner_0C, a4, 1);
                if (o->hp_30 < g_61c598)
                    o->SetAttr_52B350(0.0f, 0, 1);
            }
        }
    }
    return 1;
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
MATCH_FUNC(0x536B20)
char TRIBE_Building_Object::Repair_536B20(float amount)
{
    M536B20* m = (M536B20*)master_08;
    short c = m->class_16;
    if (c == 0x14 || c == 0x15 || c == 0x16 || c == 2 || c == 0x35) {
        int hp = m->hp_2a;
        float fhp = (float)hp;
        amount = fhp * amount / m->time_17e;
        if (amount + hp_30 > fhp)
            amount = fhp - hp_30;
        if (((Own536B20*)owner_0c)->CanMake_59F980(m->id_10, amount / (hp + hp), 1))
            return Heal_52B3A0(amount);
        return 2;
    }
    return Heal_52B3A0(amount);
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
MATCH_FUNC(0x536BE0)
char TRIBE_Building_Object::Repair_536BE0(float amount, Own536B20* payer, int a3)
{
    M536B20* m = (M536B20*)master_08;
    short c = m->class_16;
    if (c == 0x14 || c == 0x15 || c == 0x16 || c == 2 || c == 0x35 || c == 0xd || c == 0x33
        || c == 0x36 || c == 0x37) {
        int hp = m->hp_2a;
        float fhp = (float)hp;
        if (amount + hp_30 > fhp)
            amount = fhp - hp_30;
        if (payer->CanMake_59F980(m->id_10, amount / (hp + hp), 1))
            return Heal_52B3A0(amount);
        return 2;
    }
    return Heal_52B3A0(amount);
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
MATCH_FUNC(0x536CA0)
int TRIBE_Building_Object::CanAffordRepair_536CA0()
{
    Master627428* m = (Master627428*)master_08;
    float hp = m->hp_2a;
    hp = (hp - hp_30) / hp;
    return ((Own536CA0*)owner_0c)->CanAfford_59F7F0(m->f10, 0, hp * 0.5f, 0, 0, 0) != 0;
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
MATCH_FUNC(0x536CE0)
void TRIBE_Building_Object::Repair_536CE0(TRIBE_Building_Object* t)
{
    if (t == this || !t)
        return;
    Master627428* m = (Master627428*)master_08;
    if (m->f10 != 0x9c && m->f10 != 0xde) {
        void* type;
        if (m->f10c == 1)
            type = owner_0C->types_74[0x9c];
        else
            type = owner_0C->types_74[0xde];
        if (!type)
            return;
        ((Vt531120*)this)->V_5C(type);
        m = (Master627428*)master_08;
        if (m->f10 != 0x9c && m->f10 != 0xde)
            return;
    }
    TaskList627428* list = m->tasks_f8;
    if (!list)
        return;
    Task627428* task = 0;
    int n = list->count_8;
    for (int i = 0; i < n; i++) {
        task = list->items_4[i];
        if (task) {
            if (task->w6 == 0x6a && task->w8 == -1)
                break;
            task = 0;
        }
    }
    short kind;
    void* cur = acts_130->Task_4061B0();
    if (cur && task == cur && acts_130->Retarget_406140(t, t->world_x_38, t->world_y_3c, t->world_z_40)) {
        kind = acts_130->Top_406170()->Kind_18();
    } else if (task && (cur = acts_130->Make_08(task, t, t->world_x_38, t->world_y_3c, t->world_z_40)) != 0) {
        kind = ((Act627428*)cur)->Kind_18();
        this->SetAction_408850(cur);
    } else {
        kind = 0;
    }
    if (ai_int_6c) {
        int a = -1;
        int b = -1;
        if (kind == 0x6a) {
            b = 0x26a;
            a = 0x2ce;
        }
        unit_ai_6c->SetA_412BE0(a);
        unit_ai_6c->SetB_412BF0(b);
        unit_ai_6c->Set_416DA0(t->id_04, t->master_08->cls_16,
                                           t->world_x_38, t->world_y_3c, t->world_z_40);
        unit_ai_6c->Flush_416ED0();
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
MATCH_FUNC(0x536E80)
void TRIBE_Building_Object::Work_536E80(TRIBE_Building_Object* t, unsigned char mode)
{
    if (t == this)
        return;
    TaskList627428* list = ((Master627428*)master_08)->tasks_f8;
    Task627428* found = 0;
    int n = list->count_8;
    int i;
    for (i = 0; i < n; i++) {
        Task627428* task = list->items_4[i];
        switch (mode) {
        case 1:
            if (task->w6 == 0x7a && task->w8 == 3)
                found = task;
            break;
        case 2:
            if (task->w6 == 0x87 && task->w8 == 4)
                found = task;
            break;
        }
        if (found)
            break;
    }
    if (!found)
        return;
    void* cur;
    if (mode == 2) {
        if (!acts_130->Top_406170() || acts_130->Top_406170()->id_4 != 0x87)
            goto MAKE;
        cur = found;
    } else {
        cur = acts_130->Task_4061B0();
    }
    if (cur && found == cur && acts_130->Retarget_406140(t, t->world_x_38, t->world_y_3c, t->world_z_40)) {
        acts_130->Top_406170()->Kind_18();
    } else {
    MAKE:
        Act627428* a = acts_130->Make_08(found, t, t->world_x_38, t->world_y_3c, t->world_z_40);
        if (a) {
            a->Kind_18();
            this->SetAction_408850(a);
        }
    }
    if (ai_int_6c) {
        unit_ai_6c->SetA_412BE0(-1);
        unit_ai_6c->SetB_412BF0(-1);
        unit_ai_6c->Set_416DA0(t->id_04, t->master_08->cls_16,
                                           t->world_x_38, t->world_y_3c, t->world_z_40);
        unit_ai_6c->Flush_416ED0();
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
// 0x536FF0 — grouped id switch: 2->0, 1->1, 0x38->2, 3->3, 0->4, else -1.
MATCH_FUNC(0x536FF0)
int TRIBE_Building_Object::GroupId_536FF0(int a1)
{
    switch (a1) {
    case 2:
        return 0;
    case 1:
        return 1;
    case 0x38:
        return 2;
    case 3:
        return 3;
    case 0:
        return 4;
    default:
        return -1;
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
// 0x537090 — inverse of 0x536FF0: 0->2, 1->1, 2->0x38, 3->3, 4->0, else -1.
MATCH_FUNC(0x537090)
int TRIBE_Building_Object::GroupIdInv_537090(int a1)
{
    switch (a1) {
    case 0:
        return 2;
    case 1:
        return 1;
    case 2:
        return 0x38;
    case 3:
        return 3;
    case 4:
        return 0;
    default:
        return -1;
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
MATCH_FUNC(0x5370E0)
void TRIBE_Building_Object::LeaveBuilding_5370E0(int a1, int a2)
{
    ((TInputPanel*)this)->M_408050(a1, a2);
    if ((unsigned char)a2 && inside_obj_20 && inside_obj_20->owner_0C->id_9c == a1
        && inside_obj_20->master_08->type_04 == 0x50) {
        ((T530460Call*)inside_obj_20)->M_530460((AttachUnit627428*)this, -1.0f, -1.0f);
        if (inside_obj_20) {
            this->M_52AF30();
            this->Kill_408030();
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
MATCH_FUNC(0x537150)
void TRIBE_Building_Object::M_537150()
{
    if (master_08->cls_16 != 0x28)
        return;
    unsigned char v;
    if (attribute_amount_held_44 < g_627c08)
        v = 2;
    else if (attribute_amount_held_44 < g_627c04)
        v = 1;
    else
        v = 0;
    if ((short)v >= sprite_10->count_60)
        return;
    if (v != facet_35)
        facet_35 = v;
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
MATCH_FUNC(0x5371A0)
float TRIBE_Building_Object::GatherRate_5371A0()
{
    float r = g_61C584;
    Master627428* m = (Master627428*)master_08;
    if ((m->f140 > g_61C584 && m->field_134 > g_61c598) || m->class_16 == 4) {
        int id = m->f1a8;
        if (id >= 0 && id < owner_0C->f70 && m->class_16 != 4) {
            Master627428* k = ((Master627428**)owner_0c->masters_74)[id];
            R534FB0* p = (R534FB0*)k->field_12c;
            if (p) {
                int n = k->field_128;
                if (n > 0) {
                    do {
                        if (p->kind_0 == 3 || m->class_16 == 4)
                            r += p->value_2;
                        p++;
                    } while (--n);
                }
            }
            return r / m->f140;
        }
        if (m->class_16 == 4)
            return g_627c0c;
        int n = m->field_128;
        if (n > 0) {
            R534FB0* p = (R534FB0*)m->field_12c;
            for (int k = 0; k < n; k++) {
                if (p[k].kind_0 == 4 || p[k].kind_0 == 3)
                    r += p[k].value_2;
            }
        }
        return r / m->f140;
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
// 0x537290 / 0x5372E0 — for gatherer classes (0, 0x2C, 4, 0x24) and v > 0,
// add / subtract this object's 0x5371A0 rate divided by v into *acc.
MATCH_FUNC(0x537290)
void TRIBE_Building_Object::AddRate_537290(float* acc, float v)
{
    short c = master_08->cls_16;
    if ((c == 0 || c == 0x2c || c == 4 || c == 0x24) && v > 0.0)
        *acc += GatherRate_5371A0() / v;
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
MATCH_FUNC(0x5372E0)
void TRIBE_Building_Object::SubRate_5372E0(float* acc, float v)
{
    short c = master_08->cls_16;
    if ((c == 0 || c == 0x2c || c == 4 || c == 0x24) && v > g_61C584)
        *acc -= GatherRate_5371A0() / v;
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
// Matched with Scripts/permute (parenthesised 2, duplicated merged switch case bodies for cases 6/44/45/46/50).
MATCH_FUNC(0x537330)
int TRIBE_Building_Object::CanUse_537330(Owner531120* p, int type, int a3)
{
    if (!p)
        return 0;
    if (p != owner_0C) {
        if (a3 != 1)
            return 0;
        if (owner_0C->Vt_1c(p->id_9c) != 1)
            return 0;
        if (!p->Vt_1c(owner_0C->id_9c))
            return 0;
    }
    if (object_state_48 == (2) && master_08->cls_16 == 0x14 &&
        p->types_74[type]->kind_4 == 0x46) {
        if (owner_0C->map_8c->HasEntry_5CE6E0(p->id_9c, type, 3, 0x14) != 1)
            return 0;
        return this->CanAttach_DC() == 1;
    }
    if (object_state_48 != 2)
        return 0;
    if (p->types_74[type]->kind_4 != 0x46)
        return 0;
    if (master_08->type_04 != 0x50)
        return 0;
    TRIBE_Building_Object* t = field_1c4;
    TRIBE_Building_Object* u = t ? t : this;
    if (!(u->hp_30 > u->master_08->hit_points_2a * 0.2))
        return 0;
    if (u->master_08->garrison_capacity_30 <= 0)
        return 0;
    if (owner_0C->map_8c->HasEntry_5CE6E0(p->id_9c, type, 3, 3) != 1)
        return 0;
    unsigned char mask = ((Master627428*)u->master_08)->f200;
    switch (p->types_74[type]->class_16) {
    case 0: case 6:
        if (!(mask & 2))
            goto FAIL;
        break; case 44:
        if (!(mask & 2))
            goto FAIL;
        break; case 45:
        if (!(mask & 2))
            goto FAIL;
        break; case 46:
        if (!(mask & 2))
            goto FAIL;
        break; case 50:
        if (!(mask & 2))
            goto FAIL;
        break; case 56:
        if (!(mask & 2))
            goto FAIL;
        break;
    case 12: case 36: case 47: case 57:
        if (!(mask & 4))
            goto FAIL;
        break;
    case 4: case 19:
        if (!(mask & 1))
            goto FAIL;
        break;
    case 18: case 42: case 43:
        if (!(mask & 8))
            goto FAIL;
        break;
    default:
        goto FAIL;
    }
    return u->CanAttach_DC() == 1;
FAIL:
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
MATCH_FUNC(0x537510)
void TRIBE_Building_Object::Attach_537510(TRIBE_Building_Object* o)
{
    if (o->master_08->type_04 == 0x46) {
        float v = GatherRate_5371A0();
        o->AddRate_537290(&field_198, v);
    }
    this->Attach_52AF50(o);
    int snd = ((M533A80*)master_08)->sound_1b4;
    if (snd && objects_24 && objects_24->count_4 == 1) {
        sprite_list_18->Remove_41A820(snd);
        sprite_list_18->Add_41A760(((M533A80*)master_08)->sound_1b4, 0x5a, 0, 0, 0);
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
MATCH_FUNC(0x537590)
void TRIBE_Building_Object::Detach_537590(TRIBE_Building_Object* o)
{
    if (o->master_08->type_04 == 0x46) {
        float v = GatherRate_5371A0();
        o->SubRate_5372E0(&field_198, v);
    }
    int snd = ((M533A80*)master_08)->sound_1b4;
    if (snd && objects_24 && objects_24->count_4 == 1)
        sprite_list_18->Remove_41A820(snd);
    this->Detach_52AF90(o);
    if (!objects_24 || !objects_24->count_4)
        *(int*)&field_198 = ((M533A80*)master_08)->rate_194;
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
// 0x537610 / 0x537690 — hand this building's work rate (0x5371A0) to every
// attached object of kind 0x46 through 0x5372E0 / 0x537290.
MATCH_FUNC(0x537610)
void TRIBE_Building_Object::M_537610()
{
    if (objects_24 && ((RGE_Master_Combat_Object*)master_08)->reload_time_140 > g_61C584) {
        float v = GatherRate_5371A0();
        if (v > g_61C584) {
            for (int i = 0; i < objects_24->count_4; i++) {
                TRIBE_Building_Object* it = ((TRIBE_Building_Object**)objects_24->data_0)[i];
                if (it->master_08->type_04 == 0x46)
                    it->SubRate_5372E0(&field_198, v);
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
MATCH_FUNC(0x537690)
void TRIBE_Building_Object::M_537690()
{
    if (objects_24 && ((RGE_Master_Combat_Object*)master_08)->reload_time_140 > g_61C584) {
        float v = GatherRate_5371A0();
        if (v > g_61C584) {
            for (int i = 0; i < objects_24->count_4; i++) {
                TRIBE_Building_Object* it = ((TRIBE_Building_Object**)objects_24->data_0)[i];
                if (it->master_08->type_04 == 0x46)
                    it->AddRate_537290(&field_198, v);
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
MATCH_FUNC(0x537710)
void TRIBE_Building_Object::M_537710(int a1)
{
#ifndef MATCHED_NATIVE
    if (((int)this->sprite_10) == a1)
        return;
    if (overlayShown_19D) {
        int idx = ((S537710Master*)master_08)->f1ac;
        RGE_Player* o = owner_0c;
        void* p = ((void**)o->world_8c->sprites_44)[idx];
        ((T41A820Call*)sprite_list_18)->Remove_41A820(p);
        overlayShown_19D = 0;
    }
    unsigned char t = facet_35;
    ((T48CAE0Call*)this)->SetGraphic_48CAE0(a1);
    facet_35 = t;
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
MATCH_FUNC(0x537770)
bool TRIBE_Building_Object::M_537770()
{
    return ((T537770Call*)acts_130)->HasActionType_4060B0(0x85);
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
// 0x537790 — range gate: id must match the master's +0x1B0; id 3 and a live
// target then check sqrt(dx^2+dy^2) minus both masters' +0x34 radii against
// g_61d23c (below -> fail).
MATCH_FUNC(0x537790)
bool TRIBE_Building_Object::M_537790(unsigned char id, void* a2)
{
    Master627428* m = (Master627428*)master_08;
    if (id != m->f1b0)
        return 0;
    if (id == 3 && a2) {
        RGE_Static_Object* o = (RGE_Static_Object*)a2;
        float dx = o->world_x_38 - world_x_38;
        float dy = o->world_y_3c - world_y_3c;
        float d = (float)sqrt((float)(dx * dx + dy * dy));
        d -= m->f34;
        d -= o->master_08->radius_x_34;
        if (d < g_61d23c)
            return 0;
    }
    return 1;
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
MATCH_FUNC(0x5377F0)
char TRIBE_Building_Object::Guard_5377F0(void* target)
{
    if (((M5377F0*)master_08)->kind_1b0 == 3 && target) {
        T5377F0Act* a = new T5377F0Act(this, target);
        acts_130->Clear_4058C0();
        ((RGE_Action_List*)acts_130)->Prepend_405F00(a);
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
MATCH_FUNC(0x537880)
void TRIBE_Building_Object::Order_537880(void* a1, float a2, float a3, float a4, int a5, int a6)
{
    if (master_08->cls_16 == 0x36) {
        Obj406170* o = ((T406170*)acts_130)->M_406170();
        if (o != 0 && (o->id_4 == 0x7d || o->id_4 == 0x7c))
            return;
    }
    RGE_Static_Object* t = (RGE_Static_Object*)a1;
    if (t != 0) {
        if (owner_0C->F_48F970() != 1 ||
            owner_0C->Vt_1c(t->owner_0C->id_9c) != 0)
            goto AFTER;
        int v;
        int r = ((Vt531120*)this)->Vt_350(a1, &v);
        if (master_08->cls_16 == 0x36 && r == 0) {
            T548220* p = new T548220(this, -1);
            if (p)
                this->SetAction_408850(p);
            return;
        }
        if (master_08->cls_16 == 0x33 && r != 0) {
            T54C060* p = new T54C060((int)this, (int)t,
                *(int*)&world_x_38, *(int*)&world_y_3c, -1);
            if (p)
                this->SetAction_408850(p);
            return;
        }
        if (v != 0) {
            this->M_407BF0(id_04, id_04, 0x1fe, t->id_04, -1, -1);
            return;
        }
    } else if (owner_0C->F_48F970() == 1
        && master_08->cls_16 == 0x36) {
        T548220* p = new T548220(this, -1);
        if (p)
            this->SetAction_408850(p);
        return;
    }
AFTER:
    if (((Master627428*)master_08)->f1b0 == 3 && t != 0
        && t->object_state_48 < 3 && t->owner_0C != owner_0C
        && owner_0C->Vt_1c(t->owner_0C->id_9c) == 0
        && t->master_08->cls_16 != 1 && M_537790(3, t)) {
        Guard_5377F0(t);
        return;
    }
    if (master_08->id_10 == 0x252) {
        if (t) {
            a2 = t->world_x_38;
            a3 = t->world_y_3c;
            a1 = 0;
        }
        field_184 = 0;
    } else if (t != 0 && master_08->cls_16 == 4
        && owner_0C->Vt_1c(t->owner_0C->id_9c) != 0
        && (t->master_08->cls_16 == 0x34
            || t->master_08->id_10 == 0x6d || t->master_08->id_10 == 0x52)) {
        Alert_538150(1);
    } else {
        field_184 = 0;
    }
    this->RGE_Action_Object::Order_408370(a1, a2, a3, a4, a5, a6);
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
// 0x537B30 — vtable +0xA8: reset +0x184 then base update with four args.
MATCH_FUNC(0x537B30)
void TRIBE_Building_Object::MoveTo_537B30(int a1, int a2, int a3, int a4)
{
    field_184 = 0;
    ((T408200Call*)this)->MoveTo_408200(a1, a2, a3, a4);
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
// 0x537B60 — what the +0x130 action object reports: store its +4 id into a,
// else 0; cases 0x66/0x67 pass (b,c,0,0), 0x7b-0x7d pass c; default fails.
MATCH_FUNC(0x537B60)
int TRIBE_Building_Object::M_537B60(short* a, short* b, short* c, int d, int e)
{
    *b = -1;
    *c = 0;
    Obj406170* o = ((T406170*)acts_130)->M_406170();
    if (o)
        *a = o->id_4;
    else
        *a = 0;
    switch ((int)*a) {
    case 0x66:
        o->Progress_547130(b, c, 0, 0);
        return 1;
    case 0x67:
        o->Progress_54AFA0(b, c, 0, 0);
        return 1;
    case 0x7b:
        o->Progress_545000(c);
        return 1;
    case 0x7c:
        o->Percent_548550(c);
        return 1;
    case 0x7d:
        o->M_548550_alias(c);
        return 1;
    default:
        return 0;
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
MATCH_FUNC(0x537C50)
int TRIBE_Building_Object::M_537C50()
{
    if (field_195)
        return 1;
    MasterCopy537C50* m = ((MasterCopy537C50*)master_08)->Copy();
    if (!m)
        return 0;
    master_08 = (RGE_Master_Static_Object*)m;
    field_195 = 1;
    return 1;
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
MATCH_FUNC(0x537C90)
void TRIBE_Building_Object::M_537C90()
{
#ifndef MATCHED_NATIVE
    if (field_195) {
        RGE_Master_Static_Object* k = master_08;
        RGE_Player* o = owner_0c;
        int i = k->id_10;
        master_08 = ((RGE_Master_Static_Object**)o->masters_74)[i];
        field_195 = 0;
        if (k)
            ((S537C90Vt*)k)->Vt_00(1);
    }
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
MATCH_FUNC(0x537CD0)
void TRIBE_Building_Object::M_537CD0(int a1)
{
    acts_130->Clear_4058C0();
    T54C740* n = new T54C740(this, a1);
    if (n)
        ((T537CD0Acts*)acts_130)->Prepend_405F00((int)n);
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
MATCH_FUNC(0x537D50)
int TRIBE_Building_Object::Tick_537D50()
{
    ++field_1A0;
    return 1;
}
#undef VO531120
#undef VS531120
#undef V16_531120

#define VO531120(n) virtual void vo_##n();
#define VS531120(n) virtual void vs_##n();
#define V16_531120(p) VS531120(p##0) VS531120(p##1) VS531120(p##2) VS531120(p##3) VS531120(p##4) VS531120(p##5) VS531120(p##6) VS531120(p##7) VS531120(p##8) VS531120(p##9) VS531120(p##a) VS531120(p##b) VS531120(p##c) VS531120(p##d) VS531120(p##e) VS531120(p##f)
MATCH_FUNC(0x537D70)
int TRIBE_Building_Object::Pop_537D70()
{
    if (field_1A0 < 1)
        return 0;
    --field_1A0;
    return 1;
}
#undef VO531120
#undef VS531120
#undef V16_531120

#define VO531120(n) virtual void vo_##n();
#define VS531120(n) virtual void vs_##n();
#define V16_531120(p) VS531120(p##0) VS531120(p##1) VS531120(p##2) VS531120(p##3) VS531120(p##4) VS531120(p##5) VS531120(p##6) VS531120(p##7) VS531120(p##8) VS531120(p##9) VS531120(p##a) VS531120(p##b) VS531120(p##c) VS531120(p##d) VS531120(p##e) VS531120(p##f)
MATCH_FUNC(0x537D90)
float TRIBE_Building_Object::M_537D90()
{
    if (field_1A0 > 0)
        return g_61C584;
    return Sub_48E2D0();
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
// 0x537DB0 — class-0x2A returns; class-0x3A returns only when the +0x44
// value is above g_61C584; otherwise tail-jumps to 0x52A9E0.
MATCH_FUNC(0x537DB0)
void TRIBE_Building_Object::ZeroHp_537DB0()
{
    short cls = master_08->cls_16;
    if (cls == 0x2a)
        return;
    if (cls == 0x3a && attribute_amount_held_44 > g_61C584)
        return;
    ZeroHp_52A9E0();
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
MATCH_FUNC(0x537DE0)
int TRIBE_Building_Object::Task_537DE0(int id, int a2)
{
    TRIBE_Building_Object* target = owner_0C->map_8c->Get_5EA420(id);
    if (!target)
        return 0;
    if (!a2 && acts_130->M_4060A0() == 1 && acts_130->Top_406170()->Target_4C() == target &&
        acts_130->Top_406170()->Kind_18() == 0x95)
        return 1;
    if (acts_130->M_4060A0() == 1 && acts_130->Top_406170()->Kind_18() == 0x95) {
        acts_130->Top_406170()->Retarget_34(target, target->world_x_38, target->world_y_3c, target->world_z_40);
        return 1;
    }
    TKey545850* r = ((Vt531120*)this)->V_320(target, target->world_x_38, target->world_y_3c, target->world_z_40, -1);
    if (!r)
        return 0;
    T549350* task = new T549350((int)this, r, (int)target);
    if (!task)
        return 0;
    acts_130->Clear_4058C0();
    this->SetAction_408850(task);
    return 1;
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
// 0x537F70 — vtable +0x324 (override of 0x408C40): for kinds 122/132/135/136 set
// the AI pair 0x277/0x2DB, for kind 149 0x278/0x2DC, otherwise relay to the
// base 408C40; then two identical 416DA0 position sets, both CopyE4 vectors
// through their own vtable slots +0x23C and the 4199C0 notify, then flush.
// The first set sits behind its own `if (target)` (VC6 threads the second
// test; that fixes the register rotation and the shared notify tail).
MATCH_FUNC(0x537F70)
void TRIBE_Building_Object::NotifyAI_537F70(int kind, RGE_Action_Object* target, float x, float y, float z)
{
    RGE_Action_Object* self = this;
    if (!self->unit_ai_6c)
        return;
    int a, b;
    switch (kind) {
    case 149: b = 0x278; a = 0x2dc; break;
    case 122:
    case 132:
    case 135:
    case 136: b = 0x277; a = 0x2db; break;
    default:
        self->RGE_Action_Object::NotifyAI_408C40(kind, target, x, y, z);
        return;
    }
    self->unit_ai_6c->SetA_412BE0(a);
    self->unit_ai_6c->SetB_412BF0(b);
    if (target)
        self->unit_ai_6c->Set_416DA0(target->id_04,
            target->master_08->cls_16, x, y, z);
    else
        self->unit_ai_6c->Set_416DA0(-1, -1, x, y, z);
    if (target) {
        self->unit_ai_6c->Set_416DA0(target->id_04,
            target->master_08->cls_16, x, y, z);
        self->unit_ai_6c->Notify_4199C0(a, b, self->Position_407CB0(),
            target->id_04, target->Position_407CB0());
    } else {
        self->unit_ai_6c->Set_416DA0(-1, -1, x, y, z);
        Vector3 p;
        p.x = x;
        p.y = z;
        p.z = y;
        self->unit_ai_6c->Notify_4199C0(a, b, self->Position_407CB0(), -1, p);
    }
    self->unit_ai_6c->Flush_416ED0();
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
MATCH_FUNC(0x538150)
char TRIBE_Building_Object::Alert_538150(unsigned char prio)
{
    if (field_184) {
        if (prio > (unsigned char)field_184)
            field_184 = prio;
        return 0;
    }
    field_184 = prio;
    T538150Obj* t = ((T538150Obj*)this->ActionTarget_408A90());
    if (!t && (!AI_52BDA0()
            || !(t = ((T538150Obj*)owner_0c->world_8c->GetObject_5EA420(((T538150AI*)AI_52BDA0())->M_419F60()))))) {
        id_188 = -1;
        field_18C = world_x_38;
        field_190 = world_y_3c;
        return 1;
    }
    id_188 = t->id_04;
    field_18C = t->field_38;
    field_190 = t->field_3c;
    return 1;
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
MATCH_FUNC(0x538200)
void TRIBE_Building_Object::Resume_538200()
{
    if (field_184) {
        int id = id_188;
        field_184 = 0;
        if (id >= 0) {
            T538150Obj* t = ((T538150Obj*)owner_0c->world_8c->GetObject_5EA420(id));
            this->Order_408370(t, field_18C, field_190, 0, 1, -1);
            return;
        }
        float x = field_18C;
        if (x > -1.0f) {
            float y = field_190;
            if (y > -1.0f)
                this->Order_408370(0, x, y, 0, 1, -1);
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
MATCH_FUNC(0x5382B0)
int TRIBE_Building_Object::UseUnit_5382B0(int id, int a2)
{
    if (master_08->cls_16 == 0x36 ||
        master_08->cls_16 == 0x33) {
        Obj406170* o = ((T406170*)acts_130)->M_406170();
        if (o != 0) {
            if (o->id_4 == 0x7d || o->id_4 == 0x7c)
                return 0;
        } else {
            TRIBE_Building_Object* t = owner_0C->map_8c->Get_5EA420(id);
            if (!t)
                return 0;
            if (master_08->cls_16 == 0x36) {
                this->Order_408370(t, t->world_x_38, t->world_y_3c, t->world_z_40, 1, -1);
                return 1;
            }
            if (owner_0C->F_48F970()) {
                int v;
                if (!((Vt531120*)this)->Vt_350(t, &v)) {
                    if (master_08->cls_16 == 0x36) {
                        T548220* p = new T548220(this, -1);
                        if (p)
                            this->SetAction_408850(p);
                        return 0;
                    }
                } else if (master_08->cls_16 == 0x33) {
                    T54C060* p = new T54C060((int)this, (int)t,
                        *(int*)&world_x_38, *(int*)&world_y_3c, -1);
                    if (p)
                        this->SetAction_408850(p);
                    return 0;
                }
            }
        }
    }
    return ((RGE_Combat_Object*)this)->M_435EB0(id, a2);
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
MATCH_FUNC(0x538470)
int TRIBE_Building_Object::M_538470(int a1, int a2)
{
    if (master_08->cls_16 == 0x36 ||
        master_08->cls_16 == 0x33) {
        Obj406170* o = ((T406170*)acts_130)->M_406170();
        if (o != 0 && (o->id_4 == 0x7d || o->id_4 == 0x7c))
            return 0;
        if (master_08->cls_16 == 0x36) {
            T548220* p = new T548220(this, -1);
            if (p)
                this->SetAction_408850(p);
            return 0;
        }
    }
    return ((T436220Call*)this)->M_436220(a1, a2);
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
MATCH_FUNC(0x538560)
int TRIBE_Building_Object::AttackPoint_538560(float a1, float a2, float a3, float a4, int a5, int a6)
{
    if (master_08->cls_16 == 0x36 ||
        master_08->cls_16 == 0x33) {
        Obj406170* o = ((T406170*)acts_130)->M_406170();
        if (o != 0 && (o->id_4 == 0x7d || o->id_4 == 0x7c))
            return 0;
        if (master_08->cls_16 == 0x36) {
            T548220* p = new T548220(this, -1);
            if (p)
                this->SetAction_408850(p);
            return 0;
        }
    }
    return ((RGE_Combat_Object*)this)->AttackPoint_436370(a1, a2, a3, a4, a5, a6);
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
