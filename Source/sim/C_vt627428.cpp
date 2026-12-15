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
#ifndef MATCHED_NATIVE
extern int* g_77227c[];
extern char g_vt_627428;
struct Kind52C930 { char pad_00[0x10]; short f10; char p12[4]; short f16; char p18[0xfc-0x18]; short ffc; };
struct Map52C930 { int M_45DA00(void* o, int* cell); };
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
class U_52C930 : public B52C930 {
public:
    unsigned char f1b4, f1b5; char p1b6[2];
    int f1b8, f1bc, f1c0, f1c4;
    int f1c8[4];
    int f1d8;
    int f1dc;
    short f1e0, f1e2, f1e4; unsigned char f1e6; char p1e7;
    int f1e8;
    unsigned char f1ec, f1ed; short f1ee;
    int f1f0, f1f4, f1f8, f1fc, f200, f204, f208, f20c;
    short f210; char p212[2];
    int f214; int f218;
    unsigned char f21c, f21d; char p21e[2];
    int f220, f224, f228, f22c, f230, f234, f238, f23c, f240, f244;
    unsigned char f248, f249; char p24a[2];
    int f24c; int f250; int f254;
    U_52C930(int a1, int a2, int a3, int a4, int a5, int a6, int a7);
    void Init_52D2E0(int a1, int a2, int a3, int a4, int a5);
    void M_408770(short v);
};
WIP_FUNC(0x52C930)
U_52C930::U_52C930(int a1, int a2, int a3, int a4, int a5, int a6, int a7)
    : B52C930(a1, a2, a3, a4, a5, 0),
      f1b4(0), f1b5(0), f1b8(0), f1bc(0), f1c0(0), f1c4(0), f1dc(0),
      f1e0(0), f1e2(0), f1e4(0), f1e6(1), f1e8(0), f1ec(0), f1ed(0), f1ee(-1),
      f1f0(0), f1f4(0), f1f8(0), f214(0), f21c(0), f21d(0),
      f220(0), f224(0), f228(0), f22c(0), f230(0), f234(0), f238(0), f23c(0), f240(1), f244(0),
      f248(0xff), f249(0), f24c(a6), f254(0)
{
    vptr_00 = &g_vt_627428;
    for (int i = 0; i < 4; i++) f1c8[i] = 0;
    f20c = -1;
    f210 = -1;
    f1fc = 0; f208 = 0; f204 = 0; f200 = 0;
    if (a7)
        Init_52D2E0(a1, a2, a3, a4, a5);
    if (field_08->f10 == 0x114)
        M_408770(field_08->ffc);
    short k = field_08->f16;
    if (k != 0x33 && k != 0x36 && !f21d && !f1c4) {
        int y = (int)f3c;
        int x = (int)f38;
        f254 = field_0c->f90->M_45DA00(this, &g_77227c[y][x]);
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
    void M_528BB0(int a1, int a2, int a3);
    void M_528570(int a1, int a2, int a3);
    void M_5283B0(int a1, int a2, int a3);
    void M_5287F0(int a1, int a2, int a3);
};
class Vt527A10Slots {
public:
    virtual void v00(); virtual void v04(); virtual void v08(); virtual void v0c();
    virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1c();
    virtual void V_20(int a1, int a2, int a3);                  // +0x20
};

MATCH_FUNC(0x527A10)
void C_vt627428::Vt_527A10(int a1, int a2, int a3)
{
    if (g_6645c4->field_1DC == 1) {
        ((T527A10Base*)this)->M_528BB0(a1, a2, a3);
        return;
    }
    switch ((unsigned char)g_6645c4->field_70) {
    case 0:
        ((Vt527A10Slots*)this)->V_20(a1, a2, a3);
        return;
    case 1:
        ((T527A10Base*)this)->M_528BB0(a1, a2, a3);
        return;
    case 2:
    case 3:
        ((T527A10Base*)this)->M_528570(a1, a2, a3);
        return;
    }
}

// 0x527A90 — vtable +0x1C: same game-screen gate family. State 1 or mode 1
// forwards to 0x5287F0; modes 2/3 forward to 0x5283B0; else ignore.
// WIP: branch/block order now matches; only the two arg-preload sites have
// swapped eax/edx (original 5283B0 site edx-first, ours eax-first, and the
// reverse at 5287F0). Tried: state-first, two early-outs, nested mode!=1.
WIP_FUNC(0x527A90)
void C_vt627428::Vt_527A90(int a1, int a2, int a3)
{
    if (g_6645c4->field_1DC != 1) {
        unsigned char mode = (unsigned char)g_6645c4->field_70;
        if (mode != 1) {
            if (mode > 1 && mode <= 3)
                ((T527A10Base*)this)->M_5283B0(a1, a2, a3);
            return;
        }
    }
    ((T527A10Base*)this)->M_5287F0(a1, a2, a3);
}

struct Res531120 {
    float f[0x148 / 4];
};
#define VO531120(n) virtual void vo_##n();
class Obs531120 {
public:
    void M_436F10(void* unit);
    void M_436FC0(void* unit);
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
    float M_5A5AD0(int id);
    void M_4AD860(C_vt627428* u);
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
    void M_405F00(Act531120* a);
    char M_4060A0();
    void Hook_405FD0();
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
    VS531120(d7) VS531120(d8) VS531120(d9)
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
#ifndef MATCHED_NATIVE
class U_52CB90 : public B52C930 {
public:
    unsigned char f1b4, f1b5; char p1b6[2];
    int f1b8, f1bc, f1c0, f1c4;
    int f1c8[4];
    int f1d8;
    int f1dc;
    short f1e0, f1e2, f1e4; unsigned char f1e6; char p1e7;
    int f1e8;
    unsigned char f1ec, f1ed; short f1ee;
    int f1f0, f1f4, f1f8, f1fc, f200, f204, f208, f20c;
    short f210; char p212[2];
    int f214; int f218;
    unsigned char f21c, f21d; char p21e[2];
    int f220, f224, f228, f22c, f230, f234, f238, f23c, f240, f244;
    unsigned char f248, f249; char p24a[2];
    int f24c; int f250; int f254;
    U_52CB90(int a1, int a2, int a3, int a4, int a5, int a6);
    void Init_52D2E0(int a1, int a2, int a3, int a4, int a5);
};
WIP_FUNC(0x52CB90)
U_52CB90::U_52CB90(int a1, int a2, int a3, int a4, int a5, int a6)
    : B52C930(a1, a2, a3, a4, a5, 0),
      f1b4(0), f1b5(0), f1b8(0), f1bc(0), f1c0(0), f1c4(0), f1dc(0),
      f1e0(0), f1e2(0), f1e4(0), f1e6(1), f1e8(0), f1ec(0), f1ed(0), f1ee(-1),
      f1f0(0), f1f4(0), f1f8(0), f214(0), f21c(0), f21d(0),
      f220(0), f224(0), f228(0), f22c(0), f230(0), f234(0), f238(0), f23c(0), f240(1), f244(0),
      f248(0xff), f249(0), f24c(-1), f254(0)
{
    vptr_00 = &g_vt_627428;
    for (int i = 0; i < 4; i++) f1c8[i] = 0;
    f20c = -1;
    f210 = -1;
    f1fc = 0; f208 = 0; f204 = 0; f200 = 0;
    if (a6)
        Init_52D2E0(a1, a2, a3, a4, a5);
    short k = field_08->f16;
    if (k != 0x33 && k != 0x36 && !f21d && (!f1c4 || k == 0x27)) {
        int y = (int)f3c;
        int x = (int)f38;
        f254 = field_0c->f90->M_45DA00(this, &g_77227c[y][x]);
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
    int f1dc;
    short f1e0, f1e2, f1e4; unsigned char f1e6; char p1e7;
    int f1e8;
    unsigned char f1ec, f1ed; short f1ee;
    int f1f0, f1f4, f1f8, f1fc, f200, f204, f208, f20c;
    short f210; char p212[2];
    int f214; int f218;
    unsigned char f21c, f21d; char p21e[2];
    int f220, f224, f228, f22c, f230, f234, f238, f23c, f240, f244;
    unsigned char f248, f249; char p24a[2];
    int f24c; int f250; int f254;
    U_52CD90(int a1, int a2, int a3);
    int Load_52D630(int fd, int a2);
};
// WIP: the 0x52CB90 scheduling plateau (+0x240 = 1 hoisted next to +0x1E6;
// the original loads ecx=1 / eax=-1 before +0x1DC and stores +0x240 after +0x238).
WIP_FUNC(0x52CD90)
U_52CD90::U_52CD90(int a1, int a2, int a3)
    : B52CD90(a1, a2, 0),
      f1b4(0), f1b5(0), f1b8(0), f1bc(0), f1c0(0), f1c4(0), f1dc(0),
      f1e0(0), f1e2(0), f1e4(0), f1e6(1), f1e8(0), f1ec(0), f1ed(0), f1ee(-1),
      f1f0(0), f1f4(0), f1f8(0), f214(0), f21c(0), f21d(0),
      f220(0), f224(0), f228(0), f22c(0), f230(0), f234(0), f238(0), f23c(0), f240(1), f244(0),
      f248(0xff), f249(0), f254(0)
{
    vptr_00 = &g_vt_627428;
    for (int i = 0; i < 4; i++) f1c8[i] = 0;
    f20c = -1;
    f210 = -1;
    f1fc = 0; f208 = 0; f204 = 0; f200 = 0;
    if (a3)
        Load_52D630(a1, a2);
    short k = field_08->f16;
    if (k != 0x33 && k != 0x36 && !f21d && (!f1c4 || k == 0x27)) {
        int y = (int)f3c;
        int x = (int)f38;
        f254 = field_0c->f90->M_45DA00(this, &g_77227c[y][x]);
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
struct T52CF70Group { C_vt627428* M_499E40(int id); void M_499DD0(void* u, int a2); };
struct T52CF70World {
    char pad_00[0x29]; char f29; char pad_2a[0x34 - 0x2a]; C_vt6213C0* map_34;
    char pad_38[0x2a0 - 0x38]; T52CF70Group* group_2a0;
};
struct T52CF70Cells { void M_45DAB0(void* u); };
struct T52CF70Obs { void M_436FC0(void* u); };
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
    void M_531050();
    void M_531470(char a1);
};
MATCH_FUNC(0x52CF70)
U_52CF70::~U_52CF70()
{
    field_0c->cells_90->M_45DAB0(this);
    if (f249) {
        field_0c->obs_94->M_436FC0(this);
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
    M_531050();
    if (f1e8) {
        f1e8->Delete(1);
        f1e8 = 0;
    }
    if (f1dc) {
        sub_5F90B0(f1dc);
        f1dc = 0;
    }
    if (f214) {
        if (field_0c->world_8c->group_2a0 && field_0c->world_8c->group_2a0->M_499E40(field_04) == (C_vt627428*)this)
            field_0c->world_8c->group_2a0->M_499DD0(this, 0);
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
class T52D170Call { public: void M_407E30(); };
class T52D170List { public: void Clear_4058C0(); };
MATCH_FUNC(0x52D170)
void C_vt627428::Reset_52D170()
{
    if (field_1B8)
        ((T52D170List*)field_1B8)->Clear_4058C0();
    if (field_1BC)
        ((T52D170List*)field_1BC)->Clear_4058C0();
    M_531050();
    if (acts_1E8)
        acts_1E8->Clear_4058C0();
    if (id_1DC) {
        sub_5F90B0(id_1DC);
        id_1DC = 0;
        field_1E0 = 0;
        field_1E2 = 0;
        field_1E4 = 0;
        field_1E6 = 1;
        field_1EC = 0;
        field_1ED = 0;
        field_1EE = -1;
    }
    if (field_214) {
        if (((T52CF70World*)owner_0C->map_8c)->group_2a0
            && ((T52CF70World*)owner_0C->map_8c)->group_2a0->M_499E40(field_04) == this)
            ((T52CF70World*)owner_0C->map_8c)->group_2a0->M_499DD0(this, 0);
        field_214 = 0;
    }
    if ((((T52CF70Kind*)field_08)->f10 == 0x165 && !((T52CF70World*)owner_0C->map_8c)->f29)
        || (((T52CF70Kind*)field_08)->f10 == 0x32 && !((T52CF70World*)owner_0C->map_8c)->f29
            && ((T52D170Map*)((T52CF70World*)owner_0C->map_8c)->map_34)->M_481740((int)x_38, (int)y_3c) != 8))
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
    ((T52D170Call*)this)->M_407E30();
}
#endif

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
void C_vt627428::M_531120()
{
    short a, c, b;
    if (!field_1E6 || !field_1E2)
        return;
    if (((Vt531120*)this)->Vt_36c(&a, &b, &c, 0, 0)) {
        if ((a == 0x66 && !owner_0C->F_48F970()) || a == 0x67 || a == 0x7b || a == 0x7c || a == 0x7d) {
            field_1ED = 1;
            return;
        }
    }
    field_1ED = 0;
    if (acts_1E8->f8 == 0) {
        float r = owner_0C->M_5A5AD0(*id_1DC);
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
                M_531050();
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
            acts_1E8->M_405F00(n);
    }
    char s = acts_1E8->State_10();
    if (s == 3 || s == 2 || s == 1) {
        acts_1E8->Hook_405FD0();
        M_530FA0();
    }
}

MATCH_FUNC(0x531B00)
int C_vt627428::Diff_531B00()
{
    if (field_24 == 0)
        return 0;
    return ((S531B00Node*)field_24)->field_4 - field_1F8;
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
    int* v2 = (int*)this->field_08;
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
    int v = ((S535EC0Sub*)field_08)->field_16;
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
class T530A20List { public: void Clear_4058C0(); void M_405F00(void* a); };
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
        ((T530A20List*)field_1BC)->M_405F00(a);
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
    int M_54AFA0(short* b, short* c, int d, int e);
    int M_547130(short* b, short* c, int d, int e);
    void M_545000(short* c);
    void M_548550(short* c);
    void M_548550_alias(short* c);   // identical callee; case 0x7d keeps its own body
};
class T406170 {
public:
    Obj406170* M_406170();
    void M_4060F0();
    void M_4058C0();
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
    char pad_1a4[0x1a8 - 0x1a4];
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
bool C_vt627428::M_5353E0()
{
    if (!Less_52AE20())
        return 0;
    if (field_4C == 9) {
        Master627428* m = (Master627428*)field_08;
        if (m->kind_4 != 0x50) {
            int n = 0;
            if (field_24)
                n = *(int*)((char*)field_24 + 4);
            int c = (int)(n + field_44);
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
void C_vt627428::M_535440(C_vt627428* o, int a2)
{
    Base_435A50(o, a2);
    if (field_20 == o && ((Master627428*)o->field_08)->kind_4 == 0x50)
        ((Vt627428G*)o)->Vis_F0(owner_0C, 0, 5, 0);
}

MATCH_FUNC(0x535480)
void C_vt627428::M_535480()
{
    C_vt627428* g = field_20;
    if (!g)
        return;
    ((Vt627428G*)g)->Ungarrison_EC(this);
    if (field_20 == g)
        return;
    if (((Master627428*)g->field_08)->kind_4 == 0x50)
        ((Vt627428G*)g)->Unvis_F4(owner_0C, 0, 5, 0);
    if (field_20 != g)
        field_180 = 0;
}

// 0x530360 — count a1: class-4 adds +0x1C0, kind-0x46 with +0x180 adds
// +0x1F8, class-0x2A with the owner busy flag adds +0x1F0 and +1.0 to the
// resource's +0x1C float.
class T537510Call { public: void M_537510(C_vt627428* a1); };
MATCH_FUNC(0x530360)
void C_vt627428::M_530360(C_vt627428* a1)
{
    ((T537510Call*)this)->M_537510(a1);
    if (((Master627428*)a1->field_08)->class_16 == 4)
        field_1C0++;
    if (((Master627428*)a1->field_08)->kind_4 == 0x46 && a1->field_180 != 0)
        field_1F8++;
    if (((Master627428*)a1->field_08)->class_16 == 0x2a) {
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
short C_vt627428::M_530F40(int a1)
{
    short count = field_1E2;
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
class T537590Call { public: void M_537590(C_vt627428* a1); };
MATCH_FUNC(0x5303E0)
void C_vt627428::M_5303E0(C_vt627428* a1)
{
    ((T537590Call*)this)->M_537590(a1);
    if (((Master627428*)a1->field_08)->class_16 == 4)
        field_1C0--;
    if (((Master627428*)a1->field_08)->kind_4 == 0x46 && a1->field_180 != 0)
        field_1F8--;
    if (((Master627428*)a1->field_08)->class_16 == 0x2a) {
        Owner531120* o = (Owner531120*)owner_0C;
        if (o->fA1) {
            field_1F0--;
            float t = o->res_a8->f[0x1c / 4];
            t -= g_61c598;
            o->res_a8->f[0x1c / 4] = t;
        }
    }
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
void C_vt627428::M_530FA0()
{
    if (field_1E2 == 0)
        return;
    ((Owner531120*)owner_0C)->Vt_78(
        0x50, -((Owner531120*)owner_0C)->M_5A5AD0(((P530FA0*)id_1DC)->type), 0);
    ((P530FA0*)id_1DC)->amount--;
    unsigned char change = *(unsigned char*)((char*)this + 0x1EC);
    *(short*)((char*)this + 0x1E4) -= 1;
    change++;
    *(unsigned char*)((char*)this + 0x1EC) = change;
    if (((P530FA0*)id_1DC)->amount > 0)
        return;
    field_1E2--;
    for (int i = 0; i < field_1E2; i++) {
        ((P530FA0*)id_1DC)[i].type = ((P530FA0*)id_1DC)[i + 1].type;
        ((P530FA0*)id_1DC)[i].amount = ((P530FA0*)id_1DC)[i + 1].amount;
    }
}

// 0x531050 — drain the carried list: for each {type, amount} entry call the
// owner's 59FA00 `amount` times, notify Vt_78(0x50, -value*amount, 0), then
// clear the stance notify, the acts list, count/total, and bump the change
// counter.
class T531050Owner { public: void M_59FA00(int type); };
class T531050Acts { public: void Clear_4058C0(); };
MATCH_FUNC(0x531050)
void C_vt627428::M_531050()
{
    for (int i = 0; i < field_1E2; i++) {
        int type = ((P530FA0*)id_1DC)[i].type;
        int amount = ((P530FA0*)id_1DC)[i].amount;
        if (amount > 0) {
            for (int n = amount; n != 0; n--)
                ((T531050Owner*)owner_0C)->M_59FA00(type);
        }
        ((Owner531120*)owner_0C)->Vt_78(0x50,
            -((Owner531120*)owner_0C)->M_5A5AD0(type) * amount, 0);
    }
    if (field_1EE != -1) {
        g_6645c4->Notify_40(0x7d, ((Owner531120*)owner_0C)->id_9c, field_1EE, 0, 0);
        field_1EE = -1;
    }
    field_1E2 = 0;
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
class T530CA0Owner { public: void M_59FA00(short type); };
MATCH_FUNC(0x530CA0)
void C_vt627428::M_530CA0(short type, short amt)
{
    short count = field_1E2;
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
            ((T530CA0Owner*)owner_0C)->M_59FA00(type);
    }
    ((Owner531120*)owner_0C)->Vt_78(0x50,
        -(((Owner531120*)owner_0C)->M_5A5AD0(type) * n), 0);
    ((P530FA0*)id_1DC)[i].amount -= amt;
    unsigned char change = *(unsigned char*)((char*)this + 0x1EC);
    *(short*)((char*)this + 0x1E4) -= amt;
    change++;
    *(unsigned char*)((char*)this + 0x1EC) = change;
    if (((P530FA0*)id_1DC)[i].amount > 0)
        return;
    field_1E2--;
    for (short k = i; k < field_1E2; k++) {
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
void C_vt627428::M_530E00(int index)
{
    short count = field_1E2;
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
    ((T530CA0Owner*)owner_0C)->M_59FA00(type);
    ((Owner531120*)owner_0C)->Vt_78(0x50, -((Owner531120*)owner_0C)->M_5A5AD0(type), 0);
    ((P530FA0*)id_1DC)[j].amount--;
    unsigned char change = *(unsigned char*)((char*)this + 0x1EC);
    *(short*)((char*)this + 0x1E4) -= 1;
    change++;
    *(unsigned char*)((char*)this + 0x1EC) = change;
    if (((P530FA0*)id_1DC)[j].amount <= 0) {
        field_1E2--;
        for (short m = j; m < field_1E2; m++) {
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
class T52A9E0Call { public: void M_52A9E0(); };
MATCH_FUNC(0x537DB0)
void C_vt627428::M_537DB0()
{
    short cls = ((Master627428*)field_08)->class_16;
    if (cls == 0x2a)
        return;
    if (cls == 0x3a && field_44 > g_61C584)
        return;
    ((T52A9E0Call*)this)->M_52A9E0();
}

MATCH_FUNC(0x52C190)
void C_vt627428::M_52C190(unsigned char v)
{
    if (field_49 == v)
        return;
    if (v == 0) {
        if (field_4B) {
            field_49 = 0;
            field_4B = 0;
            return;
        }
        owner_0C->Vt_114(this, field_49, field_4A, field_58);
        field_49 = 0;
        field_58 = owner_0C->Vt_110(this, 0, field_4A);
        return;
    }
    field_4B = 1;
    field_49 = v;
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
struct Map52F480 { int M_45DA00(void* o, int* cell); void M_45DAB0(void* o); };
struct World52F510 { char pad_00[0x10]; int time_10; };
struct Own52F480 { char pad_00[0x74]; Kind52F480** kinds_74; char pad_78[0x8c - 0x78]; World52F510* world_8c; Map52F480* map_90; };
class Obs52F480 { public: void M_49B660(void* o); void M_49BBB0(void* o); };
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
    float x_38;                   // +0x38
    float y_3c;                   // +0x3C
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
    int x = (int)x_38;
    int y = (int)y_3c;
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
        M6213Unit* o = map->Nearest_4829F0((M6213List*)&map->rows[ny][nx], ((Master627428*)field_08)->f10, -1.0f, -1.0f, 0, 0, 0);
        if (!o) {
            Master627428* m = (Master627428*)field_08;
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
    if (!field_10)
        return;
    Neighbours_52F030(n);
    if (((Master627428*)field_08)->class_16 != 0x27) {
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
void C_vt627428::M_52F300()
{
    char f = field_34;
    field_1A4 = 1;
    field_1B4 = f;
    M_52F320();
}

// 0x52F320 — cancel/destroy before completion: refund the cost resources
// (the not-yet-built fraction of an unfinished object, everything for a
// +0x21D object with hp), drop attached state, zero hp, an unfinished
// +0x21D object removes itself (slot +0x70), then notify the owner (+0x160).
// WIP: only block layout: the original places the `frac = 0` path out of line
// (after the +0x21D block, jumping back); ours stores 0 up front. Tried
// if/else, inverted condition, goto into the refund loop.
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
WIP_FUNC(0x52F320)
void C_vt627428::Cancel_52F320()
{
    float frac;
    M_52C190(0);
    if (field_36 & 1)
        owner_0C->M_4AD860(this);
    frac = 0.0f;
    if ((unsigned char)field_48 < 2 && hp_30 >= 1.0f) {
        float t = (float)((Master627428*)field_08)->f17e;
        frac = (t - field_218) / t;
        if (frac > 1.0f)
            frac = 1.0f;
    }
    if (field_21D && hp_30 > 0.0f)
        frac = 1.0f;
    if (frac > 0.0f) {
        for (int i = 0; i < 3; i++) {
            short type = ((Master627428*)field_08)->cost[i].type;
            if (type >= 0 && ((Master627428*)field_08)->cost[i].flag)
                owner_0C->Vt_78(type, ((Master627428*)field_08)->cost[i].amount * frac, 0);
        }
    }
    if (field_249)
        M_532C60(0);
    hp_30 = 0.0f;
    if ((unsigned char)field_48 < 2 && field_21D)
        ((Vt52F320Self*)this)->Remove_70();
    ((Vt52F320Owner*)owner_0C)->Notify_160(6, -1, 0, x_38, y_3c, field_24C, -1);
}

MATCH_FUNC(0x52F480)
void C_vt627428_52F480::Found_52F480()
{
    if (!field_195 && field_218 == g_61C584 && !field_21d) {
        Log_168(&g_655c58);
        g_66db74->M_49BBB0(this);
        field_08 = field_08->Clone_20();
        field_195 = 1;
        field_08->f3c = 0;
        field_08->f93 = 0;
        field_0c->map_90->M_45DAB0(this);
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
            int y = (int)y_3c;
            int x = (int)x_38;
            field_254 = field_0c->map_90->M_45DA00(this, &g_77227c[y][x]);
        }
        g_66db74->M_49B660(this);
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
    if (field_48 || hp_30 < g_61c598)
        return 1;
    if (field_21D) {
        M_52F510();
        M_531960();
    }
    Master627428* m = (Master627428*)field_08;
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
            o->M_54AFA0(b, c, 0, 0);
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
        if (((Master627428*)field_08)->f10 == 0x52)
            a4->f1674->M_5397F0(7, (float)n, 0, 0);
        if (((Master627428*)field_08)->f10 == 0x114)
            a4->f1674->M_5397F0(5, (float)owner_0C->id_9c, 0, 0);
        if (!field_1c4) {
            short id = ((Master627428*)field_08)->f10;
            if (id != 0x48 && id != 0x75 && id != 0x9b) {
                float sum = g_61C584;
                for (int i = 0; i < 3; i++) {
                    if (((Master627428*)field_08)->cost[i].type >= 0 && ((Master627428*)field_08)->cost[i].flag == 1)
                        sum += ((Master627428*)field_08)->cost[i].amount;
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
                    if (!IS_SET_52F8A0(((Master627428*)field_08)->f10)) a4->Vt_78(a, 1.0f, 0); \
                    else a4->Vt_78(b, 1.0f, 0); \
                    break;
                C1(1, 0x76, 0x45) C1(2, 0x77, 0x46) C1(3, 0x78, 0x47) C1(4, 0x79, 0x48)
                C1(5, 0x7a, 0x49) C1(6, 0x7b, 0x4a) C1(7, 0x7c, 0x4b) C1(8, 0x7d, 0x4c)
#undef C1
                }
                switch (a4->id_9c) {
#define C2(k, a, b) case k: \
                    if (!IS_SET_52F8A0(((Master627428*)field_08)->f10)) owner_0C->Vt_78(a, 1.0f, 0); \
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
                    if (!IS_SET_52F8A0(((Master627428*)field_08)->f10)) a4->Vt_78(a, sum, 0); \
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
    void M_481BA0(int a, int b, int x0, int y0, int x1, int y1, char terrain, int c, int d);
    C_vt627428* Get_5EA420(int id);
    int M_5CE6E0(int player, int type, int a3, int a4);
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
class T534700Call { public: float M_534700(C_vt627428* a1); };
MATCH_FUNC(0x531400)
float C_vt627428::M_531400(C_vt627428* a1)
{
    float t = ((T534700Call*)this)->M_534700(a1);
    if (field_1F4 > 0)
        t *= g_623e70;
    else if (field_1F0 > 0)
        t *= g_621494;
    if (((Master627428*)a1->field_08)->kind_4 == 0x50) {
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
WIP_FUNC(0x534E10)
char C_vt627428::M_534E10(C_vt627428* a1, int a2, int a3, int a4, int a5, float a6)
{
    if (!a1)
        return false;
    if (g_6645c4->field_9DC != 0) {
        if (((Master627428*)field_08)->f10 == 0x7a ||
            ((Master627428*)field_08)->f10 == 0x7b) {
            ((Vt531120*)this)->V170(field_04, field_04, 0x200, 0x258, a1->field_04, 0);
            ((Vt531120*)a1)->V74();
            return true;
        }
    }
    if (((Master627428*)field_08)->field_138 > g_61C584 &&
        ((Master627428*)field_08)->field_134 < g_627c00) {
        ((Vt531120*)this)->V330(a3, a4, a5, a2, a1, 0);
        ((Vt531120*)this)->V170(field_04, field_04, 0x200, 0x258, a1->field_04, 0);
        int n = Rand_5FCA45() * 100;
        int q = n / 32767;
        if (q <= ((Master627428*)field_08)->field_146) {
            float f = ((Vt531120*)this)->V10C(a1);
            void* own = owner_0C;
            Master627428* g = (Master627428*)field_08;
            float r = f * a6;
            ((Vt531120*)a1)->V78(g->field_128, g->field_12c, r, own, a2, 1);
        }
        return true;
    }
    char res = ((T4354E0*)this)->M_4354E0(a1, a2, a3, a4, a5, a6);
    if (a1->hp_30 < g_61c598 && ((Master627428*)field_08)->f10 == 0x2a)
        ((Vt531120*)a1)->V8C(0.0f, 0, 1);
    return res;
}

// 0x534770 — spawn (vtable +0x334): units with a +0x198 batch size emit
// up to that many (minus the +0x19C pending count) through 0x534C10, each at
// a random offset in the master's +0x19C/+0x1A0 box; the first spawn of a
// batch (or no batch) then goes through base 0x435170.
// WIP: logic/branches match; register roles differ: original keeps the batch
// max then n in ebx, count in eax and a late-pushed ebp loop counter; ours
// caches a4 in ebx and n/count in ebp (tried separate count/i, float a4).
WIP_FUNC(0x534770)
char C_vt627428::Spawn_534770(float x, float y, float z, int a4)
{
    char first = 0;
    Master627428* m = (Master627428*)field_08;
    if (m->f144 < 0 && (m->f1a8 < 0 || m->f1a8 >= owner_0C->f70))
        return 0;
    unsigned char max = m->f198;
    if (max) {
        int n = (int)*(float*)&field_198;
        if (!field_19C)
            first = 1;
        if (n > max)
            n = max;
        n -= (unsigned char)field_19C;
        int count;
        int k;
        if (m->class_16 != 0xd) {
            if (m->f19c <= 0.0f && m->f1a0 <= 0.0f)
                k = 1;
            else
                k = rand() * 2 / 0x7fff + 1;
            if (k < n) {
                field_168 = 0.05f;
                field_19C += k;
                count = k;
                goto SPAWN;
            }
        }
        count = n;
        field_19C = 0;
    SPAWN:
        if (first)
            count--;
        for (; count > 0; count--) {
            m = (Master627428*)field_08;
            float dx = rand() * m->f19c * 3.0518509e-05f - m->f19c * 0.5f;
            m = (Master627428*)field_08;
            float dy = rand() * m->f1a0 * 3.0518509e-05f - m->f1a0 * 0.5f;
            sub_534C10(x, y, z, a4, dx, dy, 0, 0);
        }
        if (!first)
            return 0;
    }
    if (((Master627428*)field_08)->f144 >= 0)
        return Base_435170(x, y, z, a4);
    return 0;
}

// 0x534580 — change owner (C_vt627844 slot +0x4C): recolour the attached
// sprites, leave the old owner's tables, rejoin the new owner's, refresh the
// master copy fields and announce order 0x20B. Class 1 relays to 0x408960.
class T419700AI { public: void M_419700(int a); };
MATCH_FUNC(0x534580)
void C_vt627428::SetOwner_534580(Owner531120* p)
{
    if (field_04 >= 0) {
        for (int i = 0; i < 9; i++)
            if (field_138[i])
                field_138[i]->color_5 = (unsigned char)p->id_9c;
    }
    if (((Master627428*)field_08)->class_16 == 1) {
        Base_408960(p);
        return;
    }
    if (!p->types_74[((Master627428*)field_08)->f10])
        return;
    if (field_36 & 1)
        owner_0C->M_4AD860(this);
    M_527680();
    owner_0C->Vt_114(this, field_49, field_4A, field_58);
    field_58 = p->Vt_110(this, field_49, field_4A);
    if (field_48 == 2)
        ((Vt627428G*)this)->Unvis_F4(owner_0C, 0, -1, 0);
    sub_532F10(this, -1.0f);
    owner_0C = p;
    sub_532F10(this, 1.0f);
    if (M_537C50()) {
        ((Master627428*)field_08)->f6d = p->types_74[((Master627428*)field_08)->f10]->f6d;
        if (((Master627428*)field_08)->f10 == 0x252)
            ((Master627428*)field_08)->f2c = p->types_74[0x252]->f2c;
    }
    if (field_48 == 2)
        ((Vt627428G*)this)->Vis_F0(owner_0C, 0, -1, 0);
    M_5275B0();
    if (field_6C)
        ((T419700AI*)field_6C)->M_419700(((Owner531120*)owner_0C)->map_8c->f10);
    ((Vt531120*)this)->V170(field_04, field_04, 0x20b, p->id_9c, 0, 0);
}

// 0x534700 — travel factor: 1.25 when the +0x368 slot accepts a1, else 0.75
// when this's +0x40 is below a1's, else 1.0; doubled when the master is kind 3
// and the +0x130 action list has code 0x85.
MATCH_FUNC(0x534700)
float C_vt627428::M_534700(C_vt627428* a1)
{
    float v = 1.0f;
    if (((Vt531120*)this)->Vt_368(a1))
        v = 1.25f;
    else if (field_40 < a1->field_40)
        v = 0.75f;
    if (((Master627428*)field_08)->f1b0 == 3 && M_537770())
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
    float hp_30;                  // +0x30 hit points
    char pad_34[0x38 - 0x34];
    float x_38;                   // +0x38
    float y_3c;                   // +0x3C
    float f_40;                   // +0x40
};
struct S534940Obj { char pad_00[0x44]; float f44; };

class T434FB0Obj {
public:
    void M_487C50(int a2, S534940Target* target, float d, int counter);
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
    Master627428* m = (Master627428*)field_08;
    short w = m->f144;
    if (w >= 0) {
        float c = cos(field_b8);
        float s = sin(field_b8);
        float x = (-s) * m->f14c + c * m->f150 + x_38;
        float y = s * m->f150 + c * m->f14c + y_3c;
        float z = m->f154 + field_40;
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
        ((T434FB0Obj*)ob)->M_487C50(a2, target, d, field_164);
        if (((Master627428*)field_08)->f10 != 0x49
            && ((Master627428*)field_08)->f10 != 0x22f)
            ((Vt531120*)this)->V170(field_04, field_04, 0x200, 0x258, target->field_04, 0);
        if (((Master627428*)field_08)->field_134 > g_61c598) {
            if (target->owner_0C->F_48F970() == 1) {
                short maxhp = ((Master627428*)target->field_08)->hp_2a;
                ((Vt531120*)target)->V170(field_04, target->field_04, 0x20f, field_04,
                                          (int)target->hp_30, maxhp);
                return true;
            }
        }
    } else {
        ((Vt531120*)this)->V_33C(target, a2, x_38, y_3c, field_40, 1.0f);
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
WIP_FUNC(0x534940)
bool C_vt627428::M_534940(S534940Target* target, int a2)
{
    int n = 0;
    char changed = 0;
    unsigned char tb;
    int t, k, d;
    S534940Target* const tg = target;
    if (tg) {
        if (((Master627428*)field_08)->f10 == 0x20f
            || ((Master627428*)field_08)->f10 == 0x210
            || ((Master627428*)field_08)->f10 == 0x2c2) {
            if (field_48 == 2) {
                ((Owner531120*)owner_0C)->Vt_A4(0x70, x_38, y_3c, field_40, 0);
                ((Vt531120*)this)->V74();
                goto fail;
            }
        }
        if (((Master627428*)field_08)->f144 < 0) {
            int v = ((Master627428*)field_08)->f1a8;
            if (v < 0 || v >= ((Owner531120*)owner_0C)->f70)
                return sub_434FB0(tg, a2);
        }
        unsigned char mb = ((Master627428*)field_08)->f198;
        if (mb == 0) {
            changed = 1;
            goto gate;
        }
        t = sub_5FCA14(*(float*)&field_198);
        tb = field_19C;
        if (tb == 0)
            changed = 1;
        k = t;
        if (k > (int)mb)
            k = (int)mb;
        d = k - (int)tb;
        if (((Master627428*)field_08)->class_16 != 0xd) {
            int r;
            if (((Master627428*)field_08)->f19c > g_61c584
                || ((Master627428*)field_08)->f1a0 > g_61c584)
                r = sub_5FCA45() * 2 / 32767 + 1;
            else
                r = 1;
            k = r;
            if (k < d)
                goto lower;
        }
        k = d;
        field_19C = 0;
        if (((Master627428*)field_08)->f10 == 0x49
            || ((Master627428*)field_08)->f10 == 0x22f)
            ((Vt531120*)this)->V170(field_04, field_04, 0x200, 0x258, -1, 0);
        goto after_n;
lower:
        field_168 = 0.05f;
        field_19C = (char)(field_19C + (char)k);
after_n:
        n = k;
        if (changed) {
            k--;
            n = k;
        }
gate:
        if (((Master627428*)field_08)->f144 >= 0 || n > 0) {
            Owner531120* o = (Owner531120*)tg->owner_0C;
            if (o->id_9c > 0) {
                S534940Obj* ob = (S534940Obj*)o->Vt_A4(0x70, tg->x_38, tg->y_3c, tg->f_40, 0);
                if (ob && ((Master627428*)field_08)->class_16 == 0x36)
                    ob->f44 = ob->f44 + ob->f44;
            }
            if (n > 0) {
                do {
                    int r1 = sub_5FCA45();
                    float fa = (float)((float)r1 * ((Master627428*)field_08)->f19c * g_61cca0
                                       - ((Master627428*)field_08)->f19c * g_61c588);
                    int r2 = sub_5FCA45();
                    float fb = (float)((float)r2 * ((Master627428*)field_08)->f1a0 * g_61cca0
                                       - ((Master627428*)field_08)->f1a0 * g_61c588);
                    S534940Gfx* g = (S534940Gfx*)tg->field_08;
                    float f3 = g->f3c * g_61c588 + tg->f_40;
                    sub_534C10(tg->x_38, tg->y_3c, f3, a2, fa, fb, 0, tg);
                    k--;
                } while (k != 0);
            }
        }
        if (changed && ((Master627428*)field_08)->f144 >= 0)
            return sub_434FB0(tg, a2);
    }
fail:
    return false;
}

// kind 4 and report the last one's +2 value as the out a, else the +0x120 byte;
// the out b is the master's +0x15C word.
// WIP plateau: a sits in edi (ours) vs esi (original), and the loop bound temp
// in esi vs edi; original saves edi inside the loop, ours at entry (112 vs 104).
// Tried nested guards, i declared before/inside, a[0] vs *a, local ptr copy,
// swapped param order; VC6 keeps the swap (register-allocation only).
WIP_FUNC(0x534FB0)
void C_vt627428::M_534FB0(short* a, short* b)
{
    *a = (short)((Master627428*)field_08)->b_120;
    if (((Master627428*)field_08)->arr_124 != 0) {
        int i = 0;
        if (((Master627428*)field_08)->n_122 > 0) {
            for (; i < ((Master627428*)field_08)->n_122; i++) {
                R534FB0* r = ((Master627428*)field_08)->arr_124;
                if (r[i].kind_0 == 4)
                    *a = r[i].value_2;
            }
        }
    }
    *b = ((Master627428*)field_08)->w_15c;
}

// 0x535020 — vtable +0x35C: sibling of 534FB0 for kind 3; the out a starts at
// -1 and falls back to the master's +0x120 byte when no record matched; the
// out b is the master's +0x184 word.
// WIP plateau: same a/edi-vs-esi + bound esi-vs-edi swap as 534FB0 (128 vs 115);
// same variants tried, VC6 keeps ours.
WIP_FUNC(0x535020)
void C_vt627428::M_535020(short* a, short* b)
{
    *a = -1;
    if (((Master627428*)field_08)->arr_124 != 0) {
        int i = 0;
        if (((Master627428*)field_08)->n_122 > 0) {
            for (; i < ((Master627428*)field_08)->n_122; i++) {
                R534FB0* r = ((Master627428*)field_08)->arr_124;
                if (r[i].kind_0 == 3)
                    *a = r[i].value_2;
            }
        }
    }
    if (*a == -1)
        *a = (short)((Master627428*)field_08)->b_120;
    *b = ((Master627428*)field_08)->w_184;
}

MATCH_FUNC(0x531550)
void C_vt627428::M_531550(char terrain)
{
    Map531550* map = ((World531550*)owner_0C->map_8c)->map_34;
    Master627428* m = (Master627428*)field_08;
    float rx = m->rx_64;
    float ry = m->ry_68;
    int x0 = (int)(x_38 - rx);
    int y0 = (int)(y_3c - ry);
    int x1 = (int)(x_38 + rx - g_61deb0);
    int y1 = (int)(y_3c + ry - g_61deb0);
    sub_5CF9B0(&x0, &y0, &x1, &y1, 0, 0, map->width_8 - 1, map->height_c - 1);
    int changed = 0;
    int count = 0;
    int ex[4];
    int ey[4];
    if (((Master627428*)field_08)->f10 == 0x6d) {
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
        map->M_481BA0(0, 0, x0, y0, x1, y1, terrain, 0, 0);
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
    int m = ((Master627428*)field_08)->f198;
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
    short c = ((Master627428*)field_08)->f10;
    if (c == 0x32 || c == 0xc7 || c == 0x114)
        return;
    Base_434BC0();
    if (field_1BC->M_406170()) {
        field_1BC->M_4060F0();
        field_1BC->M_4058C0();
        return;
    }
    M_531050();
}

MATCH_FUNC(0x5317D0)
void C_vt627428::Vt_5317D0(int a1, int a2, int a3, int a4)
{
    if (field_48 || field_218 != g_61C584
        || (owner_0C->Vt_1c(((Owner531120*)g_6645c4->M_41F840())->id_9c)
            && ((Owner531120*)g_6645c4->M_41F840())->Vt_1c(owner_0C->id_9c))) {
        M_531720();
        Base_5276E0(a1, a2, a3, a4);
    }
}

class T5278Base {
public:
    void M_5278A0(int a1, int a2, int a3, int a4);
    void M_527940(int a1, int a2, int a3);
};

MATCH_FUNC(0x531860)
void C_vt627428::M_531860(int a1, int a2, int a3, int a4)
{
    if (field_48 || field_218 != g_61C584
        || (owner_0C->Vt_1c(((Owner531120*)g_6645c4->M_41F840())->id_9c)
            && ((Owner531120*)g_6645c4->M_41F840())->Vt_1c(owner_0C->id_9c)))
        ((T5278Base*)this)->M_5278A0(a1, a2, a3, a4);
}

MATCH_FUNC(0x5318E0)
void C_vt627428::M_5318E0(int a1, int a2, int a3)
{
    if (field_48 || field_218 != g_61C584
        || (owner_0C->Vt_1c(((Owner531120*)g_6645c4->M_41F840())->id_9c)
            && ((Owner531120*)g_6645c4->M_41F840())->Vt_1c(owner_0C->id_9c)))
        ((T5278Base*)this)->M_527940(a1, a2, a3);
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
        field_114 = ((W531BC0*)g_6645c4)->f41c->f10;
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
    float x_38;                   // +0x38
    float y_3c;                   // +0x3C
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
    if (((M531BF0*)field_08)->f1fa == -1)
        return;
    if (field_48 != 2)
        return;
    if (field_240 == 1) {
        *(V3_531BF0*)&field_224[0] = ((U531BF0*)table[0])->Pos_23C();
        *(V3_531BF0*)&field_224[3] = ((U531BF0*)table[1])->Pos_23C();
        field_240 = 0;
    }
    if (field_23C == 1 && ((M531BF0*)field_08)->f3c > g_61d998)
        return;
    int allied, count;
    Scan_531D80(g_7408fc, &count, 0x19, &allied);
    if (((M531BF0*)field_08)->f3c > g_61d998 && allied > 0 && field_23C == 0) {
        ((T531BF0Owner*)owner_0C)->Vt_148(field_04);
        *(float*)&field_244 = 0;
        return;
    }
    if (((M531BF0*)field_08)->f3c < g_61d998 && count == 0) {
        if (*(float*)&field_244 > g_61C584) {
            T531BF0Owner* o = (T531BF0Owner*)owner_0C;
            *(float*)&field_244 -= o->map_8c->dt_a8;
            if (*(float*)&field_244 < g_61C584) {
                *(float*)&field_244 = 0;
                o->Vt_144(field_04);
            }
        } else {
            *(float*)&field_244 = 0.5f;
        }
    }
}

MATCH_FUNC(0x531D80)
void C_vt627428::Scan_531D80(int* ids, int* count, int max, int* allied)
{
    g_7408ec[0] = field_04;
    g_7408ec[1] = ((U531BF0*)table[0])->id_04;
    g_7408ec[2] = ((U531BF0*)table[1])->id_04;
    ((T531D80Obs*)g_66db74)->SetSkip_49C270(1, g_7408ec, 3);
    ((T531D80Obs*)g_66db74)->Set_49C2F0(1, 0.4f);
    int n;
    H531D80* hits[10];
    ((T531D80Obs*)g_66db74)->Scan_49CF60(((U531BF0*)table[0])->x_38, ((U531BF0*)table[0])->y_3c,
        ((U531BF0*)table[1])->x_38, ((U531BF0*)table[1])->y_3c, 0x10, &n, hits, 10, -2, 0, 0);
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
int C_vt627428::Vt_532FB0(int a1, int a2, int a3, int a4, int a5)
{
    field_6C = 0;
    field_1A0 = 0;
    field_1A4 = 0;
    field_1A8 = 0;
    Base_434970(a1, a2, a3, a4, a5);
    if (owner_0C->id_9c == 0) {
        short k = ((Master627428*)field_08)->class_16;
        if (k != 0x28 && k != 0x2a && k != 0x3a && k != 0xe && k != 0xb && k != 1
            && k != 0x26 && k != 0x29 && k != 9 && k != 10)
            field_16C = 1;
    }
    field_4E = 0x46;
    field_180 = 0;
    ((Vt531120*)this)->Vt_374();
    field_195 = 0;
    field_198 = *(int*)((char*)field_08 + 0x194);
    field_19C = 0;
    field_19D = 0;
    sub_532F10(this, 1.0f);
    short k2 = ((Master627428*)field_08)->class_16;
    if (k2 == 0x12 || k2 == 0x35) {
        field_44 = 100.0f;
        field_4C = 0x22;
    }
    for (int i = 0; i < 3; i++)
        (&field_170)[i] = 0.0f;
    field_17C = (short)(owner_0C->res_a8->f[0x104 / 4] * 1000.0f);
    field_18C = -1.0f;
    field_190 = -1.0f;
    field_184 = 0;
    field_188 = -1;
    if (((Master627428*)field_08)->kind_4 != 0x50) {
        Master627428* m = (Master627428*)field_08;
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
    field_6C = 0;
    field_1A4 = 0;
    Load_4349F0(fd, a2);
    field_4E = 0x46;
    field_198 = *(int*)((char*)field_08 + 0x194);
    if (g_6611fc >= 9.07f)
        sub_4BE980(fd, &field_19C, 1);
    else
        field_19C = 0;
    if (g_6611fc >= 9.25f)
        sub_4BE980(fd, &field_19D, 1);
    else
        field_19D = 0;
    sub_4BE980(fd, &field_195, 1);
    if (field_195) {
        char type;
        sub_4BE980(fd, &type, 1);
        if (type == 0x46)
            field_08 = new T533170Master70(fd, ((T533170Tables*)owner_0C->map_8c)->t44,
                                           ((T533170Tables*)owner_0C->map_8c)->t3c, 1);
        else if (type == 0x50)
            field_08 = new T533170Master80(fd, ((T533170Tables*)owner_0C->map_8c)->t44,
                                           ((T533170Tables*)owner_0C->map_8c)->t3c, 1);
    }
    if (g_6611fc >= 9.26f) {
        for (int i = 0; i < 6; i++)
            sub_4BE980(fd, (short*)&field_170 + i, 2);
    } else if (g_6611fc >= 9.06f) {
        for (int i = 0; i < 5; i++)
            sub_4BE980(fd, (short*)&field_170 + i, 2);
        ((short*)&field_170)[5] = 0;
    } else {
        for (int i = 0; i < 3; i++)
            ((int*)&field_170)[i] = 0;
    }
    if (g_6611fc >= 9.16f)
        sub_4BE980(fd, &field_17C, 2);
    else
        field_17C = (short)(owner_0C->res_a8->f[0x104 / 4] * 1000.0f);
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
        if (field_6C)
            ((Load6C533170*)field_6C)->Load(fd);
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
        sub_4BE980(fd, &field_1A8, 4);
    else
        field_1A8 = 0;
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
    Base_434B20(fd);
    sub_4BEBD0(fd, &field_19C, 1);
    sub_4BEBD0(fd, &field_19D, 1);
    sub_4BEBD0(fd, &field_195, 1);
    if (field_195)
        ((SaveV08*)field_08)->Save(fd);
    for (int i = 0; i < 6; i++)
        sub_4BEBD0(fd, (short*)&field_170 + i, 2);
    sub_4BEBD0(fd, &field_17C, 2);
    sub_4BEBD0(fd, &field_180, 4);
    sub_4BEBD0(fd, &field_1A0, 4);
    int has;
    if (field_6C) {
        has = 1;
        sub_4BEBD0(fd, &has, 4);
        ((SaveV6C*)field_6C)->Save(fd);
    } else {
        has = 0;
        sub_4BEBD0(fd, &has, 4);
    }
    sub_4BEBD0(fd, &field_184, 1);
    sub_4BEBD0(fd, &field_188, 4);
    sub_4BEBD0(fd, &field_18C, 4);
    sub_4BEBD0(fd, &field_190, 4);
    sub_4BEBD0(fd, &field_1A8, 4);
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
        acts_130->Top_406170()->Retarget_34(target, target->x_38, target->y_3c, target->field_40);
        return 1;
    }
    TKey545850* r = ((Vt531120*)this)->V_320(target, target->x_38, target->y_3c, target->field_40, -1);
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
        acts_130->Top_406170()->Retarget_34(target, target->x_38, target->y_3c, target->field_40);
        return 1;
    }
    TKey545850* r = ((Vt531120*)this)->V_320(target, target->x_38, target->y_3c, target->field_40, -1);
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
        acts_130->Top_406170()->Retarget_34(target, target->x_38, target->y_3c, target->field_40);
        return 1;
    }
    TKey545850* r = ((Vt531120*)this)->V_320(target, target->x_38, target->y_3c, target->field_40, -1);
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
        acts_130->Top_406170()->Retarget_34(target, target->x_38, target->y_3c, target->field_40);
        return 1;
    }
    void* t;
    if (((Master627428*)field_08)->f10c == 1 && (t = owner_0C->types_74[0x9c]) != 0 ||
        ((Master627428*)field_08)->f10c == 2 && (t = owner_0C->types_74[0xde]) != 0)
        ((Vt531120*)this)->V_5C(t);
    TKey545850* r = ((Vt531120*)this)->V_320(target, target->x_38, target->y_3c, target->field_40, 0x6a);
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
        acts_130->Top_406170()->Retarget_34(target, target->x_38, target->y_3c, target->field_40);
        return 1;
    }
    TKey545850* r = ((Vt531120*)this)->V_320(target, target->x_38, target->y_3c, target->field_40, -1);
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
        acts_130->Top_406170()->Retarget_34(target, target->x_38, target->y_3c, target->field_40);
        return 1;
    }
    TKey545850* r = ((Vt531120*)this)->V_320(target, target->x_38, target->y_3c, target->field_40, -1);
    if (!r)
        return 0;
    T54B0F0* task = new T54B0F0((int)this, r, (int)target);
    if (!task)
        return 0;
    acts_130->Clear_4058C0();
    ((Vt531120*)this)->V_318((T548220*)task);
    return 1;
}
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
    Master627428* m = (Master627428*)field_08;
    if (m->f10 != 0x9c && m->f10 != 0xde) {
        void* type;
        if (m->f10c == 1)
            type = owner_0C->types_74[0x9c];
        else
            type = owner_0C->types_74[0xde];
        if (!type)
            return;
        ((Vt531120*)this)->V_5C(type);
        m = (Master627428*)field_08;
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
    if (cur && task == cur && acts_130->Retarget_406140(t, t->x_38, t->y_3c, t->field_40)) {
        kind = acts_130->Top_406170()->Kind_18();
    } else if (task && (cur = acts_130->Make_08(task, t, t->x_38, t->y_3c, t->field_40)) != 0) {
        kind = ((Act627428*)cur)->Kind_18();
        ((Vt531120*)this)->V_318((T548220*)cur);
    } else {
        kind = 0;
    }
    if (field_6C) {
        int a = -1;
        int b = -1;
        if (kind == 0x6a) {
            b = 0x26a;
            a = 0x2ce;
        }
        ((T61CE24AI*)field_6C)->SetA_412BE0(a);
        ((T61CE24AI*)field_6C)->SetB_412BF0(b);
        ((T61CE24AI*)field_6C)->Set_416DA0(t->field_04, ((Master627428*)t->field_08)->class_16,
                                           t->x_38, t->y_3c, t->field_40);
        ((T61CE24AI*)field_6C)->Flush_416ED0();
    }
}

MATCH_FUNC(0x536E80)
void C_vt627428::Work_536E80(C_vt627428* t, unsigned char mode)
{
    if (t == this)
        return;
    TaskList627428* list = ((Master627428*)field_08)->tasks_f8;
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
    if (cur && found == cur && acts_130->Retarget_406140(t, t->x_38, t->y_3c, t->field_40)) {
        acts_130->Top_406170()->Kind_18();
    } else {
    MAKE:
        Act627428* a = acts_130->Make_08(found, t, t->x_38, t->y_3c, t->field_40);
        if (a) {
            a->Kind_18();
            ((Vt531120*)this)->V_318((T548220*)a);
        }
    }
    if (field_6C) {
        ((T61CE24AI*)field_6C)->SetA_412BE0(-1);
        ((T61CE24AI*)field_6C)->SetB_412BF0(-1);
        ((T61CE24AI*)field_6C)->Set_416DA0(t->field_04, ((Master627428*)t->field_08)->class_16,
                                           t->x_38, t->y_3c, t->field_40);
        ((T61CE24AI*)field_6C)->Flush_416ED0();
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
class VtDC627428 {
public:
    V16_531120(0) V16_531120(1) V16_531120(2)
    VS531120(30) VS531120(31) VS531120(32) VS531120(33) VS531120(34) VS531120(35) VS531120(36)
    virtual char V_DC();                                            // +0xDC
};
WIP_FUNC(0x537330)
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
    if (field_48 == 2 && ((Master627428*)field_08)->class_16 == 0x14 &&
        p->types_74[type]->kind_4 == 0x46) {
        if (owner_0C->map_8c->M_5CE6E0(p->id_9c, type, 3, 0x14) != 1)
            return 0;
        return ((VtDC627428*)this)->V_DC() == 1;
    }
    if (field_48 != 2)
        return 0;
    if (p->types_74[type]->kind_4 != 0x46)
        return 0;
    if (((Master627428*)field_08)->kind_4 != 0x50)
        return 0;
    C_vt627428* t = (C_vt627428*)field_1c4;
    C_vt627428* u = t ? t : this;
    if (!(u->hp_30 > ((Master627428*)u->field_08)->hp_2a * 0.2))
        return 0;
    if (((Master627428*)u->field_08)->b_30 <= 0)
        return 0;
    if (owner_0C->map_8c->M_5CE6E0(p->id_9c, type, 3, 3) != 1)
        return 0;
    unsigned char mask = ((Master627428*)u->field_08)->f200;
    switch (p->types_74[type]->class_16) {
    case 0: case 6: case 44: case 45: case 46: case 50: case 56:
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
        if (((Master627428*)o->field_08)->class_16 != 0x22 || o == last)
            continue;
        last = o;
        if (*(int*)angle == 0xbf800000) {
            *angle = (float)atan2(from->y_3c - y_3c, from->x_38 - x_38);
            if (*angle < 0.0f)
                *angle += g_62117c;
        }
        int k = o->field_35;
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
        acts_130->Top_406170()->Retarget_34(target, target->x_38, target->y_3c, target->field_40);
        return 1;
    }
    TKey545850* r = ((Vt531120*)this)->V_320(target, target->x_38, target->y_3c, target->field_40, -1);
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
    short cls = ((Master627428*)field_08)->class_16;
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
    void M_52A5A0(int a1, char a2);
    void M_52A680(float a1, char a2);
    void M_52A710(float a1, char a2);
};
// WIP: same size/shape; VC6 hoists `mov edx,[esp+4]` before the 0x66 compare
// and pushes that edx, while the original loads inside the branch and
// reloads arg1 into eax. Tried float/int arg, int/float bit forms.
MATCH_FUNC(0x5339E0)
void C_vt627428::M_5339E0(int a1, char a2)
{
    if (a2 == 0x66)
        field_198 = *(volatile int*)&a1;
    ((T5339Call*)this)->M_52A5A0(a1, a2);
}

MATCH_FUNC(0x533A00)
void C_vt627428::M_533A00(float a1, char a2)
{
    if (a2 == 0x66) {
        float* p = (float*)&field_198;
        *p += a1;
    }
    ((T5339Call*)this)->M_52A680(a1, a2);
}

MATCH_FUNC(0x533A30)
void C_vt627428::M_533A30(float a1, char a2)
{
    if (a2 == 0x66) {
        float* p = (float*)&field_198;
        *p *= a1;
    }
    ((T5339Call*)this)->M_52A710(a1, a2);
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
class T5370E0Call { public: void M_5370E0(int a1, int a2); };
class T530460Call { public: void M_530460(AttachUnit627428* p, float a, float b); };
class T41A3F0Call { public: void M_41A3F0(int a1, int a2, int a3); };
class T408200Call { public: void M_408200(int a1, int a2, int a3, int a4); };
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
class T533A80Call { public: void M_533A80(void* src); };
class T52F210Call { public: void M_52F210(int a); };
class T48E940Call { public: void M_48E940(int a1); };

struct Vt1cItem627428 {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06();
    virtual int Vt_1c(int a);                                  // +0x1C
};

// 0x52E380 — vtable +0x2C override: base 0x407FB0, then (game running) remap
// the +0x1C4/+0x1C8[4] table ids via 0x529B40 and re-register the map cell
// (non-class-0x27); finally clear the +0x1B8/+0x1BC/+0x1E8 action lists.
// WIP: register roles only: original this=esi / table pointer=edi, ours swapped.
// Tried: index loop, pointer do-while, count-down loop, inline remap helper, permute.
#include "sim/C_vt627094.hpp"
WIP_FUNC(0x52E380)
void C_vt627428::Vt_52E380()
{
#ifndef MATCHED_NATIVE
    Base_407FB0();
    if (g_6645c4->Get9D8_421790()) {
        if (field_1c4) {
            field_1c4 = ((C_vt627094*)this)->M_529B40(field_1c4 - 1);
            if (((Kind52F480*)field_08)->f16 != 0x27)
                ((Own52F480*)owner_0C)->map_90->M_45DAB0(this);
        }
        for (int i = 0; i < 4; i++) {
            if (table[i])
                table[i] = (int*)((C_vt627094*)this)->M_529B40((int)table[i] - 1);
        }
    }
    ((T4058C0Target*)field_1B8)->Clear_405860();
    ((T4058C0Target*)field_1BC)->Clear_405860();
    ((T4058C0Target*)acts_1E8)->Clear_405860();
#endif
}

// 0x52E420 — vtable +0x24: when +0x249/+0x4B are set, raise the 0x49 flag and
// run the owner's 0x114/0x110 unit notifications, keeping the latter's result.
// Only the first branch is modelled here. Catalog size is 1535 bytes: the
// field_249==0 path jumps past the early ret and resumes at 0x52E47B, so this
// is a >1 KB body — deferred to priority 4.
WIP_FUNC(0x52E420)
bool C_vt627428::Vt_52E420()
{
    if (field_249 && field_4B) {
        field_4B = 0;
        field_49 = 1;
        owner_0C->Vt_114(this, 0, field_4A, field_58);
        field_58 = owner_0C->Vt_110(this, 1, field_4A);
    }
    return 0;
}

// 0x52EFF0 — vtable +0x50: id 0x11 casts the float value to the +0x35 byte,
// otherwise dispatch both args to 0x5339E0.
MATCH_FUNC(0x52EFF0)
void C_vt627428::Vt_52EFF0(float v, char id)
{
    if (id != 0x11) {
        M_5339E0(*(int*)&v, id);
        return;
    }
    field_35 = (char)(int)v;
}

// 0x52F7A0 — percent complete: 100 unless under construction (state 0)
// with a nonzero build time (+0x17E).
MATCH_FUNC(0x52F7A0)
short C_vt627428::M_52F7A0()
{
    if (field_48)
        return 100;
    short t = ((Master627428*)field_08)->f17e;
    if (!t)
        return 100;
    return (short)(field_218 / t * 100.0f);
}

// 0x52F7F0 — vtable +0x60: when the target matches the type's id set the
// +0x40 slot, copy via 0x533A80, then bump 0x52F210 when +0x1C0 is set.
MATCH_FUNC(0x52F7F0)
void C_vt627428::Vt_52F7F0(void* src)
{
    Master627428* m = (Master627428*)field_08;
    if (field_10 == *(void**)((char*)m + 0x1bc)) {
        int a = *(int*)((char*)src + 0x1bc);
        ((Vt627428*)this)->Vt_40(a);
    }
    ((T533A80Call*)this)->M_533A80(src);
    if (((Master627428*)field_08)->field_1c0)
        ((T52F210Call*)this)->M_52F210(1);
}

// 0x52F850 — vtable +0x80: type id 0x46 with a target cycles the target's
// next animation frame through the +0x18 sprite slots, then base 0x48E940.
MATCH_FUNC(0x52F850)
void C_vt627428::Vt_52F850(int a1)
{
    if (((Master627428*)field_08)->f10 == 0x46 && field_10) {
        short n = ((T52F850Sprite*)field_18)->GetNext((T52F850Target*)field_10) + 1;
        if (n >= ((T52F850Target*)field_10)->f5e)
            n = 0;
        ((T52F850Sprite*)field_18)->Set((T52F850Target*)field_10, n);
    }
    ((T48E940Call*)this)->M_48E940(a1);
}

// 0x5306F0 — vtable +0x9C: refresh attached units whose owner is a1.
// WIP: register phase — original keeps a1 in ebp, rebuilds [this+0x24] each
// loop iteration, and uses edx for both vtable loads; ours caches the list in
// ebp and uses eax for the slots. Tried: local list, count-first, pointer bump.
WIP_FUNC(0x5306F0)
void C_vt627428::M_5306F0(int a1, int a2)
{
    ((T5370E0Call*)this)->M_5370E0(a1, a2);
    if ((unsigned char)a2) {
        AttachList627428* list = (AttachList627428*)field_24;
        int n = 0;
        if (list)
            n = list->count_4;
        for (int i = n - 1; i >= 0; i--) {
            AttachUnit627428* p = (AttachUnit627428*)list->array_0[i];
            if (p->f0c->id_9c == a1) {
                ((T530460Call*)this)->M_530460(p, -1.0f, -1.0f);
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
int C_vt627428::M_531B50(int a1)
{
    if (((S535EC0Sub*)field_08)->field_16 == 0x27
        && ((S535EC0Sub*)field_08)->field_1fa != -1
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
    float dx = x - x_38;
    float dy = y - y_3c;
    if (dx < 0.0f)
        dx = -dx;
    if (dy < 0.0f)
        dy = -dy;
    m = (Master627428*)field_08;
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
// the original keeps x_38, y_3c and (ry + py) on the x87 stack, (rx + px) in p's dead
// home, and computes y0 and y1 separately; ours CSEs y0 == y1 and uses memory operands
// (same in the +0.5 ring). (2) `rx * 0.25f + rx + x0` (orig fld rx; fmul .25; fadd rx;
// fadd x0): SP5 folds a*0.25+a to a*1.25 for every spelling tried (literal, / 4.0f,
// 0.25f * r, x0 + rx + rx*.25, an extern 0.25 global -> a*(g+1)); only the inline helper
// with a local keeps the three ops, but adds x0 before rx. (3) register roles: orig p=edi,
// ebx = 0 then ox, ebp = 1 then oy; ours p=ebp, edi = 0.
#include "engine-late/C_vt62D238.hpp"
static inline float Ext_532030(float r) { float q = r * 0.25f; return q + r; }
WIP_FUNC(0x532030)
char C_vt627428::FindSpot_532030(T532C10Proto* p, float* ox, float* oy)
{
    int f0 = 0, f1 = 0, f2 = 0, f3 = 0;
    int cnt;
    Master627428* m = (Master627428*)field_08;
    float rx = m->f34;
    float ry = m->f38;
    float px = p->f34 + p->f34 + 0.1f;
    float py = p->f38 + p->f38 + 0.1f;
    float x0, y0, x1, y1, x2, y2, x3, y3;
    x0 = x_38 - (rx + px);
    y0 = y_3c + (ry + py);
    x1 = x2 = x_38 + (rx + px);
    y1 = y_3c + (ry + py);
    y2 = y3 = y_3c - (ry + py);
    x3 = x_38 - (rx + px);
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
    if (tx == -1.0f && field_1FC && field_20C != field_04) {
        tx = f200;
        ty = f204;
    }
    float s, e;
    int i = 1;
    float dx = (float)fabs(x_38 - tx);
    float dy = (float)fabs(y_3c - ty);
    do {
        if (!f0) {
            if (ty == -1.0f || i == 2 || (ty > y_3c && dy >= dx && (tx == -1.0f || tx < x_38))) {
                e = x0 + Ext_532030(rx);
                for (s = x0; s < e; s += px)
                    if (M_532B80(p, s, y0, px, py, ox, oy))
                        return 1;
            }
            if (tx == -1.0f || i == 2 || (tx < x_38 && dx > dy && (ty == -1.0f || ty > y_3c))) {
                e = y0 - Ext_532030(ry);
                for (s = y0; s > e; s -= py)
                    if (M_532B80(p, x0, s, px, py, ox, oy))
                        return 1;
            }
            if (!f1) {
                if (ty == -1.0f || i == 2 || (ty > y_3c && dy >= dx)) {
                    e = rx * 2 + px * 2 + x0;
                    for (s = x0 + Ext_532030(rx); s < e; s += px)
                        if (M_532B80(p, s, y0, px, py, ox, oy))
                            return 1;
                }
            }
            if (!f3) {
                if (tx == -1.0f || i == 2 || (tx < x_38 && dx > dy)) {
                    e = y0 - (ry * 2 + py * 2);
                    for (s = y0 - Ext_532030(ry); s > e; s -= py)
                        if (M_532B80(p, x0, s, px, py, ox, oy))
                            return 1;
                }
            }
        }
        if (!f1 && (tx == -1.0f || i == 2 || (tx > x_38 && dx > dy))) {
            if (ty == -1.0f || i == 2 || ty > y_3c) {
                e = y1 - ry;
                for (s = y1; s > e; s -= py)
                    if (M_532B80(p, x1, s, px, py, ox, oy))
                        return 1;
            }
            if (!f2) {
                e = y1 - (ry * 2 + py * 2);
                for (s = y1 - ry; s > e; s -= py)
                    if (M_532B80(p, x1, s, px, py, ox, oy))
                        return 1;
            }
        }
        if (!f3 && (ty == -1.0f || i == 2 || (ty < y_3c && dy >= dx))) {
            if (tx == -1.0f || i == 2 || tx < x_38) {
                e = x3 + rx;
                for (s = x3; s < e; s += px)
                    if (M_532B80(p, s, y3, px, py, ox, oy))
                        return 1;
            }
            if (!f2) {
                e = rx * 2 + px * 2 + x3;
                for (s = x3 + rx; s < e; s += px)
                    if (M_532B80(p, s, y3, px, py, ox, oy))
                        return 1;
            }
        }
        if (!f2 && f1 && f3 && i == 2) {
            e = x2 - rx;
            for (s = x2; s > e; s -= px)
                if (M_532B80(p, s, y2, px, py, ox, oy))
                    return 1;
            e = y2 + ry;
            for (s = y2; s < e; s += py)
                if (M_532B80(p, x2, s, px, py, ox, oy))
                    return 1;
        }
    } while (tx != -1.0f && ++i <= 2);
    x0 = x_38 - (rx + 0.5f);
    y0 = y_3c + ry + 0.5f;
    x1 = x2 = x_38 + rx + 0.5f;
    y1 = y_3c + ry + 0.5f;
    y2 = y3 = y_3c - (ry + 0.5f);
    x3 = x_38 - (rx + 0.5f);
    for (s = x0 + 1.0f; s < x1; s += 1.0f)
        if (M_532C10(p, s, y0, ox, oy))
            return 1;
    for (s = y1 - 1.0f; s > y2; s -= 1.0f)
        if (M_532C10(p, x1, s, ox, oy))
            return 1;
    for (s = x2 - 1.0f; s > x3; s -= 1.0f)
        if (M_532C10(p, s, y2, ox, oy))
            return 1;
    for (s = y3 + 1.0f; s < y0; s += 1.0f)
        if (M_532C10(p, x3, s, ox, oy))
            return 1;
    return 0;
}

// 0x532C10 — (x, y) is free for type p (its +0x24 blocked test): copy it out.
MATCH_FUNC(0x532C10)
char C_vt627428::M_532C10(T532C10Proto* p, float x, float y, float* ox, float* oy)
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
char C_vt627428::M_532B80(T532C10Proto* p, float x, float y, float dx, float dy, float* ox, float* oy)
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
        M_52C190(1);
        owner_0C->obs_94->M_436F10(this);
    } else {
        M_52C190(0);
        owner_0C->obs_94->M_436FC0(this);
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
    M536B20* m = (M536B20*)field_08;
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
    M536B20* m = (M536B20*)field_08;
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
class Own536CA0 { public: char M_59F7F0(short id, int a2, float n, int a4, int a5, int a6); };
MATCH_FUNC(0x536CA0)
int C_vt627428::M_536CA0()
{
    Master627428* m = (Master627428*)field_08;
    float hp = m->hp_2a;
    hp = (hp - hp_30) / hp;
    return ((Own536CA0*)owner_0C)->M_59F7F0(m->f10, 0, hp * 0.5f, 0, 0, 0) != 0;
}

// 0x536FF0 — grouped id switch: 2->0, 1->1, 0x38->2, 3->3, 0->4, else -1.
MATCH_FUNC(0x536FF0)
int C_vt627428::M_536FF0(int a1)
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
int C_vt627428::M_537090(int a1)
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
float C_vt627428::M_5371A0()
{
    float r = g_61C584;
    Master627428* m = (Master627428*)field_08;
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
void C_vt627428::M_537290(float* acc, float v)
{
    short c = ((Master627428*)field_08)->class_16;
    if ((c == 0 || c == 0x2c || c == 4 || c == 0x24) && v > 0.0)
        *acc += M_5371A0() / v;
}

MATCH_FUNC(0x5372E0)
void C_vt627428::M_5372E0(float* acc, float v)
{
    short c = ((Master627428*)field_08)->class_16;
    if ((c == 0 || c == 0x2c || c == 4 || c == 0x24) && v > g_61C584)
        *acc -= M_5371A0() / v;
}

// 0x537B30 — vtable +0xA8: reset +0x184 then base update with four args.
MATCH_FUNC(0x537B30)
void C_vt627428::M_537B30(int a1, int a2, int a3, int a4)
{
    field_184 = 0;
    ((T408200Call*)this)->M_408200(a1, a2, a3, a4);
}

// 0x537770 — ask the +0x130 action list for code 0x85.
class T537770Call { public: bool M_4060B0(int a); };
MATCH_FUNC(0x537770)
bool C_vt627428::M_537770()
{
    return ((T537770Call*)acts_130)->M_4060B0(0x85);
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
    Master627428* m = (Master627428*)field_08;
    if (id != m->f1b0)
        return 0;
    if (id == 3 && a2) {
        Obj537790* o = (Obj537790*)a2;
        float dx = o->x38 - x_38;
        float dy = o->y3c - y_3c;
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
    if (((Master627428*)field_08)->class_16 == 0x36) {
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
        if (((Master627428*)field_08)->class_16 == 0x36 && r == 0) {
            T548220* p = new T548220(this, -1);
            if (p)
                ((Vt531120*)this)->V_318(p);
            return;
        }
        if (((Master627428*)field_08)->class_16 == 0x33 && r != 0) {
            T54C060* p = new T54C060((int)this, (int)t,
                *(int*)&x_38, *(int*)&y_3c, -1);
            if (p)
                ((Vt531120*)this)->V_318((T548220*)p);
            return;
        }
        if (v != 0) {
            ((Vt531120*)this)->V170(field_04, field_04, 0x1fe, t->field_04, -1, -1);
            return;
        }
    } else if (owner_0C->F_48F970() == 1
        && ((Master627428*)field_08)->class_16 == 0x36) {
        T548220* p = new T548220(this, -1);
        if (p)
            ((Vt531120*)this)->V_318(p);
        return;
    }
AFTER:
    if (((Master627428*)field_08)->f1b0 == 3 && t != 0
        && t->state_48 < 3 && t->owner_0c != owner_0C
        && owner_0C->Vt_1c(t->owner_0c->id_9c) == 0
        && t->m08->class_16 != 1 && M_537790(3, t)) {
        M_5377F0(t);
        return;
    }
    if (((Master627428*)field_08)->f10 == 0x252) {
        if (t) {
            a2 = t->x38;
            a3 = t->y3c;
            a1 = 0;
        }
        field_184 = 0;
    } else if (t != 0 && ((Master627428*)field_08)->class_16 == 4
        && owner_0C->Vt_1c(t->owner_0c->id_9c) != 0
        && (t->m08->class_16 == 0x34
            || t->m08->f10 == 0x6d || t->m08->f10 == 0x52)) {
        M_538150(1);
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
        S537C90Kind* k = (S537C90Kind*)field_08;
        S537C90Owner* o = (S537C90Owner*)owner_0C;
        int i = k->f10;
        field_08 = o->types_74[i];
        field_195 = 0;
        if (k)
            ((S537C90Vt*)k)->Vt_00(1);
    }
#endif
}

// 0x5377F0 — kind-3 units guard a target: queue a 0x40 guard action (ctor
// 0x540790) as the only entry of the +0x130 list.
class T5377F0Acts { public: void Clear_4058C0(); void M_405F00(void* a); };
class T5377F0Act {
public:
    T5377F0Act(C_vt627428* unit, void* target);
    char pad_00[0x40];
};
struct M5377F0 { char pad_00[0x1b0]; unsigned char kind_1b0; };
MATCH_FUNC(0x5377F0)
char C_vt627428::Guard_5377F0(void* target)
{
    if (((M5377F0*)field_08)->kind_1b0 == 3 && target) {
        T5377F0Act* a = new T5377F0Act(this, target);
        ((T5377F0Acts*)acts_130)->Clear_4058C0();
        ((T5377F0Acts*)acts_130)->M_405F00(a);
    }
    return 0;
}

// 0x537CD0 — clear the acts list, allocate a 0x44 act (0x54C740) with
// (this, a1), and register it through the acts list's 0x405F00.
class T537CD0Acts {
public:
    void Clear_4058C0();
    void M_405F00(int a1);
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
        ((T537CD0Acts*)acts_130)->M_405F00((int)n);
}

// 0x538150 / 0x538200 — alert: remember the current target (slot +0xD8,
// else the AI's 0x419F60 object) or the unit's own position at +0x188..
// +0x190 under priority +0x184; resume: go back to it (slot +0x308).
class T538150Obj { public: char pad_00[4]; int id_04; char pad_08[0x38 - 8]; float x_38, y_3c; };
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
        field_18C = x_38;
        field_190 = y_3c;
        return 1;
    }
    field_188 = t->id_04;
    field_18C = t->x_38;
    field_190 = t->y_3c;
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
    if (((S537150Master*)field_08)->class_16 != 0x28)
        return;
    unsigned char v;
    if (field_44 < g_627c08)
        v = 2;
    else if (field_44 < g_627c04)
        v = 1;
    else
        v = 0;
    if ((short)v >= ((S537150Target*)field_10)->count_60)
        return;
    if (v != field_35)
        field_35 = v;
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
class T41A820Call { public: void M_41A820(void* p); };
class T48CAE0Call { public: void M_48CAE0(int a1); };
MATCH_FUNC(0x537710)
void C_vt627428::M_537710(int a1)
{
#ifndef MATCHED_NATIVE
    if (*(int*)((char*)this + 0x10) == a1)
        return;
    if (field_19D) {
        int idx = ((S537710Master*)field_08)->f1ac;
        S537710Owner* o = (S537710Owner*)owner_0C;
        void* p = o->world_8c->arr_44[idx];
        ((T41A820Call*)field_18)->M_41A820(p);
        field_19D = 0;
    }
    unsigned char t = field_35;
    ((T48CAE0Call*)this)->M_48CAE0(a1);
    field_35 = t;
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
        o->M_547130(b, c, 0, 0);
        return 1;
    case 0x67:
        o->M_54AFA0(b, c, 0, 0);
        return 1;
    case 0x7b:
        o->M_545000(c);
        return 1;
    case 0x7c:
        o->M_548550(c);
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
class T536B20Call { public: char M_536B20(float amt); };

MATCH_FUNC(0x52DBA0)
char C_vt627428::M_52DBA0(float a1)
{
    Master627428* m = (Master627428*)field_08;
    int hp = m->hp_2a;
    float fhp = (float)hp;
    a1 = fhp * a1 / m->f17e;
    if (a1 + hp_30 > fhp)
        a1 = fhp - hp_30;
    if (((T59F980Owner*)owner_0C)->M_59F980(m->f10, a1 / (hp + hp), 0))
        return ((T536B20Call*)this)->M_536B20(a1);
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
    Master627428* m = (Master627428*)field_08;
    short c = m->class_16;
    if (c == 0x33 || c == 0x36)
        return Repair_536BE0(amount, payer, a3);
    int id = m->f10;
    if (a3 && field_1c4)
        return ((Vt52DC20*)field_1c4)->Repair_370(amount, payer, 1);
    for (int i = 0; i < 4; i++)
        if (table[i])
            ((Vt52DC20*)table[i])->Repair_370(amount, payer, 0);
    int hp = ((Master627428*)field_08)->hp_2a;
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
    if (((S535EC0Sub*)field_08)->field_16 == 0x1b)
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
        unsigned char* u = (unsigned char*)field_08;
        if (u[0x90 + i] >= 4 && *(short*)(u + 0x72 + i * 2) >= 0)
            owner_0C->Vt_78(*(short*)(u + 0x72 + i * 2), -*(float*)(u + 0x78 + i * 4), 0);
    }
    if (field_4C == 4) {
        owner_0C->Vt_78(4, -field_44, 0);
        ((Vt52DA70*)this)->Set_88(-1, 0);
    }
}

// 0x52DB00 — vtable +0x380: notify the owner of the three attribute ids.
// WIP: original drives three parallel pointers (edi index, ebp +0x72, esi
// +0x78) and re-reads [this+8] each iteration; ours uses i<3 with a cached
// unit base. Tried: array fields, pointer loop, re-read unit.
MATCH_FUNC(0x52DB00)
void C_vt627428::M_52DB00()
{
    for (int i = 0; i < 3; i++) {
        unsigned char* u = (unsigned char*)field_08;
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
    if (field_48 == 2)
        ((Vt627428H*)this)->Die_37C();
    Base_408030();
    ((Own52F480*)owner_0C)->map_90->M_45DAB0(this);
    field_254 = 0;
#endif
}

// 0x52EA20 — vtable +0xF0: reveal around this object.
// WIP: argument preloads — original keeps a3/a4 in ecx/edx; ours reorders
// pushes because the tail call has 4 args. Tried: direct arg use, no locals.
WIP_FUNC(0x52EA20)
void C_vt627428::M_52EA20(void* p, char area, int a3, int a4)
{
    if (field_251) {
        Unit627428* u = (Unit627428*)field_08;
        float s = u->y_38 + u->x_34;
        int v = (int)s;
        int x = 1;
        if (v & 1)
            x = a4;
        if (g_740960)
            x = 0;
        ((T52ExploreCall*)this)->Explore_52AFE0(p, area, a3, x);
    } else {
        ((T52ExploreCall*)this)->Explore_52AFE0(p, 1, a3, a4);
    }
}

// 0x52EA90 — vtable +0xF4: drop this object's visibility.
// WIP: the field_251 test loads cl in ours (original al + separate test); the
// x87 cast branch also differs in register order. Tried: cache flag in int.
WIP_FUNC(0x52EA90)
void C_vt627428::M_52EA90(void* p, char area, int a3, int a4)
{
    int x;
    if (field_251) {
        Unit627428* u = (Unit627428*)field_08;
        float s = u->y_38 + u->x_34;
        if ((int)s & 1)
            x = a4;
        else
            x = 1;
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
// WIP: only the copy loop's SIB operand order differs (original [eax+edx] =
// index+base for the old-list loads, ours [edx+eax]). Tried: typed Pair* field,
// (i + p)->x, byte-offset casts, short* i*2 indexing; all give [edx+eax].
WIP_FUNC(0x530AD0)
void C_vt627428::M_530AD0(short type, short amt)
{
    if (field_1E4 >= 15) {
        g_6645c4->Notify_40(0x84, owner_0C->id_9c, type, 0, 0);
        return;
    }
    if (field_1E4 + amt > 15)
        amt = 15 - field_1E4;
    if (!((Own530AD0*)owner_0C)->M_59F980(type, (float)amt, 1)) {
        do {
            if (amt <= 1)
                return;
            amt--;
        } while (!((Own530AD0*)owner_0C)->M_59F980(type, (float)amt, 1));
    }
    owner_0C->Vt_78(0x50, owner_0C->M_5A5AD0(type) * amt, 0);
    if (field_1E2 > 0 && ((Pair627428*)id_1DC)[field_1E2 - 1].type == type) {
        ((Pair627428*)id_1DC)[field_1E2 - 1].amount += amt;
        field_1E4 += amt;
    } else {
        if (field_1E2 == field_1E0) {
            Pair627428* p = (Pair627428*)sub_5F8FF0(field_1E0 + 10, 4);
            if (!p)
                return;
            if (id_1DC) {
                for (short i = 0; i < field_1E0; i++) {
                    p[i].type = ((Pair627428*)id_1DC)[i].type;
                    p[i].amount = ((Pair627428*)id_1DC)[i].amount;
                }
                sub_5F90B0(id_1DC);
            }
            field_1E0 += 10;
            id_1DC = (short*)p;
        }
        ((Pair627428*)id_1DC)[field_1E2].type = type;
        ((Pair627428*)id_1DC)[field_1E2].amount = amt;
        field_1E4 += amt;
        field_1E2++;
    }
    field_1EC++;
}

// 0x531380 — what the unit is carrying: a gather action's resource, else
// the first carried pair.
class Obj531380 {
public:
    char pad_00[4];
    short id_4;                // +4
    int M_547130(short* b, short* c, int d, int e);
};
MATCH_FUNC(0x531380)
int C_vt627428::M_531380(short* b, short* c)
{
    *b = -1;
    *c = 0;
    Obj531380* o = (Obj531380*)((T406170*)acts_1E8)->M_406170();
    if (o && o->id_4 == 0x66) {
        o->M_547130(b, c, 0, 0);
        return 1;
    }
    if (field_1E2 > 0) {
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
struct Map531470 {
    char pad_00[0x8ecd];
    unsigned char f8ecd;       // +0x8ECD
    unsigned char f8ece;       // +0x8ECE
};
struct World531470 { char pad_00[0x34]; Map531470* map_34; char pad_38[0x4c - 0x38]; class Player531470** players_4c; char pad_50[0x94 - 0x50]; short cur_94; };
class Vis531470 { public: unsigned char M_5DDB50(int x, int y); };
class Player531470 {
public:
    char pad_00[0x88];
    Vis531470* vis_88;         // +0x88
    World531470* world_8c;     // +0x8C
};
WIP_FUNC(0x531470)
void C_vt627428::M_531470(char terrain)
{
    if (g_6645c4->field_1D8 == 7 && ((Master627428*)field_08)->f10 != 0x32)
        return;
    World531470* w = (World531470*)owner_0C->map_8c;
    Player531470* p = w->players_4c[w->cur_94];
    if (terrain == 8 && p != (Player531470*)owner_0C)
        terrain = 0x1b;
    unsigned char v;
    Map531470* m;
    unsigned char e;
    if (p == (Player531470*)owner_0C || terrain == 1 || terrain == 0x1c || terrain == 0xe
        || (v = p->vis_88->M_5DDB50((int)x_38, (int)y_3c)) == 0xf)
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
    Unit627428* m = (Unit627428*)field_08;
    int x0 = (int)(x_38 - m->x_34) - 5;
    int y0 = (int)(y_3c - m->y_38) - 5;
    float fx = m->x_34;
    fx += x_38;
    int x1 = (int)fx + 5;
    int y1 = (int)(m->y_38 + y_3c) + 5;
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
                Master627428* um = (Master627428*)u->field_08;
                if (um->kind_4 == 0x50 && u->field_21D) {
                    float dx = u->x_38 - x_38;
                    float dy = u->y_3c - y_3c;
                    if (dx < g_61C584)
                        dx = -dx;
                    if (dy < g_61C584)
                        dy = -dy;
                    float r = ((Unit627428*)field_08)->x_34;
                    r += ((Unit627428*)um)->x_34;
                    if (dx < r && dy < r)
                        u->M_52F320();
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
    switch (((Master627428*)u->field_08)->class_16) {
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
    void M_5372E0(int* acc, float v);
    void M_537290(int* acc, float v);
};
struct List537610 { Item537610** arr; int count; };
struct Master537610 { char pad_00[0x140]; float f140; };
MATCH_FUNC(0x537610)
void C_vt627428::M_537610()
{
    if (field_24 && ((Master537610*)field_08)->f140 > g_61C584) {
        float v = M_5371A0();
        if (v > g_61C584) {
            for (int i = 0; i < ((List537610*)field_24)->count; i++) {
                Item537610* it = ((List537610*)field_24)->arr[i];
                if (it->master_08->kind_4 == 0x46)
                    it->M_5372E0(&field_198, v);
            }
        }
    }
}

MATCH_FUNC(0x537690)
void C_vt627428::M_537690()
{
    if (field_24 && ((Master537610*)field_08)->f140 > g_61C584) {
        float v = M_5371A0();
        if (v > g_61C584) {
            for (int i = 0; i < ((List537610*)field_24)->count; i++) {
                Item537610* it = ((List537610*)field_24)->arr[i];
                if (it->master_08->kind_4 == 0x46)
                    it->M_537290(&field_198, v);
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
class AI533A80 { public: void M_4174A0(int a1); };
class B435DF0 { public: void SetType_435DF0(M533A80* t); };
class Item537510Master { public: char pad_00[4]; unsigned char kind_04; };
class Item537510 {
public:
    char pad_00[8];
    Item537510Master* master_08;  // +0x08
    void M_537290(int* acc, float v);
    void M_5372E0(int* acc, float v);
};
class B52AF50 { public: void Attach_52AF50(Item537510* o); void Detach_52AF90(Item537510* o); };
MATCH_FUNC(0x533A80)
void C_vt627428::SetType_533A80(M533A80* t)
{
    int snd = ((M533A80*)field_08)->sound_1b4;
    if (snd && field_24 && ((List533A80*)field_24)->count > 0) {
        ((Spr533A80*)field_18)->Stop_41A820(snd);
        void* old = field_08;
        field_08 = t;
        ((Spr533A80*)field_18)->Play_41A760(((M533A80*)field_08)->sound_1b4, 0x5a, 0, 0, 0);
        field_08 = old;
    }
    if (((M533A80*)field_08)->class_16 == 0x2f && t->class_16 != 0x2f && field_6C)
        ((AI533A80*)field_6C)->M_4174A0(0);
    ((B435DF0*)this)->SetType_435DF0(t);
}

MATCH_FUNC(0x537510)
void C_vt627428::Attach_537510(Item537510* o)
{
    if (o->master_08->kind_04 == 0x46) {
        float v = M_5371A0();
        o->M_537290(&field_198, v);
    }
    ((B52AF50*)this)->Attach_52AF50(o);
    int snd = ((M533A80*)field_08)->sound_1b4;
    if (snd && field_24 && ((List533A80*)field_24)->count == 1) {
        ((Spr533A80*)field_18)->Stop_41A820(snd);
        ((Spr533A80*)field_18)->Play_41A760(((M533A80*)field_08)->sound_1b4, 0x5a, 0, 0, 0);
    }
}

MATCH_FUNC(0x537590)
void C_vt627428::Detach_537590(Item537510* o)
{
    if (o->master_08->kind_04 == 0x46) {
        float v = M_5371A0();
        o->M_5372E0(&field_198, v);
    }
    int snd = ((M533A80*)field_08)->sound_1b4;
    if (snd && field_24 && ((List533A80*)field_24)->count == 1)
        ((Spr533A80*)field_18)->Stop_41A820(snd);
    ((B52AF50*)this)->Detach_52AF90(o);
    if (!field_24 || !((List533A80*)field_24)->count)
        field_198 = ((M533A80*)field_08)->rate_194;
}

// 0x5370E0 — vtable +0x9C (0x627844): base 0x408050, then leave the
// building we are garrisoned in when its owner is a1.
class T408050Call { public: void M_408050(int a1, int a2); };
MATCH_FUNC(0x5370E0)
void C_vt627428::M_5370E0(int a1, int a2)
{
    ((T408050Call*)this)->M_408050(a1, a2);
    if ((unsigned char)a2 && field_20 && field_20->owner_0C->id_9c == a1
        && ((Master627428*)field_20->field_08)->kind_4 == 0x50) {
        ((T530460Call*)field_20)->M_530460((AttachUnit627428*)this, -1.0f, -1.0f);
        if (field_20) {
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
    MasterCopy537C50* m = ((MasterCopy537C50*)field_08)->Copy();
    if (!m)
        return 0;
    field_08 = m;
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
// (ours CSEs field_08 + i). Tried: Master cost[i], short[9] view, inline getter.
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
    VS10_627428(t) VS10_627428(u) VS10_627428(v) VS627428(w0) VS627428(w1)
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
WIP_FUNC(0x530770)
void C_vt627428::M_530770()
{
    short id = *(short*)((char*)field_08 + 0x20c);
    if (id != -1 && !field_1A4) {
        T530770World* w = ((T530770Game*)g_6645c4)->world_41c;
        T530770Type* t = Type530770(w, id);
        if (t) {
            g_74098c = t->Make_1c(w->list_4c[0], x_38, y_3c, field_40);
            if (g_74098c) {
                short total = 0;
                for (int i = 0; i < 0x12; i += 6) {
                    short r = *(short*)((char*)field_08 + i + 0x16c);
                    if (r != -1 && *(short*)((char*)field_08 + i + 0x16e) > 0) {
                        int k = M_536FF0(r);
                        if (k != -1) {
                            short v = (short)(*(short*)((char*)field_08 + i + 0x16e) * 0.3f + 0.5f);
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
// WIP: logic complete, 368 vs 370; only register allocation/scheduling
// differs (original saves ebx/ebp only inside the second guard and reserves
// the result float in the push-ecx slot; ours frames 0xC bytes and hoists the
// map pointer/ebx ahead of the guard). Moving the owner/map declarations
// inside each guard made it worse (384). Tried: declarations inside guard,
// direct expression bounds; both keep the hoist. Parked as a plateau.
struct T5308World { char pad_00[0x34]; C_vt6213C0* map_34; };
class T436D50Call { public: float M_436D50(float a1, float a2, float a3); };
WIP_FUNC(0x5308A0)
float C_vt627428::M_5308A0(float a1, float a2, float a3)
{
    Master627428* m = (Master627428*)field_08;
    C_vt6213C0* map = ((T5308World*)owner_0C->map_8c)->map_34;
    if (field_1c != 0 && field_1c4 == 0) {
        map->Place_47CB80(
            (int)(x_38 - m->f34),
            (int)(y_3c - m->f38),
            (int)(x_38 + m->f34 - g_61c950),
            (int)(m->f38 + y_3c - g_61c950));
    }
    float r = ((T436D50Call*)this)->M_436D50(a1, a2, a3);
    if (field_1c != 0 && field_1c4 == 0) {
        int cx = (int)x_38;
        int cy = (int)y_3c;
        int x0 = (int)(x_38 - m->f34);
        int y0 = (int)(y_3c - m->f38);
        int x1 = (int)(x_38 + m->f34 - g_61c950);
        int y1 = (int)(m->f38 + y_3c - g_61c950);
        map->Place_47C990(cx, cy, x0, y0, x1, y1);
        field_160 = (char)map->AddExtent_47CDF0(cx, cy, x0, y0, x1, y1);
        field_161 = (char)((m->f38 + m->f34) * g_61c588 + g_61c588);
    }
    return r;
}

// 0x537F70 — vtable +0x324 (override of 0x408C40): for kinds 122/132/135 set
// the AI pair 0x277/0x2DB, for kind 149 0x278/0x2DC, otherwise relay to the
// base 408C40; then two identical 416DA0 position sets, both CopyE4 vectors
// through their own vtable slots +0x23C and the 4199C0 notify, then flush.
WIP_FUNC(0x537F70)
void C_vt627428::M_537F70(int kind, C_vt61CE24* target, float x, float y, float z)
{
    C_vt61CE24* self = (C_vt61CE24*)this;
    if (!self->field_6C)
        return;
    int a, b;
    switch (kind) {
    case 149: b = 0x278; a = 0x2dc; break;
    case 122:
    case 132:
    case 135: b = 0x277; a = 0x2db; break;
    default:
        self->C_vt61CE24::M_408C40(kind, target, x, y, z);
        return;
    }
    self->field_6C->SetA_412BE0(a);
    self->field_6C->SetB_412BF0(b);
    if (target) {
        self->field_6C->Set_416DA0(target->field_04,
            *(short*)((char*)target->field_08 + 0x16), x, y, z);
        self->field_6C->Set_416DA0(target->field_04,
            *(short*)((char*)target->field_08 + 0x16), x, y, z);
        self->field_6C->Notify_4199C0(a, b, self->CopyE4_407CB0(),
            target->field_04, target->CopyE4_407CB0());
    } else {
        self->field_6C->Set_416DA0(-1, -1, x, y, z);
        self->field_6C->Set_416DA0(-1, -1, x, y, z);
        Vector3 p;
        p.x = x;
        p.y = z;
        p.z = y;
        self->field_6C->Notify_4199C0(a, b, self->CopyE4_407CB0(), -1, p);
    }
    self->field_6C->Flush_416ED0();
}

// 0x5382B0 — vtable +0x180 (use unit `id`): for kinds 0x36/0x33 with no
// active 0x7C/0x7D action, kind 0x36 moves to the unit through slot +0x308;
// otherwise (owner flag 0x48F970 set) slot +0x350 picks a 0x548220 node
// (kind 0x36) or a 0x54C060 node (kind 0x33) for slot +0x318. Else base 0x435EB0.
class T435EB0Call { public: int M_435EB0(int id, int a2); };
MATCH_FUNC(0x5382B0)
int C_vt627428::M_5382B0(int id, int a2)
{
    if (((Master627428*)field_08)->class_16 == 0x36 ||
        ((Master627428*)field_08)->class_16 == 0x33) {
        Obj406170* o = ((T406170*)acts_130)->M_406170();
        if (o != 0) {
            if (o->id_4 == 0x7d || o->id_4 == 0x7c)
                return 0;
        } else {
            C_vt627428* t = owner_0C->map_8c->Get_5EA420(id);
            if (!t)
                return 0;
            if (((Master627428*)field_08)->class_16 == 0x36) {
                ((Vt531120*)this)->V_308(t, t->x_38, t->y_3c, t->field_40, 1, -1);
                return 1;
            }
            if (owner_0C->F_48F970()) {
                int v;
                if (!((Vt531120*)this)->Vt_350(t, &v)) {
                    if (((Master627428*)field_08)->class_16 == 0x36) {
                        T548220* p = new T548220(this, -1);
                        if (p)
                            ((Vt531120*)this)->V_318(p);
                        return 0;
                    }
                } else if (((Master627428*)field_08)->class_16 == 0x33) {
                    T54C060* p = new T54C060((int)this, (int)t,
                        *(int*)&x_38, *(int*)&y_3c, -1);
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
    if (((Master627428*)field_08)->class_16 == 0x36 ||
        ((Master627428*)field_08)->class_16 == 0x33) {
        Obj406170* o = ((T406170*)acts_130)->M_406170();
        if (o != 0 && (o->id_4 == 0x7d || o->id_4 == 0x7c))
            return 0;
        if (((Master627428*)field_08)->class_16 == 0x36) {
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
class T436370Call { public: int M_436370(float a1, float a2, float a3, int a4, int a5, int a6); };
MATCH_FUNC(0x538560)
int C_vt627428::M_538560(float a1, float a2, float a3, int a4, int a5, int a6)
{
    if (((Master627428*)field_08)->class_16 == 0x36 ||
        ((Master627428*)field_08)->class_16 == 0x33) {
        Obj406170* o = ((T406170*)acts_130)->M_406170();
        if (o != 0 && (o->id_4 == 0x7d || o->id_4 == 0x7c))
            return 0;
        if (((Master627428*)field_08)->class_16 == 0x36) {
            T548220* p = new T548220(this, -1);
            if (p)
                ((Vt531120*)this)->V_318(p);
            return 0;
        }
    }
    return ((T436370Call*)this)->M_436370(a1, a2, a3, a4, a5, a6);
}
