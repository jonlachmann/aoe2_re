#include "C_vt627428.hpp"
#include "ui/C_vt6213C0.hpp"
#include "app/C_vt61CE24.hpp"
#include "sim/C_vt6289FC.hpp"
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
struct Kind52C930 { char pad_00[0x10]; short f10; char p12[4]; short f16; char p18[0xfc-0x18]; short ffc; };
struct Map52C930 { int Add_45DA00(void* o, int* cell); };
struct Own52C930 { char pad_00[0x90]; Map52C930* f90; };
class B52C930 {
public:
    B52C930(int a1, int a2, int a3, int a4, int a5, int a6);
    ~B52C930();
    void* vptr_00;            // +0x00
    char pad_04[4];
    Kind52C930* field_08;     // +0x08
    Own52C930* field_0c;      // +0x0C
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
    if (field_08->f10 == 0x114)
        M_408770(field_08->ffc);
    short k = field_08->f16;
    if (k != 0x33 && k != 0x36 && !f21d && !f1c4) {
        int y = (int)f3c;
        int x = (int)f38;
        f254 = field_0c->f90->Add_45DA00(this, &g_77227c[y][x]);
    }
}
#endif

extern float g_61C584;

MATCH_FUNC(0x52CB50)
int C_vt627428::Get_52CB50()
{
    return *(int*)((char*)this + 0x1a0);
}

MATCH_FUNC(0x52CB60)
int C_vt627428::Get_52CB60()
{
    return *(int*)((char*)this + 0x23c);
}

#include "sim/C_vt62C1E0.hpp"   // game object g_6645c4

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
class Vt527A10Slots {
public:
    virtual void v00(); virtual void v04(); virtual void v08(); virtual void v0c();
    virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1c();
    virtual void V_20(int a1, int a2, int a3);                  // +0x20
};

MATCH_FUNC(0x527A10)
void C_vt627428::DrawFrame_527A10(int a1, int a2, int a3)
{
    if (g_6645c4->field_1DC == 1) {
        ((T527A10Base*)this)->DrawFrame3D_528BB0(a1, a2, a3);
        return;
    }
    switch ((unsigned char)g_6645c4->field_70) {
    case 0:
        ((Vt527A10Slots*)this)->V_20(a1, a2, a3);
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
void C_vt627428::DrawFrame2_527A90(int a1, int a2, int a3)
{
    if (g_6645c4->field_1DC == 1) {
        ((T527A10Base*)this)->DrawFrame3DBack_5287F0(a1, a2, a3);
        return;
    }
    switch ((unsigned char)g_6645c4->field_70) {
    case 1:
        ((T527A10Base*)this)->DrawFrame3DBack_5287F0(a1, a2, a3);
        return;
    case 2:
    case 3:
        ((T527A10Base*)this)->DrawFrameBack_5283B0(a1, a2, a3);
        return;
    }
}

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
    void SelectRemove_4AD860(C_vt627428* u);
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
    virtual class Act627428* Make_08(void* task, C_vt627428* t, float x, float y, float z); // +0x08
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
    int Retarget_406140(C_vt627428* t, float x, float y, float z);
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
    virtual float V10C(C_vt627428* a1);                             // +0x10C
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
    virtual TKey545850* V_320(C_vt627428* t, float x, float y, float z, int a5); // +0x320
    VS531120(c9) VS531120(ca) VS531120(cb)
    virtual void V330(int a1, int a2, int a3, int a4, C_vt627428* a5, int a6); // +0x330
    VS531120(cd) VS531120(ce)
    virtual void V_33C(void* target, int a2, float x, float y, float z, float f); // +0x33C
    VS531120(d0) VS531120(d1) VS531120(d2) VS531120(d3)
    virtual int Vt_350(void* a1, int* out);                        // +0x350
    VS531120(d5) VS531120(d6)
    VS531120(d7) VS531120(d8)
    virtual int Vt_364(C_vt627428* from, int x, int y, float x0, float y0, float x1, float y1,
                       void* map, C_vt627428* last, float* angle, int* count); // +0x364
    virtual int Vt_368(C_vt627428* a1);

    virtual int Vt_36c(short* a, short* b, short* c, int d, int e);
    VS531120(dc)
    virtual void Vt_374();
};


// 0x52F020 — thiscall forwarder to 0x533A60.
class T533A60 {
public:
    void Other_533A60(int a1);
};

// 0x532CC0 — thiscall forwarder to 0x537710.
class T537710 {
public:
    void Other_537710(int a1);
};

// Scalar deleting destructor wrappers.
extern void __cdecl sub_5F90B0(void* p);

class Td52cf70 {
public:
    void Other_52cf70();
};
MATCH_FUNC(0x52CB70)
C_vt627428* C_vt627428::D_52CB70(int flags)
{
    ((Td52cf70*)this)->Other_52cf70();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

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
    short k = field_08->f16;
    if (k != 0x33 && k != 0x36 && !f21d && (!f1c4 || k == 0x27)) {
        int y = (int)f3c;
        int x = (int)f38;
        f254 = field_0c->f90->Add_45DA00(this, &g_77227c[y][x]);
    }
}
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
    Kind52C930* field_08;     // +0x08
    Own52C930* field_0c;      // +0x0C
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
    short k = field_08->f16;
    if (k != 0x33 && k != 0x36 && !f21d && (!f1c4 || k == 0x27)) {
        int y = (int)f3c;
        int x = (int)f38;
        f254 = field_0c->f90->Add_45DA00(this, &g_77227c[y][x]);
    }
}
#endif

// 0x52CF70 — 0x627428 destructor: unregister from the map cell (0x45DAB0)
// and the owner's observer list, unlink the four +0x1C8 links and the
// +0x1C4 back link, delete the +0x1B8/+0x1BC children, clear the action
// lists (0x531050), delete +0x1E8, free +0x1DC, drop the +0x214 group entry,
// the type-0x165 notice (0x531470), re-place the footprint, then the
// 0x627844 destructor 0x532EB0.
#ifndef MATCHED_NATIVE
class T52CF70Del { public: virtual void Delete(int flags); };
struct T52CF70Group { C_vt627428* Find_499E40(int id); void Remove_499DD0(void* u, int a2); };
struct T52CF70World {
    char pad_00[0x29]; char f29; char pad_2a[0x34 - 0x2a]; C_vt6213C0* map_34;
    char pad_38[0x2a0 - 0x38]; T52CF70Group* group_2a0;
};
struct T52CF70Cells { void Remove_45DAB0(void* u); };
struct T52CF70Obs { void Remove_436FC0(void* u); };
struct T52CF70Own { char pad_00[0x8c]; T52CF70World* world_8c; T52CF70Cells* cells_90; T52CF70Obs* obs_94; };
struct T52CF70Kind { char pad_00[0x10]; short f10; char pad_12[0x34 - 0x12]; float f34; float f38; };
class B52CF70 {
public:
    virtual void V00();
    ~B52CF70();               // 0x532EB0
    int field_04;             // +0x04
    T52CF70Kind* field_08;    // +0x08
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
        if (field_0c->world_8c->group_2a0 && field_0c->world_8c->group_2a0->Find_499E40(field_04) == (C_vt627428*)this)
            field_0c->world_8c->group_2a0->Remove_499DD0(this, 0);
        f214 = 0;
    }
    if (field_08->f10 == 0x165 && !field_0c->world_8c->f29)
        M_531470(0x1b);
    if (!f7c && field_1c && !f1c4) {
        T52CF70Kind* m = field_08;
        int x0 = (int)(f38 - m->f34);
        int y0 = (int)(f3c - m->f38);
        int x1 = (int)(m->f34 + f38 - 0.01f);
        int y1 = (int)(m->f38 + f3c - 0.01f);
        field_0c->world_8c->map_34->Place_47CB80(x0, y0, x1, y1);
    }
}
#endif

// 0x52D170 — reset on death/conversion: clear the three action lists and the
// carried list, drop the +0x214 group entry, the type-0x165 / blocked
// type-0x32 notice (0x531470), clear +0x224..+0x248, then base 0x407E30.
#ifndef MATCHED_NATIVE
struct T52D170Map { char M_481740(int x, int y); };
class T52D170Call { public: void Destroy_407E30(); };
class T52D170List { public: void Clear_4058C0(); };
MATCH_FUNC(0x52D170)
void C_vt627428::Reset_52D170()
{
    if (actions_1B8)
        ((T52D170List*)actions_1B8)->Clear_4058C0();
    if (field_1BC)
        ((T52D170List*)field_1BC)->Clear_4058C0();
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
    if ((((T52CF70Kind*)master_08)->f10 == 0x165 && !((T52CF70World*)owner_0C->map_8c)->f29)
        || (((T52CF70Kind*)master_08)->f10 == 0x32 && !((T52CF70World*)owner_0C->map_8c)->f29
            && ((T52D170Map*)((T52CF70World*)owner_0C->map_8c)->map_34)->M_481740((int)world_x_38, (int)world_y_3c) != 8))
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
    ((T52D170Call*)this)->Destroy_407E30();
}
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
class V52D2E0 {
public:
    virtual void vi_00(); virtual void vi_01(); virtual void vi_02(); virtual void vi_03(); virtual void vi_04(); virtual void vi_05();
    virtual void vi_06(); virtual void vi_07(); virtual void vi_08(); virtual void vi_09(); virtual void vi_0a(); virtual void vi_0b();
    virtual void vi_0c(); virtual void vi_0d(); virtual void vi_0e(); virtual void vi_0f();
    virtual void Vt_40(int a1);  // +0x40
    virtual void vi_11(); virtual void vi_12(); virtual void vi_13(); virtual void vi_14(); virtual void vi_15(); virtual void vi_16();
    virtual void vi_17(); virtual void vi_18();
    virtual void Vt_64(int a1);  // +0x64
    virtual void vi_1a(); virtual void vi_1b(); virtual void vi_1c(); virtual void vi_1d(); virtual void vi_1e(); virtual void vi_1f();
    virtual void vi_20(); virtual void vi_21(); virtual void vi_22(); virtual void vi_23(); virtual void vi_24(); virtual void vi_25();
    virtual void vi_26(); virtual void vi_27(); virtual void vi_28(); virtual void vi_29(); virtual void vi_2a(); virtual void vi_2b();
    virtual void vi_2c(); virtual void vi_2d(); virtual void vi_2e(); virtual void vi_2f(); virtual void vi_30(); virtual void vi_31();
    virtual void vi_32(); virtual void vi_33(); virtual void vi_34(); virtual void vi_35(); virtual void vi_36(); virtual void vi_37();
    virtual void vi_38(); virtual void vi_39(); virtual void vi_3a(); virtual void vi_3b(); virtual void vi_3c(); virtual void vi_3d();
    virtual void vi_3e(); virtual void vi_3f(); virtual void vi_40(); virtual void vi_41(); virtual void vi_42(); virtual void vi_43();
    virtual void vi_44(); virtual void vi_45(); virtual void vi_46(); virtual void vi_47(); virtual void vi_48(); virtual void vi_49();
    virtual void vi_4a(); virtual void vi_4b(); virtual void vi_4c(); virtual void vi_4d(); virtual void vi_4e(); virtual void vi_4f();
    virtual void vi_50(); virtual void vi_51(); virtual void vi_52(); virtual void vi_53(); virtual void vi_54(); virtual void vi_55();
    virtual void vi_56(); virtual void vi_57(); virtual void vi_58(); virtual void vi_59(); virtual void vi_5a(); virtual void vi_5b();
    virtual void vi_5c(); virtual void vi_5d(); virtual void vi_5e(); virtual void vi_5f(); virtual void vi_60(); virtual void vi_61();
    virtual void vi_62(); virtual void vi_63(); virtual void vi_64(); virtual void vi_65(); virtual void vi_66(); virtual void vi_67();
    virtual void vi_68(); virtual void vi_69(); virtual void vi_6a(); virtual void vi_6b(); virtual void vi_6c(); virtual void vi_6d();
    virtual void vi_6e(); virtual void vi_6f(); virtual void vi_70(); virtual void vi_71(); virtual void vi_72(); virtual void vi_73();
    virtual void vi_74(); virtual void vi_75(); virtual void vi_76(); virtual void vi_77(); virtual void vi_78(); virtual void vi_79();
    virtual void vi_7a(); virtual void vi_7b(); virtual void vi_7c(); virtual void vi_7d(); virtual void vi_7e(); virtual void vi_7f();
    virtual void vi_80(); virtual void vi_81(); virtual void vi_82(); virtual void vi_83(); virtual void vi_84(); virtual void vi_85();
    virtual void vi_86(); virtual void vi_87(); virtual void vi_88(); virtual void vi_89(); virtual void vi_8a(); virtual void vi_8b();
    virtual void vi_8c(); virtual void vi_8d(); virtual void vi_8e(); virtual void vi_8f(); virtual void vi_90(); virtual void vi_91();
    virtual void vi_92(); virtual void vi_93(); virtual void vi_94(); virtual void vi_95(); virtual void vi_96(); virtual void vi_97();
    virtual void vi_98(); virtual void vi_99(); virtual void vi_9a(); virtual void vi_9b(); virtual void vi_9c(); virtual void vi_9d();
    virtual void vi_9e(); virtual void vi_9f(); virtual void vi_a0(); virtual void vi_a1(); virtual void vi_a2(); virtual void vi_a3();
    virtual void vi_a4(); virtual void vi_a5(); virtual void vi_a6(); virtual void vi_a7(); virtual void vi_a8(); virtual void vi_a9();
    virtual void vi_aa(); virtual void vi_ab(); virtual void vi_ac(); virtual void vi_ad(); virtual void vi_ae(); virtual void vi_af();
    virtual void vi_b0(); virtual void vi_b1(); virtual void vi_b2(); virtual void vi_b3(); virtual void vi_b4(); virtual void vi_b5();
    virtual void vi_b6(); virtual void vi_b7(); virtual void vi_b8(); virtual void vi_b9(); virtual void vi_ba(); virtual void vi_bb();
    virtual void vi_bc(); virtual void vi_bd(); virtual void vi_be(); virtual void vi_bf(); virtual void vi_c0(); virtual void vi_c1();
    virtual void vi_c2(); virtual void vi_c3(); virtual void vi_c4(); virtual void vi_c5(); virtual void vi_c6(); virtual void vi_c7();
    virtual void vi_c8(); virtual void vi_c9(); virtual void vi_ca();
    virtual void* Vt_32C();  // +0x32C
};
struct Ext52D2E0 {
    char pad_00[0x1ac];
    char f1ac; char p1ad[3];    // +0x1AC
    int f1b0;                   // +0x1B0
    char p1b4[0x1d8 - 0x1b4];
    int f1d8;                   // +0x1D8
    char p1dc[0x250 - 0x1dc];
    unsigned char f250;         // +0x250
};
struct Annex52D2E0 { char pad_00[0x1c4]; C_vt627428* host_1c4; };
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
struct Group52D2E0 { int AddHead_499D90(C_vt627428* u); };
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
struct Own52D2E0 {
    char pad_00[0x8c];
    World52D2E0* world_8c;      // +0x8C
    Cells52D2E0* cells_90;      // +0x90
    void Count_4AEB80(int type, int a2);
};
class Base52D2E0 { public: int Setup_532FB0(Master52D2E0* m, Owner531120* o, float x, float y, float z); };
class Found52D2E0 { public: void Found_52F480(); };
MATCH_FUNC(0x52D2E0)
int C_vt627428::Init_52D2E0(Master52D2E0* m, Owner531120* o, float x, float y, float z)
{
    field_251 = 0;
    if (m->class_16 == 0x33 || m->class_16 == 0x36)
        field_251 = 1;
    ((Base52D2E0*)this)->Setup_532FB0(m, o, x, y, z);
    byte_4e = 0x50;
    object_state_48 = 0;
    ((V52D2E0*)this)->Vt_64(0);
    ((Own52D2E0*)owner_0C)->Count_4AEB80(((Master52D2E0*)master_08)->f10, -1);
    if (((Master52D2E0*)master_08)->class_16 != 0x33 && ((Master52D2E0*)master_08)->f10 != 0x165
        && ((Master52D2E0*)master_08)->f1f8 == -1) {
        if (((Master52D2E0*)master_08)->build_17e > 0) {
            ((V52D2E0*)this)->Vt_40(((Master52D2E0*)master_08)->f1bc);
            if (((Master52D2E0*)master_08)->b1c0)
                Connect_52F210(1);
            if (((Master52D2E0*)master_08)->f10 == 0x32)
                M_531470(0x1d);
            if (((Master52D2E0*)master_08)->class_16 != 0x33)
                hp_30 = 1.0f;
        }
        field_218 = 0.0f;
    } else {
        field_218 = (float)((Master52D2E0*)master_08)->build_17e;
    }
    if (((Master52D2E0*)master_08)->build_17e > 0 && ((Master52D2E0*)master_08)->class_16 != 0x33
        && ((Master52D2E0*)master_08)->class_16 != 0x36)
        ((Found52D2E0*)this)->Found_52F480();
    if (!((Master52D2E0*)master_08)->b1c0 && ((Master52D2E0*)master_08)->class_16 != 0x33
        && ((Master52D2E0*)master_08)->class_16 != 0x36)
        facet_35 = ((Master52D2E0*)master_08)->b1c2;
    ((Ext52D2E0*)this)->f250 = o->fA1;
    ((Ext52D2E0*)this)->f1ac = 0;
    ((Ext52D2E0*)this)->f1b0 = 0;
    field_1c4 = 0;
    int i;
    for (i = 0; i < 4; i++)
        table[i] = 0;
    ((Ext52D2E0*)this)->f1d8 = 0;
    ((Own52D2E0*)owner_0C)->world_8c->ClearFootprint_5C9E10((short)owner_0C->id_9c,
                                               ((Master52D2E0*)master_08)->f10, world_x_38, world_y_3c, 0);
    ((Own52D2E0*)owner_0C)->world_8c->f8c = 0;
    for (i = 0; i < 4; i++) {
        if (m->annex_1d0[i] != -1) {
            Annex52D2E0* a = ((Type52D2E0*)o->types_74[m->annex_1d0[i]])
                                 ->Make_1C(o, x + m->ax_1d8[i], y + m->ay_1e8[i], z);
            table[i] = (int*)a;
            if (a) {
                a->host_1c4 = this;
                if (((Master52D2E0*)master_08)->class_16 != 0x27)
                    ((Own52D2E0*)owner_0C)->cells_90->Remove_45DAB0(table[i]);
            }
        }
    }
    actions_1B8 = ((V52D2E0*)this)->Vt_32C();
    field_1BC = (T406170*)((V52D2E0*)this)->Vt_32C();
    acts_1E8 = (Acts531120*)((V52D2E0*)this)->Vt_32C();
    if (((Master52D2E0*)master_08)->f10 == 0x114) {
        Group52D2E0* g = ((Own52D2E0*)owner_0C)->world_8c->group_2a0;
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
    if (owner_0C->id_9c && ((Own52D2E0*)owner_0C)->world_8c->f29 == 3
        && g_6645c4->Get928_421760() && g_6645c4->Get9A9_4217B0() && g_6645c4->gameMode_1D8 != 7) {
        int t = ((Master52D2E0*)master_08)->f10;
        if (t == 0x75 || t == 0x9b || t == 0x46)
            M_532C60(1);
    }
    return 1;
}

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
MATCH_FUNC(0x52D630)
int C_vt627428::Load_52D630(int fd, int a2)
{
    Ext52D630* s = (Ext52D630*)this;
    Load_533170(fd, a2);
    byte_4e = 0x50;
    sub_4BE980(fd, &field_251, 1);
    sub_4BE980(fd, &field_218, 4);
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
        field_1c4 = id + 1;
    int i;
    for (i = 0; i < 4; i++) {
        sub_4BE980(fd, &id, 4);
        if (id == -1)
            table[i] = 0;
        else
            table[i] = (int*)(id + 1);
    }
    actions_1B8 = ((V52D2E0*)this)->Vt_32C();
    field_1BC = (T406170*)((V52D2E0*)this)->Vt_32C();
    acts_1E8 = (Acts531120*)((V52D2E0*)this)->Vt_32C();
    sub_4BE980(fd, &s->f1b5, 1);
    ((List52D630*)actions_1B8)->Load_4057F0(fd);
    ((List52D630*)field_1BC)->Load_4057F0(fd);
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
    if (((Master52D2E0*)master_08)->f10 == 0x114) {
        Group52D2E0* g = ((Own52D2E0*)owner_0C)->world_8c->group_2a0;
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

MATCH_FUNC(0x52F020)
void C_vt627428::M_52F020(int a1)
{
    ((T533A60*)this)->Other_533A60(a1);
}
MATCH_FUNC(0x532CC0)
void C_vt627428::M_532CC0(int a1)
{
    ((T537710*)this)->Other_537710(a1);
}

// Per-tick resource/garrison status check: raise or clear the 0x7c/0x7d
// notifications, or queue a 0x546850 action on the action list at +0x1E8.
MATCH_FUNC(0x531120)
void C_vt627428::StatusCheck_531120()
{
    short a, c, b;
    if (!field_1E6 || !carriedCount_1E2)
        return;
    if (((Vt531120*)this)->Vt_36c(&a, &b, &c, 0, 0)) {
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
                g_6645c4->Notify_40(0x7d, owner_0C->id_9c, field_1EE, 0, 0);
            field_1EE = mode;
            g_6645c4->Notify_40(0x7c, owner_0C->id_9c, mode, 0, 0);
            return;
        }
        if (field_1EE != -1) {
            g_6645c4->Notify_40(0x7d, owner_0C->id_9c, field_1EE, 0, 0);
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

MATCH_FUNC(0x531B00)
int C_vt627428::Diff_531B00()
{
    if (objects_24 == 0)
        return 0;
    return ((S531B00Node*)objects_24)->field_4 - field_1F8;
}

MATCH_FUNC(0x531F00)
int C_vt627428::Get_531F00(int index)
{
    int* v2;
    if (index >= 0 && index < 4 && (v2 = this->table[index]) != 0)
        return *(int*)((char*)v2 + 4);
    else
        return -1;
}

MATCH_FUNC(0x535E70)
bool __stdcall C_vt627428::M_535E70(int id)
{
    if (id == 0x32 || id == 0x2d)
        return true;
    return false;
}

MATCH_FUNC(0x535E90)
char C_vt627428::Check_535E90(int a2)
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

MATCH_FUNC(0x535EC0)
unsigned char C_vt627428::IsOther_535EC0()
{
    int v = ((S535EC0Sub*)master_08)->field_16;
    if (v == 0x15 || v == 2)
        return 0;
    return 1;
}

MATCH_FUNC(0x537D50)
int C_vt627428::Tick_537D50()
{
    ++field_1A0;
    return 1;
}

MATCH_FUNC(0x537D70)
int C_vt627428::Pop_537D70()
{
    if (field_1A0 < 1)
        return 0;
    --field_1A0;
    return 1;
}

MATCH_FUNC(0x537D90)
float C_vt627428::M_537D90()
{
    if (field_1A0 > 0)
        return g_61C584;
    return Sub_48E2D0();
}

// 0x530A20 — start researching: queue a 0x48 research action (ctor
// 0x54ABE0) as the only entry of the +0x1BC list; 0 when it cannot be built.
class T530A20List { public: void Clear_4058C0(); void Prepend_405F00(void* a); };
class T530A20Act {
public:
    T530A20Act(C_vt627428* unit, int tech, int a3);
    char pad_00[0x48];
};
MATCH_FUNC(0x530A20)
char C_vt627428::Research_530A20(int tech, int a2)
{
    T530A20Act* a = new T530A20Act(this, tech, a2);
    if (a) {
        ((T530A20List*)field_1BC)->Clear_4058C0();
        ((T530A20List*)field_1BC)->Prepend_405F00(a);
        return 1;
    }
    return 0;
}

MATCH_FUNC(0x530AC0)
void C_vt627428::M_530AC0()
{
    M_537150();
}

// ---- batch 14 (q9) ----
class T545050 {
public:
    T545050(C_vt627428* unit);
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
class Vt627428G {
public:
    VS10_627428(a) VS10_627428(b) VS10_627428(c) VS10_627428(d) VS10_627428(e)
    VS627428(f0) VS627428(f1) VS627428(f2) VS627428(f3) VS627428(f4)
    VS627428(f5) VS627428(f6) VS627428(f7) VS627428(f8)
    virtual void Ungarrison_EC(C_vt627428* u);                      // +0xEC
    virtual void Vis_F0(void* owner, int a, int b, int c);          // +0xF0
    virtual void Unvis_F4(void* owner, int a, int b, int c);        // +0xF4
};
class Vt627428H {
public:
    VS10_627428(a) VS10_627428(b) VS10_627428(c) VS10_627428(d) VS10_627428(e)
    VS10_627428(f) VS10_627428(g) VS10_627428(h) VS10_627428(i) VS10_627428(j)
    VS10_627428(k) VS10_627428(l) VS10_627428(m) VS10_627428(n) VS10_627428(o)
    VS10_627428(p) VS10_627428(q) VS10_627428(r) VS10_627428(s) VS10_627428(t)
    VS10_627428(u) VS10_627428(v)
    VS627428(w0) VS627428(w1) VS627428(w2)
    virtual void Die_37C();                                         // +0x37C
};

extern float g_61c598;  // 1.0f
extern float g_61c588;  // 0.5f
extern float g_61c950;
extern float g_61d23c;  // distance threshold
extern float g_623e70;
extern float g_61e690;   // 0x434FB0 distance bias
extern float g_621494;
extern float g_6277c0;
extern float g_6277bc;
extern void __cdecl sub_532F10(C_vt627428* u, float f);

// 0x5353E0 — can take more: 0x52AE20 passes and, for a class-9 resource
// holder that is not type 0x50, carried + amount stays below the cap (+0x30).
MATCH_FUNC(0x5353E0)
bool C_vt627428::CanTakeMore_5353E0()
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

// 0x535440 / 0x535480 — garrison into / out of +0x20: a type-0x50 holder
// also gets the owner's visibility (vtable +0xF0 / +0xF4, kind 5).
MATCH_FUNC(0x535440)
void C_vt627428::Garrison_535440(C_vt627428* o, int a2)
{
    Base_435A50(o, a2);
    if (inside_obj_20 == o && ((Master627428*)o->master_08)->kind_4 == 0x50)
        ((Vt627428G*)o)->Vis_F0(owner_0C, 0, 5, 0);
}

MATCH_FUNC(0x535480)
void C_vt627428::Ungarrison_535480()
{
    C_vt627428* g = (C_vt627428*)inside_obj_20;
    if (!g)
        return;
    ((Vt627428G*)g)->Ungarrison_EC(this);
    if (inside_obj_20 == g)
        return;
    if (((Master627428*)g->master_08)->kind_4 == 0x50)
        ((Vt627428G*)g)->Unvis_F4(owner_0C, 0, 5, 0);
    if (inside_obj_20 != g)
        field_180 = 0;
}

// 0x530360 — count a1: class-4 adds +0x1C0, kind-0x46 with +0x180 adds
// +0x1F8, class-0x2A with the owner busy flag adds +0x1F0 and +1.0 to the
// resource's +0x1C float.
class T537510Call { public: void Attach_537510(C_vt627428* a1); };
MATCH_FUNC(0x530360)
void C_vt627428::M_530360(C_vt627428* a1)
{
    ((T537510Call*)this)->Attach_537510(a1);
    if (((Master627428*)a1->master_08)->class_16 == 4)
        field_1C0++;
    if (((Master627428*)a1->master_08)->kind_4 == 0x46 && a1->field_180 != 0)
        field_1F8++;
    if (((Master627428*)a1->master_08)->class_16 == 0x2a) {
        Owner531120* o = (Owner531120*)owner_0C;
        if (o->fA1) {
            field_1F0++;
            float t = o->res_a8->f[0x1c / 4];
            t += g_61c598;
            o->res_a8->f[0x1c / 4] = t;
        }
    }
}

// 0x530F40 — return the resource type at item index a1 by walking the
// +0x1DC {type, amount} pairs; -1 when out of range.
// The nested for(;;) pair with `goto next` to the shared k++ keeps the
// original's top-tested, non-strength-reduced walk (a single loop rotates).
MATCH_FUNC(0x530F40)
short C_vt627428::CarriedType_530F40(int a1)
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

// 0x5303E0 — the subtract counterpart of 0x530360.
class T537590Call { public: void Detach_537590(C_vt627428* a1); };
MATCH_FUNC(0x5303E0)
void C_vt627428::M_5303E0(C_vt627428* a1)
{
    ((T537590Call*)this)->Detach_537590(a1);
    if (((Master627428*)a1->master_08)->class_16 == 4)
        field_1C0--;
    if (((Master627428*)a1->master_08)->kind_4 == 0x46 && a1->field_180 != 0)
        field_1F8--;
    if (((Master627428*)a1->master_08)->class_16 == 0x2a) {
        Owner531120* o = (Owner531120*)owner_0C;
        if (o->fA1) {
            field_1F0--;
            float t = o->res_a8->f[0x1c / 4];
            t -= g_61c598;
            o->res_a8->f[0x1c / 4] = t;
        }
    }
}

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
class Unit530460;
class Handler530460 {
public:
    virtual void v00();
    virtual int Vt_04(Unit530460* u, class Master530460* m, Unit530460* t, float x, float y,
                      int a6, int a7, int a8);                     // +0x04
};
class Master530460 {
public:
    char pad_00[4];
    unsigned char kind_4;         // +0x04
    char pad_05[0xf8 - 5];
    Handler530460* f8;            // +0xF8
};
class Unit530460 {
public:
    virtual void vu_00(); virtual void vu_01(); virtual void vu_02(); virtual void vu_03(); virtual void vu_04(); virtual void vu_05();
    virtual void vu_06(); virtual void vu_07(); virtual void vu_08(); virtual void vu_09(); virtual void vu_0a(); virtual void vu_0b();
    virtual void vu_0c(); virtual void vu_0d();
    virtual float Vt_38(float x, float y, float z);  // +0x38
    virtual void vu_0f(); virtual void vu_10(); virtual void vu_11(); virtual void vu_12(); virtual void vu_13(); virtual void vu_14();
    virtual void vu_15(); virtual void vu_16(); virtual void vu_17(); virtual void vu_18(); virtual void vu_19(); virtual void vu_1a();
    virtual void vu_1b(); virtual void vu_1c(); virtual void vu_1d(); virtual void vu_1e(); virtual void vu_1f(); virtual void vu_20();
    virtual void vu_21(); virtual void vu_22(); virtual void vu_23(); virtual void vu_24(); virtual void vu_25(); virtual void vu_26();
    virtual void vu_27();
    virtual void Vt_A0(Unit530460* t, float x, float y, int a4);  // +0xA0
    virtual void vu_29(); virtual void vu_2a(); virtual void vu_2b(); virtual void vu_2c(); virtual void vu_2d(); virtual void vu_2e();
    virtual void vu_2f(); virtual void vu_30(); virtual void vu_31(); virtual void vu_32(); virtual void vu_33(); virtual void vu_34();
    virtual void vu_35(); virtual void vu_36(); virtual void vu_37(); virtual void vu_38();
    virtual void Vt_E4();  // +0xE4
    virtual void vu_3a(); virtual void vu_3b(); virtual void vu_3c(); virtual void vu_3d(); virtual void vu_3e(); virtual void vu_3f();
    virtual void vu_40(); virtual void vu_41(); virtual void vu_42(); virtual void vu_43(); virtual void vu_44(); virtual void vu_45();
    virtual void vu_46(); virtual void vu_47(); virtual void vu_48(); virtual void vu_49(); virtual void vu_4a(); virtual void vu_4b();
    virtual void vu_4c(); virtual void vu_4d(); virtual void vu_4e(); virtual void vu_4f(); virtual void vu_50(); virtual void vu_51();
    virtual void Vt_148(int a1);  // +0x148
    virtual void vu_53(); virtual void vu_54(); virtual void vu_55(); virtual void vu_56(); virtual void vu_57(); virtual void vu_58();
    virtual void vu_59(); virtual void vu_5a(); virtual void vu_5b(); virtual void vu_5c(); virtual void vu_5d(); virtual void vu_5e();
    virtual void vu_5f(); virtual void vu_60(); virtual void vu_61(); virtual void vu_62(); virtual void vu_63(); virtual void vu_64();
    virtual void vu_65(); virtual void vu_66(); virtual void vu_67(); virtual void vu_68(); virtual void vu_69(); virtual void vu_6a();
    virtual void vu_6b(); virtual void vu_6c(); virtual void vu_6d(); virtual void vu_6e(); virtual void vu_6f(); virtual void vu_70();
    virtual void vu_71(); virtual void vu_72(); virtual void vu_73(); virtual void vu_74(); virtual void vu_75(); virtual void vu_76();
    virtual void vu_77(); virtual void vu_78(); virtual void vu_79(); virtual void vu_7a(); virtual void vu_7b(); virtual void vu_7c();
    virtual void vu_7d(); virtual void vu_7e(); virtual void vu_7f(); virtual void vu_80(); virtual void vu_81(); virtual void vu_82();
    virtual void vu_83(); virtual void vu_84(); virtual void vu_85(); virtual void vu_86(); virtual void vu_87(); virtual void vu_88();
    virtual void vu_89(); virtual void vu_8a(); virtual void vu_8b(); virtual void vu_8c(); virtual void vu_8d(); virtual void vu_8e();
    virtual void vu_8f(); virtual void vu_90(); virtual void vu_91(); virtual void vu_92(); virtual void vu_93(); virtual void vu_94();
    virtual void vu_95(); virtual void vu_96(); virtual void vu_97(); virtual void vu_98(); virtual void vu_99(); virtual void vu_9a();
    virtual void vu_9b(); virtual void vu_9c(); virtual void vu_9d(); virtual void vu_9e(); virtual void vu_9f(); virtual void vu_a0();
    virtual void vu_a1(); virtual void vu_a2(); virtual void vu_a3(); virtual void vu_a4(); virtual void vu_a5(); virtual void vu_a6();
    virtual void vu_a7(); virtual void vu_a8(); virtual void vu_a9(); virtual void vu_aa(); virtual void vu_ab(); virtual void vu_ac();
    virtual void vu_ad(); virtual void vu_ae(); virtual void vu_af(); virtual void vu_b0(); virtual void vu_b1(); virtual void vu_b2();
    virtual void vu_b3(); virtual void vu_b4(); virtual void vu_b5(); virtual void vu_b6(); virtual void vu_b7(); virtual void vu_b8();
    virtual void vu_b9(); virtual void vu_ba(); virtual void vu_bb(); virtual void vu_bc(); virtual void vu_bd(); virtual void vu_be();
    virtual void vu_bf(); virtual void vu_c0(); virtual void vu_c1();
    virtual void Vt_308(Unit530460* t, float x, float y, int a4, int a5, int a6);  // +0x308
    char pad_04[8 - 4];
    Master530460* field_08;       // +0x08
    void SetPos_52B820(float x, float y, float z);
    AI530460* AI_52BDA0();
};
class World530460 { public: Unit530460* Get_5EA420(int id); };
MATCH_FUNC(0x530460)
int C_vt627428::M_530460(Unit530460* u, float x, float y)
{
    float ox = x;
    float oy = y;
    if (FindSpot_532030((T532C10Proto*)u->field_08, &ox, &oy)) {
        M_5306A0();
        u->SetPos_52B820(ox, oy, world_z_40);
        u->Vt_E4();
        u->Vt_38(ox, oy, world_z_40);
        if (x == -1.0f) {
            if (rallySet_1FC && field_20C != id_04) {
                x = rallyX_200;
                y = rallyY_204;
                if (field_20C != -1) {
                    Unit530460* t = ((World530460*)owner_0C->map_8c)->Get_5EA420(field_20C);
                    if (t) {
                        u->AI_52BDA0()->M_416D20();
                        u->Vt_148(1);
                        if (t->field_08->kind_4 == 0x50
                            && u->field_08->f8->Vt_04(u, u->field_08, t, x, y, 0, 3, 0)) {
                            u->Vt_308(t, x, y, 0, 0, 3);
                            return 1;
                        }
                        u->Vt_A0(t, x, y, 0);
                        return 1;
                    }
                }
            }
        }
        if (x != -1.0f && y != -1.0f) {
            if (u->AI_52BDA0())
                u->AI_52BDA0()->M_416D20();
            u->Vt_148(1);
            u->Vt_A0(0, x, y, 0);
            return 1;
        }
        if (u->AI_52BDA0()) {
            u->AI_52BDA0()->Vt_54(1);
            u->AI_52BDA0()->M_416D20();
            unsigned char st = u->AI_52BDA0()->stance_169;
            u->AI_52BDA0()->SetStance_4174A0(st);
        }
        return 1;
    }
    return 0;
}

// 0x5306A0 — if the unit's voice pan/volume resolves and the owner's world
// has a sound player, play sound mode 1 at that pan/volume.
class T5306A0Pan { public: char Pan_52C240(int* pan, int* vol); };
class T5306A0Sound {
public:
    void Play_51FF10(int mode, int pan, int volume, short civ, short player);
};
class T5306A0Outer {
public:
    char pad_00[0x65C];
    T5306A0Sound* snd_65C;      // +0x65C
};
class T5306A0Mid {
public:
    char pad_00[0x3C];
    T5306A0Outer* outer_3C;     // +0x3C
};
MATCH_FUNC(0x5306A0)
void C_vt627428::M_5306A0()
{
    int volume;
    int pan;
    if (((T5306A0Pan*)this)->Pan_52C240(&pan, &volume)) {
        T5306A0Outer* o = ((T5306A0Mid*)owner_0C->map_8c)->outer_3C;
        T5306A0Sound* s = o->snd_65C;
        if (s != 0)
            s->Play_51FF10(1, pan, volume, -1, -1);
    }
}

// 0x530FA0 — remove the first carried resource entry: notify the owner's
// Vt_78 with id 0x50 and the negated 5A5AD0 value, decrement its amount and
// the carried total, advance the change counter, then drop the entry and
// compact the +0x1DC pair array.
struct P530FA0 { short type; short amount; };
MATCH_FUNC(0x530FA0)
void C_vt627428::DropFirstCarried_530FA0()
{
    if (carriedCount_1E2 == 0)
        return;
    ((Owner531120*)owner_0C)->Vt_78(
        0x50, -((Owner531120*)owner_0C)->Sum_5A5AD0(((P530FA0*)id_1DC)->type), 0);
    ((P530FA0*)id_1DC)->amount--;
    unsigned char change = *(unsigned char*)((char*)this + 0x1EC);
    *(short*)((char*)this + 0x1E4) -= 1;
    change++;
    *(unsigned char*)((char*)this + 0x1EC) = change;
    if (((P530FA0*)id_1DC)->amount > 0)
        return;
    carriedCount_1E2--;
    for (int i = 0; i < carriedCount_1E2; i++) {
        ((P530FA0*)id_1DC)[i].type = ((P530FA0*)id_1DC)[i + 1].type;
        ((P530FA0*)id_1DC)[i].amount = ((P530FA0*)id_1DC)[i + 1].amount;
    }
}

// 0x531050 — drain the carried list: for each {type, amount} entry call the
// owner's 59FA00 `amount` times, notify Vt_78(0x50, -value*amount, 0), then
// clear the stance notify, the acts list, count/total, and bump the change
// counter.
class T531050Owner { public: void AddCost_59FA00(int type); };
class T531050Acts { public: void Clear_4058C0(); };
MATCH_FUNC(0x531050)
void C_vt627428::DrainCarried_531050()
{
    for (int i = 0; i < carriedCount_1E2; i++) {
        int type = ((P530FA0*)id_1DC)[i].type;
        int amount = ((P530FA0*)id_1DC)[i].amount;
        if (amount > 0) {
            for (int n = amount; n != 0; n--)
                ((T531050Owner*)owner_0C)->AddCost_59FA00(type);
        }
        ((Owner531120*)owner_0C)->Vt_78(0x50,
            -((Owner531120*)owner_0C)->Sum_5A5AD0(type) * amount, 0);
    }
    if (field_1EE != -1) {
        g_6645c4->Notify_40(0x7d, ((Owner531120*)owner_0C)->id_9c, field_1EE, 0, 0);
        field_1EE = -1;
    }
    carriedCount_1E2 = 0;
    ((T531050Acts*)acts_1E8)->Clear_4058C0();
    unsigned char change = *(unsigned char*)((char*)this + 0x1EC);
    *(short*)((char*)this + 0x1E4) = 0;
    change++;
    *(unsigned char*)((char*)this + 0x1EC) = change;
}

// 0x530CA0 — drop up to `amt` of carried resource `type`: find its entry in
// the +0x1DC {type, amount} pairs (from the back), call the owner's 59FA00
// once per unit, notify Vt_78(0x50, -value*n, 0), decrement the entry and the
// carried total, bump the change counter and compact the list when the entry
// empties; removing entry 0 also clears the stance notify and the acts list.
class T530CA0Owner { public: void AddCost_59FA00(short type); };
MATCH_FUNC(0x530CA0)
void C_vt627428::DropCarried_530CA0(short type, short amt)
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
            ((T530CA0Owner*)owner_0C)->AddCost_59FA00(type);
    }
    ((Owner531120*)owner_0C)->Vt_78(0x50,
        -(((Owner531120*)owner_0C)->Sum_5A5AD0(type) * n), 0);
    ((P530FA0*)id_1DC)[i].amount -= amt;
    unsigned char change = *(unsigned char*)((char*)this + 0x1EC);
    *(short*)((char*)this + 0x1E4) -= amt;
    change++;
    *(unsigned char*)((char*)this + 0x1EC) = change;
    if (((P530FA0*)id_1DC)[i].amount > 0)
        return;
    carriedCount_1E2--;
    for (short k = i; k < carriedCount_1E2; k++) {
        ((P530FA0*)id_1DC)[k].type = ((P530FA0*)id_1DC)[k + 1].type;
        ((P530FA0*)id_1DC)[k].amount = ((P530FA0*)id_1DC)[k + 1].amount;
    }
    if (i == 0) {
        if (field_1EE != -1) {
            g_6645c4->Notify_40(0x7d, ((Owner531120*)owner_0C)->id_9c, field_1EE, 0, 0);
            field_1EE = -1;
        }
        ((T531050Acts*)acts_1E8)->Clear_4058C0();
    }
}

// 0x530E00 — drop one unit of the carried item at flat index `index`
// (walking the {type, amount} pairs, same loop shape as 0x530F40), as
// 0x530CA0 with a count of one.
MATCH_FUNC(0x530E00)
void C_vt627428::DropCarriedAt_530E00(int index)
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
    ((T530CA0Owner*)owner_0C)->AddCost_59FA00(type);
    ((Owner531120*)owner_0C)->Vt_78(0x50, -((Owner531120*)owner_0C)->Sum_5A5AD0(type), 0);
    ((P530FA0*)id_1DC)[j].amount--;
    unsigned char change = *(unsigned char*)((char*)this + 0x1EC);
    *(short*)((char*)this + 0x1E4) -= 1;
    change++;
    *(unsigned char*)((char*)this + 0x1EC) = change;
    if (((P530FA0*)id_1DC)[j].amount <= 0) {
        carriedCount_1E2--;
        for (short m = j; m < carriedCount_1E2; m++) {
            ((P530FA0*)id_1DC)[m].type = ((P530FA0*)id_1DC)[m + 1].type;
            ((P530FA0*)id_1DC)[m].amount = ((P530FA0*)id_1DC)[m + 1].amount;
        }
    }
    if (index == 0) {
        if (field_1EE != -1) {
            g_6645c4->Notify_40(0x7d, ((Owner531120*)owner_0C)->id_9c, field_1EE, 0, 0);
            field_1EE = -1;
        }
        ((T531050Acts*)acts_1E8)->Clear_4058C0();
    }
}

// 0x537DB0 — class-0x2A returns; class-0x3A returns only when the +0x44
// value is above g_61C584; otherwise tail-jumps to 0x52A9E0.
class T52A9E0Call { public: void ZeroHp_52A9E0(); };
MATCH_FUNC(0x537DB0)
void C_vt627428::M_537DB0()
{
    short cls = ((Master627428*)master_08)->class_16;
    if (cls == 0x2a)
        return;
    if (cls == 0x3a && attribute_amount_held_44 > g_61C584)
        return;
    ((T52A9E0Call*)this)->ZeroHp_52A9E0();
}

MATCH_FUNC(0x52C190)
void C_vt627094::SetSleep_52C190(unsigned char v)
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

// 0x52F480 / 0x52F510 — swap to / back from the foundation (construction
// site) unit type: 0x52F480 clones the type (slot +0x20), zeroes its +0x3c /
// +0x93 and unregisters from the obstruction map; 0x52F510 deletes the clone,
// restores the owner's type (+0x74[id]) and re-registers the map cell.
// Local vptr-carrying view (the shared header has no vtable); guest-only.
#ifndef MATCHED_NATIVE
extern int* g_77227c[];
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
struct World52F510 { char pad_00[0x10]; int time_10; };
struct Own52F480 { char pad_00[0x74]; Kind52F480** kinds_74; char pad_78[0x8c - 0x78]; World52F510* world_8c; Map52F480* map_90; };
class Obs52F480 { public: void Add_49B660(void* o); void Remove_49BBB0(void* o); };
extern Obs52F480* g_66db74;
class C_vt627428_52F480 {
public:
    VF52F16(0) VF52F16(1) VF52F16(2) VF52F16(3) VF52F16(4)
    VF52F(50) VF52F(51) VF52F(52) VF52F(53) VF52F(54) VF52F(55) VF52F(56) VF52F(57) VF52F(58) VF52F(59)
    virtual void __cdecl Log_168(void* a);              // +0x168
    char pad_04[0x08 - 4];
    Kind52F480* field_08;         // +0x08
    Own52F480* field_0c;          // +0x0C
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
#ifndef MATCHED_NATIVE
struct T52F030World { char pad_00[0x34]; C_vt6213C0* map_34; };
MATCH_FUNC(0x52F030)
int C_vt627428::Neighbours_52F030(C_vt627428** out)
{
    C_vt6213C0* map = ((T52F030World*)owner_0C->map_8c)->map_34;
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
        M6213Unit* o = map->Nearest_4829F0((M6213List*)&map->rows[ny][nx], ((Master627428*)master_08)->f10, -1.0f, -1.0f, 0, 0, 0);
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
        if ((void*)o->owner == (void*)owner_0C) {
            out[i] = (C_vt627428*)o;
            count++;
        }
    }
    return count;
}
#endif

// 0x52F210 — wall/gate facing from the connected neighbours (N+S -> 1,
// W+E -> 0, NW+SE -> 3, NE+SW -> 4, else 2); with `recurse`, refresh the
// neighbours too.
class Vt52F210 {
public:
    VS10_627428(a) VS10_627428(b) VS10_627428(c) VS10_627428(d) VS10_627428(e)
    VS10_627428(f) VS10_627428(g) VS10_627428(h) VS10_627428(i) VS10_627428(j)
    VS10_627428(k) VS10_627428(l) VS10_627428(m) VS10_627428(n) VS10_627428(o)
    VS10_627428(p) VS10_627428(q) VS10_627428(r)
    VS627428(s0) VS627428(s1) VS627428(s2) VS627428(s3) VS627428(s4) VS627428(s5)
    VS627428(s6) VS627428(s7) VS627428(s8)
    virtual void Sync_2F4();                                        // +0x2F4
};
MATCH_FUNC(0x52F210)
void C_vt627428::Connect_52F210(int recurse)
{
    C_vt627428* n[8];
    if (!sprite_10)
        return;
    Neighbours_52F030(n);
    if (((Master627428*)master_08)->class_16 != 0x27) {
        ((Vt52F210*)this)->Sync_2F4();
        if (n[0] && n[1] && !n[2] && !n[3])
            ((C_vt627094*)this)->SetFacing_52C200(1);
        else if (n[2] && n[3] && !n[0] && !n[1])
            ((C_vt627094*)this)->SetFacing_52C200(0);
        else if (n[4] && n[7] && !n[5] && !n[6])
            ((C_vt627094*)this)->SetFacing_52C200(3);
        else if (n[5] && n[6] && !n[4] && !n[7])
            ((C_vt627094*)this)->SetFacing_52C200(4);
        else
            ((C_vt627094*)this)->SetFacing_52C200(2);
    }
    if (recurse) {
        for (int i = 0; i < 8; i++)
            if (n[i])
                n[i]->Connect_52F210(0);
    }
}

// 0x52F300 — remember the facing (+0x34) in +0x1B4, flag +0x1A4, then 0x52F320.
MATCH_FUNC(0x52F300)
void C_vt627428::SaveFacing_52F300()
{
    char f = curr_damage_percent_34;
    field_1A4 = 1;
    facing_1B4 = f;
    Cancel_52F320();
}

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
// W7-6: `frac = 0` as the else arm (18 -> 8 lines): the block now sits after
// the compute block; the original puts it after the +0x21D block (a goto to an
// `if (0) { zero: ...; goto back; }` after it lays out the same as the else).
// W10: nested ifs with two `frac = 0` else arms (13), an inline helper with an
// early `return 0` (43): no.
WIP_FUNC(0x52F320)
void C_vt627428::Cancel_52F320()
{
    float frac;
    SetSleep_52C190(0);
    if (selected_36 & 1)
        owner_0C->SelectRemove_4AD860(this);
    if ((unsigned char)object_state_48 < 2 && hp_30 >= 1.0f) {
        float t = (float)((Master627428*)master_08)->f17e;
        frac = (t - field_218) / t;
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
        ((Vt52F320Self*)this)->Remove_70();
    ((Vt52F320Owner*)owner_0C)->Notify_160(6, -1, 0, world_x_38, world_y_3c, field_24C, -1);
}

MATCH_FUNC(0x52F480)
void C_vt627428_52F480::Found_52F480()
{
    if (!field_195 && field_218 == g_61C584 && !field_21d) {
        Log_168(&g_655c58);
        g_66db74->Remove_49BBB0(this);
        field_08 = field_08->Clone_20();
        field_195 = 1;
        field_08->f3c = 0;
        field_08->f93 = 0;
        field_0c->map_90->Remove_45DAB0(this);
        field_254 = 0;
        field_21d = 1;
    }
}

MATCH_FUNC(0x52F510)
void C_vt627428_52F480::Unfound_52F510()
{
    if (field_195 && field_21d) {
        int id = field_08->f10;
        if (field_08)
            delete (KindDel52F510*)field_08;
        field_08 = field_0c->kinds_74[id];
        field_195 = 0;
        field_21d = 0;
        short k = field_08->f16;
        if (k != 0x33 && k != 0x36 && (!field_1c4 || k == 0x27)) {
            int y = (int)field_3c;
            int x = (int)field_38;
            field_254 = field_0c->map_90->Add_45DA00(this, &g_77227c[y][x]);
        }
        g_66db74->Add_49B660(this);
        field_114 = field_0c->world_8c->time_10;
    }
}
#endif

MATCH_FUNC(0x52F5D0)
char C_vt627428::M_52F5D0(float amt)
{
    for (int i = 0; i < 4; i++)
        if (table[i])
            ((C_vt627428*)table[i])->M_52F5D0(amt);
    if (object_state_48 || hp_30 < g_61c598)
        return 1;
    if (field_21D) {
        Unfound_52F510();
        M_531960();
    }
    Master627428* m = (Master627428*)master_08;
    float maxv = (float)m->f17e;
    if (amt + field_218 > maxv)
        amt = maxv - field_218;
    if (maxv < g_61c598)
        hp_30 = (float)m->hp_2a;
    else
        hp_30 += (float)m->hp_2a * amt / maxv;
    if ((float)m->hp_2a < hp_30)
        hp_30 = (float)m->hp_2a;
    field_218 += amt;
    if (field_218 >= (float)m->f17e) {
        ((Vt627428*)this)->Vt_64(2);
        return 1;
    }
    return 0;
}

MATCH_FUNC(0x52F700)
int C_vt627428::Vt_52F700(short* a, short* b, short* c, char* d, int e)
{
    Obj406170* o = field_1BC->M_406170();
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

// 0x52F8A0 — take damage (slot +0x78): forwarded to the +0x1C4 object when
// a6 is set; otherwise the C_vt61E328 base applies it (at least 1 hp), and a
// kill credits the attacking player a4 and this owner: kill/loss counters by
// target class and civ, plus the target's resource value. Then the hp is
// mirrored into the four attached objects.
#include "game/C_vt61E328.hpp"
#include "sim/S538660.hpp"
class Vt52F8A0Fwd {
public:
    VS10_627428(a) VS10_627428(b) VS10_627428(c)
    virtual void Damage_78(int a1, int a2, float a3, Owner531120* a4, C_vt61E328* a5, int a6);  // +0x78
};
#define IS_SET_52F8A0(id) ((id) == 0x2a || (id) == 0x14b || (id) == 0x2aa || (id) == 0x2da || (id) == 0x2ab || (id) == 0x2d9)
MATCH_FUNC(0x52F8A0)
void C_vt627428::Damage_52F8A0(int a1, int a2, float a3, Owner531120* a4, C_vt61E328* a5, int a6)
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
    ((C_vt61E328*)this)->Damage_4355E0(a1, a2, a3, a4, a5, 1);
    if (old - hp_30 < 1.0)
        hp_30 = old - g_61c598;
    int n = owner_0C->id_9c;
    if (n > 0 && hp_30 < 1.0) {
        if (((Master627428*)master_08)->f10 == 0x52)
            a4->f1674->AddSite_5397F0(7, (float)n, 0, 0);
        if (((Master627428*)master_08)->f10 == 0x114)
            a4->f1674->AddSite_5397F0(5, (float)owner_0C->id_9c, 0, 0);
        if (!field_1c4) {
            short id = ((Master627428*)master_08)->f10;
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
            ((C_vt627428*)table[i])->hp_30 = hp_30;
}

// Map view for 0x531550 (tiles are 28 bytes, terrain id at +5).
struct Tile531550 {
    char pad_00[5];
    char terrain_5;            // +5
    char pad_06[0xd - 6];
    unsigned char count_d;     // +0xD objects on the tile
    char pad_0e[0x14 - 0xe];
    C_vt627428** objs_14;      // +0x14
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
    C_vt627428* Get_5EA420(int id);
    int HasEntry_5CE6E0(int player, int type, int a3, int a4);
};
class World531550 {
public:
    char pad_00[0x34];
    Map531550* map_34;         // +34
    char pad_38[0x4c - 0x38];
    void** list_4c;            // +4C
};
extern void __cdecl sub_5CF9B0(int* x0, int* y0, int* x1, int* y1, int minx, int miny, int maxx, int maxy);
extern double g_61deb0;  // 0.001

// 0x531400 — travel factor: 534700(a1) then scale by this's +0x1F4/+0x1F0
// and, when a1's master is kind 0x50, by a1's +0x1F4/+0x1F0.
class T534700Call { public: float TravelFactor_534700(C_vt627428* a1); };
MATCH_FUNC(0x531400)
float C_vt627428::TravelFactor_531400(C_vt627428* a1)
{
    float t = ((T534700Call*)this)->TravelFactor_534700(a1);
    if (field_1F4 > 0)
        t *= g_623e70;
    else if (field_1F0 > 0)
        t *= g_621494;
    if (((Master627428*)a1->master_08)->kind_4 == 0x50) {
        if (a1->field_1F4 > 0)
            t *= g_6277c0;
        else if (a1->field_1F0 > 0)
            t *= g_6277bc;
    }
    return t;
}

// 0x534E10 — vtable +0x??; ...
extern float g_627c00;   // 0.99f
extern int __cdecl Rand_5FCA45();
class T4354E0 {
public:
    char M_4354E0(C_vt627428* a1, int a2, int a3, int a4, int a5, float a6);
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
MATCH_FUNC(0x534E10)
char C_vt627428::M_534E10(C_vt627428* a1, int a2, int a3, int a4, int a5, float a6)
{
    if (!a1)
        return false;
    if (g_6645c4->field_9DC != 0) {
        if (((Master627428*)master_08)->f10 == 0x7a ||
            ((Master627428*)master_08)->f10 == 0x7b) {
            ((Vt531120*)this)->V170(id_04, id_04, 0x200, 0x258, a1->id_04, 0);
            ((Vt531120*)a1)->V74();
            return true;
        }
    }
    if (((Master627428*)master_08)->field_138 > g_61C584 &&
        ((Master627428*)master_08)->field_134 < g_627c00) {
        ((Vt531120*)this)->V330(a3, a4, a5, a2, a1, 0);
        ((Vt531120*)this)->V170(id_04, id_04, 0x200, 0x258, a1->id_04, 0);
        int n = Rand_5FCA45() * 100;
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
    if (a1->hp_30 < g_61c598 && ((Master627428*)master_08)->f10 == 0x2a)
        ((Vt531120*)a1)->V8C(0.0f, 0, 1);
    return res;
}

// 0x534770 — spawn (vtable +0x334): units with a +0x198 batch size emit
// up to that many (minus the +0x19C pending count) through 0x534C10, each at
// a random offset in the master's +0x19C/+0x1A0 box; the first spawn of a
// batch (or no batch) then goes through base 0x435170.
// WIP: logic/branches match; blk 32 (was 49), bytes/frame 0xC match. Split
// a4 into local p = a4 at SPAWN used by loop+Fire, and reuse int max for n
// (max = v - field_19C): max/n and p share ebx, a4 stays stack.
// Left: max is int so load does xor/test ebx/jle instead of original
// unsigned-char mov bl/test bl/jbe/and ebx,0xff; k<n branch is inverted
// (jge vs jl/jmp); loop/Fire arg scheduling keeps p in ebx vs stack reload.
// logic-check 2026-12-16: imms 0/1, call pushes = codegen: 0x534C10 (8 args)
// and 0x435170 (4 args) argument order checked equal.
WIP_FUNC(0x534770)
char C_vt627428::Spawn_534770(float x, float y, float z, int a4)
{
    char first = 0;
    int p;
    Master627428* m = (Master627428*)master_08;
    if (m->f144 < 0 && (m->f1a8 < 0 || m->f1a8 >= owner_0C->f70))
        return 0;
    int max = m->f198;
    if (max > 0) {
        int v = (int)*(float*)&field_198;
        if (!field_19C)
            first = 1;
        if (v > max)
            v = max;
        max = v - (unsigned char)field_19C;
        int count;
        int k;
        if (m->class_16 != 0xd) {
            if (m->f19c <= 0.0f && m->f1a0 <= 0.0f)
                k = 1;
            else
                k = rand() * 2 / 0x7fff + 1;
            if (k < max) {
                field_168 = 0.05f;
                field_19C += k;
                count = k;
                goto SPAWN;
            }
        }
        count = max;
        field_19C = 0;
    SPAWN:
        p = a4;
        if (first)
            count--;
        for (int i = 0; i < count; i++) {
            m = (Master627428*)master_08;
            float dx = rand() * m->f19c * 3.0518509e-05f - m->f19c * 0.5f;
            m = (Master627428*)master_08;
            float dy = rand() * m->f1a0 * 3.0518509e-05f - m->f1a0 * 0.5f;
            sub_534C10(x, y, z, p, dx, dy, 0, 0);
        }
        if (!first)
            return 0;
    }
    if (((Master627428*)master_08)->f144 >= 0)
        return Fire_435170(x, y, z, p);
    return 0;
}

// 0x534580 — change owner (C_vt627844 slot +0x4C): recolour the attached
// sprites, leave the old owner's tables, rejoin the new owner's, refresh the
// master copy fields and announce order 0x20B. Class 1 relays to 0x408960.
class T419700AI { public: void M_419700(int a); };
MATCH_FUNC(0x534580)
void C_vt627428::SetOwner_534580(Owner531120* p)
{
    if (id_04 >= 0) {
        for (int i = 0; i < 9; i++)
            if (sprites_138[i])
                sprites_138[i]->color_5 = (unsigned char)p->id_9c;
    }
    if (((Master627428*)master_08)->class_16 == 1) {
        C_vt61CE24::ChangeOwner_408960((int)p);
        return;
    }
    if (!p->types_74[((Master627428*)master_08)->f10])
        return;
    if (selected_36 & 1)
        owner_0C->SelectRemove_4AD860(this);
    TakeMode2Attrs_527680();
    owner_0C->Vt_114(this, sleep_flag_49, dopple_flag_4a, owner_node_58);
    owner_node_58 = p->Vt_110(this, sleep_flag_49, dopple_flag_4a);
    if (object_state_48 == 2)
        ((Vt627428G*)this)->Unvis_F4(owner_0C, 0, -1, 0);
    sub_532F10(this, -1.0f);
    owner_0C = p;
    sub_532F10(this, 1.0f);
    if (M_537C50()) {
        ((Master627428*)master_08)->f6d = p->types_74[((Master627428*)master_08)->f10]->f6d;
        if (((Master627428*)master_08)->f10 == 0x252)
            ((Master627428*)master_08)->f2c = p->types_74[0x252]->f2c;
    }
    if (object_state_48 == 2)
        ((Vt627428G*)this)->Vis_F0(owner_0C, 0, -1, 0);
    GiveAttrs_5275B0();
    if (ai_int_6c)
        ((T419700AI*)ai_int_6c)->M_419700(((Owner531120*)owner_0C)->map_8c->f10);
    ((Vt531120*)this)->V170(id_04, id_04, 0x20b, p->id_9c, 0, 0);
}

// 0x534700 — travel factor: 1.25 when the +0x368 slot accepts a1, else 0.75
// when this's +0x40 is below a1's, else 1.0; doubled when the master is kind 3
// and the +0x130 action list has code 0x85.
MATCH_FUNC(0x534700)
float C_vt627428::TravelFactor_534700(C_vt627428* a1)
{
    float v = 1.0f;
    if (((Vt531120*)this)->Vt_368(a1))
        v = 1.25f;
    else if (world_z_40 < a1->world_z_40)
        v = 0.75f;
    if (((Master627428*)master_08)->f1b0 == 3 && M_537770())
        return v + v;
    return v;
}

// Helpers for 0x534940.
struct S534940Gfx { char pad_00[0x3c]; float f3c; };
class S534940Target {
public:
    char pad_00[4];
    int field_04;                 // +0x04 id
    void* field_08;               // +0x08 graphic object
    Owner531120* owner_0C;        // +0x0C
    char pad_10[0x30 - 0x10];
    float field_30;                  // +0x30 hit points
    char pad_34[0x38 - 0x34];
    float field_38;                   // +0x38
    float field_3c;                   // +0x3C
    float f_40;                   // +0x40
};
struct S534940Obj { char pad_00[0x44]; float f44; };

class T434FB0Obj {
public:
    void TargetObj_487C50(int a2, S534940Target* target, float d, int counter);
};

// Master type object's +0x1C spawn slot (7 virtuals precede it).
class VtMFB0 {
public:
    virtual void m0(); virtual void m1(); virtual void m2(); virtual void m3();
    virtual void m4(); virtual void m5(); virtual void m6();
    virtual void* V_1C(Owner531120* o, float x, float y, float z);
};

// 0x434FB0 — stance update of a target command: for a master with a negative
// +0x144 row, call this's +0x33C slot with the order record and return; else
// compute the rotated spawn position/radius from the master's +0x14C/+0x150/
// +0x154/+0x34/+0x38/+0x134 vectors, spawn via the owner's +0x74 type entry
// (+0x1C), hand it the counter/order (0x487C50), and report the target's
// +0x170; when the master's +0x134 is positive and the target's player check
// passes, report damage at 0x20F.
MATCH_FUNC(0x434FB0)
bool C_vt627428::sub_434FB0(S534940Target* target, int a2)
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
        if (((Master627428*)master_08)->f10 != 0x49
            && ((Master627428*)master_08)->f10 != 0x22f)
            ((Vt531120*)this)->V170(id_04, id_04, 0x200, 0x258, target->field_04, 0);
        if (((Master627428*)master_08)->field_134 > g_61c598) {
            if (target->owner_0C->F_48F970() == 1) {
                short maxhp = ((Master627428*)target->field_08)->hp_2a;
                ((Vt531120*)target)->V170(id_04, target->field_04, 0x20f, id_04,
                                          (int)target->field_30, maxhp);
                return true;
            }
        }
    } else {
        ((Vt531120*)this)->V_33C(target, a2, world_x_38, world_y_3c, world_z_40, 1.0f);
    }
    return true;
}

extern float g_61cca0;
extern float g_61c584;
extern int __cdecl sub_5FCA45();       // rand
extern int __cdecl sub_5FCA14(float v);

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
// logic-check 2026-12-16: imms 0/1, call pushes = bug fixed: field_198 went through sub_5FCA14(float) (= __ftol, which converts ST0) with the float pushed on the stack, so ST0 was garbage; now a plain (int) cast like the original's fld+ftol (111 -> 102)
// 2026-12-17 big-WIP wave: 102 -> 95. The count/stance middle is plain
// if/else now (no goto lower), the master's byte count is a local tested
// `mb <= 0` (original `test bl,bl; ja`). Left: registers. The original keeps
// target in ebp, the CSE'd master_08 in edi, mb in bl (ebx pushed late, only on
// this path) and spills d into target's dead home; ours gives ebx to the
// master, edi to target, ebp to d and spills mb/tb. The k < d "lower" arm is
// still laid out inline (original: after the V170 block); else-first and
// `||` spellings give the same layout.
WIP_FUNC(0x534940)
bool C_vt627428::M_534940(S534940Target* target, int a2)
{
    int n = 0;
    char changed = 0;
    unsigned char tb;
    int t, k, d;
    S534940Target* const tg = target;
    if (tg) {
        if (((Master627428*)master_08)->f10 == 0x20f
            || 0x210 == ((Master627428*)master_08)->f10
            || 0x2c2 == ((Master627428*)master_08)->f10) {
            if (object_state_48 == 2) {
                ((Owner531120*)owner_0C)->Vt_A4(0x70, world_x_38, world_y_3c, world_z_40, 0);
                ((Vt531120*)this)->V74();
                goto fail;
            }
        }
        if (((Master627428*)master_08)->f144 < 0) {
            
            if (((Master627428*)master_08)->f1a8 < 0 || ((Master627428*)master_08)->f1a8 >= ((Owner531120*)owner_0C)->f70)
                return sub_434FB0(tg, a2);
        }
        unsigned char mb = ((Master627428*)master_08)->f198;
        if (mb <= 0) {
            changed = 1;
            goto gate;
        }
        k = (int)*(float*)&field_198;
        tb = field_19C;
        if (tb == 0)
            changed = 1;
        if (k > mb)
            k = mb;
        d = k - tb;
        if (0xd != ((Master627428*)master_08)->class_16) {
            if (((Master627428*)master_08)->f19c > g_61c584 || ((Master627428*)master_08)->f1a0 > g_61c584)
                k = sub_5FCA45() * 2 / 32767 + 1;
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
            if (((Master627428*)master_08)->f10 == 0x49 || ((Master627428*)master_08)->f10 == 0x22f)
                ((Vt531120*)this)->V170(id_04, id_04, 0x200, 0x258, -1, 0);
        }
after_n:
        n = k;
        if (changed) {
            k--;
            n = k;
        }
gate:
        if (((Master627428*)master_08)->f144 >= 0 || n > 0) {
            Owner531120* o = (Owner531120*)tg->owner_0C;
            if (o->id_9c > 0) {
                S534940Obj* ob = (S534940Obj*)o->Vt_A4(0x70, tg->field_38, tg->field_3c, tg->f_40, 0);
                if (ob && ((Master627428*)master_08)->class_16 == 0x36)
                    ob->f44 = ob->f44 + ob->f44;
            }
            if (n > 0) {
                do {
                    int r1 = sub_5FCA45();
                    int r2 = sub_5FCA45();
                    float fa = (float)((float)r1 * ((Master627428*)master_08)->f19c * g_61cca0
                                       - ((Master627428*)master_08)->f19c * g_61c588);
                    float fb = (float)((float)r2 * ((Master627428*)master_08)->f1a0 * g_61cca0
                                       - (((Master627428*)master_08)->f1a0) * g_61c588);
                    S534940Gfx* g = (S534940Gfx*)tg->field_08;
                    float f3 = (g->f3c) * g_61c588 + tg->f_40;
                    sub_534C10(tg->field_38, tg->field_3c, f3, a2, fa, fb, 0, tg);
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

// 0x534C10 — launch one projectile: rotate the (fa, fb) offset by the +0xB8
// heading onto (x, y), lift z by dz; scale the master's +0x14C/+0x150/+0x154
// launch offsets by 1/+0x1A4 when it is positive, spawn through the owner's
// +0x74 type entry (+0x1A8 row if valid, else +0x144), hand it the point and
// counter (0x487D10), tag it with our id and report 0x200 unless 0x49/0x22F.
class T534C10Obj {
public:
    void TargetPoint_487D10(int a1, float x, float y, float z, float d, int ctr, S534940Target* t);
    char pad_00[0x178];
    int f178;
};
MATCH_FUNC(0x534C10)
bool C_vt627428::sub_534C10(float x, float y, float z, int a4, float fa, float fb, float dz, S534940Target* target)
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
    if (((Master627428*)master_08)->f10 != 0x49
        && ((Master627428*)master_08)->f10 != 0x22f)
        ((Vt531120*)this)->V170(id_04, id_04, 0x200, 0x258, -1, 0);
    return true;
}

// kind 4 and report the last one's +2 value as the out a, else the +0x120 byte;
// the out b is the master's +0x15C word.
// No `n > 0` guard (VC6 tests the bound in memory against i = 0) and a
// record pointer `&arr[i]`.
MATCH_FUNC(0x534FB0)
void C_vt627428::M_534FB0(short* a, short* b)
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

// 0x535020 — vtable +0x35C: sibling of 534FB0 for kind 3; the out a starts at
// -1 and falls back to the master's +0x120 byte when no record matched; the
// out b is the master's +0x184 word.
MATCH_FUNC(0x535020)
void C_vt627428::M_535020(short* a, short* b)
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

// 0x5350A0 — drop this unit on the nearest free tile around its container
// (+0x20) or itself: grow a square ring tile by tile, skip tiles whose
// terrain class (0x481740) is 1 or 2, ask the master's +0x24 placement test
// at each tile centre, and fall back to the start point when the ring covers
// the whole map; then move there (0x52B820, +0xE4, +0x38), re-home to the
// world's first player (+0x4C), announce +0xA8 and reset +0x30 to 1.
#define VP5350A0(n) virtual void vp_##n();
class Map5350A0 {
public:
    char pad_00[8];
    int width_8;                  // +8
    int height_c;                 // +C
    unsigned char TerrainAt_481740(short x, short y);
};
class Master5350A0 {
public:
    VP5350A0(0) VP5350A0(1) VP5350A0(2) VP5350A0(3) VP5350A0(4) VP5350A0(5) VP5350A0(6)
    VP5350A0(7) VP5350A0(8)
    virtual char V24(Owner531120* o, float x, float y, int a4, int a5, int a6, int a7,
                     int a8, int a9, int a10, int a11, int a12);   // +0x24
};
class Unit5350A0 {
public:
    VP5350A0(00) VP5350A0(01) VP5350A0(02) VP5350A0(03) VP5350A0(04) VP5350A0(05) VP5350A0(06)
    VP5350A0(07) VP5350A0(08) VP5350A0(09) VP5350A0(0a) VP5350A0(0b) VP5350A0(0c) VP5350A0(0d)
    virtual float V38(float x, float y, float z);                   // +0x38
    VP5350A0(0f) VP5350A0(10) VP5350A0(11) VP5350A0(12)
    virtual void V4C(void* player);                                 // +0x4C
    VP5350A0(14) VP5350A0(15) VP5350A0(16) VP5350A0(17) VP5350A0(18) VP5350A0(19) VP5350A0(1a)
    VP5350A0(1b) VP5350A0(1c) VP5350A0(1d) VP5350A0(1e) VP5350A0(1f) VP5350A0(20) VP5350A0(21)
    VP5350A0(22) VP5350A0(23) VP5350A0(24) VP5350A0(25) VP5350A0(26) VP5350A0(27) VP5350A0(28)
    VP5350A0(29)
    virtual void VA8(int a1, float x, float y, float z);            // +0xA8
    VP5350A0(2b) VP5350A0(2c) VP5350A0(2d) VP5350A0(2e) VP5350A0(2f) VP5350A0(30) VP5350A0(31)
    VP5350A0(32) VP5350A0(33) VP5350A0(34) VP5350A0(35) VP5350A0(36) VP5350A0(37) VP5350A0(38)
    virtual void VE4();                                             // +0xE4
    void SetPos_52B820(float x, float y, float z);
};
// WIP: 37 diff lines, loop rotation only: the original reloads y0 in loop 1's
// latch and x0 at loop 2's head (entry jumps over it); ours does the reverse.
// Tried reversed/lt conditions, short casts, decl orders, permute 6x40.
// W10: SymPad scan 0..65: flat (not the symbol counter).
WIP_FUNC(0x5350A0)
void C_vt627428::M_5350A0()
{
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
    Map5350A0* map = (Map5350A0*)((World531550*)owner_0C->map_8c)->map_34;
    int maxx = map->width_8 - 1;
    int maxy = map->height_c - 1;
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
        fx = inside_obj_20->world_x_38;
        fy = inside_obj_20->world_y_3c;
    } else {
        fx = world_x_38;
        fy = world_y_3c;
    }
place:
    ((Unit5350A0*)this)->SetPos_52B820(fx, fy, world_z_40);
    if (inside_obj_20)
        ((Unit5350A0*)this)->VE4();
    ((Unit5350A0*)this)->V38(fx, fy, world_z_40);
    ((Unit5350A0*)this)->V4C(((World531550*)owner_0C->map_8c)->list_4c[0]);
    ((Unit5350A0*)this)->VA8(0, fx, fy, world_z_40);
    hp_30 = 1.0f;
}

MATCH_FUNC(0x531550)
void C_vt627428::M_531550(char terrain)
{
    Map531550* map = ((World531550*)owner_0C->map_8c)->map_34;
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
    if (((Master627428*)master_08)->f10 == 0x6d) {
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

MATCH_FUNC(0x531720)
void C_vt627428::M_531720()
{
    if (field_248 != -1) {
        M_531550(field_248);
        field_248 = -1;
    }
}

// 0x531740 — clamp the +0x198 float to the master's +0x198 byte, then
// decrement if positive.
MATCH_FUNC(0x531740)
int C_vt627428::M_531740()
{
    int v = (int)*(float*)&field_198;
    int m = ((Master627428*)master_08)->f198;
    if (v > m)
        v = m;
    if (v > 0)
        v--;
    return v;
}

// 0x531770 — except for classes 0x32 / 0xC7 / 0x114: base 0x434BC0, then
// advance the +0x1BC queue (0x4060F0 / 0x4058C0) or, when empty, 0x531050.
MATCH_FUNC(0x531770)
void C_vt627428::M_531770()
{
    short c = ((Master627428*)master_08)->f10;
    if (c == 0x32 || c == 0xc7 || c == 0x114)
        return;
    Base_434BC0();
    if (field_1BC->M_406170()) {
        field_1BC->IsBusy_4060F0();
        field_1BC->Clear_4058C0();
        return;
    }
    DrainCarried_531050();
}

MATCH_FUNC(0x5317D0)
void C_vt627428::Vt_5317D0(int a1, int a2, int a3, int a4)
{
    if (object_state_48 || field_218 != g_61C584
        || (owner_0C->Vt_1c(((Owner531120*)g_6645c4->CurrentPlayer_41F840())->id_9c)
            && ((Owner531120*)g_6645c4->CurrentPlayer_41F840())->Vt_1c(owner_0C->id_9c))) {
        M_531720();
        Draw_5276E0(a1, (short)a2, (short)a3, a4);
    }
}

class T5278Base {
public:
    void Draw_5278A0(int a1, int a2, int a3, int a4);
    void Draw_527940(int a1, int a2, int a3);
};

MATCH_FUNC(0x531860)
void C_vt627428::M_531860(int a1, int a2, int a3, int a4)
{
    if (object_state_48 || field_218 != g_61C584
        || (owner_0C->Vt_1c(((Owner531120*)g_6645c4->CurrentPlayer_41F840())->id_9c)
            && ((Owner531120*)g_6645c4->CurrentPlayer_41F840())->Vt_1c(owner_0C->id_9c)))
        ((T5278Base*)this)->Draw_5278A0(a1, a2, a3, a4);
}

MATCH_FUNC(0x5318E0)
void C_vt627428::M_5318E0(int a1, int a2, int a3)
{
    if (object_state_48 || field_218 != g_61C584
        || (owner_0C->Vt_1c(((Owner531120*)g_6645c4->CurrentPlayer_41F840())->id_9c)
            && ((Owner531120*)g_6645c4->CurrentPlayer_41F840())->Vt_1c(owner_0C->id_9c)))
        ((T5278Base*)this)->Draw_527940(a1, a2, a3);
}

MATCH_FUNC(0x531B20)
bool C_vt627428::Vt_531B20()
{
    if (acts_130->M_4060A0())
        return 1;
    if (acts_1E8->M_4060A0())
        return 1;
    return 0;
}

// 0x531BC0 — record mode a1; on mode 1 pull the +0x41C object's +0x10 value
// into +0x114.
struct S531BC0Lookup { char pad_00[0x10]; int f10; };
struct W531BC0 { char pad_00[0x41c]; S531BC0Lookup* f41c; };
MATCH_FUNC(0x531BC0)
void C_vt627428::M_531BC0(int a1)
{
    field_23C = a1;
    if (a1 == 1)
        moveTime_114 = ((W531BC0*)g_6645c4)->f41c->f10;
}

// 0x531BF0 / 0x531D80 — two-ended (gate/wall-pair) open/close logic: the two
// +0x1C8/+0x1CC end objects' positions are cached at +0x224/+0x230 when
// +0x240 is set; 0x531D80 scans the obstruction grid between the ends
// (skipping this and both ends, margin 0.4) for live units and counts those
// the owner treats as allied (vtable +0x1C == 1). Guest-only (g_66db74 view).
#ifndef MATCHED_NATIVE
struct V3_531BF0 { float x, y, z; };
struct M531BF0 {
    char pad_00[0x16];
    short class_16;               // +0x16
    char pad_18[0x3c - 0x18];
    float f3c;                    // +0x3C
    char pad_40[0x1fa - 0x40];
    short f1fa;                   // +0x1FA
};
struct T531BF0Map { char pad_00[0xa8]; float dt_a8; };
class T531BF0Owner {
public:
    virtual void o00(); virtual void o01(); virtual void o02(); virtual void o03(); virtual void o04(); virtual void o05(); virtual void o06();
    virtual int Vt_1c(int player);                                  // +0x1C
    virtual void p00(); virtual void p01(); virtual void p02(); virtual void p03(); virtual void p04(); virtual void p05(); virtual void p06(); virtual void p07();
    virtual void p08(); virtual void p09(); virtual void p0a(); virtual void p0b(); virtual void p0c(); virtual void p0d(); virtual void p0e(); virtual void p0f();
    virtual void p10(); virtual void p11(); virtual void p12(); virtual void p13(); virtual void p14(); virtual void p15(); virtual void p16(); virtual void p17();
    virtual void p18(); virtual void p19(); virtual void p1a(); virtual void p1b(); virtual void p1c(); virtual void p1d(); virtual void p1e(); virtual void p1f();
    virtual void p20(); virtual void p21(); virtual void p22(); virtual void p23(); virtual void p24(); virtual void p25(); virtual void p26(); virtual void p27();
    virtual void p28(); virtual void p29(); virtual void p2a(); virtual void p2b(); virtual void p2c(); virtual void p2d(); virtual void p2e(); virtual void p2f();
    virtual void p30(); virtual void p31(); virtual void p32(); virtual void p33(); virtual void p34(); virtual void p35(); virtual void p36(); virtual void p37();
    virtual void p38(); virtual void p39(); virtual void p3a(); virtual void p3b(); virtual void p3c(); virtual void p3d(); virtual void p3e(); virtual void p3f();
    virtual void p40(); virtual void p41(); virtual void p42(); virtual void p43(); virtual void p44(); virtual void p45(); virtual void p46(); virtual void p47();
    virtual void p48();
    virtual void Vt_144(int id);                                    // +0x144
    virtual void Vt_148(int id);                                    // +0x148
    char pad_04[0x8c - 0x04];
    T531BF0Map* map_8c;           // +0x8C
    char pad_90[0x9c - 0x90];
    int id_9c;                    // +0x9C
};
class U531BF0 {
public:
    virtual void u00(); virtual void u01(); virtual void u02(); virtual void u03(); virtual void u04(); virtual void u05(); virtual void u06(); virtual void u07();
    virtual void u08(); virtual void u09(); virtual void u0a(); virtual void u0b(); virtual void u0c(); virtual void u0d(); virtual void u0e(); virtual void u0f();
    virtual void u10(); virtual void u11(); virtual void u12(); virtual void u13(); virtual void u14(); virtual void u15(); virtual void u16(); virtual void u17();
    virtual void u18(); virtual void u19(); virtual void u1a(); virtual void u1b(); virtual void u1c(); virtual void u1d(); virtual void u1e(); virtual void u1f();
    virtual void u20(); virtual void u21(); virtual void u22(); virtual void u23(); virtual void u24(); virtual void u25(); virtual void u26(); virtual void u27();
    virtual void u28(); virtual void u29(); virtual void u2a(); virtual void u2b(); virtual void u2c(); virtual void u2d(); virtual void u2e(); virtual void u2f();
    virtual void u30(); virtual void u31(); virtual void u32(); virtual void u33(); virtual void u34(); virtual void u35(); virtual void u36(); virtual void u37();
    virtual void u38(); virtual void u39(); virtual void u3a(); virtual void u3b(); virtual void u3c(); virtual void u3d(); virtual void u3e(); virtual void u3f();
    virtual void u40(); virtual void u41(); virtual void u42(); virtual void u43(); virtual void u44(); virtual void u45();
    virtual float Vt_118();                                         // +0x118
    virtual void w00(); virtual void w01(); virtual void w02(); virtual void w03(); virtual void w04(); virtual void w05(); virtual void w06(); virtual void w07();
    virtual void w08(); virtual void w09(); virtual void w0a(); virtual void w0b(); virtual void w0c(); virtual void w0d(); virtual void w0e(); virtual void w0f();
    virtual void w10(); virtual void w11(); virtual void w12(); virtual void w13(); virtual void w14(); virtual void w15(); virtual void w16(); virtual void w17();
    virtual void w18(); virtual void w19(); virtual void w1a(); virtual void w1b(); virtual void w1c(); virtual void w1d(); virtual void w1e(); virtual void w1f();
    virtual void w20(); virtual void w21(); virtual void w22(); virtual void w23(); virtual void w24(); virtual void w25(); virtual void w26(); virtual void w27();
    virtual void w28(); virtual void w29(); virtual void w2a(); virtual void w2b(); virtual void w2c(); virtual void w2d(); virtual void w2e(); virtual void w2f();
    virtual void w30(); virtual void w31(); virtual void w32(); virtual void w33(); virtual void w34(); virtual void w35(); virtual void w36(); virtual void w37();
    virtual void w38(); virtual void w39(); virtual void w3a(); virtual void w3b(); virtual void w3c(); virtual void w3d(); virtual void w3e(); virtual void w3f();
    virtual void w40(); virtual void w41(); virtual void w42(); virtual void w43(); virtual void w44(); virtual void w45(); virtual void w46(); virtual void w47();
    virtual V3_531BF0 Pos_23C();                                    // +0x23C
    int id_04;                    // +0x04
    M531BF0* master_08;           // +0x08
    T531BF0Owner* owner_0c;       // +0x0C
    char pad_10[0x38 - 0x10];
    float field_38;                   // +0x38
    float field_3c;                   // +0x3C
};
struct H531D80 { char pad_00[8]; U531BF0* unit_08; };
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
MATCH_FUNC(0x531BF0)
void C_vt627428::M_531BF0()
{
    if (((M531BF0*)master_08)->f1fa == -1)
        return;
    if (object_state_48 != 2)
        return;
    if (field_240 == 1) {
        *(V3_531BF0*)&field_224[0] = ((U531BF0*)table[0])->Pos_23C();
        *(V3_531BF0*)&field_224[3] = ((U531BF0*)table[1])->Pos_23C();
        field_240 = 0;
    }
    if (field_23C == 1 && ((M531BF0*)master_08)->f3c > g_61d998)
        return;
    int allied, count;
    Scan_531D80(g_7408fc, &count, 0x19, &allied);
    if (((M531BF0*)master_08)->f3c > g_61d998 && allied > 0 && field_23C == 0) {
        ((T531BF0Owner*)owner_0C)->Vt_148(id_04);
        *(float*)&field_244 = 0;
        return;
    }
    if (((M531BF0*)master_08)->f3c < g_61d998 && count == 0) {
        if (*(float*)&field_244 > g_61C584) {
            T531BF0Owner* o = (T531BF0Owner*)owner_0C;
            *(float*)&field_244 -= o->map_8c->dt_a8;
            if (*(float*)&field_244 < g_61C584) {
                *(float*)&field_244 = 0;
                o->Vt_144(id_04);
            }
        } else {
            *(float*)&field_244 = 0.5f;
        }
    }
}

MATCH_FUNC(0x531D80)
void C_vt627428::Scan_531D80(int* ids, int* count, int max, int* allied)
{
    g_7408ec[0] = id_04;
    g_7408ec[1] = ((U531BF0*)table[0])->id_04;
    g_7408ec[2] = ((U531BF0*)table[1])->id_04;
    ((T531D80Obs*)g_66db74)->SetSkip_49C270(1, g_7408ec, 3);
    ((T531D80Obs*)g_66db74)->Set_49C2F0(1, 0.4f);
    int n;
    H531D80* hits[10];
    ((T531D80Obs*)g_66db74)->Scan_49CF60(((U531BF0*)table[0])->field_38, ((U531BF0*)table[0])->field_3c,
        ((U531BF0*)table[1])->field_38, ((U531BF0*)table[1])->field_3c, 0x10, &n, hits, 10, -2, 0, 0);
    *count = 0;
    *allied = 0;
    if (n > 0) {
        for (int i = 0; i < n; i++) {
            if (*count >= max)
                break;
            if (hits[i]->unit_08) {
                short c = hits[i]->unit_08->master_08->class_16;
                if (c != 0x1b && c != 3 && c != 0x27 && c != 0x34) {
                    if (hits[i]->unit_08->Vt_118() >= g_61d998
                        || hits[i]->unit_08->owner_0c->id_9c != 0) {
                        ids[*count] = hits[i]->unit_08->id_04;
                        (*count)++;
                        if (((T531BF0Owner*)owner_0C)->Vt_1c(hits[i]->unit_08->owner_0c->id_9c) == 1)
                            (*allied)++;
                    }
                }
            }
        }
    }
    ((T531D80Obs*)g_66db74)->Set_49C2F0(0, 0);
}
#endif
// Slot +0x378 init override. The +0x170 triple is an (unrolled) 3-step loop:
// that is what gives the original's fresh `xor eax,eax` stores.
MATCH_FUNC(0x532FB0)
int C_vt627428::Setup_532FB0(int a1, int a2, int a3, int a4, int a5)
{
    ai_int_6c = 0;
    field_1A0 = 0;
    field_1A4 = 0;
    regenCarryI_1A8 = 0;
    Init_434970(a1, a2, a3, a4, a5);
    if (owner_0C->id_9c == 0) {
        short k = ((Master627428*)master_08)->class_16;
        if (k != 0x28 && k != 0x2a && k != 0x3a && k != 0xe && k != 0xb && k != 1
            && k != 0x26 && k != 0x29 && k != 9 && k != 10)
            field_16C = 1;
    }
    byte_4e = 0x46;
    field_180 = 0;
    ((Vt531120*)this)->Vt_374();
    field_195 = 0;
    field_198 = *(int*)((char*)master_08 + 0x194);
    field_19C = 0;
    overlayShown_19D = 0;
    sub_532F10(this, 1.0f);
    short k2 = ((Master627428*)master_08)->class_16;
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
    field_188 = -1;
    if (((Master627428*)master_08)->kind_4 != 0x50) {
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

// 0x533170 — load (C_vt627844, called by the 0x532DE0 stream ctor): base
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
struct T533170Tables { char pad_00[0x3c]; void* t3c; char pad_40[4]; void* t44; };
class Load6C533170 { public: virtual void v0(); virtual void v1(); virtual void Load(int fd); };
MATCH_FUNC(0x533170)
int C_vt627428::Load_533170(int fd, int a2)
{
    ai_int_6c = 0;
    field_1A4 = 0;
    Load_4349F0(fd, a2);
    byte_4e = 0x46;
    field_198 = *(int*)((char*)master_08 + 0x194);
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
            master_08 = (T627094Unit*)new T533170Master70(fd, ((T533170Tables*)owner_0C->map_8c)->t44,
                                           ((T533170Tables*)owner_0C->map_8c)->t3c, 1);
        else if (type == 0x50)
            master_08 = (T627094Unit*)new T533170Master80(fd, ((T533170Tables*)owner_0C->map_8c)->t44,
                                           ((T533170Tables*)owner_0C->map_8c)->t3c, 1);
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
        ((Vt531120*)this)->Vt_374();
        if (ai_int_6c)
            ((Load6C533170*)ai_int_6c)->Load(fd);
    }
    if (g_6611fc >= 10.30f) {
        sub_4BE980(fd, &field_184, 1);
        sub_4BE980(fd, &field_188, 4);
        sub_4BE980(fd, &field_18C, 4);
        sub_4BE980(fd, &field_190, 4);
    } else {
        field_184 = 0;
        field_188 = -1;
        field_18C = -1.0f;
        field_190 = -1.0f;
    }
    if (g_6611fc >= 10.42f)
        sub_4BE980(fd, &regenCarryI_1A8, 4);
    else
        regenCarryI_1A8 = 0;
    if (g_6611fc >= 10.46f)
        sub_4BE980(fd, &field_194, 1);
    else
        field_194 = 0;
    return 1;
}
#endif

MATCH_FUNC(0x533510)
T545050* C_vt627428::Vt_533510()
{
    return new T545050(this);
}

// 0x533570 — save (C_vt627844 slot +0x30): base 0x434B20, then the +0x170..
// state; the +0x195 own-master flag saves the master, +0x6C AI saves itself.
extern void __cdecl sub_4BEBD0(int fd, void* buf, int n);   // write
class SaveV08 { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void Save(int fd); };
class SaveV6C { public: virtual void v0(); virtual void Save(int fd); };
MATCH_FUNC(0x533570)
void C_vt627428::Save_533570(int fd)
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
        ((SaveV6C*)ai_int_6c)->Save(fd);
    } else {
        has = 0;
        sub_4BEBD0(fd, &has, 4);
    }
    sub_4BEBD0(fd, &field_184, 1);
    sub_4BEBD0(fd, &field_188, 4);
    sub_4BEBD0(fd, &field_18C, 4);
    sub_4BEBD0(fd, &field_190, 4);
    sub_4BEBD0(fd, &regenCarryI_1A8, 4);
    sub_4BEBD0(fd, &field_194, 1);
}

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
    virtual void Retarget_34(C_vt627428* t, float x, float y, float z); // +0x34
    virtual void v38(); virtual void v3c(); virtual void v40(); virtual void v44();
    virtual void v48();
    virtual C_vt627428* Target_4C();                                 // +0x4C
    short id_4;                                                      // +0x04
};
MATCH_FUNC(0x5354D0)
int C_vt627428::Task_5354D0(int id, int a2)
{
    C_vt627428* target = owner_0C->map_8c->Get_5EA420(id);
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
    ((Vt531120*)this)->V_318((T548220*)task);
    return 1;
}
MATCH_FUNC(0x535660)
int C_vt627428::Task_535660(int id, int a2)
{
    C_vt627428* target = owner_0C->map_8c->Get_5EA420(id);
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
    ((Vt531120*)this)->V_318((T548220*)task);
    return 1;
}
MATCH_FUNC(0x5357F0)
int C_vt627428::Task_5357F0(int id, int a2)
{
    C_vt627428* target = owner_0C->map_8c->Get_5EA420(id);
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
    ((Vt531120*)this)->V_318((T548220*)task);
    return 1;
}
MATCH_FUNC(0x535980)
int C_vt627428::Task_535980(int id, int a2)
{
    C_vt627428* target = owner_0C->map_8c->Get_5EA420(id);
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
    ((Vt531120*)this)->V_318((T548220*)task);
    return 1;
}
MATCH_FUNC(0x535B50)
int C_vt627428::Task_535B50(int id, int a2)
{
    C_vt627428* target = owner_0C->map_8c->Get_5EA420(id);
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
    ((Vt531120*)this)->V_318((T548220*)task);
    return 1;
}
MATCH_FUNC(0x535CE0)
int C_vt627428::Task_535CE0(int id, int a2)
{
    C_vt627428* target = owner_0C->map_8c->Get_5EA420(id);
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
    ((Vt531120*)this)->V_318((T548220*)task);
    return 1;
}

// 0x535EE0 — (re)build the unit's AI object at +0x6C: delete the old one,
// then pick the AI class by the master's class (+0x16) and id (+0x10).
#ifndef MATCHED_NATIVE
class S62AUnit;
struct T62A544Unit;
#define AI535EE0(cls, sz, ctor) class cls { public: ctor; char pad_00[sz]; };
AI535EE0(C_vt62A628_588330, 0x1a0, C_vt62A628_588330(int a, int b))
AI535EE0(C_vt62A0C0_584C90, 0x1a0, C_vt62A0C0_584C90(int a, int b))
AI535EE0(C_vt62A1AC_585DE0, 0x1a0, C_vt62A1AC_585DE0(int a, int b))
AI535EE0(C_vt629E10_583FA0, 0x1ac, C_vt629E10_583FA0(C_vt61CE24* unit, int b))
AI535EE0(C_vt629EF4_584580, 0x1ac, C_vt629EF4_584580(C_vt61CE24* unit, int b))
AI535EE0(C_vt629FD8_584870, 0x1a4, C_vt629FD8_584870(int a, int b))
AI535EE0(C_vt62A460_587300, 0x1a0, C_vt62A460_587300(int a, int b))
AI535EE0(C_vt62A298_586A00, 0x1a0, C_vt62A298_586A00(int a, int b))
AI535EE0(C_vt62A37C_586FC0, 0x1a0, C_vt62A37C_586FC0(int a, int b))
AI535EE0(C_vt62A70C_5888D0, 0x1a0, C_vt62A70C_5888D0(int a, int b))
AI535EE0(C_vt62A8D8_589520, 0x1a0, C_vt62A8D8_589520(int a, int b))
AI535EE0(C_vt62A544_5876D0, 0x1a0, C_vt62A544_5876D0(T62A544Unit* unit, int b))
AI535EE0(C_vt62A7F0_588CF0, 0x1a0, C_vt62A7F0_588CF0(S62AUnit* a, int b))
class Del535EE0 { public: virtual ~Del535EE0(); };
MATCH_FUNC(0x535EE0)
void C_vt627428::MakeAI_535EE0()
{
    if (ai_int_6c) {
        delete (Del535EE0*)ai_int_6c;
        ai_int_6c = 0;
    }
    Master627428* m = (Master627428*)master_08;
    short cls = m->class_16;
    if (cls == 0x36 || cls == 0x33 || m->f10 == 0x23 || m->f10 == 0x1a6 || m->f10 == 0x224 ||
        m->f10 == 0x118 || m->f10 == 0x226 || m->f10 == 0x24c || m->f10 == 0x24 ||
        m->f10 == 0x117 || m->f10 == 0x21e) {
        ai_int_6c = (int)new C_vt62A7F0_588CF0((S62AUnit*)this, 10);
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
            ai_int_6c = (int)new C_vt629E10_583FA0((C_vt61CE24*)this, 10);
            break;
        case 0xa:
            if (m->f10 == 0x30)
                ai_int_6c = (int)new C_vt629EF4_584580((C_vt61CE24*)this, 10);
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
// 0x536CE0 / 0x536E80 — start the master's task (kind 0x6A repair / 0x7A
// gather or 0x87 build, from the +0xF8 task list) on unit t: retarget the
// current action when it is that task (0x406140), else build it through the
// action list's slot +8 and queue it (slot +0x318); then tell the unit AI.
// 0x536CE0 first upgrades the master (slot +0x5C) unless it is 0x9C/0xDE.
struct Task627428 { char pad_00[6]; short w6; short w8; };
struct TaskList627428 { char pad_00[4]; Task627428** items_4; short count_8; };
MATCH_FUNC(0x536CE0)
void C_vt627428::Repair_536CE0(C_vt627428* t)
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
        ((Vt531120*)this)->V_318((T548220*)cur);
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
        ((T61CE24AI*)ai_int_6c)->SetA_412BE0(a);
        ((T61CE24AI*)ai_int_6c)->SetB_412BF0(b);
        ((T61CE24AI*)ai_int_6c)->Set_416DA0(t->id_04, ((Master627428*)t->master_08)->class_16,
                                           t->world_x_38, t->world_y_3c, t->world_z_40);
        ((T61CE24AI*)ai_int_6c)->Flush_416ED0();
    }
}

MATCH_FUNC(0x536E80)
void C_vt627428::Work_536E80(C_vt627428* t, unsigned char mode)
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
            ((Vt531120*)this)->V_318((T548220*)a);
        }
    }
    if (ai_int_6c) {
        ((T61CE24AI*)ai_int_6c)->SetA_412BE0(-1);
        ((T61CE24AI*)ai_int_6c)->SetB_412BF0(-1);
        ((T61CE24AI*)ai_int_6c)->Set_416DA0(t->id_04, ((Master627428*)t->master_08)->class_16,
                                           t->world_x_38, t->world_y_3c, t->world_z_40);
        ((T61CE24AI*)ai_int_6c)->Flush_416ED0();
    }
}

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
// Matched with Scripts/permute (parenthesised 2, duplicated merged switch case bodies for cases 6/44/45/46/50).
MATCH_FUNC(0x537330)
int C_vt627428::CanUse_537330(Owner531120* p, int type, int a3)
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
    if (object_state_48 == (2) && ((Master627428*)master_08)->class_16 == 0x14 &&
        p->types_74[type]->kind_4 == 0x46) {
        if (owner_0C->map_8c->HasEntry_5CE6E0(p->id_9c, type, 3, 0x14) != 1)
            return 0;
        return ((VtDC627428*)this)->V_DC() == 1;
    }
    if (object_state_48 != 2)
        return 0;
    if (p->types_74[type]->kind_4 != 0x46)
        return 0;
    if (((Master627428*)master_08)->kind_4 != 0x50)
        return 0;
    C_vt627428* t = (C_vt627428*)field_1c4;
    C_vt627428* u = t ? t : this;
    if (!(u->hp_30 > ((Master627428*)u->master_08)->hp_2a * 0.2))
        return 0;
    if (((Master627428*)u->master_08)->b_30 <= 0)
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
    return ((VtDC627428*)u)->V_DC() == 1;
FAIL:
    return 0;
}

// 0x5362A0 — vtable +0x364: scan the objects on map tile (x, y) for a new
// class-0x22 object whose direction sector (table 0x655C70 by its +0x35
// byte) box overlaps (x0..y1); then count +1/-1 into *count depending on
// whether the angle to `from` lies in that sector's primary/secondary arc.
struct Dir655C70 { float a0, a1, b0, b1; float off[4]; };
extern Dir655C70 g_655c70[];
extern float g_62117c;  // 2*pi
extern int __cdecl sub_5532F0(float x0, float y0, float x1, float y1,
                              float bx0, float by0, float bx1, float by1);
MATCH_FUNC(0x5362A0)
int C_vt627428::Scan_5362A0(C_vt627428* from, int x, int y, float x0, float y0,
                            float x1, float y1, Map531550* map, C_vt627428* last,
                            float* angle, int* count)
{
    if (y < 0 || y >= map->height_c || x < 0 || x >= map->width_8)
        return 0;
    Tile531550* t = &map->rows[y][x];
    for (int i = 0; i < t->count_d; i++) {
        C_vt627428* o = t->objs_14[i];
        if (((Master627428*)o->master_08)->class_16 != 0x22 || o == last)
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
int C_vt627428::LineOfSight_536450(C_vt627428* from)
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
    void* map = ((World531550*)owner_0C->map_8c)->map_34;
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
            if (!((Vt531120*)this)->Vt_364(from, tx, ty, x0, y0, x1, y1, map, 0, &angle, &count) &&
                !((Vt531120*)this)->Vt_364(from, tx + ox1, ty + oy1, x0, y0, x1, y1, map, 0, &angle, &count))
                ((Vt531120*)this)->Vt_364(from, tx + ox2, ty + oy2, x0, y0, x1, y1, map, 0, &angle, &count);
        }
    }
    if (count < 1)
        count = 0;
    else if (count > 0)
        count = 1;
    return count > 0;
}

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
MATCH_FUNC(0x536730)
char C_vt627428::Splash_536730(float x, float y, float z, int a4, C_vt627428* skip,
                               C_vt627428* target)
{
    Map531550* map = ((World531550*)owner_0C->map_8c)->map_34;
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
                C_vt627428* o = map->rows[ty][tx].objs_14[i];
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
                short id = ((Master536730*)master_08)->f10;
                if ((id == 0x23 || id == 0x1a6 || id == 0x224) &&
                    ((Master536730*)o->master_08)->kind_4 != 0x50 && o != target)
                    continue;
                float dx = o->world_x_38 - x;
                float dy = o->world_y_3c - y;
                if (dx < g_61c584)
                    dx = -dx;
                if (dy < g_61c584)
                    dy = -dy;
                float rx = ((Master536730*)o->master_08)->f34;
                float ry = ((Master536730*)o->master_08)->f38;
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
                    if (o != target || ((Master536730*)target->master_08)->kind_4 != 0x50)
                        goto sq;
                    dist = g_61c584;
                    goto fall;
                }
                if (m->f10 == 0xef || m->f10 == 0x22e)
                    dmg = dmg * 0.5f;
                ((Vt531120*)o)->V78(m->field_128, m->field_12c, dmg, owner_0C, a4, 1);
                if (o->hp_30 < g_61c598)
                    ((Vt531120*)o)->V8C(0.0f, 0, 1);
            }
        }
    }
    return 1;
}

MATCH_FUNC(0x537DE0)
int C_vt627428::Task_537DE0(int id, int a2)
{
    C_vt627428* target = owner_0C->map_8c->Get_5EA420(id);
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
    ((Vt531120*)this)->V_318((T548220*)task);
    return 1;
}

// 0x533FC0 — vtable +0x358: units of master class 0x3A/1/0x2A skip the
// +0x74 refresh; the others set the +0x1A4 flag and tail-jump to slot +0x74.
MATCH_FUNC(0x533FC0)
void C_vt627428::M_533FC0()
{
    short cls = ((Master627428*)master_08)->class_16;
    if (cls != 0x3a && cls != 1 && cls != 0x2a) {
        field_1A4 = 1;
        ((Vt531120*)this)->V74();
    }
}

// 0x5339E0 / 0x533A00 / 0x533A30 — slot +0x198 setters used by the +0x50
// dispatch: on id 0x66 replace / add / multiply the field by v, then forward
// (v, id) to 0x52A5A0 / 0x52A680 / 0x52A710.
class T5339Call {
public:
    void SetHp_52A5A0(int a1, char a2);
    void AddHp_52A680(float a1, char a2);
    void MulHp_52A710(float a1, char a2);
};
// WIP: same size/shape; VC6 hoists `mov edx,[esp+4]` before the 0x66 compare
// and pushes that edx, while the original loads inside the branch and
// reloads arg1 into eax. Tried float/int arg, int/float bit forms.
MATCH_FUNC(0x5339E0)
void C_vt627428::M_5339E0(int a1, char a2)
{
    if (a2 == 0x66)
        field_198 = *(volatile int*)&a1;
    ((T5339Call*)this)->SetHp_52A5A0(a1, a2);
}

MATCH_FUNC(0x533A00)
void C_vt627428::M_533A00(float a1, char a2)
{
    if (a2 == 0x66) {
        float* p = (float*)&field_198;
        *p += a1;
    }
    ((T5339Call*)this)->AddHp_52A680(a1, a2);
}

MATCH_FUNC(0x533A30)
void C_vt627428::M_533A30(float a1, char a2)
{
    if (a2 == 0x66) {
        float* p = (float*)&field_198;
        *p *= a1;
    }
    ((T5339Call*)this)->MulHp_52A710(a1, a2);
}

// ---- batch 17: further 0x627428 slots ----
extern unsigned char g_740960;
struct Unit627428 {
    char pad_00[0x34];
    float x_34;                   // +0x34
    float y_38;                   // +0x38
    char pad_3c[0x72 - 0x3c];
    short f72[3];                 // +0x72
    float f78[3];                 // +0x78
    char pad_84[0x90 - 0x84];
    unsigned char f90[3];         // +0x90
};
struct AttachList627428 {
    void** array_0;               // +0x00
    int count_4;                  // +0x04
};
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
class T5370E0Call { public: void LeaveBuilding_5370E0(int a1, int a2); };
class T530460Call { public: void M_530460(AttachUnit627428* p, float a, float b); };
class T41A3F0Call { public: void M_41A3F0(int a1, int a2, int a3); };
class T408200Call { public: void MoveTo_408200(int a1, int a2, int a3, int a4); };
class T48CE80Call { public: void Sync_48CE80(); };
class T52ExploreCall {
public:
    int Explore_52AFE0(void* p, char area, int r, int d);
    void Unexplore_52B110(void* p, char area, int r, int d);
};
struct T52F850Target {
    char pad_00[0x10];
    short f10;                    // +0x10
    char pad_12[0x5e - 0x12];
    short f5e;                    // +0x5E
};
class T52F850Sprite {
public:
    virtual void v00();
    virtual short GetNext(T52F850Target* t);                    // +0x04
    virtual void v08(); virtual void v0c(); virtual void v10();
    virtual void v14(); virtual void v18();
    virtual void Set(T52F850Target* t, short n);                // +0x1C
};
class T533A80Call { public: void SetType_533A80(void* src); };
class T52F210Call { public: void Connect_52F210(int a); };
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
class V52DD40 {
public:
    virtual void vd_00(); virtual void vd_01(); virtual void vd_02(); virtual void vd_03(); virtual void vd_04(); virtual void vd_05();
    virtual void vd_06(); virtual void vd_07(); virtual void vd_08(); virtual void vd_09(); virtual void vd_0a(); virtual void vd_0b();
    virtual void vd_0c(); virtual void vd_0d(); virtual void vd_0e(); virtual void vd_0f();
    virtual void Vt_40(int a1);  // +0x40
    virtual void vd_11(); virtual void vd_12(); virtual void vd_13(); virtual void vd_14(); virtual void vd_15(); virtual void vd_16();
    virtual void vd_17(); virtual void vd_18();
    virtual void Vt_64(unsigned char st);  // +0x64
    virtual void vd_1a(); virtual void vd_1b();
    virtual void Vt_70();  // +0x70
    virtual void vd_1d(); virtual void vd_1e(); virtual void vd_1f(); virtual void vd_20(); virtual void vd_21(); virtual void vd_22();
    virtual void vd_23(); virtual void vd_24(); virtual void vd_25(); virtual void vd_26(); virtual void vd_27(); virtual void vd_28();
    virtual void vd_29(); virtual void vd_2a(); virtual void vd_2b(); virtual void vd_2c(); virtual void vd_2d(); virtual void vd_2e();
    virtual void vd_2f(); virtual void vd_30(); virtual void vd_31(); virtual void vd_32(); virtual void vd_33(); virtual void vd_34();
    virtual void vd_35(); virtual void vd_36(); virtual void vd_37(); virtual void vd_38(); virtual void vd_39(); virtual void vd_3a();
    virtual void vd_3b();
    virtual void Vis_F0(void* owner, int a, int b, int c);  // +0xF0
    virtual void Unvis_F4(void* owner, int a, int b, int c);  // +0xF4
    virtual void vd_3e(); virtual void vd_3f(); virtual void vd_40(); virtual void vd_41(); virtual void vd_42(); virtual void vd_43();
    virtual void vd_44(); virtual void vd_45(); virtual void vd_46(); virtual void vd_47(); virtual void vd_48(); virtual void vd_49();
    virtual void vd_4a(); virtual void vd_4b(); virtual void vd_4c(); virtual void vd_4d(); virtual void vd_4e(); virtual void vd_4f();
    virtual void vd_50(); virtual void vd_51(); virtual void vd_52(); virtual void vd_53(); virtual void vd_54(); virtual void vd_55();
    virtual void vd_56(); virtual void vd_57(); virtual void vd_58(); virtual void vd_59(); virtual void vd_5a(); virtual void vd_5b();
    virtual void vd_5c(); virtual void vd_5d(); virtual void vd_5e(); virtual void vd_5f(); virtual void vd_60(); virtual void vd_61();
    virtual void vd_62(); virtual void vd_63(); virtual void vd_64(); virtual void vd_65(); virtual void vd_66(); virtual void vd_67();
    virtual void vd_68(); virtual void vd_69(); virtual void vd_6a(); virtual void vd_6b(); virtual void vd_6c(); virtual void vd_6d();
    virtual void vd_6e(); virtual void vd_6f(); virtual void vd_70(); virtual void vd_71(); virtual void vd_72(); virtual void vd_73();
    virtual void vd_74(); virtual void vd_75(); virtual void vd_76(); virtual void vd_77(); virtual void vd_78(); virtual void vd_79();
    virtual void vd_7a(); virtual void vd_7b(); virtual void vd_7c(); virtual void vd_7d(); virtual void vd_7e(); virtual void vd_7f();
    virtual void vd_80(); virtual void vd_81(); virtual void vd_82(); virtual void vd_83(); virtual void vd_84(); virtual void vd_85();
    virtual void vd_86(); virtual void vd_87(); virtual void vd_88(); virtual void vd_89(); virtual void vd_8a(); virtual void vd_8b();
    virtual void vd_8c(); virtual void vd_8d(); virtual void vd_8e(); virtual void vd_8f(); virtual void vd_90(); virtual void vd_91();
    virtual void vd_92(); virtual void vd_93(); virtual void vd_94(); virtual void vd_95(); virtual void vd_96(); virtual void vd_97();
    virtual void vd_98(); virtual void vd_99(); virtual void vd_9a(); virtual void vd_9b(); virtual void vd_9c(); virtual void vd_9d();
    virtual void vd_9e(); virtual void vd_9f(); virtual void vd_a0(); virtual void vd_a1(); virtual void vd_a2(); virtual void vd_a3();
    virtual void vd_a4(); virtual void vd_a5(); virtual void vd_a6(); virtual void vd_a7(); virtual void vd_a8(); virtual void vd_a9();
    virtual void vd_aa(); virtual void vd_ab(); virtual void vd_ac(); virtual void vd_ad(); virtual void vd_ae(); virtual void vd_af();
    virtual void vd_b0(); virtual void vd_b1(); virtual void vd_b2(); virtual void vd_b3(); virtual void vd_b4(); virtual void vd_b5();
    virtual void vd_b6(); virtual void vd_b7(); virtual void vd_b8(); virtual void vd_b9(); virtual void vd_ba(); virtual void vd_bb();
    virtual void vd_bc(); virtual void vd_bd(); virtual void vd_be(); virtual void vd_bf(); virtual void vd_c0(); virtual void vd_c1();
    virtual void vd_c2(); virtual void vd_c3(); virtual void vd_c4(); virtual void vd_c5(); virtual void vd_c6(); virtual void vd_c7();
    virtual void vd_c8(); virtual void vd_c9(); virtual void vd_ca(); virtual void vd_cb(); virtual void vd_cc(); virtual void vd_cd();
    virtual void vd_ce(); virtual void vd_cf(); virtual void vd_d0(); virtual void vd_d1(); virtual void vd_d2(); virtual void vd_d3();
    virtual void vd_d4(); virtual void vd_d5(); virtual void vd_d6(); virtual void vd_d7(); virtual void vd_d8(); virtual void vd_d9();
    virtual void vd_da(); virtual void vd_db(); virtual void vd_dc(); virtual void vd_dd(); virtual void vd_de();
    virtual void Vt_37C();  // +0x37C
    virtual void Vt_380();  // +0x380
};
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
    T5306A0Sound* sound_1b8;    // +0x1B8 completion sound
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
struct Tech52DD40 { void Research_5904DD(short id); void ClearStatus_5903E6(short id); };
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
    Tech52DD40* tech_102c;      // +0x102C
    char pad_1030[0x1674 - 0x1030];
    Site52DD40* site_1674;      // +0x1674
};
extern float g_61c950;
extern unsigned char g_664544;
#define M52DD40 ((Master52DD40*)master_08)
#define O52DD40 ((OwnF52DD40*)owner_0C)
#define VO52DD40 ((Own52DD40*)owner_0C)
MATCH_FUNC(0x52DD40)
void C_vt627428::SetState_52DD40(unsigned char st)
{
#ifndef MATCHED_NATIVE
    char built = 0;
    char died = 0;
    for (int i = 0; i < 4; i++)
        if (table[i])
            ((V52DD40*)table[i])->Vt_64(st);
    if (object_state_48 == 0 && st >= 2)
        ((Own52D2E0*)owner_0C)->Count_4AEB80(M52DD40->f10, 1);
    if (object_state_48 == 0 && st > 0)
        ((C_vt627428_52F480*)this)->Unfound_52F510();
    if (st == 0 && M52DD40->b1c0)
        Connect_52F210(1);
    if (object_state_48 == 0 && st == 2) {
        built = 1;
        field_218 = (float)M52DD40->build_17e;
        ((V52DD40*)this)->Vt_380();
        if (!field_251) {
            field_251 = 1;
            ((V52DD40*)this)->Unvis_F4(owner_0C, 1, -1, 0);
            ((V52DD40*)this)->Vis_F0(owner_0C, 0, -1, 0);
        }
        ((V52DD40*)this)->Vt_40(M52DD40->f18);
        if (!M52DD40->b1c0 && M52DD40->class_16 != 0x33 && M52DD40->class_16 != 0x36)
            facet_35 = M52DD40->b1c2;
        ((Spr52DD40*)sprite_list_18)->Vt_1C(sprite_10, ((Ext52DD40*)this)->f21c);
        if (M52DD40->b1c0)
            Connect_52F210(1);
        if (M52DD40->type_1c6 > -1) {
            g_66db74->Remove_49BBB0(this);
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
                g_6645c4->Notify_40(0x69, O52DD40->id_9c, M52DD40->f10, id_04, 0);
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
        ((V52DD40*)this)->Vt_37C();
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
        ((V52DD40*)this)->Vt_70();
#endif
}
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
MATCH_FUNC(0x52E380)
void C_vt627428::Vt_52E380()
{
#ifndef MATCHED_NATIVE
    C_vt61CE24::Relink_407FB0();
    if (g_6645c4->Get9D8_421790()) {
        if (field_1c4) {
            int id = field_1c4 - 1;
            field_1c4 = ((C_vt627094*)this)->GetObject_529B40(id);
            if (((Kind52F480*)master_08)->f16 != 0x27)
                ((Own52F480*)owner_0C)->map_90->Remove_45DAB0(this);
        }
        for (int i = 0; i < 4; i++) {
            if (table[i])
                table[i] = (int*)((C_vt627094*)this)->GetObject_529B40((int)table[i] - 1);
        }
    }
    ((T4058C0Target*)actions_1B8)->Clear_405860();
    ((T4058C0Target*)field_1BC)->Clear_405860();
    ((T4058C0Target*)acts_1E8)->Clear_405860();
#endif
}

// 0x52E420 — vtable +0x24: per-tick update. A +0x249 object only flushes its
// pending +0x4B visibility change (owner slots +0x114/+0x110) and returns 0.
// Walls/gates (class 0x1B, type 0x46) just step the construction frame and
// finish at full progress. Otherwise: drop annex links to dead (state >= 7)
// objects, class 0x27 scan (0x531BF0); while building (state 0) step the
// construction frame / the type-0x32 terrain stage / the +0x35 icon, and
// finish (slot +0x64 state 2) at full progress; when finished (state 2) eject
// the garrison below 20% hp, and per elapsed second (+0x1D8 clock) tick the
// +0x68 counter, the type-0x68 trickle, the garrison timers and healing.
// Returns the 0x5336C0 base result; dead objects clear their action lists.
class Gar52E420;
struct GarMaster52E420 { char pad_00[4]; unsigned char kind_4; char pad_05[0x2a - 5]; short hp_2a; };
class Gar52E420 {
public:
    virtual void vg_00(); virtual void vg_01(); virtual void vg_02(); virtual void vg_03(); virtual void vg_04(); virtual void vg_05();
    virtual void vg_06(); virtual void vg_07(); virtual void vg_08(); virtual void vg_09(); virtual void vg_0a(); virtual void vg_0b();
    virtual void vg_0c(); virtual void vg_0d(); virtual void vg_0e(); virtual void vg_0f(); virtual void vg_10(); virtual void vg_11();
    virtual void vg_12(); virtual void vg_13(); virtual void vg_14(); virtual void vg_15(); virtual void vg_16(); virtual void vg_17();
    virtual void vg_18(); virtual void vg_19(); virtual void vg_1a(); virtual void vg_1b();
    virtual void V70();  // +0x70
    virtual void vg_1d(); virtual void vg_1e(); virtual void vg_1f(); virtual void vg_20(); virtual void vg_21(); virtual void vg_22();
    virtual void vg_23(); virtual void vg_24();
    virtual void Vt_94(float amount);  // +0x94
    virtual void vg_26(); virtual void vg_27(); virtual void vg_28(); virtual void vg_29(); virtual void vg_2a(); virtual void vg_2b();
    virtual void vg_2c(); virtual void vg_2d(); virtual void vg_2e(); virtual void vg_2f(); virtual void vg_30(); virtual void vg_31();
    virtual void vg_32(); virtual void vg_33(); virtual void vg_34(); virtual void vg_35(); virtual void vg_36(); virtual void vg_37();
    virtual void vg_38();
    virtual void VE4();  // +0xE4
    char pad_04[8 - 4];
    GarMaster52E420* master_08;  // +0x08
    char pad_0c[0x30 - 0xc];
    float field_30;                 // +0x30
    char pad_34[0x180 - 0x34];
    int timer_180;               // +0x180
    AI530460* AI_52BDA0();
};
struct GarList52E420 { Gar52E420** array_0; int count_4; };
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
struct Map52E420 { void Fill_47C740(int x0, int y0, int x1, int y1, int a5); };
struct World52E420 { char pad_00[0x10]; unsigned int time_10; char pad_14[0x34 - 0x14]; Map52E420* map_34; };
struct OwnA2_52E420 { char pad_00[0x8c]; World52E420* world_8c; char pad_90[0xa2 - 0x90]; char fA2; };
class List52E420 { public: char pad_00[8]; int f8; void Clear_4058C0(); char Purge_546180(); };
class V52E420 { public: void M_531BF0(); char Update_5336C0(); };
#define M52E420 ((Master52E420*)master_08)
static inline int Cnt52E420(GarList52E420* l) { if (!l) return 0; return l->count_4; }
MATCH_FUNC(0x52E420)
char C_vt627428::Vt_52E420()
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
                short frames = ((Tgt52E420*)sprite_10)->frames_5e;
                short f = (unsigned char)(int)(frames * field_218 / build);
                if (f < frames && f != ((Spr52E420*)sprite_list_18)->Frame_04(sprite_10)) {
                    ((Spr52E420*)sprite_list_18)->SetFrame_1C(sprite_10, f);
                    int x0 = (int)(world_x_38 - M52E420->f34 - g_61c598);
                    int y0 = (int)(world_y_3c - M52E420->f38 - g_61c598);
                    int x1 = (int)(M52E420->f34 + world_x_38);
                    int y1 = (int)(M52E420->f38 + world_y_3c);
                    ((OwnA2_52E420*)owner_0C)->world_8c->map_34->Fill_47C740(x0, y0, x1, y1, 0);
                }
            }
        }
        if (M52E420->build_17e <= field_218)
            ((V52DD40*)this)->Vt_64(2);
        return ((V52E420*)this)->Update_5336C0();
    }
    if (field_1c4 && (unsigned char)((C_vt627428*)field_1c4)->object_state_48 >= 7)
        field_1c4 = 0;
    for (int i = 0; i < 4; i++)
        if (table[i] && (unsigned char)((C_vt627428*)table[i])->object_state_48 >= 7)
            table[i] = 0;
    if (M52E420->class_16 == 0x27)
        ((V52E420*)this)->M_531BF0();
    switch ((unsigned char)object_state_48) {
    case 0: {
        short build = M52E420->build_17e;
        if (build > 0) {
            if (M52E420->class_16 == 0x1b) {
                if (sprite_list_18 && sprite_10) {
                    short frames = ((Tgt52E420*)sprite_10)->frames_5e;
                    short f = (unsigned char)(int)(frames * field_218 / build);
                    if (f < frames && f != ((Spr52E420*)sprite_list_18)->Frame_04(sprite_10)) {
                        ((Spr52E420*)sprite_list_18)->SetFrame_1C(sprite_10, f);
                        int x0 = (int)(world_x_38 - M52E420->f34 - g_61c598);
                        int y0 = (int)(world_y_3c - M52E420->f38 - g_61c598);
                        int x1 = (int)(M52E420->f34 + world_x_38);
                        int y1 = (int)(M52E420->f38 + world_y_3c);
                        ((OwnA2_52E420*)owner_0C)->world_8c->map_34->Fill_47C740(x0, y0, x1, y1, 0);
                    }
                }
            } else if (M52E420->f10 == 0x32) {
                unsigned char n = (unsigned char)(int)(field_218 * 3.0f / build);
                if (n > 2)
                    n = 2;
                M_531470(n + 0x1d);
            } else {
                short icons = ((Tgt52E420*)sprite_10)->icons_60;
                unsigned char n = (unsigned char)(int)(icons * field_218 / build);
                if ((short)n < icons && n != facet_35) {
                    facet_35 = n;
                    int x0 = (int)(world_x_38 - M52E420->f34 - g_61c598);
                    int y0 = (int)(world_y_3c - M52E420->f38 - g_61c598);
                    int x1 = (int)(M52E420->f34 + world_x_38);
                    int y1 = (int)(M52E420->f38 + world_y_3c);
                    ((OwnA2_52E420*)owner_0C)->world_8c->map_34->Fill_47C740(x0, y0, x1, y1, 0);
                }
            }
        }
        if (M52E420->build_17e <= field_218)
            ((V52DD40*)this)->Vt_64(2);
        break;
    }
    case 2: {
        int k;
        if (M52E420->hp_2a * 0.2f >= hp_30 && objects_24) {
            for (k = ((GarList52E420*)objects_24)->count_4 - 1; k >= 0; k--)
                M_530460((Unit530460*)((GarList52E420*)objects_24)->array_0[k], -1.0f, -1.0f);
            for (k = ((GarList52E420*)objects_24)->count_4 - 1; k >= 0; k--) {
                Gar52E420* u = ((GarList52E420*)objects_24)->array_0[k];
                u->VE4();
                u->V70();
            }
        }
        int ticks = (unsigned int)(((OwnA2_52E420*)owner_0C)->world_8c->time_10 - ((Ext52D630*)this)->f1d8) / 1000;
        if (ticks > 0) {
            ((Ext52D630*)this)->f1d8 += ticks * 1000;
            if (field_68 > 0)
                field_68--;
            if (M52E420->f10 == 0x68 && !((OwnA2_52E420*)owner_0C)->fA2) {
                float v = (float)(field_1F0 + field_1F4 * 2) * ticks * 0.25f;
                owner_0C->Vt_78(3, v, 1);
                owner_0C->Vt_78(0x64, v, 1);
            }
            for (k = Cnt52E420((GarList52E420*)objects_24) - 1; k >= 0; k--) {
                Gar52E420* u = ((GarList52E420*)objects_24)->array_0[k];
                if (u->master_08->kind_4 == 0x46 && u->timer_180 > 0) {
                    if (u->timer_180 <= 1) {
                        if (u->AI_52BDA0())
                            u->AI_52BDA0()->Vt_54(1);
                        M_530460((Unit530460*)u, -1.0f, -1.0f);
                    } else {
                        u->timer_180--;
                    }
                }
            }
            if (objects_24 && ((GarList52E420*)objects_24)->count_4 > 0) {
                int heal = M52E420->heal_204 > 0.0f ? 1 : 0;
                for (int j = 0; j < ((GarList52E420*)objects_24)->count_4; j++) {
                    Gar52E420* u = ((GarList52E420*)objects_24)->array_0[j];
                    if (heal && u->master_08->hp_2a > u->field_30)
                        u->Vt_94(M52E420->heal_204);
                }
            }
        }
        break;
    }
    }
    char r = ((V52E420*)this)->Update_5336C0();
    if ((unsigned char)object_state_48 > 2) {
        if (((List52E420*)actions_1B8)->f8)
            ((List52E420*)actions_1B8)->Clear_4058C0();
        if (((List52E420*)field_1BC)->f8)
            ((List52E420*)field_1BC)->Clear_4058C0();
        DrainCarried_531050();
        return r;
    }
    ((Ext52D630*)this)->f1b5 = ((List52E420*)actions_1B8)->Purge_546180();
    ((List52E420*)field_1BC)->Purge_546180();
    StatusCheck_531120();
    return r;
}
#undef M52E420

// 0x52EAF0 — vtable +0x30: save. Base 0x533570, then the +0x1AC..+0x251
// state; the +0x1C4 and four +0x1C8 object links are written as their ids
// (+0x04, -1 when unset), the three action lists save themselves (0x405880),
// and the carried {type, amount} pairs follow their +0x1E0 count. The +0x224
// block is written twice (the original repeats the same address).
class List52EAF0 { public: void Save_405880(int fd); };
struct Link52EAF0 { char pad_00[4]; int id_4; };
struct Save52EAF0 {
    char pad_00[0x1ac];
    char f1ac; char p1ad[3];
    int f1b0;                   // +0x1B0
    char p1b4;
    char f1b5; char p1b6[2];    // +0x1B5
    List52EAF0* list_1b8;       // +0x1B8
    List52EAF0* list_1bc;       // +0x1BC
    char p1c0[4];
    Link52EAF0* link_1c4;       // +0x1C4
    Link52EAF0* link_1c8[4];    // +0x1C8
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
MATCH_FUNC(0x52EAF0)
void C_vt627428::Save_52EAF0(int fd)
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
        id = s->link_1c4->id_4;
    sub_4BEBD0(fd, &id, 4);
    for (int i = 0; i < 4; i++) {
        if (!s->link_1c8[i])
            id = -1;
        else
            id = s->link_1c8[i]->id_4;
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
class Tech52EDA0 { public: void Research_5904DD(short id); };
struct Own52EDA0 { char pad_00[0x102c]; Tech52EDA0* tech_102c; };
class Clr52EDA0 { public: void Clear_4058C0(); };
static inline int Cnt52EDA0(AttachList627428* l) { if (!l) return 0; return l->count_4; }
MATCH_FUNC(0x52EDA0)
void C_vt627428::SetOwner_52EDA0(Owner531120* p)
{
    int i;
    if (object_state_48 == 2) {
        for (i = 0; i < 3; i++) {
            if (((Master52EDA0*)master_08)->mode_90[i] >= 4
                && ((Master52EDA0*)master_08)->res_72[i] >= 0)
                owner_0C->Vt_78(((Master52EDA0*)master_08)->res_72[i],
                                -((Master52EDA0*)master_08)->amt_78[i], 0);
        }
        if (attribute_type_held_4c == 4)
            owner_0C->Vt_78(4, -attribute_amount_held_44, 0);
    }
    if (object_state_48 == 0)
        ((Vt627428G*)this)->Unvis_F4(owner_0C, 1, -1, 0);
    ((Clr52EDA0*)acts_130)->Clear_4058C0();
    ((Clr52EDA0*)actions_1B8)->Clear_4058C0();
    ((Clr52EDA0*)field_1BC)->Clear_4058C0();
    DrainCarried_531050();
    if (field_249)
        owner_0C->obs_94->Remove_436FC0(this);
    SetOwner_534580(p);
    if (field_249)
        p->obs_94->Add_436F10(this);
    if (object_state_48 == 0)
        ((Vt627428G*)this)->Vis_F0(owner_0C, 1, -1, 0);
    if (object_state_48 == 2) {
        short t = ((Master52EDA0*)master_08)->type_1c6;
        if (t > -1)
            ((Type52EDA0*)owner_0C->types_74[t])->Vt_1C(owner_0C, world_x_38, world_y_3c, world_z_40);
        short tech = ((Master52EDA0*)master_08)->tech_1cc;
        if (tech > -1)
            ((Own52EDA0*)owner_0C)->tech_102c->Research_5904DD(tech);
        if (object_state_48 == 2) {
            for (i = 0; i < 3; i++) {
                if (((Master52EDA0*)master_08)->mode_90[i] >= 4
                    && ((Master52EDA0*)master_08)->res_72[i] >= 0)
                    owner_0C->Vt_78(((Master52EDA0*)master_08)->res_72[i],
                                    ((Master52EDA0*)master_08)->amt_78[i], 0);
            }
            if (attribute_type_held_4c == 4)
                owner_0C->Vt_78(4, attribute_amount_held_44, 0);
        }
    }
    int n;
    if (!objects_24)
        n = 0;
    else
        n = ((AttachList627428*)objects_24)->count_4;
    for (i = n - 1; i >= 0; i--)
        M_530460((Unit530460*)((AttachList627428*)objects_24)->array_0[i], -1.0f, -1.0f);
    for (i = Cnt52EDA0((AttachList627428*)objects_24) - 1; i >= 0; i--) {
        AttachUnit627428* u = (AttachUnit627428*)((AttachList627428*)objects_24)->array_0[i];
        u->VE4();
        u->V70();
    }
}

// 0x52EFF0 — vtable +0x50: id 0x11 casts the float value to the +0x35 byte,
// otherwise dispatch both args to 0x5339E0.
MATCH_FUNC(0x52EFF0)
void C_vt627428::SetHp_52EFF0(float v, char id)
{
    if (id != 0x11) {
        M_5339E0(*(int*)&v, id);
        return;
    }
    facet_35 = (char)(int)v;
}

// 0x52F7A0 — percent complete: 100 unless under construction (state 0)
// with a nonzero build time (+0x17E).
MATCH_FUNC(0x52F7A0)
short C_vt627428::PercentDone_52F7A0()
{
    if (object_state_48)
        return 100;
    short t = ((Master627428*)master_08)->f17e;
    if (!t)
        return 100;
    return (short)(field_218 / t * 100.0f);
}

// 0x52F7F0 — vtable +0x60: when the target matches the type's id set the
// +0x40 slot, copy via 0x533A80, then bump 0x52F210 when +0x1C0 is set.
MATCH_FUNC(0x52F7F0)
void C_vt627428::Retype_52F7F0(void* src)
{
    Master627428* m = (Master627428*)master_08;
    if (sprite_10 == *(void**)((char*)m + 0x1bc)) {
        int a = *(int*)((char*)src + 0x1bc);
        ((Vt627428*)this)->Vt_40(a);
    }
    ((T533A80Call*)this)->SetType_533A80(src);
    if (((Master627428*)master_08)->field_1c0)
        ((T52F210Call*)this)->Connect_52F210(1);
}

// 0x52F850 — vtable +0x80: type id 0x46 with a target cycles the target's
// next animation frame through the +0x18 sprite slots, then base 0x48E940.
MATCH_FUNC(0x52F850)
void C_vt627428::Turn_52F850(int a1)
{
    if (((Master627428*)master_08)->f10 == 0x46 && sprite_10) {
        short n = ((T52F850Sprite*)sprite_list_18)->GetNext((T52F850Target*)sprite_10) + 1;
        if (n >= ((T52F850Target*)sprite_10)->f5e)
            n = 0;
        ((T52F850Sprite*)sprite_list_18)->Set((T52F850Target*)sprite_10, n);
    }
    ((T48E940Call*)this)->M_48E940(a1);
}

// 0x5306F0 — vtable +0x9C: unload attached units whose owner is a1 (0x530460)
// and redraw the ones still in a building. Re-reading +0x24 each iteration and
// the 0x52EDA0 count helper give the original's list/register shape.
MATCH_FUNC(0x5306F0)
void C_vt627428::M_5306F0(int a1, int a2)
{
    ((T5370E0Call*)this)->LeaveBuilding_5370E0(a1, a2);
    if ((unsigned char)a2) {
        for (int i = Cnt52EDA0((AttachList627428*)objects_24) - 1; i >= 0; i--) {
            AttachUnit627428* p = (AttachUnit627428*)((AttachList627428*)objects_24)->array_0[i];
            if (p->f0c->id_9c == a1) {
                M_530460((Unit530460*)p, -1.0f, -1.0f);
                if (p->f20) {
                    p->VE4();
                    p->V70();
                }
            }
        }
    }
}

// 0x531B50 — vtable +0x2E0: is a1 a live player whose object is visible?
MATCH_FUNC(0x531B50)
int C_vt627428::IsVisiblePlayer_531B50(int a1)
{
    if (((S535EC0Sub*)master_08)->field_16 == 0x27
        && ((S535EC0Sub*)master_08)->field_1fa != -1
        && field_23C != 1
        && owner_0C->Vt_1c(a1)
        && ((Vt1cItem627428*)((World531550*)owner_0C->map_8c)->list_4c[a1])
               ->Vt_1c(owner_0C->id_9c))
        return 1;
    return 0;
}

// 0x531F30 — vtable +0xCC: base init then clear attached state when set.
MATCH_FUNC(0x531F30)
void C_vt627428::M_531F30(int a1, int a2, int a3)
{
    ((T41A3F0Call*)this)->M_41A3F0(a1, a2, a3);
    if (field_249)
        M_532C60(0);
}

// 0x531F60 — cost of reaching (x, y): the gap between the point and this
// object's footprint (2 * master radii), at least 0.1, scaled by
// (gap / map width + 0.3) * a3 * 2 / a4.
struct T531F60Map { char pad_00[8]; int width_8; };
struct T531F60World { char pad_00[0x34]; T531F60Map* map_34; };
MATCH_FUNC(0x531F60)
float C_vt627428::Cost_531F60(float x, float y, float a3, float a4)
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
    return (d / (float)((T531F60World*)owner_0C->map_8c)->map_34->width_8 + 0.3f) * d * a3 * 2.0f / a4;
}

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
WIP_FUNC(0x532030)
char C_vt627428::FindSpot_532030(T532C10Proto* p, float* ox, float* oy)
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
    y0 = world_y_3c + (ry + py);
    float tmp1 = x2 = rx + px + world_x_38;
    x1 = tmp1;
    y1 = world_y_3c + (ry + py);
    float tmp2 = y3 = world_y_3c - (ry + py);
    y2 = tmp2;
    x3 = world_x_38 - (rx + px);
#define W_532030 ((C_vt62D238*)owner_0C->map_8c)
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
    x0 = world_x_38 - (rx + 0.5f);
    float tmp4 = x1 = world_x_38 + rx + 0.5f;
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

// 0x532C10 — (x, y) is free for type p (its +0x24 blocked test): copy it out.
MATCH_FUNC(0x532C10)
char C_vt627428::SpotFree_532C10(T532C10Proto* p, float x, float y, float* ox, float* oy)
{
    if (!p->Blocked_24(owner_0C, x, y, 0, 1, 1, 1, 0, 0, 1, 0, 0)) {
        *ox = x;
        *oy = y;
        return 1;
    }
    return 0;
}

// 0x532B80 — try (x, y), then y-dy, x+dx, y+dy (cumulative) for a free spot of type p.
MATCH_FUNC(0x532B80)
char C_vt627428::FindSpot_532B80(T532C10Proto* p, float x, float y, float dx, float dy, float* ox, float* oy)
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

// 0x532C60 — set the +0x249 flag and notify the owner's list.
MATCH_FUNC(0x532C60)
void C_vt627428::M_532C60(unsigned char v)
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

// 0x533A60 — refresh the field_08 type pointer (0x537C90) then forward to the
// same object's 0x434BF0 with a1.
class T537C90Call { public: void M_537C90(); };
class T434BF0Call { public: void M_434BF0(int a1); };
MATCH_FUNC(0x533A60)
void C_vt627428::M_533A60(int a1)
{
    ((T537C90Call*)this)->M_537C90();
    ((T434BF0Call*)this)->M_434BF0(a1);
}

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
class B52B3A0 { public: char Repair_52B3A0(float amount); };
MATCH_FUNC(0x536B20)
char C_vt627428::Repair_536B20(float amount)
{
    M536B20* m = (M536B20*)master_08;
    short c = m->class_16;
    if (c == 0x14 || c == 0x15 || c == 0x16 || c == 2 || c == 0x35) {
        int hp = m->hp_2a;
        float fhp = (float)hp;
        amount = fhp * amount / m->time_17e;
        if (amount + hp_30 > fhp)
            amount = fhp - hp_30;
        if (((Own536B20*)owner_0C)->CanMake_59F980(m->id_10, amount / (hp + hp), 1))
            return ((B52B3A0*)this)->Repair_52B3A0(amount);
        return 2;
    }
    return ((B52B3A0*)this)->Repair_52B3A0(amount);
}

MATCH_FUNC(0x536BE0)
char C_vt627428::Repair_536BE0(float amount, Own536B20* payer, int a3)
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
            return ((B52B3A0*)this)->Repair_52B3A0(amount);
        return 2;
    }
    return ((B52B3A0*)this)->Repair_52B3A0(amount);
}

// 0x536CA0 — can the owner afford repairing the missing hit points (half
// the type's cost scaled by the damaged fraction; owner 0x59F7F0)?
class Own536CA0 { public: char CanAfford_59F7F0(short id, int a2, float n, int a4, int a5, int a6); };
MATCH_FUNC(0x536CA0)
int C_vt627428::CanAffordRepair_536CA0()
{
    Master627428* m = (Master627428*)master_08;
    float hp = m->hp_2a;
    hp = (hp - hp_30) / hp;
    return ((Own536CA0*)owner_0C)->CanAfford_59F7F0(m->f10, 0, hp * 0.5f, 0, 0, 0) != 0;
}

// 0x536FF0 — grouped id switch: 2->0, 1->1, 0x38->2, 3->3, 0->4, else -1.
MATCH_FUNC(0x536FF0)
int C_vt627428::GroupId_536FF0(int a1)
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

// 0x537090 — inverse of 0x536FF0: 0->2, 1->1, 2->0x38, 3->3, 4->0, else -1.
MATCH_FUNC(0x537090)
int C_vt627428::GroupIdInv_537090(int a1)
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

// 0x5371A0 — gather rate: the carried-resource amounts (kind 3; any kind for
// class 4) of the +0x1A8 master (own master for class 4 / no link: kinds 4
// and 3) divided by the +0x140 rate; class 4 without a link is 2.5.
struct Own5371A0 { char pad_00[0x70]; int count_70; Master627428** kinds_74; };
extern float g_627c0c;  // 2.5f
MATCH_FUNC(0x5371A0)
float C_vt627428::GatherRate_5371A0()
{
    float r = g_61C584;
    Master627428* m = (Master627428*)master_08;
    if ((m->f140 > g_61C584 && m->field_134 > g_61c598) || m->class_16 == 4) {
        int id = m->f1a8;
        if (id >= 0 && id < ((Own5371A0*)owner_0C)->count_70 && m->class_16 != 4) {
            Master627428* k = ((Own5371A0*)owner_0C)->kinds_74[id];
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

// 0x537290 / 0x5372E0 — for gatherer classes (0, 0x2C, 4, 0x24) and v > 0,
// add / subtract this object's 0x5371A0 rate divided by v into *acc.
MATCH_FUNC(0x537290)
void C_vt627428::AddRate_537290(float* acc, float v)
{
    short c = ((Master627428*)master_08)->class_16;
    if ((c == 0 || c == 0x2c || c == 4 || c == 0x24) && v > 0.0)
        *acc += GatherRate_5371A0() / v;
}

MATCH_FUNC(0x5372E0)
void C_vt627428::SubRate_5372E0(float* acc, float v)
{
    short c = ((Master627428*)master_08)->class_16;
    if ((c == 0 || c == 0x2c || c == 4 || c == 0x24) && v > g_61C584)
        *acc -= GatherRate_5371A0() / v;
}

// 0x537B30 — vtable +0xA8: reset +0x184 then base update with four args.
MATCH_FUNC(0x537B30)
void C_vt627428::M_537B30(int a1, int a2, int a3, int a4)
{
    field_184 = 0;
    ((T408200Call*)this)->MoveTo_408200(a1, a2, a3, a4);
}

// 0x537770 — ask the +0x130 action list for code 0x85.
class T537770Call { public: bool HasActionType_4060B0(int a); };
MATCH_FUNC(0x537770)
bool C_vt627428::M_537770()
{
    return ((T537770Call*)acts_130)->HasActionType_4060B0(0x85);
}

// 0x537790 — range gate: id must match the master's +0x1B0; id 3 and a live
// target then check sqrt(dx^2+dy^2) minus both masters' +0x34 radii against
// g_61d23c (below -> fail).
struct Obj537790 {
    char pad_00[4];
    int field_04;              // +0x04 unit id
    Master627428* m08;         // +0x08
    Owner531120* owner_0c;     // +0x0C owning player
    char pad_10[0x38 - 0x10];
    float x38;                 // +0x38
    float y3c;                 // +0x3C
    char pad_40[0x48 - 0x40];
    unsigned char state_48;    // +0x48
};
MATCH_FUNC(0x537790)
bool C_vt627428::M_537790(unsigned char id, void* a2)
{
    Master627428* m = (Master627428*)master_08;
    if (id != m->f1b0)
        return 0;
    if (id == 3 && a2) {
        Obj537790* o = (Obj537790*)a2;
        float dx = o->x38 - world_x_38;
        float dy = o->y3c - world_y_3c;
        float d = (float)sqrt((float)(dx * dx + dy * dy));
        d -= m->f34;
        d -= o->m08->f34;
        if (d < g_61d23c)
            return 0;
    }
    return 1;
}

// 0x537880 — vtable +0x308 override: gate on master class/active action, then
// either publish a 0x48 0x548220 node (class 0x36) or a 0x4C 0x54C060 node
// (class 0x33) through slot +0x318, or raise the 0x1FE order; afterwards the
// stance/owner gates and the final six-argument relay to base 0x408370.
class T548220 {
public:
    T548220(C_vt627428* owner, int a2);
    ~T548220();
    char pad_00[0x48];
};
MATCH_FUNC(0x537880)
void C_vt627428::M_537880(void* a1, float a2, float a3, float a4, int a5, int a6)
{
    if (((Master627428*)master_08)->class_16 == 0x36) {
        Obj406170* o = ((T406170*)acts_130)->M_406170();
        if (o != 0 && (o->id_4 == 0x7d || o->id_4 == 0x7c))
            return;
    }
    Obj537790* t = (Obj537790*)a1;
    if (t != 0) {
        if (owner_0C->F_48F970() != 1 ||
            owner_0C->Vt_1c(t->owner_0c->id_9c) != 0)
            goto AFTER;
        int v;
        int r = ((Vt531120*)this)->Vt_350(a1, &v);
        if (((Master627428*)master_08)->class_16 == 0x36 && r == 0) {
            T548220* p = new T548220(this, -1);
            if (p)
                ((Vt531120*)this)->V_318(p);
            return;
        }
        if (((Master627428*)master_08)->class_16 == 0x33 && r != 0) {
            T54C060* p = new T54C060((int)this, (int)t,
                *(int*)&world_x_38, *(int*)&world_y_3c, -1);
            if (p)
                ((Vt531120*)this)->V_318((T548220*)p);
            return;
        }
        if (v != 0) {
            ((Vt531120*)this)->V170(id_04, id_04, 0x1fe, t->field_04, -1, -1);
            return;
        }
    } else if (owner_0C->F_48F970() == 1
        && ((Master627428*)master_08)->class_16 == 0x36) {
        T548220* p = new T548220(this, -1);
        if (p)
            ((Vt531120*)this)->V_318(p);
        return;
    }
AFTER:
    if (((Master627428*)master_08)->f1b0 == 3 && t != 0
        && t->state_48 < 3 && t->owner_0c != owner_0C
        && owner_0C->Vt_1c(t->owner_0c->id_9c) == 0
        && t->m08->class_16 != 1 && M_537790(3, t)) {
        Guard_5377F0(t);
        return;
    }
    if (((Master627428*)master_08)->f10 == 0x252) {
        if (t) {
            a2 = t->x38;
            a3 = t->y3c;
            a1 = 0;
        }
        field_184 = 0;
    } else if (t != 0 && ((Master627428*)master_08)->class_16 == 4
        && owner_0C->Vt_1c(t->owner_0c->id_9c) != 0
        && (t->m08->class_16 == 0x34
            || t->m08->f10 == 0x6d || t->m08->f10 == 0x52)) {
        Alert_538150(1);
    } else {
        field_184 = 0;
    }
    ((C_vt61CE24*)this)->C_vt61CE24::Order_408370(a1, a2, a3, a4, a5, a6);
}

// 0x537C90 — refresh field_08 from the owner's +0x74 type table indexed by the
// current type's +0x10 short, clear +0x195, and notify the old type vtable
// slot 0 with 1 when it was non-null.
struct S537C90Kind {
    char pad_00[0x10];
    short f10;                    // +0x10
};
struct S537C90Owner {
    char pad_00[0x74];
    S537C90Kind** types_74;       // +0x74
};
class S537C90Vt {
public:
    virtual void Vt_00(int a);
};
MATCH_FUNC(0x537C90)
void C_vt627428::M_537C90()
{
#ifndef MATCHED_NATIVE
    if (field_195) {
        S537C90Kind* k = (S537C90Kind*)master_08;
        S537C90Owner* o = (S537C90Owner*)owner_0C;
        int i = k->f10;
        master_08 = (T627094Unit*)o->types_74[i];
        field_195 = 0;
        if (k)
            ((S537C90Vt*)k)->Vt_00(1);
    }
#endif
}

// 0x5377F0 — kind-3 units guard a target: queue a 0x40 guard action (ctor
// 0x540790) as the only entry of the +0x130 list.
class T5377F0Acts { public: void Clear_4058C0(); void Prepend_405F00(void* a); };
class T5377F0Act {
public:
    T5377F0Act(C_vt627428* unit, void* target);
    char pad_00[0x40];
};
struct M5377F0 { char pad_00[0x1b0]; unsigned char kind_1b0; };
MATCH_FUNC(0x5377F0)
char C_vt627428::Guard_5377F0(void* target)
{
    if (((M5377F0*)master_08)->kind_1b0 == 3 && target) {
        T5377F0Act* a = new T5377F0Act(this, target);
        ((T5377F0Acts*)acts_130)->Clear_4058C0();
        ((T5377F0Acts*)acts_130)->Prepend_405F00(a);
    }
    return 0;
}

// 0x537CD0 — clear the acts list, allocate a 0x44 act (0x54C740) with
// (this, a1), and register it through the acts list's 0x405F00.
class T537CD0Acts {
public:
    void Clear_4058C0();
    void Prepend_405F00(int a1);
};
class T54C740 {
public:
    T54C740(C_vt627428* unit, int a2);
    char pad_00[0x44];
};
MATCH_FUNC(0x537CD0)
void C_vt627428::M_537CD0(int a1)
{
    ((T537CD0Acts*)acts_130)->Clear_4058C0();
    T54C740* n = new T54C740(this, a1);
    if (n)
        ((T537CD0Acts*)acts_130)->Prepend_405F00((int)n);
}

// 0x538150 / 0x538200 — alert: remember the current target (slot +0xD8,
// else the AI's 0x419F60 object) or the unit's own position at +0x188..
// +0x190 under priority +0x184; resume: go back to it (slot +0x308).
class T538150Obj { public: char pad_00[4]; int id_04; char pad_08[0x38 - 8]; float field_38, field_3c; };
class T538150World { public: T538150Obj* Get_5EA420(int id); };
class T538150Own { public: char pad_00[0x8c]; T538150World* world_8c; };
class T538150AI { public: int M_419F60(); };
class V538150 {
public:
    virtual void a000(); virtual void a001(); virtual void a002(); virtual void a003(); virtual void a004(); virtual void a005();
    virtual void a006(); virtual void a007(); virtual void a008(); virtual void a009(); virtual void a010(); virtual void a011();
    virtual void a012(); virtual void a013(); virtual void a014(); virtual void a015(); virtual void a016(); virtual void a017();
    virtual void a018(); virtual void a019(); virtual void a020(); virtual void a021(); virtual void a022(); virtual void a023();
    virtual void a024(); virtual void a025(); virtual void a026(); virtual void a027(); virtual void a028(); virtual void a029();
    virtual void a030(); virtual void a031(); virtual void a032(); virtual void a033(); virtual void a034(); virtual void a035();
    virtual void a036(); virtual void a037(); virtual void a038(); virtual void a039(); virtual void a040(); virtual void a041();
    virtual void a042(); virtual void a043(); virtual void a044(); virtual void a045(); virtual void a046(); virtual void a047();
    virtual void a048(); virtual void a049(); virtual void a050(); virtual void a051(); virtual void a052(); virtual void a053();
    virtual T538150Obj* Target_D8();                             // +0xD8
    virtual void b055(); virtual void b056(); virtual void b057(); virtual void b058(); virtual void b059(); virtual void b060();
    virtual void b061(); virtual void b062(); virtual void b063(); virtual void b064(); virtual void b065(); virtual void b066();
    virtual void b067(); virtual void b068(); virtual void b069(); virtual void b070(); virtual void b071(); virtual void b072();
    virtual void b073(); virtual void b074(); virtual void b075(); virtual void b076(); virtual void b077(); virtual void b078();
    virtual void b079(); virtual void b080(); virtual void b081(); virtual void b082(); virtual void b083(); virtual void b084();
    virtual void b085(); virtual void b086(); virtual void b087(); virtual void b088(); virtual void b089(); virtual void b090();
    virtual void b091(); virtual void b092(); virtual void b093(); virtual void b094(); virtual void b095(); virtual void b096();
    virtual void b097(); virtual void b098(); virtual void b099(); virtual void b100(); virtual void b101(); virtual void b102();
    virtual void b103(); virtual void b104(); virtual void b105(); virtual void b106(); virtual void b107(); virtual void b108();
    virtual void b109(); virtual void b110(); virtual void b111(); virtual void b112(); virtual void b113(); virtual void b114();
    virtual void b115(); virtual void b116(); virtual void b117(); virtual void b118(); virtual void b119(); virtual void b120();
    virtual void b121(); virtual void b122(); virtual void b123(); virtual void b124(); virtual void b125(); virtual void b126();
    virtual void b127(); virtual void b128(); virtual void b129(); virtual void b130(); virtual void b131(); virtual void b132();
    virtual void b133(); virtual void b134(); virtual void b135(); virtual void b136(); virtual void b137(); virtual void b138();
    virtual void b139(); virtual void b140(); virtual void b141(); virtual void b142(); virtual void b143(); virtual void b144();
    virtual void b145(); virtual void b146(); virtual void b147(); virtual void b148(); virtual void b149(); virtual void b150();
    virtual void b151(); virtual void b152(); virtual void b153(); virtual void b154(); virtual void b155(); virtual void b156();
    virtual void b157(); virtual void b158(); virtual void b159(); virtual void b160(); virtual void b161(); virtual void b162();
    virtual void b163(); virtual void b164(); virtual void b165(); virtual void b166(); virtual void b167(); virtual void b168();
    virtual void b169(); virtual void b170(); virtual void b171(); virtual void b172(); virtual void b173(); virtual void b174();
    virtual void b175(); virtual void b176(); virtual void b177(); virtual void b178(); virtual void b179(); virtual void b180();
    virtual void b181(); virtual void b182(); virtual void b183(); virtual void b184(); virtual void b185(); virtual void b186();
    virtual void b187(); virtual void b188(); virtual void b189(); virtual void b190(); virtual void b191(); virtual void b192();
    virtual void b193();
    virtual void Goto_308(T538150Obj* t, float x, float y, int a4, int a5, int a6); // +0x308
    T538150AI* AI_52BDA0();
};
MATCH_FUNC(0x538150)
char C_vt627428::Alert_538150(unsigned char prio)
{
    if (field_184) {
        if (prio > (unsigned char)field_184)
            field_184 = prio;
        return 0;
    }
    field_184 = prio;
    T538150Obj* t = ((V538150*)this)->Target_D8();
    if (!t && (!((V538150*)this)->AI_52BDA0()
            || !(t = ((T538150Own*)owner_0C)->world_8c->Get_5EA420(((V538150*)this)->AI_52BDA0()->M_419F60())))) {
        field_188 = -1;
        field_18C = world_x_38;
        field_190 = world_y_3c;
        return 1;
    }
    field_188 = t->id_04;
    field_18C = t->field_38;
    field_190 = t->field_3c;
    return 1;
}

MATCH_FUNC(0x538200)
void C_vt627428::Resume_538200()
{
    if (field_184) {
        int id = field_188;
        field_184 = 0;
        if (id >= 0) {
            T538150Obj* t = ((T538150Own*)owner_0C)->world_8c->Get_5EA420(id);
            ((V538150*)this)->Goto_308(t, field_18C, field_190, 0, 1, -1);
            return;
        }
        float x = field_18C;
        if (x > -1.0f) {
            float y = field_190;
            if (y > -1.0f)
                ((V538150*)this)->Goto_308(0, x, y, 0, 1, -1);
        }
    }
}

// 0x537150 — class-0x28 stance: pick 2/1/0 from the +0x44 float vs the two
// 0x627C04/08 thresholds, then store at +0x35 when below the +0x10 target's
// +0x60 count and changed.
extern float g_627c08;
extern float g_627c04;
struct S537150Master {
    char pad_00[0x16];
    short class_16;               // +0x16
};
struct S537150Target {
    char pad_00[0x60];
    short count_60;               // +0x60
};
MATCH_FUNC(0x537150)
void C_vt627428::M_537150()
{
    if (((S537150Master*)master_08)->class_16 != 0x28)
        return;
    unsigned char v;
    if (attribute_amount_held_44 < g_627c08)
        v = 2;
    else if (attribute_amount_held_44 < g_627c04)
        v = 1;
    else
        v = 0;
    if ((short)v >= ((S537150Target*)sprite_10)->count_60)
        return;
    if (v != facet_35)
        facet_35 = v;
}

// 0x537710 — retarget the +0x10 target: when changed and +0x19D is set, pick
// the owner's +0x8C/+0x44 entry indexed by the master's +0x1AC, notify the
// +0x18 object (0x41A820), clear +0x19D, then refresh +0x35 around 0x48CAE0.
struct S537710Master {
    char pad_00[0x1ac];
    int f1ac;                     // +0x1AC
};
struct S537710World {
    char pad_00[0x44];
    void** arr_44;                // +0x44
};
struct S537710Owner {
    char pad_00[0x8c];
    S537710World* world_8c;       // +0x8C
};
class T41A820Call { public: void Remove_41A820(void* p); };
class T48CAE0Call { public: void SetGraphic_48CAE0(int a1); };
MATCH_FUNC(0x537710)
void C_vt627428::M_537710(int a1)
{
#ifndef MATCHED_NATIVE
    if (*(int*)((char*)this + 0x10) == a1)
        return;
    if (overlayShown_19D) {
        int idx = ((S537710Master*)master_08)->f1ac;
        S537710Owner* o = (S537710Owner*)owner_0C;
        void* p = o->world_8c->arr_44[idx];
        ((T41A820Call*)sprite_list_18)->Remove_41A820(p);
        overlayShown_19D = 0;
    }
    unsigned char t = facet_35;
    ((T48CAE0Call*)this)->SetGraphic_48CAE0(a1);
    facet_35 = t;
#endif
}

// 0x537B60 — what the +0x130 action object reports: store its +4 id into a,
// else 0; cases 0x66/0x67 pass (b,c,0,0), 0x7b-0x7d pass c; default fails.
MATCH_FUNC(0x537B60)
int C_vt627428::M_537B60(short* a, short* b, short* c, int d, int e)
{
    *b = -1;
    *c = 0;
    Obj406170* o = (Obj406170*)((T406170*)acts_130)->M_406170();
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

// 0x52DBA0 — travel-time probe: convert master speed*amount/f17e into a
// distance, clamp around +0x30, ask the owner's 0x59F980 pick, then 0x536B20.
class T59F980Owner {
public:
    char M_59F980(short idx, float value, int zero);
};
class T536B20Call { public: char Repair_536B20(float amt); };

MATCH_FUNC(0x52DBA0)
char C_vt627428::M_52DBA0(float a1)
{
    Master627428* m = (Master627428*)master_08;
    int hp = m->hp_2a;
    float fhp = (float)hp;
    a1 = fhp * a1 / m->f17e;
    if (a1 + hp_30 > fhp)
        a1 = fhp - hp_30;
    if (((T59F980Owner*)owner_0C)->M_59F980(m->f10, a1 / (hp + hp), 0))
        return ((T536B20Call*)this)->Repair_536B20(a1);
    return 2;
}

// 0x52DC20 — vtable +0x370 repair override: walls/gates (0x33/0x36) repair
// directly; a linked part (+0x1C4) forwards to its parent, otherwise the
// four +0x1C8 parts are repaired too, then the payer pays for the hit
// points actually restored (2 = cannot afford).
class Vt52DC20 {
public:
    VS10_627428(a) VS10_627428(b) VS10_627428(c) VS10_627428(d) VS10_627428(e)
    VS10_627428(f) VS10_627428(g) VS10_627428(h) VS10_627428(i) VS10_627428(j)
    VS10_627428(k) VS10_627428(l) VS10_627428(m) VS10_627428(n) VS10_627428(o)
    VS10_627428(p) VS10_627428(q) VS10_627428(r) VS10_627428(s) VS10_627428(t)
    VS10_627428(u) VS10_627428(v)
    virtual char Repair_370(float amount, Own536B20* payer, int a3);  // +0x370
};
MATCH_FUNC(0x52DC20)
char C_vt627428::Repair_52DC20(float amount, Own536B20* payer, int a3)
{
    Master627428* m = (Master627428*)master_08;
    short c = m->class_16;
    if (c == 0x33 || c == 0x36)
        return Repair_536BE0(amount, payer, a3);
    int id = m->f10;
    if (a3 && field_1c4)
        return ((Vt52DC20*)field_1c4)->Repair_370(amount, payer, 1);
    for (int i = 0; i < 4; i++)
        if (table[i])
            ((Vt52DC20*)table[i])->Repair_370(amount, payer, 0);
    int hp = ((Master627428*)master_08)->hp_2a;
    float fhp = (float)hp;
    if (amount + hp_30 > fhp)
        amount = fhp - hp_30;
    if (payer->CanMake_59F980(id, amount / (hp + hp), 1))
        return Repair_536BE0(amount, payer, 1);
    return 2;
}

// 0x52F840 — vtable +0x2F4: facing sync unless the subtype excludes it.
MATCH_FUNC(0x52F840)
void C_vt627428::M_52F840()
{
    if (((S535EC0Sub*)master_08)->field_16 == 0x1b)
        return;
    ((T48CE80Call*)this)->Sync_48CE80();
}

// 0x52DA70 — withdraw the three attribute contributions (negated values)
// from the owner, plus attribute 4 (+0x44) when +0x4C is 4, then slot +0x88(-1, 0).
class Vt52DA70 {
public:
    VS10_627428(a) VS10_627428(b) VS10_627428(c) VS627428(d0) VS627428(d1)
    VS627428(d2) VS627428(d3)
    virtual void Set_88(int a, int b);                              // +0x88
};
MATCH_FUNC(0x52DA70)
void C_vt627428::M_52DA70()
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

// 0x52DB00 — vtable +0x380: notify the owner of the three attribute ids.
// WIP: original drives three parallel pointers (edi index, ebp +0x72, esi
// +0x78) and re-reads [this+8] each iteration; ours uses i<3 with a cached
// unit base. Tried: array fields, pointer loop, re-read unit.
MATCH_FUNC(0x52DB00)
void C_vt627428::NotifyAttrs_52DB00()
{
    for (int i = 0; i < 3; i++) {
        unsigned char* u = (unsigned char*)master_08;
        if (u[0x90 + i] >= 4 && *(short*)(u + 0x72 + i * 2) >= 0)
            owner_0C->Vt_78(*(short*)(u + 0x72 + i * 2), *(float*)(u + 0x78 + i * 4), 0);
    }
}

// 0x52DB60 — vtable +0x37C when alive, base 0x408030, then drop the
// map-cell registration (owner +0x90, 0x45DAB0).
MATCH_FUNC(0x52DB60)
void C_vt627428::M_52DB60()
{
#ifndef MATCHED_NATIVE
    if (object_state_48 == 2)
        ((Vt627428H*)this)->Die_37C();
    C_vt61CE24::Kill_408030();
    ((Own52F480*)owner_0C)->map_90->Remove_45DAB0(this);
    field_254 = 0;
#endif
}

// 0x52EA20 — vtable +0xF0: reveal around this object. The `!(..) ? 1 : a4`
// ternary gives the original's `mov eax,1; je` (an if/assign keeps x in edi).
MATCH_FUNC(0x52EA20)
void C_vt627428::Reveal_52EA20(void* p, char area, int a3, int a4)
{
    if (field_251) {
        Unit627428* u = (Unit627428*)master_08;
        int x = !((int)(u->y_38 + u->x_34) & 1) ? 1 : a4;
        if (g_740960)
            x = 0;
        ((T52ExploreCall*)this)->Explore_52AFE0(p, area, a3, x);
    } else {
        ((T52ExploreCall*)this)->Explore_52AFE0(p, 1, a3, a4);
    }
}

// 0x52EA90 — vtable +0xF4: drop this object's visibility.
MATCH_FUNC(0x52EA90)
void C_vt627428::Unreveal_52EA90(void* p, char area, int a3, int a4)
{
    int x;
    if (field_251) {
        Unit627428* u = (Unit627428*)master_08;
        x = !((int)(u->y_38 + u->x_34) & 1) ? 1 : a4;
        if (g_740960)
            x = 0;
    } else {
        x = a4;
    }
    ((T52ExploreCall*)this)->Unexplore_52B110(p, area, a3, x);
}

// 0x532EB0 — 0x627844 destructor: vtable store, refresh type pointer
// (0x537C90), credit -1.0 (0x532F10), then base destructor 0x434860.
// Ownership fact: 0x532DC0 is the scalar deleting destructor that calls it.
class T434860Call { public: void M_434860(); };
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
MATCH_FUNC(0x532EB0)
U_532EB0::~U_532EB0()
{
    M_537C90();
    sub_532F10((C_vt627428*)this, -1.0f);
}

// ---- batch 18 (u1): 0x627428 / 0x627844 bodies ----
extern "C" void* __cdecl sub_5F8FF0(int n, int size);    // calloc
struct Pair627428 { short type; short amount; };
class Own530AD0 {
public:
    char M_59F980(short idx, float value, int one);
};

// 0x530AD0 — add `amt` of resource `type` to the carried list at +0x1DC
// (capacity +0x1E0, count +0x1E2, total +0x1E4, capped at 15).
// Copy loop SIB order ([index+base]): a named field pointer `pp` with
// id 8 (3 dead pads) keys the load below the index temp (SIB rule).
MATCH_FUNC(0x530AD0)
void C_vt627428::AddCarried_530AD0(short type, short amt)
{
    if (carriedTotal_1E4 >= 15) {
        g_6645c4->Notify_40(0x84, owner_0C->id_9c, type, 0, 0);
        return;
    }
    if (carriedTotal_1E4 + amt > 15)
        amt = 15 - carriedTotal_1E4;
    if (!((Own530AD0*)owner_0C)->M_59F980(type, (float)amt, 1)) {
        do {
            if (amt <= 1)
                return;
            amt--;
        } while (!((Own530AD0*)owner_0C)->M_59F980(type, (float)amt, 1));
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

// 0x531380 — what the unit is carrying: a gather action's resource, else
// the first carried pair.
class Obj531380 {
public:
    char pad_00[4];
    short id_4;                // +4
    int Progress_547130(short* b, short* c, int d, int e);
};
MATCH_FUNC(0x531380)
int C_vt627428::M_531380(short* b, short* c)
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
struct Map531470 {
    char pad_00[0x8ecd];
    unsigned char f8ecd;       // +0x8ECD
    unsigned char f8ece;       // +0x8ECE
};
struct World531470 { char pad_00[0x34]; Map531470* map_34; char pad_38[0x4c - 0x38]; class Player531470** players_4c; char pad_50[0x94 - 0x50]; short cur_94; };
class Vis531470 { public: unsigned char Get_5DDB50(int x, int y); };
class Player531470 {
public:
    char pad_00[0x88];
    Vis531470* vis_88;         // +0x88
    World531470* world_8c;     // +0x8C
};
// W7-6: goto store/change labels with the store last, split e/v tests: 15.
// W10: `if (e) goto defer; call; return;` / `if (e || v != 0x80) goto defer;
// change: call; return; defer: store;` (call before store in source): VC6
// still inverts the 0x80 test so the store falls through (18).
WIP_FUNC(0x531470)
void C_vt627428::M_531470(char terrain)
{
    if (g_6645c4->gameMode_1D8 == 7 && ((Master627428*)master_08)->f10 != 0x32)
        return;
    World531470* w = (World531470*)owner_0C->map_8c;
    Player531470* p = w->players_4c[w->cur_94];
    if (terrain == 8 && p != (Player531470*)owner_0C)
        terrain = 0x1b;
    unsigned char v;
    Map531470* m;
    unsigned char e;
    if (p == (Player531470*)owner_0C || terrain == 1 || terrain == 0x1c || terrain == 0xe
        || (v = p->vis_88->Get_5DDB50((int)world_x_38, (int)world_y_3c)) == 0xf)
        goto change;
    m = p->world_8c->map_34;
    e = m->f8ece;
    if (m->f8ecd) {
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

// 0x531960 — call 0x52F320 on every kind-0x50 object with +0x21D set whose
// footprint overlaps ours (tiles scanned with a 5-tile margin).
struct Tile531960 {
    char pad_00[0xd];
    unsigned char count_d;     // +0x0D
    char pad_0e[0x14 - 0xe];
    C_vt627428** objs_14;      // +0x14
    char pad_18[0x1c - 0x18];
};
struct Map531960 {
    char pad_00[8];
    int width_8;               // +8
    int height_c;              // +C
    int f10;                   // +0x10
    char pad_14[0x8e8c - 0x14];
    Tile531960** rows;         // +8E8C
};
MATCH_FUNC(0x531960)
void C_vt627428::M_531960()
{
    Unit627428* m = (Unit627428*)master_08;
    int x0 = (int)(world_x_38 - m->x_34) - 5;
    int y0 = (int)(world_y_3c - m->y_38) - 5;
    float fx = m->x_34;
    fx += world_x_38;
    int x1 = (int)fx + 5;
    int y1 = (int)(m->y_38 + world_y_3c) + 5;
    Map531960* map = (Map531960*)((World531550*)owner_0C->map_8c)->map_34;
    int w = map->width_8;
    int h = map->height_c;
    Tile531960** rows = map->rows;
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
                C_vt627428* u = t->objs_14[i];
                Master627428* um = (Master627428*)u->master_08;
                if (um->kind_4 == 0x50 && u->field_21D) {
                    float dx = u->world_x_38 - world_x_38;
                    float dy = u->world_y_3c - world_y_3c;
                    if (dx < g_61C584)
                        dx = -dx;
                    if (dy < g_61C584)
                        dy = -dy;
                    float r = ((Unit627428*)master_08)->x_34;
                    r += ((Unit627428*)um)->x_34;
                    if (dx < r && dy < r)
                        u->Cancel_52F320();
                }
            }
        }
    }
}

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
struct Vec532CD0 {
    float x, y, z;
};
class U_532CD0 : public B532CD0 {
public:
    Vec532CD0 f170;            // +0x170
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
    Vec532CD0 f170;            // +0x170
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

// 0x532F10 — credit `f` to the owner's resource +0x94 or +0xA0 by the
// object's class (+0x16 of its master).
struct Res532F10 { char pad_00[0x94]; float f94; char pad_98[0xa0 - 0x98]; float fa0; };
struct Own532F10 { char pad_00[0xa8]; Res532F10* res_a8; };
MATCH_FUNC(0x532F10)
void __cdecl sub_532F10(C_vt627428* u, float f)
{
    switch (((Master627428*)u->master_08)->class_16) {
    case 2: case 4: case 19: case 20: case 21:
        ((Own532F10*)u->owner_0C)->res_a8->f94 += f;
        break;
    case 0: case 6: case 12: case 13: case 22: case 23: case 24: case 26: case 28:
    case 35: case 36: case 44: case 45: case 46: case 47: case 50: case 51: case 53:
    case 54: case 55: case 56: case 57:
        ((Own532F10*)u->owner_0C)->res_a8->fa0 += f;
        break;
    }
}

// 0x537610 / 0x537690 — hand this building's work rate (0x5371A0) to every
// attached object of kind 0x46 through 0x5372E0 / 0x537290.
struct Item537610 {
    char pad_00[8];
    Master627428* master_08;   // +0x08
    void SubRate_5372E0(int* acc, float v);
    void AddRate_537290(int* acc, float v);
};
struct List537610 { Item537610** arr; int count; };
struct Master537610 { char pad_00[0x140]; float f140; };
MATCH_FUNC(0x537610)
void C_vt627428::M_537610()
{
    if (objects_24 && ((Master537610*)master_08)->f140 > g_61C584) {
        float v = GatherRate_5371A0();
        if (v > g_61C584) {
            for (int i = 0; i < ((List537610*)objects_24)->count; i++) {
                Item537610* it = ((List537610*)objects_24)->arr[i];
                if (it->master_08->kind_4 == 0x46)
                    it->SubRate_5372E0(&field_198, v);
            }
        }
    }
}

MATCH_FUNC(0x537690)
void C_vt627428::M_537690()
{
    if (objects_24 && ((Master537610*)master_08)->f140 > g_61C584) {
        float v = GatherRate_5371A0();
        if (v > g_61C584) {
            for (int i = 0; i < ((List537610*)objects_24)->count; i++) {
                Item537610* it = ((List537610*)objects_24)->arr[i];
                if (it->master_08->kind_4 == 0x46)
                    it->AddRate_537290(&field_198, v);
            }
        }
    }
}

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
class Spr533A80 {
public:
    void Stop_41A820(int id);
    void Play_41A760(int id, int a2, int a3, int a4, int a5);
};
struct List533A80 { void* arr; int count; };
#include "app/C_vt61D890.hpp"   // unit AI (stance 0x4174A0)
class B435DF0 { public: void SetType_435DF0(M533A80* t); };
class Item537510Master { public: char pad_00[4]; unsigned char kind_04; };
class Item537510 {
public:
    char pad_00[8];
    Item537510Master* master_08;  // +0x08
    void AddRate_537290(int* acc, float v);
    void SubRate_5372E0(int* acc, float v);
};
class B52AF50 { public: void Attach_52AF50(Item537510* o); void Detach_52AF90(Item537510* o); };
MATCH_FUNC(0x533A80)
void C_vt627428::SetType_533A80(M533A80* t)
{
    int snd = ((M533A80*)master_08)->sound_1b4;
    if (snd && objects_24 && ((List533A80*)objects_24)->count > 0) {
        ((Spr533A80*)sprite_list_18)->Stop_41A820(snd);
        void* old = master_08;
        master_08 = (T627094Unit*)t;
        ((Spr533A80*)sprite_list_18)->Play_41A760(((M533A80*)master_08)->sound_1b4, 0x5a, 0, 0, 0);
        master_08 = (T627094Unit*)old;
    }
    if (((M533A80*)master_08)->class_16 == 0x2f && t->class_16 != 0x2f && ai_int_6c)
        ((C_vt61D890*)ai_int_6c)->SetStance_4174A0(0);
    ((B435DF0*)this)->SetType_435DF0(t);
}

// 0x533B00 — state change (C_vt627844 slot +0x64): a dying unit of id 0x80
// with a positive +0x44 morphs into type 0xCC; in game types without +0x29 a
// class-1 unit is relocated (0x5350A0) instead; on death stop the +0x1B4 and
// +0x9C sounds, zero hp, spawn the class-0x2B wonder-like death effect on
// player 0, and on state 3 refund the +0x16C costs into resources 0x62 and
// 0xA4/0xA5; then the base 0x52AC50.
struct Cost533B00 { short type; short amount; unsigned char flag; char pad; };
struct Snd533B00 { int id; int pad; };
struct M533B00 {
    char pad_00[4];
    unsigned char kind_4;         // +0x04
    char pad_05[0x10 - 5];
    short f10;                    // +0x10
    char pad_12[0x16 - 0x12];
    short class_16;               // +0x16
    char pad_18[0x9b - 0x18];
    unsigned char nsnd_9b;        // +0x9B
    Snd533B00* snd_9c;            // +0x9C
    char pad_a0[0x16c - 0xa0];
    Cost533B00 cost[3];           // +0x16C
    char pad_17e[0x1b4 - 0x17e];
    int sound_1b4;                // +0x1B4
};
struct World533B00 {
    char pad_00[0x29];
    char f29;                     // +0x29 game type
    char pad_2a[0x4c - 0x2a];
    Owner531120** list_4c;        // +0x4C players
};
MATCH_FUNC(0x533B00)
void C_vt627428::SetState_533B00(unsigned char state)
{
    if (((M533B00*)master_08)->f10 == 0x80 && attribute_amount_held_44 > g_61c584 && state >= 3 && (unsigned char)object_state_48 <= 2)
        ((Vt531120*)this)->V_5C(owner_0C->types_74[0xcc]);
    if (!((World533B00*)owner_0C->map_8c)->f29) {
        if (state < 3)
            goto base;
        if ((unsigned char)object_state_48 <= 2 && ((M533B00*)master_08)->class_16 == 1) {
            M_5350A0();
            return;
        }
    }
    if (state < 3)
        goto base;
    if ((unsigned char)object_state_48 <= 2) {
        int snd = ((M533B00*)master_08)->sound_1b4;
        if (snd && objects_24 && ((List533A80*)objects_24)->count > 0)
            ((Spr533A80*)sprite_list_18)->Stop_41A820(snd);
        if (sprite_list_18) {
            for (int i = 0; i < ((M533B00*)master_08)->nsnd_9b; i++)
                ((Spr533A80*)sprite_list_18)->Stop_41A820(((M533B00*)master_08)->snd_9c[i].id);
        }
        hp_30 = 0.0f;
        if (((M533B00*)master_08)->class_16 == 0x2b) {
            switch (((M533B00*)master_08)->f10) {
            case 0x11e:
                ((World533B00*)owner_0C->map_8c)->list_4c[0]->Vt_A4(0x11d, world_x_38, world_y_3c, world_z_40, 0);
                break;
            case 0x12c:
                ((World533B00*)owner_0C->map_8c)->list_4c[0]->Vt_A4(0x11f, world_x_38, world_y_3c, world_z_40, 0);
                break;
            case 0x12d:
                ((World533B00*)owner_0C->map_8c)->list_4c[0]->Vt_A4(0x120, world_x_38, world_y_3c, world_z_40, 0);
                break;
            case 0x12e:
                ((World533B00*)owner_0C->map_8c)->list_4c[0]->Vt_A4(0x121, world_x_38, world_y_3c, world_z_40, 0);
                break;
            case 0x12f:
                ((World533B00*)owner_0C->map_8c)->list_4c[0]->Vt_A4(0x122, world_x_38, world_y_3c, world_z_40, 0);
                break;
            case 0x130:
                ((World533B00*)owner_0C->map_8c)->list_4c[0]->Vt_A4(0x124, world_x_38, world_y_3c, world_z_40, 0);
                break;
            case 0x131:
                ((World533B00*)owner_0C->map_8c)->list_4c[0]->Vt_A4(0x126, world_x_38, world_y_3c, world_z_40, 0);
                break;
            case 0x132:
                ((World533B00*)owner_0C->map_8c)->list_4c[0]->Vt_A4(0x127, world_x_38, world_y_3c, world_z_40, 0);
                break;
            case 0x133:
                ((World533B00*)owner_0C->map_8c)->list_4c[0]->Vt_A4(0x128, world_x_38, world_y_3c, world_z_40, 0);
                break;
            case 0x134:
                ((World533B00*)owner_0C->map_8c)->list_4c[0]->Vt_A4(0x129, world_x_38, world_y_3c, world_z_40, 0);
                break;
            case 0x135:
                ((World533B00*)owner_0C->map_8c)->list_4c[0]->Vt_A4(0x12a, world_x_38, world_y_3c, world_z_40, 0);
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
                ((Own52DD40*)owner_0C)->Vt_78(0x62, neg, 0);
                if (owner_0C->res_a8->f[0x188 / 4] < g_61c584)
                    ((Own52DD40*)owner_0C)->Vt_74(0x62, 0);
                if (((M533B00*)master_08)->f10 != 0x52 && ((M533B00*)master_08)->f10 != 0x114) {
                    ((Own52DD40*)owner_0C)->Vt_78(0xa5, neg, 0);
                    if (owner_0C->res_a8->f[0x294 / 4] < g_61c584)
                        ((Own52DD40*)owner_0C)->Vt_74(0xa5, 0);
                }
            }
        } else {
            float neg = -sum;
            ((Own52DD40*)owner_0C)->Vt_78(0x62, neg, 0);
            if (owner_0C->res_a8->f[0x188 / 4] < g_61c584)
                ((Own52DD40*)owner_0C)->Vt_74(0x62, 0);
            ((Own52DD40*)owner_0C)->Vt_78(0xa4, neg, 0);
            if (owner_0C->res_a8->f[0x290 / 4] < g_61c584)
                ((Own52DD40*)owner_0C)->Vt_74(0xa4, 0);
        }
    }
base:
    ((C_vt627094*)this)->C_vt627094::SetState_52AC50(state);
}

// 0x533FF0 — take damage (C_vt627844 slot +0x78): a facing (0x48CBC0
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
struct World533FF0 {
    char pad_00[0x44];
    void** snd_44;                // +0x44 sound table
    char pad_48[0x4c - 0x48];
    Owner531120** list_4c;        // +0x4C players
};
class Spr533FF0 {
public:
    char Has_41AC30(void* snd);
    void Play_41A760(void* snd, int a2, int a3, int a4, short a5);
    void M_41AC00(void* snd, int a2);
};
class AI533FF0 { public: int M_4175B0(); };
class Vt533FF0 {
public:
    VP5350A0(00) VP5350A0(01) VP5350A0(02) VP5350A0(03) VP5350A0(04) VP5350A0(05) VP5350A0(06)
    VP5350A0(07) VP5350A0(08) VP5350A0(09) VP5350A0(0a) VP5350A0(0b) VP5350A0(0c) VP5350A0(0d)
    VP5350A0(0e) VP5350A0(0f) VP5350A0(10) VP5350A0(11) VP5350A0(12)
    virtual void V4C(void* player);                                 // +0x4C
    VP5350A0(14) VP5350A0(15) VP5350A0(16) VP5350A0(17) VP5350A0(18) VP5350A0(19) VP5350A0(1a)
    VP5350A0(1b) VP5350A0(1c) VP5350A0(1d) VP5350A0(1e) VP5350A0(1f) VP5350A0(20) VP5350A0(21)
    VP5350A0(22) VP5350A0(23) VP5350A0(24) VP5350A0(25) VP5350A0(26) VP5350A0(27) VP5350A0(28)
    VP5350A0(29) VP5350A0(2a) VP5350A0(2b) VP5350A0(2c) VP5350A0(2d) VP5350A0(2e) VP5350A0(2f)
    VP5350A0(30) VP5350A0(31) VP5350A0(32) VP5350A0(33) VP5350A0(34) VP5350A0(35) VP5350A0(36)
    VP5350A0(37) VP5350A0(38) VP5350A0(39) VP5350A0(3a) VP5350A0(3b) VP5350A0(3c) VP5350A0(3d)
    VP5350A0(3e) VP5350A0(3f) VP5350A0(40) VP5350A0(41) VP5350A0(42) VP5350A0(43) VP5350A0(44)
    VP5350A0(45) VP5350A0(46) VP5350A0(47) VP5350A0(48) VP5350A0(49) VP5350A0(4a) VP5350A0(4b)
    VP5350A0(4c) VP5350A0(4d) VP5350A0(4e) VP5350A0(4f) VP5350A0(50) VP5350A0(51) VP5350A0(52)
    VP5350A0(53) VP5350A0(54) VP5350A0(55)
    virtual char V158(int cls);                                     // +0x158
};
MATCH_FUNC(0x533FF0)
void C_vt627428::Damage_533FF0(int a1, int a2, float a3, Owner531120* a4, C_vt61E328* a5, int a6)
{
    float sum = 0.0f;
    float old = hp_30;
    if (hp_30 < 1.0)
        return;
    C_vt627428* att = (C_vt627428*)a5;
    if (((M533FF0*)master_08)->f1b0 == 1 && !acts_130->M_4060A0()) {
        float d = ((C_vt61CE24*)this)->Diff_48CBC0((C_vt61CE24*)a5, 0, 0);
        if (d > -1.2 && d < 1.2) {
            a3 = a3 * 0.66f;
            int s = ((M533FF0*)master_08)->snd_1ac;
            if (s >= 0) {
                void* snd = ((World533FF0*)owner_0C->map_8c)->snd_44[s];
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
    if (((M533FF0*)master_08)->f1b0 == 2 && ai_int_6c && ((AI533FF0*)ai_int_6c)->M_4175B0() &&
        !acts_130->M_4060A0() && ((M533FF0*)att->master_08)->field_134 < 0.2f) {
        float d = ((C_vt61CE24*)this)->Diff_48CBC0((C_vt61CE24*)a5, 0, 0);
        if (d > -1.2 && d < 1.2) {
            float dmg = ((Vt531120*)this)->V10C(att);
            if (((M533FF0*)att->master_08)->kind_4 == 0x46 && att->M_537770())
                dmg = dmg * 4.0f;
            M533FF0* m = (M533FF0*)master_08;
            ((Vt531120*)att)->V78(m->field_128, m->field_12c, dmg, owner_0C, (int)this, 1);
            if (att->hp_30 <= 1.0)
                a3 = 0.0f;
        }
    }
    ((C_vt61E328*)this)->Damage_4355E0(a1, a2, a3, a4, a5, 1);
    if (hp_30 < 1.0) {
        if (!((Vt533FF0*)this)->V158(((M533FF0*)att->master_08)->class_16))
            ((Vt531120*)this)->V8C(0.0f, 0, 1);
        if (((M533FF0*)master_08)->f10 == 0x252 && owner_0C->id_9c)
            ((Vt533FF0*)this)->V4C(((World533FF0*)owner_0C->map_8c)->list_4c[0]);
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

MATCH_FUNC(0x537510)
void C_vt627428::Attach_537510(Item537510* o)
{
    if (o->master_08->kind_04 == 0x46) {
        float v = GatherRate_5371A0();
        o->AddRate_537290(&field_198, v);
    }
    ((B52AF50*)this)->Attach_52AF50(o);
    int snd = ((M533A80*)master_08)->sound_1b4;
    if (snd && objects_24 && ((List533A80*)objects_24)->count == 1) {
        ((Spr533A80*)sprite_list_18)->Stop_41A820(snd);
        ((Spr533A80*)sprite_list_18)->Play_41A760(((M533A80*)master_08)->sound_1b4, 0x5a, 0, 0, 0);
    }
}

MATCH_FUNC(0x537590)
void C_vt627428::Detach_537590(Item537510* o)
{
    if (o->master_08->kind_04 == 0x46) {
        float v = GatherRate_5371A0();
        o->SubRate_5372E0(&field_198, v);
    }
    int snd = ((M533A80*)master_08)->sound_1b4;
    if (snd && objects_24 && ((List533A80*)objects_24)->count == 1)
        ((Spr533A80*)sprite_list_18)->Stop_41A820(snd);
    ((B52AF50*)this)->Detach_52AF90(o);
    if (!objects_24 || !((List533A80*)objects_24)->count)
        field_198 = ((M533A80*)master_08)->rate_194;
}

// 0x5370E0 — vtable +0x9C (0x627844): base 0x408050, then leave the
// building we are garrisoned in when its owner is a1.
class T408050Call { public: void M_408050(int a1, int a2); };
MATCH_FUNC(0x5370E0)
void C_vt627428::LeaveBuilding_5370E0(int a1, int a2)
{
    ((T408050Call*)this)->M_408050(a1, a2);
    if ((unsigned char)a2 && inside_obj_20 && inside_obj_20->owner_0C->id_9c == a1
        && ((Master627428*)inside_obj_20->master_08)->kind_4 == 0x50) {
        ((T530460Call*)inside_obj_20)->M_530460((AttachUnit627428*)this, -1.0f, -1.0f);
        if (inside_obj_20) {
            ((AttachUnit627428*)this)->VE4();
            ((AttachUnit627428*)this)->V70();
        }
    }
}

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
MATCH_FUNC(0x537C50)
int C_vt627428::M_537C50()
{
    if (field_195)
        return 1;
    MasterCopy537C50* m = ((MasterCopy537C50*)master_08)->Copy();
    if (!m)
        return 0;
    master_08 = (T627094Unit*)m;
    field_195 = 1;
    return 1;
}

// 0x530770 — leave the master's corpse object (+0x20C type of the gaia
// player, created at the unit's position into g_74098c) holding 30% (+0.5)
// of each cost resource; with nothing to hold it is removed again (slot
// +0x70). Then the 0x538140 base step.
// WIP: the original keeps the world in eax and reloads world->list[0] for the
// Make_1c owner argument (ours caches the gaia player), and its cost loop
// uses a 0-based i*6 induction with +0x16C/+0x16E displacements and r in bx
// (ours CSEs field_08 + i). Tried: Master cost[i], short[9] view, inline getter;
// (w4_08) *(int*)/`*list` arg, direct types_74 lookup, re-reading g_6645c4,
// (i + 0x16C) grouping, Cost627428 cast. Fixed: Done_360 was declared at +0x364.
class T530770Pile {
public:
    VS10_627428(a) VS10_627428(b) VS627428(c0) VS627428(c1) VS627428(c2) VS627428(c3)
    VS627428(c4) VS627428(c5) VS627428(c6) VS627428(c7)
    virtual void Remove_70();                                       // +0x70
    VS627428(d0) VS627428(d1) VS627428(d2) VS627428(d3) VS627428(d4)
    virtual void Set_88(int attr, float v);                         // +0x88
    VS10_627428(e) VS10_627428(f) VS10_627428(g) VS10_627428(h) VS10_627428(i)
    VS10_627428(j) VS10_627428(k) VS10_627428(l) VS10_627428(m) VS10_627428(n)
    VS10_627428(o) VS10_627428(p) VS10_627428(q) VS10_627428(r) VS10_627428(s)
    VS10_627428(t) VS10_627428(u) VS10_627428(v) VS627428(w0)
    virtual void Done_360();                                        // +0x360
    char pad_04[0x170 - 4];
    short res_170[6];                                               // +0x170
};
class T530770Type {
public:
    VS627428(a0) VS627428(a1) VS627428(a2) VS627428(a3) VS627428(a4) VS627428(a5) VS627428(a6)
    virtual T530770Pile* Make_1c(void* owner, float x, float y, float z);  // +0x1C
};
struct T530770Player { char pad_00[0x74]; T530770Type** types_74; };
struct T530770World { char pad_00[0x4c]; T530770Player** list_4c; };
struct T530770Game { char pad_00[0x41c]; T530770World* world_41c; };
extern T530770Pile* g_74098c;
class T538140Call { public: void M_538140(); };
static inline T530770Type* Type530770(T530770World* w, short id) { return w->list_4c[0]->types_74[id]; }
// W10: typed cost[i] with .type read twice (no r local) gives the original
// loop shape; computing t directly from g_6645c4 while keeping the local w for
// Make_1c's first arg stops the list_4c[0] CSE and gives the original reload.
MATCH_FUNC(0x530770)
void C_vt627428::M_530770()
{
    short id = *(short*)((char*)master_08 + 0x20c);
    if (id != -1 && !field_1A4) {
        T530770World* w = ((T530770Game*)g_6645c4)->world_41c;
        T530770Type* t = ((T530770Game*)g_6645c4)->world_41c->list_4c[0]->types_74[id];
        if (t) {
            g_74098c = t->Make_1c(w->list_4c[0], world_x_38, world_y_3c, world_z_40);
            if (g_74098c) {
                short total = 0;
                for (int i = 0; i < 3; i++) {
                    if (((Master627428*)master_08)->cost[i].type != -1 && ((Master627428*)master_08)->cost[i].amount > 0) {
                        int k = GroupId_536FF0(((Master627428*)master_08)->cost[i].type);
                        if (k != -1) {
                            short v = (short)(((Master627428*)master_08)->cost[i].amount * 0.3f + 0.5f);
                            total += v;
                            g_74098c->res_170[k] = v;
                        }
                    }
                }
                if (total > 0) {
                    g_74098c->Set_88(12, (float)total);
                    g_74098c->Done_360();
                    ((T538140Call*)this)->M_538140();
                    return;
                }
                g_74098c->Remove_70();
            }
        }
    }
    ((T538140Call*)this)->M_538140();
}

// 0x5308A0 — vtable +0x38: when footprint-active (+0x1C) and not cleared
// (+0x1C4), clear the map cells in the master's radius footprint; run the
// three-argument 0x436D50 move and, when the footprint guard still holds,
// stamp and intern the same footprint around the unit tile, store the extent
// and the 0x160/0x161 nearest-tile bytes, then return the move result.
// Master and map are re-read inside each guard (no hoist). The radius byte is
// `* 0.5f + g_61c588`: the same constant twice lets VC6 fold x*c + c into
// (x + 1)*c (fadd before fmul), the literal/global pair keeps fmul, fadd.
struct T5308World { char pad_00[0x34]; C_vt6213C0* map_34; };
class T436D50Call { public: float M_436D50(float a1, float a2, float a3); };
MATCH_FUNC(0x5308A0)
float C_vt627428::M_5308A0(float a1, float a2, float a3)
{
    if (tile_1c != 0 && field_1c4 == 0) {
        ((T5308World*)owner_0C->map_8c)->map_34->Place_47CB80(
            (int)(world_x_38 - ((Master627428*)master_08)->f34),
            (int)(world_y_3c - ((Master627428*)master_08)->f38),
            (int)(world_x_38 + ((Master627428*)master_08)->f34 - g_61c950),
            (int)(((Master627428*)master_08)->f38 + world_y_3c - g_61c950));
    }
    float r = ((T436D50Call*)this)->M_436D50(a1, a2, a3);
    if (tile_1c != 0 && field_1c4 == 0) {
        int cx = (int)world_x_38;
        int cy = (int)world_y_3c;
        int x0 = (int)(world_x_38 - ((Master627428*)master_08)->f34);
        int y0 = (int)(world_y_3c - ((Master627428*)master_08)->f38);
        int x1 = (int)(world_x_38 + ((Master627428*)master_08)->f34 - g_61c950);
        int y1 = (int)(((Master627428*)master_08)->f38 + world_y_3c - g_61c950);
        ((T5308World*)owner_0C->map_8c)->map_34->Place_47C990(cx, cy, x0, y0, x1, y1);
        field_160 = (char)((T5308World*)owner_0C->map_8c)->map_34->AddExtent_47CDF0(cx, cy, x0, y0, x1, y1);
        field_161 = (char)((((Master627428*)master_08)->f38 + ((Master627428*)master_08)->f34) * 0.5f + g_61c588);
    }
    return r;
}

// 0x537F70 — vtable +0x324 (override of 0x408C40): for kinds 122/132/135/136 set
// the AI pair 0x277/0x2DB, for kind 149 0x278/0x2DC, otherwise relay to the
// base 408C40; then two identical 416DA0 position sets, both CopyE4 vectors
// through their own vtable slots +0x23C and the 4199C0 notify, then flush.
// The first set sits behind its own `if (target)` (VC6 threads the second
// test; that fixes the register rotation and the shared notify tail).
MATCH_FUNC(0x537F70)
void C_vt627428::M_537F70(int kind, C_vt61CE24* target, float x, float y, float z)
{
    C_vt61CE24* self = (C_vt61CE24*)this;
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
        self->C_vt61CE24::NotifyAI_408C40(kind, target, x, y, z);
        return;
    }
    self->unit_ai_6c->SetA_412BE0(a);
    self->unit_ai_6c->SetB_412BF0(b);
    if (target)
        self->unit_ai_6c->Set_416DA0(target->id_04,
            *(short*)((char*)target->master_08 + 0x16), x, y, z);
    else
        self->unit_ai_6c->Set_416DA0(-1, -1, x, y, z);
    if (target) {
        self->unit_ai_6c->Set_416DA0(target->id_04,
            *(short*)((char*)target->master_08 + 0x16), x, y, z);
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

// 0x5382B0 — vtable +0x180 (use unit `id`): for kinds 0x36/0x33 with no
// active 0x7C/0x7D action, kind 0x36 moves to the unit through slot +0x308;
// otherwise (owner flag 0x48F970 set) slot +0x350 picks a 0x548220 node
// (kind 0x36) or a 0x54C060 node (kind 0x33) for slot +0x318. Else base 0x435EB0.
class T435EB0Call { public: int M_435EB0(int id, int a2); };
MATCH_FUNC(0x5382B0)
int C_vt627428::UseUnit_5382B0(int id, int a2)
{
    if (((Master627428*)master_08)->class_16 == 0x36 ||
        ((Master627428*)master_08)->class_16 == 0x33) {
        Obj406170* o = ((T406170*)acts_130)->M_406170();
        if (o != 0) {
            if (o->id_4 == 0x7d || o->id_4 == 0x7c)
                return 0;
        } else {
            C_vt627428* t = owner_0C->map_8c->Get_5EA420(id);
            if (!t)
                return 0;
            if (((Master627428*)master_08)->class_16 == 0x36) {
                ((Vt531120*)this)->V_308(t, t->world_x_38, t->world_y_3c, t->world_z_40, 1, -1);
                return 1;
            }
            if (owner_0C->F_48F970()) {
                int v;
                if (!((Vt531120*)this)->Vt_350(t, &v)) {
                    if (((Master627428*)master_08)->class_16 == 0x36) {
                        T548220* p = new T548220(this, -1);
                        if (p)
                            ((Vt531120*)this)->V_318(p);
                        return 0;
                    }
                } else if (((Master627428*)master_08)->class_16 == 0x33) {
                    T54C060* p = new T54C060((int)this, (int)t,
                        *(int*)&world_x_38, *(int*)&world_y_3c, -1);
                    if (p)
                        ((Vt531120*)this)->V_318((T548220*)p);
                    return 0;
                }
            }
        }
    }
    return ((T435EB0Call*)this)->M_435EB0(id, a2);
}

// 0x538470 — vtable +0x184: same kind 0x36/0x33 gate as 0x538560, then relays
// (a1, a2) to base 0x436220.
class T436220Call { public: int M_436220(int a1, int a2); };
MATCH_FUNC(0x538470)
int C_vt627428::M_538470(int a1, int a2)
{
    if (((Master627428*)master_08)->class_16 == 0x36 ||
        ((Master627428*)master_08)->class_16 == 0x33) {
        Obj406170* o = ((T406170*)acts_130)->M_406170();
        if (o != 0 && (o->id_4 == 0x7d || o->id_4 == 0x7c))
            return 0;
        if (((Master627428*)master_08)->class_16 == 0x36) {
            T548220* p = new T548220(this, -1);
            if (p)
                ((Vt531120*)this)->V_318(p);
            return 0;
        }
    }
    return ((T436220Call*)this)->M_436220(a1, a2);
}

// 0x538560 — vtable +0x17C: for unit kinds 0x36/0x33 an active action whose
// object kind is 0x7C/0x7D cancels; kind 0x36 creates the 0x48-byte 0x628E24
// node (ctor 0x548220(this,-1)) through operator new and hands it to slot
// +0x318; other kinds relay the six move args to 0x436370.
class T436370Call { public: int AttackPoint_436370(float a1, float a2, float a3, int a4, int a5, int a6); };
MATCH_FUNC(0x538560)
int C_vt627428::M_538560(float a1, float a2, float a3, int a4, int a5, int a6)
{
    if (((Master627428*)master_08)->class_16 == 0x36 ||
        ((Master627428*)master_08)->class_16 == 0x33) {
        Obj406170* o = ((T406170*)acts_130)->M_406170();
        if (o != 0 && (o->id_4 == 0x7d || o->id_4 == 0x7c))
            return 0;
        if (((Master627428*)master_08)->class_16 == 0x36) {
            T548220* p = new T548220(this, -1);
            if (p)
                ((Vt531120*)this)->V_318(p);
            return 0;
        }
    }
    return ((T436370Call*)this)->AttackPoint_436370(a1, a2, a3, a4, a5, a6);
}
