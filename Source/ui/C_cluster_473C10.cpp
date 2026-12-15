#include "Function.hpp"
#include "C_vt620F40.hpp"
#include "C_vt620D6C.hpp"

// Genie master object-type record loaders (DAT unit-type chain), cluster
// C_cluster_473C10. Each derived Load_ calls its base loader, then sets the
// type byte (+4) and reads its own fields from fd via sub_4BE980; fields are
// gated on the data version float g_6611fc. Type 20 = 0x4749E0, type 10 =
// 0x4781E0 (S4781E0, below). Callers: load ctors 0x474D10 / 0x476D20 /
// 0x597CE0.

void __cdecl sub_4BE980(int fd, char* buf, int n);
void __cdecl sub_4BEBD0(int fd, char* buf, int n);
extern int __cdecl sub_5FE1FC(void* f, char* fmt, ...);    // fscanf
typedef int (__cdecl* TMasterScanF1)(void* f, char* fmt, float* a);
typedef int (__cdecl* TMasterScan8)(void* f, char* fmt, short*, short*, int*, short*, short*, short*, int*, short*);
typedef int (__cdecl* TMasterScan8b)(void* f, char* fmt, int*, int*, short*, short*, short*, short*, short*, short*);
typedef int (__cdecl* TMasterScan2)(void* f, char* fmt, short*, short*);
typedef int (__cdecl* TMasterScan18)(void* f, char* fmt, short*, short*, short*, short*, short*,
                                     float*, float*, float*, short*, short*, short*, short*,
                                     int*, int*, int*, short*, int*, float*);
typedef int (__cdecl* TMasterScan6)(void* f, char* fmt, short*, short*, short*, short*, short*, int*);
#include "matched_mem.h"
extern void* __cdecl sub_5F8FF0(unsigned int a1, int a2);
extern "C" void __cdecl sub_5F90B0(void* p);
extern float g_6611fc;
#include "sim/C_vt62C1E0.hpp"   // game object g_6645c4
#include "ui/S4781E0.hpp"       // type-10 base record (vtable 0x621200)

struct TMasterActEntry {
    char pad0[4];
    char f4;                // +0x04
    char pad5;
    short id;               // +0x06
};

class TMasterActList {
public:
    void* vtbl;             // +0x00
    TMasterActEntry** items; // +0x04
    short count;            // +0x08

    void Dtor_58A150();
    void Load_58A160(int fd, void** tbl2, void** tbl3);
};

struct TMasterAttack {
    short a;
    short b;
};


// Type 25 (vtable 0x620F40): the type-20 record with byte +0x6d forced to 3.

// local view kept: the 0x621110/0x620C7C headers model this layout with a raw vptr pad (C_vt621110 fields), this chain with real virtuals; needs a layout merge
class TMasterMovingObj : public C_vt620D6C {
public:
    void* fc8;              // +0xc8
    void* fcc;              // +0xcc
    int fd0;                // +0xd0
    char fd4;               // +0xd4
    char padd5;
    short fd6;              // +0xd6
    char fd8;               // +0xd8
    char padd9[3];
    int fdc;                // +0xdc
    char fe0;               // +0xe0
    char pade1[3];
    float fe4;              // +0xe4
    float fe8;              // +0xe8
    float fec;              // +0xec
    float ff0;              // +0xf0
    float ff4;              // +0xf4

    int Copy_4774C0(TMasterMovingObj* src);
    int Load_477570(int fd, void** tbl2, void** tbl3);
    int Read_4776E0(void* f, int a2, int a3, int a4);
    void Save_477C60(int fd);
    int Load_4777D0(int fd, void** tbl, int a3, int a4);
};

// local view kept: the 0x621110/0x620C7C headers model this layout with a raw vptr pad (C_vt621110 fields), this chain with real virtuals; needs a layout merge
class TMasterActionObj : public TMasterMovingObj {
public:
    TMasterActList* ff8;         // +0xf8
    short ffc;              // +0xfc
    short padfe;
    int f100;               // +0x100
    int f104;               // +0x104
    short f108;             // +0x108
    short f10a;             // +0x10a
    char f10c;              // +0x10c
    char pad10d[3];
    void* f110;             // +0x110
    void* f114;             // +0x114
    char f118;              // +0x118
    char pad119[3];

    int Copy_473E40(TMasterActionObj* src);
    int Load_473EE0(int fd, void** tbl2, void** tbl3);
    int Read_474050(void* f, int a2, int a3, int a4);
    TMasterActionObj* Clone_474390();
    TMasterActEntry* FindAct_474430(int id);
    void Save_4745D0(int fd);
    void Update_474480(TMasterActionObj* src);   // 0x474480 (C_vt620C7C::Vt_474480)
    void Save_474610(int fd);                    // 0x474610 (C_vt620C7C::Save_474610)
    int Load_474160(int fd, void** tbl, int a3, int a4);
};

// local view kept: the 0x621110/0x620C7C headers model this layout with a raw vptr pad (C_vt621110 fields), this chain with real virtuals; needs a layout merge
class TMasterCombatObj : public TMasterActionObj {
public:
    void* f11c;             // +0x11c
    unsigned char f120;     // +0x120
    char pad121;
    short f122;             // +0x122
    TMasterAttack* f124;           // +0x124
    short f128;             // +0x128
    short pad12a;
    TMasterAttack* f12c;           // +0x12c
    short f130;             // +0x130
    short pad132;
    float f134;             // +0x134
    float f138;             // +0x138
    char f13c;              // +0x13c
    char pad13d[3];
    float f140;             // +0x140
    short f144;             // +0x144
    short f146;             // +0x146
    char f148;              // +0x148
    char pad149;
    short f14a;             // +0x14a
    int f14c;               // +0x14c
    int f150;               // +0x150
    int f154;               // +0x154
    int f158;               // +0x158
    short f15c;             // +0x15c
    short f15e;             // +0x15e
    float f160;             // +0x160
    float f164;             // +0x164
    float f168;             // +0x168

    int Copy_474F00(TMasterCombatObj* src);
    int Load_4750D0(int fd, void** tbl2, void** tbl3);
    int Read_475450(void* f, int a2, int a3, int a4);
    void* Clone_475AA0();
    int Load_475720(int fd, void** tbl, int a3, int a4);
    void Dtor_475980();
    void Add_475E70(float v, int id);       // slot +0x0C
    void Mul_476090(float v, int id);       // slot +0x10
    void Update_475B10(TMasterCombatObj* src);
    void Set_475D00(float v, int id);       // slot +0x08
    void Save_476450(int fd);
    void Write_476350(int fd);
    int Damage_476620(TMasterCombatObj* attacker);
};

// Type 60 (vtable 0x621028).
// local view kept: the 0x621110/0x620C7C headers model this layout with a raw vptr pad (C_vt621110 fields), this chain with real virtuals; needs a layout merge
class TMasterMissileObj : public TMasterCombatObj {
public:
    char f16c;              // +0x16c
    char f16d;              // +0x16d
    char f16e;              // +0x16e
    char f16f;              // +0x16f
    char f170;              // +0x170
    char pad171[3];
    int f174;               // +0x174

    int Copy_476D20(TMasterMissileObj* src);
    int Load_476D90(int fd, void** tbl2, void** tbl3);
    int Read_476E20(void* f, int a2, int a3, int a4);
    int Load_476EC0(int fd, void** tbl, int a3, int a4);
    TMasterMissileObj* Clone_477040();
    void Update_4770B0(TMasterMissileObj* src);
    void Set_477110(float v, int id);
    void Add_477140(float v, int id);
    void Mul_477170(float v, int id);
    void Save_4771D0(int fd);
};

#ifndef MATCHED_NATIVE
// The chain's constructors, written as real C++ constructors so VC6 emits the
// EH frame (base subobject = state 0). Each takes (src, copy) or
// (fd, tbl2, tbl3, load): base ctor with 0, the literal vtable store, then the
// level's Copy_/Load_ when the flag is set. The base classes forward to the
// parent level's ctor; their dtors are empty stand-ins for the unwind path.
// Copy ctors: 10 0x477DA0, 20 0x474790, 25 0x4766F0, 30 0x477240,
// 40 0x473C10, 50 0x474D10, 60 0x476B30, 70 0x5979C0, 80 0x596130.
// Load ctors: 10 0x477DF0, 20 0x474840, 30 0x4772F0, 40 0x473CD0,
// 50 0x474D90, 60 0x476BB0.
class TMasterCtorCalls {
public:
    void CopyCtor10(void* src, int copy);
    void CopyCtor20(void* src, int copy);
    void CopyCtor30(void* src, int copy);
    void CopyCtor40(void* src, int copy);
    void CopyCtor50(void* src, int copy);
    void LoadCtor10(int fd, void** tbl2, void** tbl3, int load);
    void LoadCtor20(int fd, void** tbl2, void** tbl3, int load);
    void LoadCtor30(int fd, void** tbl2, void** tbl3, int load);
    void LoadCtor40(int fd, void** tbl2, void** tbl3, int load);
    void LoadCtor50(int fd, void** tbl2, void** tbl3, int load);
};
#define TMASTER_COPY_BASE(B, FN) \
    class B { public: B(void* src) { ((TMasterCtorCalls*)this)->FN(src, 0); } ~B(); }; \
    B::~B() {}
#define TMASTER_LOAD_BASE(B, FN) \
    class B { public: B(int fd, void** t2, void** t3) { ((TMasterCtorCalls*)this)->FN(fd, t2, t3, 0); } ~B(); }; \
    B::~B() {}
TMASTER_COPY_BASE(TMasterCopyBase10, CopyCtor10)
TMASTER_COPY_BASE(TMasterCopyBase20, CopyCtor20)
TMASTER_COPY_BASE(TMasterCopyBase30, CopyCtor30)
TMASTER_COPY_BASE(TMasterCopyBase40, CopyCtor40)
TMASTER_COPY_BASE(TMasterCopyBase50, CopyCtor50)
TMASTER_LOAD_BASE(TMasterLoadBase10, LoadCtor10)
TMASTER_LOAD_BASE(TMasterLoadBase20, LoadCtor20)
TMASTER_LOAD_BASE(TMasterLoadBase30, LoadCtor30)
TMASTER_LOAD_BASE(TMasterLoadBase40, LoadCtor40)
TMASTER_LOAD_BASE(TMasterLoadBase50, LoadCtor50)

class TMasterCopy20_474790 : public TMasterCopyBase10 {
public:
    TMasterCopy20_474790(void* src, int copy);
    char body_[0xc8];      // EBO: the empty base adds nothing
};
class TMasterLoad20_474840 : public TMasterLoadBase10 {
public:
    TMasterLoad20_474840(int fd, void** tbl2, void** tbl3, int load);
};
class TMasterCopy25_4766F0 : public TMasterCopyBase20 {
public:
    TMasterCopy25_4766F0(void* src, int copy);
    char body_[0xc8];      // the type-25 master record size
};
class TMasterLoad25_476770 : public TMasterLoadBase20 {
public:
    TMasterLoad25_476770(int fd, void** tbl2, void** tbl3, int load);
};
class TMasterCopy30_477240 : public TMasterCopyBase20 {
public:
    TMasterCopy30_477240(void* src, int copy);
};
class TMasterLoad30_4772F0 : public TMasterLoadBase20 {
public:
    TMasterLoad30_4772F0(int fd, void** tbl2, void** tbl3, int load);
};
class TMasterCopy40_473C10 : public TMasterCopyBase30 {
public:
    TMasterCopy40_473C10(void* src, int copy);
    char body_[0x11c];     // 0x474390 allocates 0x11C bytes
};
class TMasterLoad40_473CD0 : public TMasterLoadBase30 {
public:
    TMasterLoad40_473CD0(int fd, void** tbl2, void** tbl3, int load);
};
class TMasterCopy50_474D10 : public TMasterCopyBase40 {
public:
    TMasterCopy50_474D10(void* src, int copy);
    char body_[0x16c];     // 0x475AA0 allocates 0x16C bytes
};
class TMasterLoad50_474D90 : public TMasterLoadBase40 {
public:
    TMasterLoad50_474D90(int fd, void** tbl2, void** tbl3, int load);
};
class TMasterCopy60_476B30 : public TMasterCopyBase50 {
public:
    TMasterCopy60_476B30(void* src, int copy);
    char body_[0x178];     // 0x477040 allocates 0x178 bytes
};
class TMasterLoad60_476BB0 : public TMasterLoadBase50 {
public:
    TMasterLoad60_476BB0(int fd, void** tbl2, void** tbl3, int load);
};

// Text-read ctors (f, a2, a3, a4, read): 10 0x477E20, 20 0x4748B0,
// 25 0x4767E0, 30 0x477380, 40 0x473D40, 50 0x474E00, 60 0x476C20.
// Table-load ctors (fd, tbl, a3, a4, load): 10 0x477E60, 20 0x474930,
// 25 0x476860, 30 0x477420, 40 0x473DC0, 50 0x474E80, 60 0x476CA0.
class TMasterCtorCalls4 {
public:
    void ReadCtor10(void* f, int a2, int a3, int a4, int rd);
    void ReadCtor20(void* f, int a2, int a3, int a4, int rd);
    void ReadCtor30(void* f, int a2, int a3, int a4, int rd);
    void ReadCtor40(void* f, int a2, int a3, int a4, int rd);
    void ReadCtor50(void* f, int a2, int a3, int a4, int rd);
    void TblCtor10(int fd, void** tbl, int a3, int a4, int ld);
    void TblCtor20(int fd, void** tbl, int a3, int a4, int ld);
    void TblCtor30(int fd, void** tbl, int a3, int a4, int ld);
    void TblCtor40(int fd, void** tbl, int a3, int a4, int ld);
    void TblCtor50(int fd, void** tbl, int a3, int a4, int ld);
};
#define TMASTER_READ_BASE(B, FN) \
    class B { public: B(void* f, int a2, int a3, int a4) { ((TMasterCtorCalls4*)this)->FN(f, a2, a3, a4, 0); } ~B(); }; \
    B::~B() {}
#define TMASTER_TBL_BASE(B, FN) \
    class B { public: B(int fd, void** tbl, int a3, int a4) { ((TMasterCtorCalls4*)this)->FN(fd, tbl, a3, a4, 0); } ~B(); }; \
    B::~B() {}
TMASTER_READ_BASE(TMasterReadBase10, ReadCtor10)
TMASTER_READ_BASE(TMasterReadBase20, ReadCtor20)
TMASTER_READ_BASE(TMasterReadBase30, ReadCtor30)
TMASTER_READ_BASE(TMasterReadBase40, ReadCtor40)
TMASTER_READ_BASE(TMasterReadBase50, ReadCtor50)
TMASTER_TBL_BASE(TMasterTblBase10, TblCtor10)
TMASTER_TBL_BASE(TMasterTblBase20, TblCtor20)
TMASTER_TBL_BASE(TMasterTblBase30, TblCtor30)
TMASTER_TBL_BASE(TMasterTblBase40, TblCtor40)
TMASTER_TBL_BASE(TMasterTblBase50, TblCtor50)
#define TMASTER_READ_CTOR(C, B) \
    class C : public B { public: C(void* f, int a2, int a3, int a4, int rd); };
#define TMASTER_TBL_CTOR(C, B) \
    class C : public B { public: C(int fd, void** tbl, int a3, int a4, int ld); };
TMASTER_READ_CTOR(TMasterRead40_473D40, TMasterReadBase30)
TMASTER_TBL_CTOR(TMasterTbl40_473DC0, TMasterTblBase30)
TMASTER_READ_CTOR(TMasterRead20_4748B0, TMasterReadBase10)
TMASTER_TBL_CTOR(TMasterTbl20_474930, TMasterTblBase10)
TMASTER_READ_CTOR(TMasterRead50_474E00, TMasterReadBase40)
TMASTER_TBL_CTOR(TMasterTbl50_474E80, TMasterTblBase40)
TMASTER_READ_CTOR(TMasterRead25_4767E0, TMasterReadBase20)
TMASTER_TBL_CTOR(TMasterTbl25_476860, TMasterTblBase20)
TMASTER_READ_CTOR(TMasterRead60_476C20, TMasterReadBase50)
TMASTER_TBL_CTOR(TMasterTbl60_476CA0, TMasterTblBase50)
TMASTER_READ_CTOR(TMasterRead30_477380, TMasterReadBase20)
TMASTER_TBL_CTOR(TMasterTbl30_477420, TMasterTblBase20)
#endif

#ifndef MATCHED_NATIVE
// 0x473C10 — type-40 copy ctor (vtable 0x620C7C).
MATCH_FUNC(0x473C10)
TMasterCopy40_473C10::TMasterCopy40_473C10(void* src, int copy) : TMasterCopyBase30(src)
{
    *(int*)this = 0x620c7c;
    if (copy)
        ((TMasterActionObj*)this)->Copy_473E40((TMasterActionObj*)src);
}

// 0x473CD0 — type-40 load ctor (vtable 0x620C7C).
MATCH_FUNC(0x473CD0)
TMasterLoad40_473CD0::TMasterLoad40_473CD0(int fd, void** tbl2, void** tbl3, int load)
    : TMasterLoadBase30(fd, tbl2, tbl3)
{
    *(int*)this = 0x620c7c;
    if (load)
        ((TMasterActionObj*)this)->Load_473EE0(fd, tbl2, tbl3);
}

// 0x473D40 — type-40 text-read ctor (vtable 0x620C7C).
MATCH_FUNC(0x473D40)
TMasterRead40_473D40::TMasterRead40_473D40(void* f, int a2, int a3, int a4, int rd)
    : TMasterReadBase30(f, a2, a3, a4)
{
    *(int*)this = 0x620c7c;
    if (rd)
        ((TMasterActionObj*)this)->Read_474050(f, a2, a3, a4);
}

// 0x473DC0 — type-40 table-load ctor (vtable 0x620C7C).
MATCH_FUNC(0x473DC0)
TMasterTbl40_473DC0::TMasterTbl40_473DC0(int fd, void** tbl, int a3, int a4, int ld)
    : TMasterTblBase30(fd, tbl, a3, a4)
{
    *(int*)this = 0x620c7c;
    if (ld)
        ((TMasterActionObj*)this)->Load_474160(fd, tbl, a3, a4);
}
#endif

// 0x473E40 — copy the type-40 (action) record from src after the base copy.
MATCH_FUNC(0x473E40)
int TMasterActionObj::Copy_473E40(TMasterActionObj* src)
{
    Copy_4774C0(src);
    type = 40;
    ffc = src->ffc;
    f100 = src->f100;
    f104 = src->f104;
    f108 = src->f108;
    f10a = src->f10a;
    f10c = src->f10c;
    f110 = src->f110;
    f114 = src->f114;
    f118 = src->f118;
    ff8 = src->ff8;
    return 1;
}

MATCH_FUNC(0x473EE0)
int TMasterActionObj::Load_473EE0(int fd, void** tbl2, void** tbl3)
{
#ifndef MATCHED_NATIVE
    short a;
    short b;

    Load_477570(fd, tbl2, tbl3);
    type = 40;
    sub_4BE980(fd, (char*)&ffc, 2);
    sub_4BE980(fd, (char*)&f100, 4);
    sub_4BE980(fd, (char*)&f104, 4);
    sub_4BE980(fd, (char*)&f108, 2);
    sub_4BE980(fd, (char*)&f10a, 2);
    sub_4BE980(fd, (char*)&f10c, 1);
    sub_4BE980(fd, (char*)&a, 2);
    if (g_6611fc >= 6.92f)
        sub_4BE980(fd, (char*)&b, 2);
    else
        b = a;
    sub_4BE980(fd, (char*)&f118, 1);
    f110 = a >= 0 ? tbl3[a] : 0;
    f114 = b >= 0 ? tbl3[b] : 0;
    if (g_6611fc < 11.24f) {
        ff8 = v64();
        ff8->Load_58A160(fd, tbl2, tbl3);
        TMasterActList* p = ff8;
        if (p) {
            p->Dtor_58A150();
            sub_5F90B0(p);
        }
    }
    ff8 = ((TMasterActList**)*(char**)(*(char**)((char*)g_6645c4 + 0x41c) + 0x18c))[f10];
    return 1;
#else
    return 1;
#endif
}

// 0x474050 — text-read the type-40 (action) record after the type-30 read;
// the action list comes from the world table, +0xfc = first entry with +4 set.
MATCH_FUNC(0x474050)
int TMasterActionObj::Read_474050(void* f, int a2, int a3, int a4)
{
#ifndef MATCHED_NATIVE
    short c10c, a, b, c118;
    void** tbl3 = (void**)a3;

    Read_4776E0(f, a2, a3, a4);
    type = 40;
    ((TMasterScan8b)sub_5FE1FC)(f, (char*)ADDR(0x652d88), &f100, &f104, &f108, &f10a, &c10c, &a, &b, &c118);
    f10c = (char)c10c;
    f118 = (char)c118;
    f110 = a >= 0 ? tbl3[a] : 0;
    f114 = b >= 0 ? tbl3[b] : 0;
    ff8 = ((TMasterActList**)*(char**)(*(char**)((char*)g_6645c4 + 0x41c) + 0x18c))[f10];
    ffc = -1;
    for (int i = 0; i < ff8->count; i++) {
        if (ff8->items[i]->f4) {
            ffc = i;
            break;
        }
    }
#endif
    return 1;
}

// 0x474160 — table-load the type-40 record: base load, copy the type-40
// fields from the same-id record in tbl (if any), action list from the world
// table, then read +0x100 and +0x104.
MATCH_FUNC(0x474160)
int TMasterActionObj::Load_474160(int fd, void** tbl, int a3, int a4)
{
    Load_4777D0(fd, tbl, a3, a4);
    TMasterActionObj* src = (TMasterActionObj*)tbl[((S4781E0*)this)->f12];
    type = 40;
    if (src) {
        ffc = src->ffc;
        f100 = src->f100;
        f104 = src->f104;
        f108 = src->f108;
        f10a = src->f10a;
        f10c = src->f10c;
        f110 = src->f110;
        f114 = src->f114;
        f118 = src->f118;
    }
    ff8 = ((TMasterActList**)*(char**)(*(char**)((char*)g_6645c4 + 0x41c) + 0x18c))[f10];
    sub_4BE980(fd, (char*)&f100, 4);
    sub_4BE980(fd, (char*)&f104, 4);
    return 1;
}

// 0x474390 — clone: new 0x11C-byte type-40 record copied from this.
MATCH_FUNC(0x474390)
TMasterActionObj* TMasterActionObj::Clone_474390()
{
#ifndef MATCHED_NATIVE
    return (TMasterActionObj*)new TMasterCopy40_473C10(this, 1);
#else
    return 0;
#endif
}

// 0x474430 — find the action-list entry whose id (+6) is `id` (-1: none).
MATCH_FUNC(0x474430)
TMasterActEntry* TMasterActionObj::FindAct_474430(int id)
{
    if (id != -1) {
        TMasterActList* l = ff8;
        for (int i = 0; i < l->count; i++) {
            if (id == l->items[i]->id)
                return l->items[i];
        }
    }
    return 0;
}

// 0x4745D0 — save the type-40 record after the type-30 save 0x477C60.
MATCH_FUNC(0x4745D0)
void TMasterActionObj::Save_4745D0(int fd)
{
    Save_477C60(fd);
    sub_4BEBD0(fd, (char*)&f100, 4);
    sub_4BEBD0(fd, (char*)&f104, 4);
}

#ifndef MATCHED_NATIVE
// 0x474790 — type-20 copy ctor (vtable 0x620D6C).
MATCH_FUNC(0x474790)
TMasterCopy20_474790::TMasterCopy20_474790(void* src, int copy) : TMasterCopyBase10(src)
{
    *(int*)this = 0x620d6c;
    if (copy)
        ((C_vt620D6C*)this)->Copy_4749B0((C_vt620D6C*)src);
}

// 0x474840 — type-20 load ctor (vtable 0x620D6C).
MATCH_FUNC(0x474840)
TMasterLoad20_474840::TMasterLoad20_474840(int fd, void** tbl2, void** tbl3, int load)
    : TMasterLoadBase10(fd, tbl2, tbl3)
{
    *(int*)this = 0x620d6c;
    if (load)
        ((C_vt620D6C*)this)->Load_4749E0(fd, tbl2, tbl3);
}

// 0x4748B0 — type-20 text-read ctor (vtable 0x620D6C).
MATCH_FUNC(0x4748B0)
TMasterRead20_4748B0::TMasterRead20_4748B0(void* f, int a2, int a3, int a4, int rd)
    : TMasterReadBase10(f, a2, a3, a4)
{
    *(int*)this = 0x620d6c;
    if (rd)
        ((C_vt620D6C*)this)->Read_474A20(f, a2, a3, a4);
}

// 0x474930 — type-20 table-load ctor (vtable 0x620D6C).
MATCH_FUNC(0x474930)
TMasterTbl20_474930::TMasterTbl20_474930(int fd, void** tbl, int a3, int a4, int ld)
    : TMasterTblBase10(fd, tbl, a3, a4)
{
    *(int*)this = 0x620d6c;
    if (ld)
        ((C_vt620D6C*)this)->Load_474A70(fd, tbl, a3, a4);
}
#endif

// 0x4749B0 — copy the type-20 record: base copy, then the float at +0xc4.
MATCH_FUNC(0x4749B0)
int C_vt620D6C::Copy_4749B0(C_vt620D6C* src)
{
    ((S4781E0*)this)->Copy_477EA0((S4781E0*)src);
    type = 20;
    fc4 = src->fc4;
    return 1;
}

// 0x4749E0 — load the type-20 record: base load, then the float at +0xc4.
MATCH_FUNC(0x4749E0)
int C_vt620D6C::Load_4749E0(int fd, void** tbl2, void** tbl3)
{
    ((S4781E0*)this)->Load_4781E0(fd, tbl2, tbl3);
    type = 20;
    sub_4BE980(fd, (char*)&fc4, 4);
    return 1;
}

// 0x474A20 — text-read the type-20 record: base read, then the float at +0xc4.
MATCH_FUNC(0x474A20)
int C_vt620D6C::Read_474A20(void* f, int a2, int a3, int a4)
{
    ((S4781E0*)this)->Read_4788C0(f, a2, a3, a4);
    type = 20;
    ((TMasterScanF1)sub_5FE1FC)(f, (char*)ADDR(0x652da8), &fc4);
    return 1;
}

// 0x474A70 — table-load the type-20 record: base load, then the float at +0xc4.
MATCH_FUNC(0x474A70)
int C_vt620D6C::Load_474A70(int fd, void** tbl, int a3, int a4)
{
    ((S4781E0*)this)->Load_478DD0(fd, tbl, a3, a4);
    type = 20;
    sub_4BE980(fd, (char*)&fc4, 4);
    return 1;
}

// 0x474B90 — clone: new 0xC8-byte type-20 record copied from this.
MATCH_FUNC(0x474B90)
C_vt620D6C* C_vt620D6C::Clone_474B90()
{
#ifndef MATCHED_NATIVE
    return (C_vt620D6C*)new TMasterCopy20_474790(this, 1);
#else
    return 0;
#endif
}

// 0x474C00 — type-20 update-from: base update 0x479350, then the float at +0xc4.
MATCH_FUNC(0x474C00)
void C_vt620D6C::Update_474C00(C_vt620D6C* src)
{
    ((S4781E0*)this)->Update_479350((S4781E0*)src);
    fc4 = src->fc4;
}

// 0x474C20 — attribute set: 5 sets the float at +0xc4, else the base.
MATCH_FUNC(0x474C20)
void C_vt620D6C::Set_474C20(float v, unsigned char attr)
{
    if (attr != 5) {
        ((S4781E0*)this)->Set_479760(v, attr);
        return;
    }
    fc4 = v;
}

// 0x474C50 — attribute add: 5 adds to the float at +0xc4, else the base.
MATCH_FUNC(0x474C50)
void C_vt620D6C::Add_474C50(float v, unsigned char attr)
{
    if (attr != 5) {
        ((S4781E0*)this)->Add_479830(v, attr);
        return;
    }
    fc4 = v + fc4;
}

// 0x474C80 — attribute multiply: 5 scales the float at +0xc4, else the base.
MATCH_FUNC(0x474C80)
void C_vt620D6C::Mul_474C80(float v, unsigned char attr)
{
    if (attr != 5) {
        ((S4781E0*)this)->Mul_479910(v, attr);
        return;
    }
    fc4 = v * fc4;
}

#ifndef MATCHED_NATIVE
// 0x474D10 — type-50 copy ctor (vtable 0x620E50).
MATCH_FUNC(0x474D10)
TMasterCopy50_474D10::TMasterCopy50_474D10(void* src, int copy) : TMasterCopyBase40(src)
{
    *(int*)this = 0x620e50;
    if (copy)
        ((TMasterCombatObj*)this)->Copy_474F00((TMasterCombatObj*)src);
}

// 0x474D90 — type-50 load ctor (vtable 0x620E50).
MATCH_FUNC(0x474D90)
TMasterLoad50_474D90::TMasterLoad50_474D90(int fd, void** tbl2, void** tbl3, int load)
    : TMasterLoadBase40(fd, tbl2, tbl3)
{
    *(int*)this = 0x620e50;
    if (load)
        ((TMasterCombatObj*)this)->Load_4750D0(fd, tbl2, tbl3);
}

// 0x474E00 — type-50 text-read ctor (vtable 0x620E50).
MATCH_FUNC(0x474E00)
TMasterRead50_474E00::TMasterRead50_474E00(void* f, int a2, int a3, int a4, int rd)
    : TMasterReadBase40(f, a2, a3, a4)
{
    *(int*)this = 0x620e50;
    if (rd)
        ((TMasterCombatObj*)this)->Read_475450(f, a2, a3, a4);
}

// 0x474E80 — type-50 table-load ctor (vtable 0x620E50).
MATCH_FUNC(0x474E80)
TMasterTbl50_474E80::TMasterTbl50_474E80(int fd, void** tbl, int a3, int a4, int ld)
    : TMasterTblBase40(fd, tbl, a3, a4)
{
    *(int*)this = 0x620e50;
    if (ld)
        ((TMasterCombatObj*)this)->Load_475720(fd, tbl, a3, a4);
}
#endif

// 0x474F00 — copy the type-50 (combat) record from src after the base copy.
#pragma intrinsic(memcpy)
MATCH_FUNC(0x474F00)
int TMasterCombatObj::Copy_474F00(TMasterCombatObj* src)
{
#ifndef MATCHED_NATIVE
    Copy_473E40(src);
    type = 50;
    f11c = src->f11c;
    f120 = src->f120;
    f128 = src->f128;
    if (f128 > 0) {
        f12c = (TMasterAttack*)sub_5F8FF0(f128, 4);
        memcpy(f12c, src->f12c, f128 * 4);
    } else {
        f12c = 0;
    }
    f122 = src->f122;
    if (f122 > 0) {
        f124 = (TMasterAttack*)sub_5F8FF0(f122, 4);
        memcpy(f124, src->f124, f122 * 4);
    } else {
        f124 = 0;
    }
    f130 = src->f130;
    f134 = src->f134;
    f138 = src->f138;
    f140 = src->f140;
    f144 = src->f144;
    f146 = src->f146;
    f148 = src->f148;
    f14a = src->f14a;
    f14c = src->f14c;
    f150 = src->f150;
    f154 = src->f154;
    f13c = src->f13c;
    f158 = src->f158;
    f15c = src->f15c;
    f15e = src->f15e;
    f160 = src->f160;
    f164 = src->f164;
    f168 = src->f168;
#endif
    return 1;
}

MATCH_FUNC(0x4750D0)
int TMasterCombatObj::Load_4750D0(int fd, void** tbl2, void** tbl3)
{
#ifndef MATCHED_NATIVE
    short s;
    int i;

    Load_473EE0(fd, tbl2, tbl3);
    type = 50;
    sub_4BE980(fd, (char*)&f120, 1);
    sub_4BE980(fd, (char*)&f128, 2);
    if (f128 > 0) {
        f12c = (TMasterAttack*)sub_5F8FF0(f128, 4);
        sub_4BE980(fd, (char*)f12c, f128 * 4);
    } else {
        f12c = 0;
    }
    sub_4BE980(fd, (char*)&f122, 2);
    if (f122 > 0) {
        f124 = (TMasterAttack*)sub_5F8FF0(f122, 4);
        sub_4BE980(fd, (char*)f124, f122 * 4);
    } else {
        f124 = 0;
    }
    sub_4BE980(fd, (char*)&f130, 2);
    sub_4BE980(fd, (char*)&f134, 4);
    sub_4BE980(fd, (char*)&f138, 4);
    sub_4BE980(fd, (char*)&f140, 4);
    sub_4BE980(fd, (char*)&f144, 2);
    sub_4BE980(fd, (char*)&f146, 2);
    sub_4BE980(fd, (char*)&f148, 1);
    sub_4BE980(fd, (char*)&f14a, 2);
    sub_4BE980(fd, (char*)&f14c, 4);
    sub_4BE980(fd, (char*)&f150, 4);
    sub_4BE980(fd, (char*)&f154, 4);
    sub_4BE980(fd, (char*)&f13c, 1);
    sub_4BE980(fd, (char*)&f158, 4);
    if (g_6611fc >= 10.36f) {
        sub_4BE980(fd, (char*)&f168, 4);
    } else {
        f168 = f146;
        f146 = 0;
    }
    sub_4BE980(fd, (char*)&s, 2);
    f11c = s >= 0 ? tbl2[s] : 0;
    if (g_6611fc >= 7.01f) {
        sub_4BE980(fd, (char*)&f15c, 2);
        sub_4BE980(fd, (char*)&f15e, 2);
        sub_4BE980(fd, (char*)&f160, 4);
        sub_4BE980(fd, (char*)&f164, 4);
        return 1;
    }
    f15c = -1;
    if (f124) {
        for (i = 0; i < f122; i++) {
            if (f124[i].a == 4 && f124[i].b > f15c)
                f15c = f124[i].b;
        }
    }
    if (f15c == -1) {
        f15c = f120;
        if (f124) {
            for (i = 0; i < f122; i++) {
                if (f124[i].b > f15c)
                    f15c = f124[i].b;
            }
        }
    }
    f15e = 0;
    if (f12c) {
        for (i = 0; i < f128; i++) {
            if ((f12c[i].a == 4 || f12c[i].a == 3) && f12c[i].b > f15e)
                f15e = f12c[i].b;
        }
    }
    if (f15e == 0 && f12c) {
        for (i = 0; i < f128; i++) {
            if (f12c[i].b > f15e)
                f15e = f12c[i].b;
        }
    }
    f160 = f134;
    f164 = f140;
    return 1;
#else
    return 1;
#endif
}

// 0x475450 — text-read the type-50 (combat) record after the type-40 read:
// scalars, then the armour (+0x124) and attack (+0x12c) pair lists, then the
// derived +0x15c/+0x15e maxima as in 0x4750D0.
MATCH_FUNC(0x475450)
int TMasterCombatObj::Read_475450(void* f, int a2, int a3, int a4)
{
#ifndef MATCHED_NATIVE
    short s, c120, c148, c14a, c13c;
    short i;
    int j;
    void** tbl2 = (void**)a2;

    Read_474050(f, a2, a3, a4);
    type = 50;
    ((TMasterScan18)sub_5FE1FC)(f, (char*)ADDR(0x652db4), &s, &c120, &f122, &f128, &f130, &f134,
                                &f138, &f140, &f144, &f146, &c148, &c14a, &f14c, &f150, &f154,
                                &c13c, &f158, &f168);
    if (f122 > 0) {
        f124 = (TMasterAttack*)sub_5F8FF0(f122, 4);
        for (i = 0; i < f122; i++)
            ((TMasterScan2)sub_5FE1FC)(f, (char*)ADDR(0x652dac), &f124[i].a, &f124[i].b);
    } else {
        f124 = 0;
    }
    if (f128 > 0) {
        f12c = (TMasterAttack*)sub_5F8FF0(f128, 4);
        for (i = 0; i < f128; i++)
            ((TMasterScan2)sub_5FE1FC)(f, (char*)ADDR(0x652dac), &f12c[i].a, &f12c[i].b);
    } else {
        f12c = 0;
    }
    f11c = s >= 0 ? tbl2[s] : 0;
    f13c = (char)c13c;
    f120 = (unsigned char)c120;
    f148 = (char)c148;
    f14a = (unsigned char)c14a;
    f15c = -1;
    if (f124) {
        for (j = 0; j < f122; j++) {
            if (f124[j].a == 4 && f124[j].b > f15c)
                f15c = f124[j].b;
        }
    }
    if (f15c == -1) {
        f15c = f120;
        if (f124) {
            for (j = 0; j < f122; j++) {
                if (f124[j].b > f15c)
                    f15c = f124[j].b;
            }
        }
    }
    f15e = 0;
    for (j = 0; j < f128; j++) {
        if (f12c && (f12c[j].a == 4 || f12c[j].a == 3) && f12c[j].b > f15e)
            f15e = f12c[j].b;
    }
    if (f15e == 0 && f12c) {
        for (j = 0; j < f128; j++) {
            if (f12c[j].b > f15e)
                f15e = f12c[j].b;
        }
    }
    f160 = f134;
    f164 = f140;
#endif
    return 1;
}

// 0x475720 — table-load the type-50 record: base load, copy the scalar type-50
// fields from the same-id record in tbl (if any), then read the attack/armour
// arrays and the overrides from fd.
MATCH_FUNC(0x475720)
int TMasterCombatObj::Load_475720(int fd, void** tbl, int a3, int a4)
{
#ifndef MATCHED_NATIVE
    Load_474160(fd, tbl, a3, a4);
    TMasterCombatObj* src = (TMasterCombatObj*)tbl[((S4781E0*)this)->f12];
    type = 50;
    if (src) {
        f11c = src->f11c;
        f120 = src->f120;
        f130 = src->f130;
        f134 = src->f134;
        f138 = src->f138;
        f140 = src->f140;
        f144 = src->f144;
        f146 = src->f146;
        f148 = src->f148;
        f14a = src->f14a;
        f14c = src->f14c;
        f150 = src->f150;
        f154 = src->f154;
        f13c = src->f13c;
        f158 = src->f158;
        f15c = src->f15c;
        f15e = src->f15e;
        f160 = src->f160;
        f164 = src->f164;
        f168 = src->f168;
    }
    sub_4BE980(fd, (char*)&f120, 1);
    sub_4BE980(fd, (char*)&f128, 2);
    if (f128 > 0) {
        f12c = (TMasterAttack*)sub_5F8FF0(f128, 4);
        sub_4BE980(fd, (char*)f12c, f128 * 4);
    } else {
        f12c = 0;
    }
    sub_4BE980(fd, (char*)&f122, 2);
    if (f122 > 0) {
        f124 = (TMasterAttack*)sub_5F8FF0(f122, 4);
        sub_4BE980(fd, (char*)f124, f122 * 4);
    } else {
        f124 = 0;
    }
    sub_4BE980(fd, (char*)&f140, 4);
    sub_4BE980(fd, (char*)&f134, 4);
    sub_4BE980(fd, (char*)&f146, 2);
    sub_4BE980(fd, (char*)&f144, 2);
    sub_4BE980(fd, (char*)&f130, 2);
    sub_4BE980(fd, (char*)&f134, 4);
    sub_4BE980(fd, (char*)&f138, 4);
    sub_4BE980(fd, (char*)&f158, 4);
#endif
    return 1;
}

#ifndef MATCHED_NATIVE
// 0x475980 — type-50 dtor body (vtable 0x620E50): free the two attack arrays,
// then run the type-40 dtor body 0x474250.
class TMasterDtorCalls {
public:
    void Dtor40_474250();
};
MATCH_FUNC(0x475980)
void TMasterCombatObj::Dtor_475980()
{
    *(int*)this = 0x620e50;
    if (f12c) {
        sub_5F90B0(f12c);
        f12c = 0;
    }
    if (f124) {
        sub_5F90B0(f124);
        f124 = 0;
    }
    ((TMasterDtorCalls*)this)->Dtor40_474250();
}

// 0x475AA0 — clone: new 0x16C-byte type-50 record copied from this.
MATCH_FUNC(0x475AA0)
void* TMasterCombatObj::Clone_475AA0()
{
#ifndef MATCHED_NATIVE
    return new TMasterCopy50_474D10(this, 1);
#else
    return 0;
#endif
}

// 0x475E70 — type-50 slot +0x0C: add v to the attribute selected by the low
// byte of id (6 +0xD0, 10 +0x140, 11 +0x146, 12 +0x134, 15 +0x120, 16 +0x144,
// 18 sets +0x130, 20 +0x158, 22 +0x138); ids 8/9 add the low byte of (int)v to
// the attack/armour entry whose class is the next byte. Other ids go to the
// type-40 slot 0x474550.
class TMasterAttrCalls {
public:
    void Add40_474550(float v, int id);
    void Mul40_474590(float v, int id);
    void Set40_474510(float v, int id);
};

// 0x475B10 — type-50 update-from: type-40 update 0x474480, then copy the
// type-50 fields, reallocating the attack (+0x12C) and armour (+0x124) tables.
MATCH_FUNC(0x475B10)
void TMasterCombatObj::Update_475B10(TMasterCombatObj* src)
{
#ifndef MATCHED_NATIVE
    Update_474480(src);
    f11c = src->f11c;
    f120 = src->f120;
    f128 = src->f128;
    if (f12c)
        sub_5F90B0(f12c);
    if (f128 > 0) {
        f12c = (TMasterAttack*)sub_5F8FF0(f128, 4);
        memcpy(f12c, src->f12c, f128 * 4);
    } else {
        f12c = 0;
    }
    f122 = src->f122;
    if (f124)
        sub_5F90B0(f124);
    if (f122 > 0) {
        f124 = (TMasterAttack*)sub_5F8FF0(f122, 4);
        memcpy(f124, src->f124, f122 * 4);
    } else {
        f124 = 0;
    }
    f130 = src->f130;
    f134 = src->f134;
    f138 = src->f138;
    f140 = src->f140;
    f144 = src->f144;
    f146 = src->f146;
    f148 = src->f148;
    f14a = src->f14a;
    f14c = src->f14c;
    f150 = src->f150;
    f154 = src->f154;
    f13c = src->f13c;
    f158 = src->f158;
    f15c = src->f15c;
    f15e = src->f15e;
    f160 = src->f160;
    f164 = src->f164;
    f168 = src->f168;
#endif
}

// 0x475D00 — type-50 slot +0x08: set the attribute selected by the low byte of
// id (fields as 0x475E70); ids 8/9 set the armour/attack entry indexed by the
// next byte of (int)v to its low byte. Other ids go to the type-40 slot 0x474510.
MATCH_FUNC(0x475D00)
void TMasterCombatObj::Set_475D00(float v, int id)
{
    switch ((unsigned char)id) {
    case 8: {
        int iv = (int)v;
        unsigned short i = (unsigned short)((iv >> 8) & 0xff);
        if (f124 && i < f122)
            f124[i].b = (short)(iv & 0xff);
        return;
    }
    case 9: {
        int iv = (int)v;
        unsigned short i = (unsigned short)((iv >> 8) & 0xff);
        if (f12c && i < f128)
            f12c[i].b = (short)(iv & 0xff);
        return;
    }
    case 10:
        f140 = v;
        return;
    case 11:
        f146 = (short)(int)v;
        return;
    case 12:
        f134 = v;
        return;
    case 15:
        f120 = (unsigned char)(int)v;
        return;
    case 16:
        f144 = (unsigned char)(int)v;
        return;
    case 18:
        f130 = (short)(int)v;
        return;
    case 20:
        *(float*)&f158 = v;
        return;
    case 22:
        f138 = v;
        return;
    default:
        ((TMasterAttrCalls*)this)->Set40_474510(v, id);
        return;
    }
}

MATCH_FUNC(0x475E70)
void TMasterCombatObj::Add_475E70(float v, int id)
{
    switch ((unsigned char)id) {
    case 8: {
        int iv = (int)v;
        unsigned short cls = (iv >> 8) & 0xff;
        if (f124) {
            for (unsigned short i = 0; i < f122; i++) {
                if (f124[i].a == cls) {
                    f124[i].b += iv & 0xff;
                    return;
                }
            }
        }
        return;
    }
    case 9: {
        int iv = (int)v;
        unsigned short cls = (iv >> 8) & 0xff;
        if (f12c) {
            for (unsigned short i = 0; i < f128; i++) {
                if (f12c[i].a == cls) {
                    f12c[i].b += iv & 0xff;
                    return;
                }
            }
        }
        return;
    }
    case 6:
        *(float*)&fd0 += v;
        return;
    case 10:
        f140 += v;
        return;
    case 11:
        f146 += (short)(int)v;
        return;
    case 12:
        f134 += v;
        return;
    case 15:
        f120 += (unsigned char)(int)v;
        return;
    case 16:
        f144 += (short)(int)v;
        return;
    case 18:
        f130 = (short)(int)v;
        return;
    case 20:
        *(float*)&f158 += v;
        return;
    case 22:
        f138 += v;
        return;
    default:
        ((TMasterAttrCalls*)this)->Add40_474550(v, id);
        return;
    }
}

// 0x476090 — type-50 slot +0x10: the multiply counterpart of 0x475E70
// (integer fields rounded with +0.5; ids 8/9 scale the entry by the low byte
// of (int)v in percent). Other ids go to the type-40 slot 0x474590.
// The float temps pct/fb give the original's fild + fmulp (no fimul) and its
// shared tail between cases 8 and 9.
MATCH_FUNC(0x476090)
void TMasterCombatObj::Mul_476090(float v, int id)
{
    int iv;
    unsigned short i;
    switch ((unsigned char)id) {
    case 8: {
        iv = (int)v;
        unsigned short cls = (iv >> 8) & 0xff;
        if (f124) {
            for (i = 0; i < f122; i++) {
                if (f124[i].a == cls) {
                    short* p = &f124[i].b;
                    float pct = (iv & 0xff) * 0.01f;
                    float fb = *p;
                    *p = (short)(pct * fb + 0.5f);
                    return;
                }
            }
        }
        return;
    }
    case 9: {
        iv = (int)v;
        unsigned short cls = (iv >> 8) & 0xff;
        if (f12c) {
            for (i = 0; i < f128; i++) {
                if (f12c[i].a == cls) {
                    short* p = &f12c[i].b;
                    float pct = (iv & 0xff) * 0.01f;
                    float fb = *p;
                    *p = (short)(pct * fb + 0.5f);
                    return;
                }
            }
        }
        return;
    }
    case 6:
        *(float*)&fd0 *= v;
        return;
    case 10:
        f140 *= v;
        return;
    case 11:
        f146 = (short)(f146 * v + 0.5f);
        return;
    case 12:
        f134 *= v;
        return;
    case 15:
        f120 = (unsigned char)(f120 * v + 0.5f);
        return;
    case 16:
        f144 = (short)(f144 * v + 0.5f);
        return;
    case 18:
        f130 = (short)(f130 * v + 0.5f);
        return;
    case 20:
        *(float*)&f158 *= v;
        return;
    case 22:
        f138 *= v;
        return;
    default:
        ((TMasterAttrCalls*)this)->Mul40_474590(v, id);
        return;
    }
}
#endif

// 0x476350 — write the type-50 record after the type-40 part (0x4745D0):
// armour byte, attack and armour tables (count + entries), then the combat
// scalars (+0x134 twice, as in the original).
MATCH_FUNC(0x476350)
void TMasterCombatObj::Write_476350(int fd)
{
    Save_4745D0(fd);
    sub_4BEBD0(fd, (char*)&f120, 1);
    sub_4BEBD0(fd, (char*)&f128, 2);
    if (f128 > 0)
        sub_4BEBD0(fd, (char*)f12c, f128 * 4);
    sub_4BEBD0(fd, (char*)&f122, 2);
    if (f122 > 0)
        sub_4BEBD0(fd, (char*)f124, f122 * 4);
    sub_4BEBD0(fd, (char*)&f140, 4);
    sub_4BEBD0(fd, (char*)&f134, 4);
    sub_4BEBD0(fd, (char*)&f146, 2);
    sub_4BEBD0(fd, (char*)&f144, 2);
    sub_4BEBD0(fd, (char*)&f130, 2);
    sub_4BEBD0(fd, (char*)&f134, 4);
    sub_4BEBD0(fd, (char*)&f138, 4);
    sub_4BEBD0(fd, (char*)&f158, 4);
}

// 0x476450 — save the type-50 record after the type-40 save 0x474610; the
// +0x11C object is saved as its +0x72 id (-1 when absent).
struct TMasterId72 {
    char pad_00[0x72];
    short id_72;                  // +0x72
};
MATCH_FUNC(0x476450)
void TMasterCombatObj::Save_476450(int fd)
{
    short id;
    Save_474610(fd);
    if (f11c)
        id = ((TMasterId72*)f11c)->id_72;
    else
        id = -1;
    sub_4BEBD0(fd, (char*)&f120, 1);
    sub_4BEBD0(fd, (char*)&f128, 2);
    if (f12c)
        sub_4BEBD0(fd, (char*)f12c, f128 * 4);
    sub_4BEBD0(fd, (char*)&f122, 2);
    if (f124)
        sub_4BEBD0(fd, (char*)f124, f122 * 4);
    sub_4BEBD0(fd, (char*)&f130, 2);
    sub_4BEBD0(fd, (char*)&f134, 4);
    sub_4BEBD0(fd, (char*)&f138, 4);
    sub_4BEBD0(fd, (char*)&f140, 4);
    sub_4BEBD0(fd, (char*)&f144, 2);
    sub_4BEBD0(fd, (char*)&f146, 2);
    sub_4BEBD0(fd, (char*)&f148, 1);
    sub_4BEBD0(fd, (char*)&f14a, 2);
    sub_4BEBD0(fd, (char*)&f14c, 4);
    sub_4BEBD0(fd, (char*)&f150, 4);
    sub_4BEBD0(fd, (char*)&f154, 4);
    sub_4BEBD0(fd, (char*)&f13c, 1);
    sub_4BEBD0(fd, (char*)&f158, 4);
    sub_4BEBD0(fd, (char*)&f168, 4);
    sub_4BEBD0(fd, (char*)&id, 2);
    sub_4BEBD0(fd, (char*)&f15c, 2);
    sub_4BEBD0(fd, (char*)&f15e, 2);
    sub_4BEBD0(fd, (char*)&f160, 4);
    sub_4BEBD0(fd, (char*)&f164, 4);
}

// 0x476620 — damage this type takes from an attacker type: for each attack
// entry, (attack - matching armour, default +0x120) when positive, summed;
// at least 1.
MATCH_FUNC(0x476620)
int TMasterCombatObj::Damage_476620(TMasterCombatObj* att)
{
    float total = 0.0f;
    int n = att->f128;
    TMasterAttack* atk = att->f12c;
    if (atk && 0 < n) {
        for (int i = 0; i < n; i++) {
            int armour = f120;
            int m;
            if (f124 && (m = f122) > 0) {
                for (int j = 0; j < m; j++) {
                    if (f124[j].a == atk[i].a)
                        armour = f124[j].b;
                }
            }
            float d = (float)atk[i].b - armour;
            if (d > 0.0)
                total += d;
        }
    }
    if (total < 1.0)
        total = 1.0f;
    return (int)total;
}

#ifndef MATCHED_NATIVE
// 0x4766F0 — type-25 copy ctor (vtable 0x620F40).
MATCH_FUNC(0x4766F0)
TMasterCopy25_4766F0::TMasterCopy25_4766F0(void* src, int copy) : TMasterCopyBase20(src)
{
    *(int*)this = 0x620f40;
    if (copy)
        ((C_vt620F40*)this)->Copy_4768E0((C_vt620F40*)src);
}

// 0x476770 — type-25 load ctor (vtable 0x620F40).
MATCH_FUNC(0x476770)
TMasterLoad25_476770::TMasterLoad25_476770(int fd, void** tbl2, void** tbl3, int load)
    : TMasterLoadBase20(fd, tbl2, tbl3)
{
    *(int*)this = 0x620f40;
    if (load)
        ((C_vt620F40*)this)->Load_476900(fd, tbl2, tbl3);
}

// 0x4767E0 — type-25 text-read ctor (vtable 0x620F40).
MATCH_FUNC(0x4767E0)
TMasterRead25_4767E0::TMasterRead25_4767E0(void* f, int a2, int a3, int a4, int rd)
    : TMasterReadBase20(f, a2, a3, a4)
{
    *(int*)this = 0x620f40;
    if (rd)
        ((C_vt620F40*)this)->Read_476930(f, a2, a3, a4);
}

// 0x476860 — type-25 table-load ctor (vtable 0x620F40).
MATCH_FUNC(0x476860)
TMasterTbl25_476860::TMasterTbl25_476860(int fd, void** tbl, int a3, int a4, int ld)
    : TMasterTblBase20(fd, tbl, a3, a4)
{
    *(int*)this = 0x620f40;
    if (ld)
        ((C_vt620F40*)this)->Load_476970(fd, tbl, a3, a4);
}
#endif

// 0x4768E0 — copy the type-25 record (type-20 copy, +0x6d forced to 3).
MATCH_FUNC(0x4768E0)
int C_vt620F40::Copy_4768E0(C_vt620F40* src)
{
    Copy_4749B0(src);
    type = 25;
    f6d = 3;
    return 1;
}

// 0x476900 — load the type-25 record (the type-20 load, retyped).
MATCH_FUNC(0x476900)
int C_vt620F40::Load_476900(int fd, void** tbl2, void** tbl3)
{
    Load_4749E0(fd, tbl2, tbl3);
    type = 25;
    return 1;
}

// 0x476930 — text-read the type-25 record (type-20 read, +0xb0 set).
MATCH_FUNC(0x476930)
int C_vt620F40::Read_476930(void* f, int a2, int a3, int a4)
{
    Read_474A20(f, a2, a3, a4);
    type = 25;
    fb0 = 1;
    return 1;
}

// 0x476970 — table-load the type-25 record (type-20 load, +0x6d forced to 3).
MATCH_FUNC(0x476970)
int C_vt620F40::Load_476970(int fd, void** tbl, int a3, int a4)
{
    Load_474A70(fd, tbl, a3, a4);
    type = 25;
    f6d = 3;
    return 1;
}

#ifndef MATCHED_NATIVE
// 0x4769B0 / 0x476A90 — type-25 master record factory and clone.
// The returned pool object is a vtable-0x6205D0 unit; slot +0x2EC (index 187)
// takes the type record, world, x, y, a5 and the target as stack args.
#ifndef MATCHED_NATIVE
class T4769B0Obj {
public:
    virtual void d0();
    virtual void d1();
    virtual void d2();
    virtual void d3();
    virtual void d4();
    virtual void d5();
    virtual void d6();
    virtual void d7();
    virtual void d8();
    virtual void d9();
    virtual void d10();
    virtual void d11();
    virtual void d12();
    virtual void d13();
    virtual void d14();
    virtual void d15();
    virtual void d16();
    virtual void d17();
    virtual void d18();
    virtual void d19();
    virtual void d20();
    virtual void d21();
    virtual void d22();
    virtual void d23();
    virtual void d24();
    virtual void d25();
    virtual void d26();
    virtual void d27();
    virtual void d28();
    virtual void d29();
    virtual void d30();
    virtual void d31();
    virtual void d32();
    virtual void d33();
    virtual void d34();
    virtual void d35();
    virtual void d36();
    virtual void d37();
    virtual void d38();
    virtual void d39();
    virtual void d40();
    virtual void d41();
    virtual void d42();
    virtual void d43();
    virtual void d44();
    virtual void d45();
    virtual void d46();
    virtual void d47();
    virtual void d48();
    virtual void d49();
    virtual void d50();
    virtual void d51();
    virtual void d52();
    virtual void d53();
    virtual void d54();
    virtual void d55();
    virtual void d56();
    virtual void d57();
    virtual void d58();
    virtual void d59();
    virtual void d60();
    virtual void d61();
    virtual void d62();
    virtual void d63();
    virtual void d64();
    virtual void d65();
    virtual void d66();
    virtual void d67();
    virtual void d68();
    virtual void d69();
    virtual void d70();
    virtual void d71();
    virtual void d72();
    virtual void d73();
    virtual void d74();
    virtual void d75();
    virtual void d76();
    virtual void d77();
    virtual void d78();
    virtual void d79();
    virtual void d80();
    virtual void d81();
    virtual void d82();
    virtual void d83();
    virtual void d84();
    virtual void d85();
    virtual void d86();
    virtual void d87();
    virtual void d88();
    virtual void d89();
    virtual void d90();
    virtual void d91();
    virtual void d92();
    virtual void d93();
    virtual void d94();
    virtual void d95();
    virtual void d96();
    virtual void d97();
    virtual void d98();
    virtual void d99();
    virtual void d100();
    virtual void d101();
    virtual void d102();
    virtual void d103();
    virtual void d104();
    virtual void d105();
    virtual void d106();
    virtual void d107();
    virtual void d108();
    virtual void d109();
    virtual void d110();
    virtual void d111();
    virtual void d112();
    virtual void d113();
    virtual void d114();
    virtual void d115();
    virtual void d116();
    virtual void d117();
    virtual void d118();
    virtual void d119();
    virtual void d120();
    virtual void d121();
    virtual void d122();
    virtual void d123();
    virtual void d124();
    virtual void d125();
    virtual void d126();
    virtual void d127();
    virtual void d128();
    virtual void d129();
    virtual void d130();
    virtual void d131();
    virtual void d132();
    virtual void d133();
    virtual void d134();
    virtual void d135();
    virtual void d136();
    virtual void d137();
    virtual void d138();
    virtual void d139();
    virtual void d140();
    virtual void d141();
    virtual void d142();
    virtual void d143();
    virtual void d144();
    virtual void d145();
    virtual void d146();
    virtual void d147();
    virtual void d148();
    virtual void d149();
    virtual void d150();
    virtual void d151();
    virtual void d152();
    virtual void d153();
    virtual void d154();
    virtual void d155();
    virtual void d156();
    virtual void d157();
    virtual void d158();
    virtual void d159();
    virtual void d160();
    virtual void d161();
    virtual void d162();
    virtual void d163();
    virtual void d164();
    virtual void d165();
    virtual void d166();
    virtual void d167();
    virtual void d168();
    virtual void d169();
    virtual void d170();
    virtual void d171();
    virtual void d172();
    virtual void d173();
    virtual void d174();
    virtual void d175();
    virtual void d176();
    virtual void d177();
    virtual void d178();
    virtual void d179();
    virtual void d180();
    virtual void d181();
    virtual void d182();
    virtual void d183();
    virtual void d184();
    virtual void d185();
    virtual void d186();
    virtual void M_2EC(C_vt620F40* src, void* world, float x, float y, int a5, void* t); // +0x2EC
};
class T4769B0Pool {
public:
    T4769B0Obj* Find_5EA880(char type);
};
struct T4769B0World {
    char pad_00[0x8c];
    T4769B0Pool* pool_8c;         // +0x8C
};
class T45CEA0Object {
public:
    T45CEA0Object(int a1, int a2, float a3, float a4, int a5, int a6, void* t);
    char pad_00[0xcc];
};

// 0x4769B0 — make a type-25 unit: reuse a pool object when fb0 is set via
// 0x5EA880(type), else new the 0xCC-byte vtable-0x6205D0 unit through 0x45CEA0.
MATCH_FUNC(0x4769B0)
void* C_vt620F40::Make_4769B0(void* world, float x, float y, int a5, void* t)
{
    if (fb0) {
        T4769B0Obj* o = ((T4769B0World*)world)->pool_8c->Find_5EA880(type);
        if (o) {
            o->M_2EC(this, world, x, y, a5, t);
            return o;
        }
    }
    return new T45CEA0Object((int)this, (int)world, x, y, a5, 1, t);
}

// 0x476A90 — clone: new 0xC8-byte copy via the type-25 copy ctor 0x4766F0.
MATCH_FUNC(0x476A90)
void* C_vt620F40::Clone_476A90()
{
    return new TMasterCopy25_4766F0(this, 1);
}
#endif

// 0x476B30 — type-60 copy ctor (vtable 0x621028).
MATCH_FUNC(0x476B30)
TMasterCopy60_476B30::TMasterCopy60_476B30(void* src, int copy) : TMasterCopyBase50(src)
{
    *(int*)this = 0x621028;
    if (copy)
        ((TMasterMissileObj*)this)->Copy_476D20((TMasterMissileObj*)src);
}

// 0x476BB0 — type-60 load ctor (vtable 0x621028).
MATCH_FUNC(0x476BB0)
TMasterLoad60_476BB0::TMasterLoad60_476BB0(int fd, void** tbl2, void** tbl3, int load)
    : TMasterLoadBase50(fd, tbl2, tbl3)
{
    *(int*)this = 0x621028;
    if (load)
        ((TMasterMissileObj*)this)->Load_476D90(fd, tbl2, tbl3);
}

// 0x476C20 — type-60 text-read ctor (vtable 0x621028).
MATCH_FUNC(0x476C20)
TMasterRead60_476C20::TMasterRead60_476C20(void* f, int a2, int a3, int a4, int rd)
    : TMasterReadBase50(f, a2, a3, a4)
{
    *(int*)this = 0x621028;
    if (rd)
        ((TMasterMissileObj*)this)->Read_476E20(f, a2, a3, a4);
}

// 0x476CA0 — type-60 table-load ctor (vtable 0x621028).
MATCH_FUNC(0x476CA0)
TMasterTbl60_476CA0::TMasterTbl60_476CA0(int fd, void** tbl, int a3, int a4, int ld)
    : TMasterTblBase50(fd, tbl, a3, a4)
{
    *(int*)this = 0x621028;
    if (ld)
        ((TMasterMissileObj*)this)->Load_476EC0(fd, tbl, a3, a4);
}
#endif

// 0x476D20 — copy the type-60 record from src after the base copy.
MATCH_FUNC(0x476D20)
int TMasterMissileObj::Copy_476D20(TMasterMissileObj* src)
{
    Copy_474F00(src);
    type = 60;
    f16c = src->f16c;
    f16d = src->f16d;
    f16e = src->f16e;
    f16f = src->f16f;
    f170 = src->f170;
    f174 = src->f174;
    return 1;
}

// 0x476D90 — load the type-60 record after the base load.
MATCH_FUNC(0x476D90)
int TMasterMissileObj::Load_476D90(int fd, void** tbl2, void** tbl3)
{
    Load_4750D0(fd, tbl2, tbl3);
    type = 60;
    sub_4BE980(fd, &f16c, 1);
    sub_4BE980(fd, &f16d, 1);
    sub_4BE980(fd, &f16e, 1);
    sub_4BE980(fd, &f16f, 1);
    sub_4BE980(fd, &f170, 1);
    sub_4BE980(fd, (char*)&f174, 4);
    return 1;
}

// 0x476E20 — text-read the type-60 record after the base read.
MATCH_FUNC(0x476E20)
int TMasterMissileObj::Read_476E20(void* f, int a2, int a3, int a4)
{
    short c16c, c16d, c16e, c16f, c170;
    Read_475450(f, a2, a3, a4);
    fb0 = 1;
    type = 60;
    ((TMasterScan6)sub_5FE1FC)(f, (char*)ADDR(0x652df4), &c16c, &c16d, &c16e, &c16f, &c170, &f174);
    f16d = (char)c16d;
    f16e = (char)c16e;
    f16f = (char)c16f;
    f170 = (char)c170;
    f16c = (char)c16c;
    return 1;
}

// 0x476EC0 — table-load the type-60 record: base load, then copy the type-60
// fields from the same-id record in tbl (if any) and read byte +0x16d.
MATCH_FUNC(0x476EC0)
int TMasterMissileObj::Load_476EC0(int fd, void** tbl, int a3, int a4)
{
    Load_475720(fd, tbl, a3, a4);
    TMasterMissileObj* src = (TMasterMissileObj*)tbl[((S4781E0*)this)->f12];
    type = 60;
    if (src) {
        f16c = src->f16c;
        f16d = src->f16d;
        f16e = src->f16e;
        f16f = src->f16f;
        f170 = src->f170;
        f174 = src->f174;
    }
    sub_4BE980(fd, &f16d, 1);
    return 1;
}

// 0x477040 — clone: new 0x178-byte type-60 record copied from this.
MATCH_FUNC(0x477040)
TMasterMissileObj* TMasterMissileObj::Clone_477040()
{
#ifndef MATCHED_NATIVE
    return (TMasterMissileObj*)new TMasterCopy60_476B30(this, 1);
#else
    return 0;
#endif
}

// 0x4770B0 — type-60 update-from: base update 0x475B10, then the type-60 fields.
MATCH_FUNC(0x4770B0)
void TMasterMissileObj::Update_4770B0(TMasterMissileObj* src)
{
    Update_475B10(src);
    f16c = src->f16c;
    f16d = src->f16d;
    f16e = src->f16e;
    f16f = src->f16f;
    f170 = src->f170;
    f174 = src->f174;
}

// 0x477110 — type-60 slot +0x08 (set): id 19 also sets byte +0x16d.
MATCH_FUNC(0x477110)
void TMasterMissileObj::Set_477110(float v, int id)
{
    if ((unsigned char)id == 19)
        f16d = (char)v;
    Set_475D00(v, id);
}

// 0x477140 — type-60 slot +0x0C (add): id 19 also sets byte +0x16d.
MATCH_FUNC(0x477140)
void TMasterMissileObj::Add_477140(float v, int id)
{
    if ((unsigned char)id == 19)
        f16d = (char)v;
    Add_475E70(v, id);
}

// 0x477170 — type-60 slot +0x10 (mul): id 19 also sets byte +0x16d.
MATCH_FUNC(0x477170)
void TMasterMissileObj::Mul_477170(float v, int id)
{
    if ((unsigned char)id == 19)
        f16d = (char)v;
    Mul_476090(v, id);
}

// 0x4771D0 — save the type-60 record after the base save 0x476450.
MATCH_FUNC(0x4771D0)
void TMasterMissileObj::Save_4771D0(int fd)
{
    Save_476450(fd);
    sub_4BEBD0(fd, &f16c, 1);
    sub_4BEBD0(fd, &f16d, 1);
    sub_4BEBD0(fd, &f16e, 1);
    sub_4BEBD0(fd, &f16f, 1);
    sub_4BEBD0(fd, &f170, 1);
    sub_4BEBD0(fd, (char*)&f174, 4);
}

#ifndef MATCHED_NATIVE
// 0x477240 — type-30 copy ctor (vtable 0x621110): range defaults, then copy.
MATCH_FUNC(0x477240)
TMasterCopy30_477240::TMasterCopy30_477240(void* src, int copy) : TMasterCopyBase20(src)
{
    TMasterMovingObj* self = (TMasterMovingObj*)this;
    self->fe8 = 3.402823466e+38F;
    self->fec = 3.402823466e+38F;
    self->ff4 = 3.402823466e+38F;
    self->fe4 = 0;
    self->ff0 = 0;
    *(int*)this = 0x621110;
    if (copy)
        self->Copy_4774C0((TMasterMovingObj*)src);
}

// 0x4772F0 — type-30 load ctor (vtable 0x621110): range defaults, then load.
MATCH_FUNC(0x4772F0)
TMasterLoad30_4772F0::TMasterLoad30_4772F0(int fd, void** tbl2, void** tbl3, int load)
    : TMasterLoadBase20(fd, tbl2, tbl3)
{
    TMasterMovingObj* self = (TMasterMovingObj*)this;
    self->fe8 = 3.402823466e+38F;
    self->fec = 3.402823466e+38F;
    self->ff4 = 3.402823466e+38F;
    self->fe4 = 0;
    self->ff0 = 0;
    *(int*)this = 0x621110;
    if (load)
        self->Load_477570(fd, tbl2, tbl3);
}

// 0x477380 — type-30 text-read ctor (vtable 0x621110): range defaults, then read.
MATCH_FUNC(0x477380)
TMasterRead30_477380::TMasterRead30_477380(void* f, int a2, int a3, int a4, int rd)
    : TMasterReadBase20(f, a2, a3, a4)
{
    TMasterMovingObj* self = (TMasterMovingObj*)this;
    self->fe8 = 3.402823466e+38F;
    self->fec = 3.402823466e+38F;
    self->ff4 = 3.402823466e+38F;
    self->fe4 = 0;
    self->ff0 = 0;
    *(int*)this = 0x621110;
    if (rd)
        self->Read_4776E0(f, a2, a3, a4);
}

// 0x477420 — type-30 table-load ctor (vtable 0x621110): range defaults, then load.
MATCH_FUNC(0x477420)
TMasterTbl30_477420::TMasterTbl30_477420(int fd, void** tbl, int a3, int a4, int ld)
    : TMasterTblBase20(fd, tbl, a3, a4)
{
    TMasterMovingObj* self = (TMasterMovingObj*)this;
    self->fe8 = 3.402823466e+38F;
    self->fec = 3.402823466e+38F;
    self->ff4 = 3.402823466e+38F;
    self->fe4 = 0;
    self->ff0 = 0;
    *(int*)this = 0x621110;
    if (ld)
        self->Load_4777D0(fd, tbl, a3, a4);
}
#endif

// 0x4774C0 — copy the type-30 (moving) record from src after the base copy;
// the range floats reset to their defaults and v50 recomputes them.
MATCH_FUNC(0x4774C0)
int TMasterMovingObj::Copy_4774C0(TMasterMovingObj* src)
{
    Copy_4749B0(src);
    type = 30;
    fc8 = src->fc8;
    fcc = src->fcc;
    fd0 = src->fd0;
    fd4 = src->fd4;
    fd6 = src->fd6;
    fd8 = src->fd8;
    fdc = src->fdc;
    fe0 = src->fe0;
    fe4 = 0;
    fe8 = 3.402823466e+38F;
    fec = 3.402823466e+38F;
    ff0 = 0;
    ff4 = 3.402823466e+38F;
    v50();
    return 1;
}

MATCH_FUNC(0x477570)
int TMasterMovingObj::Load_477570(int fd, void** tbl2, void** tbl3)
{
#ifndef MATCHED_NATIVE
    short a;
    short b;

    Load_4749E0(fd, tbl2, tbl3);
    type = 30;
    sub_4BE980(fd, (char*)&a, 2);
    sub_4BE980(fd, (char*)&b, 2);
    sub_4BE980(fd, (char*)&fd0, 4);
    sub_4BE980(fd, (char*)&fd4, 1);
    sub_4BE980(fd, (char*)&fd6, 2);
    sub_4BE980(fd, (char*)&fd8, 1);
    sub_4BE980(fd, (char*)&fdc, 4);
    sub_4BE980(fd, (char*)&fe0, 1);
    fc8 = a >= 0 ? tbl2[a] : 0;
    fcc = b >= 0 ? tbl2[b] : 0;
    if (g_6611fc >= 10.28f) {
        sub_4BE980(fd, (char*)&fe4, 4);
        sub_4BE980(fd, (char*)&fe8, 4);
        sub_4BE980(fd, (char*)&fec, 4);
        sub_4BE980(fd, (char*)&ff0, 4);
        sub_4BE980(fd, (char*)&ff4, 4);
        return 1;
    }
    fe4 = 0;
    fe8 = 3.402823466e+38F;
    fec = 3.402823466e+38F;
    ff0 = 0;
    ff4 = 3.402823466e+38F;
    v50();
    return 1;
#else
    return 1;
#endif
}

// 0x4776E0 — text-read the type-30 (moving) record after the type-20 read;
// the range floats reset to their defaults and v50 recomputes them.
MATCH_FUNC(0x4776E0)
int TMasterMovingObj::Read_4776E0(void* f, int a2, int a3, int a4)
{
#ifndef MATCHED_NATIVE
    short a, b, c, d, e;
    void** tbl = (void**)a2;

    Read_474A20(f, a2, a3, a4);
    type = 30;
    ((TMasterScan8)sub_5FE1FC)(f, (char*)ADDR(0x652e0c), &a, &b, &fd0, &c, &fd6, &d, &fdc, &e);
    fd4 = (char)c;
    fe0 = (char)e;
    fd8 = (char)d;
    fc8 = a >= 0 ? tbl[a] : 0;
    fcc = b >= 0 ? tbl[b] : 0;
    fe4 = 0;
    fe8 = 3.402823466e+38F;
    fec = 3.402823466e+38F;
    ff0 = 0;
    ff4 = 3.402823466e+38F;
    v50();
#endif
    return 1;
}

// 0x4777D0 — table-load the type-30 record: base load, copy the type-30
// fields from the same-id record in tbl (if any), reset the ranges, v50, then
// read +0xd0.
MATCH_FUNC(0x4777D0)
int TMasterMovingObj::Load_4777D0(int fd, void** tbl, int a3, int a4)
{
    Load_474A70(fd, tbl, a3, a4);
    TMasterMovingObj* src = (TMasterMovingObj*)tbl[((S4781E0*)this)->f12];
    type = 30;
    if (src) {
        fc8 = src->fc8;
        fcc = src->fcc;
        fd0 = src->fd0;
        fd4 = src->fd4;
        fd6 = src->fd6;
        fd8 = src->fd8;
        fdc = src->fdc;
        fe0 = src->fe0;
    }
    fe4 = 0;
    fe8 = 3.402823466e+38F;
    fec = 3.402823466e+38F;
    ff0 = 0;
    ff4 = 3.402823466e+38F;
    v50();
    sub_4BE980(fd, (char*)&fd0, 4);
    return 1;
}
#include "ui/S4781E0Entry.hpp"
#include "ui/S4781E0.hpp"

// 0x477DA0 — type-10 copy ctor (vtable 0x621200; no base, no EH frame).
MATCH_FUNC(0x477DA0)
S4781E0* S4781E0::Ctor_477DA0(S4781E0* src, int copy)
{
#ifndef MATCHED_NATIVE
    *(int*)this = 0x621200;
    if (copy)
        Copy_477EA0(src);
#endif
    return this;
}

// 0x477DF0 — type-10 load ctor (vtable 0x621200): Load_4781E0 (above)
// when `load` is set.
MATCH_FUNC(0x477DF0)
S4781E0* S4781E0::Ctor_477DF0(int fd, void** tbl2, void** tbl3, int load)
{
#ifndef MATCHED_NATIVE
    *(int*)this = 0x621200;
    if (load)
        Load_4781E0(fd, tbl2, tbl3);
#endif
    return this;
}

// 0x477E20 — type-10 text-read ctor (vtable 0x621200; no EH frame).
MATCH_FUNC(0x477E20)
S4781E0* S4781E0::Ctor_477E20(void* f, int a2, int a3, int a4, int rd)
{
#ifndef MATCHED_NATIVE
    *(int*)this = 0x621200;
    if (rd)
        Read_4788C0(f, a2, a3, a4);
#endif
    return this;
}

// 0x477E60 — type-10 table-load ctor (vtable 0x621200; no EH frame).
MATCH_FUNC(0x477E60)
S4781E0* S4781E0::Ctor_477E60(int fd, void** tbl, int a3, int a4, int ld)
{
#ifndef MATCHED_NATIVE
    *(int*)this = 0x621200;
    if (ld)
        Load_478DD0(fd, tbl, a3, a4);
#endif
    return this;
}

// 0x477EA0 — copy the base object-type record (type byte 10) from src.
void __cdecl sub_499C40(void** a1, char* a2);
MATCH_FUNC(0x477EA0)
int S4781E0::Copy_477EA0(S4781E0* src)
{
#ifndef MATCHED_NATIVE
    short i;
    type = 10;
    fb0 = src->fb0;
    fc = src->fc;
    fe = src->fe;
    f12 = f10 = src->f10;
    f14 = f10;
    f16 = src->f16;
    f18 = src->f18;
    f1c = src->f1c;
    f20 = src->f20;
    f24 = src->f24;
    f28 = src->f28;
    f2a = src->f2a;
    f2c = src->f2c;
    f30 = src->f30;
    f34 = src->f34;
    f38 = src->f38;
    f3c = src->f3c;
    f44 = src->f44;
    f4c = src->f4c;
    f50 = src->f50;
    f52 = src->f52;
    f53 = src->f53;
    f54 = src->f54;
    f56 = src->f56;
    f58 = src->f58;
    f5a = src->f5a;
    f5b = src->f5b;
    f5c = src->f5c;
    f5e = src->f5e;
    f60 = src->f60;
    f62 = src->f62;
    f64 = src->f64;
    f68 = src->f68;
    f6c = src->f6c;
    f6d = src->f6d;
    f6e = src->f6e;
    f70 = src->f70;
    f84 = src->f84;
    f88 = src->f88;
    f93 = src->f93;
    f94 = src->f94;
    f95 = src->f95;
    f96 = src->f96;
    f97 = src->f97;
    f8c = src->f8c;
    f40 = src->f40;
    f48 = src->f48;
    f99 = src->f99;
    f9a = src->f9a;
    f98 = src->f98;
    fa4 = src->fa4;
    fa8 = src->fa8;
    fac = src->fac;
    fb1 = src->fb1;
    fb2 = src->fb2;
    fb3 = src->fb3;
    fb4 = src->fb4;
    fb5 = src->fb5;
    fb8 = src->fb8;
    fbc = src->fbc;
    fc0 = src->fc0;
    fa0 = src->fa0;
    fa1 = src->fa1;
    fa2 = src->fa2;
    for (i = 0; i < 3; i++)
    {
        f72[i] = src->f72[i];
        f78[i] = src->f78[i];
        f90[i] = src->f90[i];
    }
    f9b = src->f9b;
    if (f9b > 0)
    {
        f9c = (S4781E0Entry*)sub_5F8FF0(f9b, 8);
        for (i = 0; i < f9b; i++)
        {
            f9c[i].ptr = src->f9c[i].ptr;
            f9c[i].b4 = src->f9c[i].b4;
            f9c[i].b5 = src->f9c[i].b5;
        }
    }
    else
        f9c = 0;
    buf8 = 0;
    sub_499C40(&buf8, (char*)src->buf8);
#endif
    return 1;
}

// 0x4781E0 — load the base object-type record (type byte 10) from fd.
// Called by the vtable-0x621200 load ctor 0x477DF0 and the type-20 loader
// 0x4749E0. Fields gated on the data version float g_6611fc; the two short
// index arrays resolve through tbl2/tbl3 (negative index -> NULL).
void __cdecl sub_4BE980(int fd, char* buf, int n);
extern void* __cdecl sub_5F8FF0(unsigned int a1, int a2);
extern float g_6611fc;
#include "ui/S4781E0Entry.hpp"
#include "ui/S4781E0.hpp"

MATCH_FUNC(0x4781E0)
int S4781E0::Load_4781E0(int fd, void** tbl2, void** tbl3)
{
#ifndef MATCHED_NATIVE
    short len8;
    short s3_0, s3_1, s3_2, s3_3;
    short s2_0, s2_1, s2_2, s2_3;
    short e;
    short i;

    type = 10;
    sub_4BE980(fd, (char*)&len8, 2);
    sub_4BE980(fd, (char*)&f10, 2);
    sub_4BE980(fd, (char*)&fc, 2);
    if (g_6611fc >= 10.34f)
        sub_4BE980(fd, (char*)&fe, 2);
    else
        fe = -1;
    sub_4BE980(fd, (char*)&f16, 2);
    sub_4BE980(fd, (char*)&s2_0, 2);
    sub_4BE980(fd, (char*)&s2_1, 2);
    sub_4BE980(fd, (char*)&s2_2, 2);
    sub_4BE980(fd, (char*)&s2_3, 2);
    sub_4BE980(fd, (char*)&f28, 1);
    sub_4BE980(fd, (char*)&f2a, 2);
    sub_4BE980(fd, (char*)&f2c, 4);
    sub_4BE980(fd, (char*)&f30, 1);
    sub_4BE980(fd, (char*)&f34, 4);
    sub_4BE980(fd, (char*)&f38, 4);
    sub_4BE980(fd, (char*)&f3c, 4);
    sub_4BE980(fd, (char*)&s3_2, 2);
    sub_4BE980(fd, (char*)&s3_3, 2);
    sub_4BE980(fd, (char*)&f50, 2);
    sub_4BE980(fd, (char*)&f52, 1);
    sub_4BE980(fd, (char*)&f53, 1);
    sub_4BE980(fd, (char*)&f54, 2);
    sub_4BE980(fd, (char*)&f56, 1);
    sub_4BE980(fd, (char*)&f58, 2);
    sub_4BE980(fd, (char*)&f5a, 1);
    if (g_6611fc >= 11.48f)
        sub_4BE980(fd, (char*)&f5b, 1);
    else
        f5b = 0;
    sub_4BE980(fd, (char*)&f5c, 2);
    sub_4BE980(fd, (char*)&f5e, 2);
    sub_4BE980(fd, (char*)&f60, 2);
    sub_4BE980(fd, (char*)&f62, 2);
    sub_4BE980(fd, (char*)&f64, 4);
    sub_4BE980(fd, (char*)&f68, 4);
    sub_4BE980(fd, (char*)&f6c, 1);
    sub_4BE980(fd, (char*)&f6d, 1);
    sub_4BE980(fd, (char*)&f6e, 2);
    sub_4BE980(fd, (char*)&f70, 1);
    sub_4BE980(fd, (char*)&f84, 2);
    sub_4BE980(fd, (char*)&f88, 4);
    sub_4BE980(fd, (char*)&f93, 1);
    sub_4BE980(fd, (char*)&f94, 1);
    sub_4BE980(fd, (char*)&f95, 1);
    sub_4BE980(fd, (char*)&f96, 1);
    sub_4BE980(fd, (char*)&f97, 1);
    sub_4BE980(fd, (char*)&f8c, 4);
    sub_4BE980(fd, (char*)&f98, 1);
    sub_4BE980(fd, (char*)&fa4, 4);
    sub_4BE980(fd, (char*)&fa8, 4);
    sub_4BE980(fd, (char*)&fac, 4);
    sub_4BE980(fd, (char*)&fb0, 1);
    sub_4BE980(fd, (char*)&fb1, 1);
    sub_4BE980(fd, (char*)&fb2, 1);
    sub_4BE980(fd, (char*)&fb3, 1);
    if (g_6611fc >= 9.15f)
        sub_4BE980(fd, (char*)&fa0, 1);
    else
        fa0 = 0;
    if (g_6611fc >= 9.53f)
        sub_4BE980(fd, (char*)&fa1, 1);
    else
        fa1 = 0;
    if (g_6611fc >= 9.56f)
        sub_4BE980(fd, (char*)&fa2, 1);
    else
        fa2 = 0;
    if (g_6611fc >= 7.04f) {
        sub_4BE980(fd, (char*)&fb4, 1);
        sub_4BE980(fd, (char*)&fb5, 1);
        sub_4BE980(fd, (char*)&fb8, 4);
        sub_4BE980(fd, (char*)&fbc, 4);
        sub_4BE980(fd, (char*)&fc0, 4);
    } else {
        fb4 = 0;
        fb5 = 0;
        fb8 = f34;
        fbc = f38;
        fc0 = f3c;
    }
    for (i = 0; i < 3; i++) {
        sub_4BE980(fd, (char*)&f72[i], 2);
        sub_4BE980(fd, (char*)&f78[i], 4);
        sub_4BE980(fd, (char*)&f90[i], 1);
    }
    sub_4BE980(fd, (char*)&f9b, 1);
    if (f9b > 0) {
        f9c = (S4781E0Entry*)sub_5F8FF0(f9b, 8);
        for (i = 0; i < f9b; i++) {
            sub_4BE980(fd, (char*)&e, 2);
            sub_4BE980(fd, (char*)&f9c[i].b4, 2);
            sub_4BE980(fd, (char*)&f9c[i].b5, 1);
            f9c[i].ptr = e >= 0 ? tbl2[e] : 0;
        }
    } else {
        f9c = 0;
    }
    sub_4BE980(fd, (char*)&s3_0, 2);
    sub_4BE980(fd, (char*)&s3_1, 2);
    sub_4BE980(fd, (char*)&f99, 1);
    sub_4BE980(fd, (char*)&f9a, 1);
    if (len8 > 0) {
        buf8 = sub_5F8FF0(len8, 1);
        sub_4BE980(fd, (char*)buf8, len8);
    } else {
        buf8 = 0;
    }
    if (g_6611fc >= 7.12f)
        sub_4BE980(fd, (char*)&f12, 2);
    else
        f12 = f10;
    if (g_6611fc >= 9.49f)
        sub_4BE980(fd, (char*)&f14, 2);
    else
        f14 = f10;
    f40 = s3_0 >= 0 ? tbl3[s3_0] : 0;
    f48 = s3_1 >= 0 ? tbl3[s3_1] : 0;
    f44 = s3_2 >= 0 ? tbl3[s3_2] : 0;
    f4c = s3_3 >= 0 ? tbl3[s3_3] : 0;
    f18 = s2_0 >= 0 ? tbl2[s2_0] : 0;
    f1c = s2_1 >= 0 ? tbl2[s2_1] : 0;
    f20 = s2_2 >= 0 ? tbl2[s2_2] : 0;
    f24 = s2_3 >= 0 ? tbl2[s2_3] : 0;
    return 1;
#else
    return 0;
#endif
}

// 0x4788C0 — text-read the type-10 base record from the DAT text dump f
// (fscanf). Short temporaries narrow into the byte fields; the index shorts
// resolve through tbl2/tbl3 (negative -> NULL); zero fb8/fbc/fc0 default to
// f34/f38/f3c; a non-empty name is copied into buf8 via 0x499C40.
typedef int (__cdecl* TMasterScan53)(void* f, char* fmt, char*,
    short*, short*, short*, short*, short*, short*, short*, short*, short*, float*, short*,
    float*, float*, float*, short*, short*, short*, short*, short*, short*, short*, short*,
    short*, short*, short*, float*, float*, short*, short*, short*, short*, short*, short*,
    float*, float*, short*, short*, short*, short*, short*, short*, int*, int*, int*,
    short*, short*, short*, short*, short*, float*, float*, float*);
typedef int (__cdecl* TMasterScan3m)(void* f, char* fmt, short*, float*, short*);
typedef int (__cdecl* TMasterScan1)(void* f, char* fmt, short*);
typedef int (__cdecl* TMasterScan3)(void* f, char* fmt, short*, short*, short*);
typedef int (__cdecl* TMasterScan8s)(void* f, char* fmt, short*, short*, short*, short*, short*, short*, short*, short*);
MATCH_FUNC(0x4788C0)
int S4781E0::Read_4788C0(void* f, int a2, int a3, int a4)
{
#ifndef MATCHED_NATIVE
    char name[120];
    short s2_0, s2_1, s2_2, s2_3;
    short s3_0, s3_1, s3_2, s3_3;
    short b28, b30, b52, b53, b56, b5a, b6c, b6d, b6e, b70;
    short b93, b94, b95, b96, b97, b98, b99, b9a;
    short ba0, ba1, ba2, bb1, bb2, bb3, bb4, bb5;
    short t90, cnt, e, e4, e5;
    short i;
    void** tbl2 = (void**)a2;
    void** tbl3 = (void**)a3;

    type = 10;
    f10 = (short)a4;
    ((TMasterScan53)sub_5FE1FC)(f, (char*)ADDR(0x652e68), name, &fc, &fe, &f16,
        &s2_0, &s2_1, &s2_2, &s2_3, &b28, &f2a, &f2c, &b30, &f34, &f38, (float*)&f3c,
        &f50, &b52, &b53, &f54, &b56, &f58, &b5a, &f5c, &f5e, &f60, &f62,
        (float*)&f64, (float*)&f68, &b6c, &b6d, &b6e, &s3_2, &b70, &f84,
        (float*)&f8c, (float*)&f88, &b93, &b94, &b95, &b96, &b97, &b98,
        &fa4, &fa8, &fac, &bb1, &bb2, &bb3, &bb4, &bb5, &fb8, &fbc, (float*)&fc0);
    for (i = 0; i < 3; i++) {
        ((TMasterScan3m)sub_5FE1FC)(f, (char*)ADDR(0x652e5c), &f72[i], &f78[i], &t90);
        f90[i] = (char)t90;
    }
    ((TMasterScan1)sub_5FE1FC)(f, (char*)ADDR(0x652e58), &cnt);
    f9b = (unsigned char)cnt;
    if (f9b > 0) {
        f9c = (S4781E0Entry*)sub_5F8FF0(f9b, 8);
        for (i = 0; i < f9b; i++) {
            ((TMasterScan3)sub_5FE1FC)(f, (char*)ADDR(0x652e4c), &e, &e4, &e5);
            f9c[i].ptr = e >= 0 ? tbl2[e] : 0;
            f9c[i].b4 = (char)e4;
            f9c[i].b5 = (char)e5;
        }
    } else {
        f9c = 0;
    }
    ((TMasterScan8s)sub_5FE1FC)(f, (char*)ADDR(0x652e2c), &s3_0, &s3_1, &b99, &b9a, &s3_3,
        &ba0, &ba1, &ba2);
    f40 = s3_0 >= 0 ? tbl3[s3_0] : 0;
    f48 = s3_1 >= 0 ? tbl3[s3_1] : 0;
    f44 = s3_2 >= 0 ? tbl3[s3_2] : 0;
    f4c = s3_3 >= 0 ? tbl3[s3_3] : 0;
    fa0 = (char)ba0;
    fa1 = (char)ba1;
    fa2 = (char)ba2;
    f18 = s2_0 >= 0 ? tbl2[s2_0] : 0;
    f1c = s2_1 >= 0 ? tbl2[s2_1] : 0;
    f20 = s2_2 >= 0 ? tbl2[s2_2] : 0;
    f24 = s2_3 >= 0 ? tbl2[s2_3] : 0;
    f6c = (char)b6c;
    f6d = (char)b6d;
    f30 = (char)b30;
    f52 = (char)b52;
    f53 = (char)b53;
    f5a = (char)b5a;
    f70 = (char)b70;
    f93 = (char)b93;
    f94 = (char)b94;
    f95 = (char)b95;
    f96 = (char)b96;
    f97 = (char)b97;
    f6e = (unsigned char)b6e;
    f28 = (char)b28;
    f56 = (char)b56;
    f99 = (char)b99;
    f9a = (char)b9a;
    f98 = (char)b98;
    fb1 = (char)bb1;
    fb2 = (char)bb2;
    fb3 = (char)bb3;
    fb4 = (char)bb4;
    fb5 = (char)bb5;
    if (fb8 == 0.0f)
        fb8 = f34;
    if (fbc == 0.0f)
        fbc = f38;
    if (*(float*)&fc0 == 0.0f)
        fc0 = f3c;
    f12 = f10;
    f14 = f10;
    fb0 = 0;
    f5b = 0;
    if ((short)strlen(name) > 0) {
        buf8 = 0;
        sub_499C40(&buf8, name);
    }
#endif
    return 1;
}

// 0x478DD0 — table-load: read the ids, copy the base record tbl[f12] (if any),
// then read the per-type overrides (hp, speeds, ...) on top.
MATCH_FUNC(0x478DD0)
int S4781E0::Load_478DD0(int fd, void** tbl, int a3, int a4)
{
#ifndef MATCHED_NATIVE
    short i;
    S4781E0* src;
    sub_4BE980(fd, (char*)&f10, 2);
    sub_4BE980(fd, (char*)&f12, 2);
    sub_4BE980(fd, (char*)&f14, 2);
    sub_4BE980(fd, (char*)&f16, 2);
    src = (S4781E0*)tbl[f12];
    type = 10;
    if (src) {
        fb0 = src->fb0;
        fc = src->fc;
        fe = src->fe;
        f18 = src->f18;
        f1c = src->f1c;
        f20 = src->f20;
        f24 = src->f24;
        f28 = src->f28;
        f3c = src->f3c;
        f44 = src->f44;
        f4c = src->f4c;
        f50 = src->f50;
        f52 = src->f52;
        f53 = src->f53;
        f54 = src->f54;
        f58 = src->f58;
        f5a = src->f5a;
        f5b = src->f5b;
        f5c = src->f5c;
        f5e = src->f5e;
        f60 = src->f60;
        f62 = src->f62;
        f64 = src->f64;
        f68 = src->f68;
        f6c = src->f6c;
        f6d = src->f6d;
        f6e = src->f6e;
        f70 = src->f70;
        f84 = src->f84;
        f88 = src->f88;
        f93 = src->f93;
        f94 = src->f94;
        f95 = src->f95;
        f96 = src->f96;
        f97 = src->f97;
        f8c = src->f8c;
        f40 = src->f40;
        f48 = src->f48;
        f99 = src->f99;
        f9a = src->f9a;
        f98 = src->f98;
        fa4 = src->fa4;
        fa8 = src->fa8;
        fb1 = src->fb1;
        fb2 = src->fb2;
        fb3 = src->fb3;
        fb4 = src->fb4;
        fb5 = src->fb5;
        fb8 = src->fb8;
        fbc = src->fbc;
        fc0 = src->fc0;
        fa0 = src->fa0;
        fa1 = src->fa1;
        fa2 = src->fa2;
        for (i = 0; i < 3; i++)
        {
            f72[i] = src->f72[i];
            f78[i] = src->f78[i];
            f90[i] = src->f90[i];
        }
        f9b = src->f9b;
        if (f9b > 0)
        {
            f9c = (S4781E0Entry*)sub_5F8FF0(f9b, 8);
            for (i = 0; i < f9b; i++)
            {
                f9c[i].ptr = src->f9c[i].ptr;
                f9c[i].b4 = src->f9c[i].b4;
                f9c[i].b5 = src->f9c[i].b5;
            }
        }
        else
            f9c = 0;
        buf8 = 0;
        sub_499C40(&buf8, (char*)src->buf8);
    }
    sub_4BE980(fd, (char*)&fac, 4);
    sub_4BE980(fd, (char*)&f5a, 1);
    sub_4BE980(fd, (char*)&f56, 1);
    sub_4BE980(fd, (char*)&f2a, 2);
    sub_4BE980(fd, (char*)&f2c, 4);
    sub_4BE980(fd, (char*)&f30, 1);
    sub_4BE980(fd, (char*)&f34, 4);
    sub_4BE980(fd, (char*)&f38, 4);
    sub_4BE980(fd, (char*)&f84, 2);
    sub_4BE980(fd, (char*)&f78[0], 4);
    if (g_6611fc >= 11.48f)
        sub_4BE980(fd, (char*)&f5b, 1);
    else
        f5b = 0;
#endif
    return 1;
}

// 0x4791D0 — destructor body: free the +0x08 buffer and the +0x9C entry array.
MATCH_FUNC(0x4791D0)
void S4781E0::Dtor_4791D0()
{
#ifndef MATCHED_NATIVE
    *(int*)this = 0x621200;
#endif
    if (buf8) {
        sub_5F90B0(buf8);
        buf8 = 0;
    }
    if (f9c) {
        sub_5F90B0(f9c);
        f9c = 0;
    }
}

// 0x479210 — make an object of this type: reuse one from world->pool_8c
// (when +0xB0 is set) via its slot +4, else new a 0xA4-byte object (0x526890).
class T479210Obj {
public:
    virtual void V0();
    virtual void Reuse_04(S4781E0* type, void* world, int a2, int a3, int a4);
};
class T479210Pool {
public:
    T479210Obj* Find_5EA880(char type);
};
struct T479210World {
    char pad[0x8c];
    T479210Pool* pool_8c;
};
class T526890 {
public:
    T526890(S4781E0* type, void* world, int a2, int a3, int a4, int flag);
    char pad[0xa4];
};
MATCH_FUNC(0x479210)
void* S4781E0::Make_479210(void* world, int a2, int a3, int a4)
{
    if (fb0) {
        T479210Obj* o = ((T479210World*)world)->pool_8c->Find_5EA880(type);
        if (o) {
            o->Reuse_04(this, world, a2, a3, a4);
            return o;
        }
    }
    return new T526890(this, world, a2, a3, a4, 1);
}

// 0x4792E0 — clone: new 0xC4-byte copy via the copy ctor 0x477DA0.
class T477DA0 {
public:
    T477DA0(S4781E0* src, int flag);
    char pad[0xc4];
};
MATCH_FUNC(0x4792E0)
void* S4781E0::Clone_4792E0()
{
    return new T477DA0(this, 1);
}

// 0x479350 — re-base this type on src: memberwise copy of every field (vptr
// kept), keeping this type's ids, hp and flags; src gets f56 = 1.
MATCH_FUNC(0x479350)
void S4781E0::Update_479350(S4781E0* src)
{
#ifndef MATCHED_NATIVE
    short id10 = f10;
    short id14 = f14;
    short id16 = f16;
    int ac = fac;
    char c5a = f5a;
    char c5b = f5b;
    short s56 = (unsigned char)f56;
    int i, j;
    unsigned int k;
    if (buf8)
        sub_5F90B0(buf8);
    if (f9c) {
        sub_5F90B0(f9c);
        f9c = 0;
    }
    type = src->type;
    buf8 = src->buf8;
    fc = src->fc;
    fe = src->fe;
    f10 = src->f10;
    f12 = src->f12;
    f14 = src->f14;
    f16 = src->f16;
    f18 = src->f18;
    f1c = src->f1c;
    f20 = src->f20;
    f24 = src->f24;
    f28 = src->f28;
    f2a = src->f2a;
    f2c = src->f2c;
    f30 = src->f30;
    f34 = src->f34;
    f38 = src->f38;
    f3c = src->f3c;
    f40 = src->f40;
    f44 = src->f44;
    f48 = src->f48;
    f4c = src->f4c;
    f50 = src->f50;
    f52 = src->f52;
    f53 = src->f53;
    f54 = src->f54;
    f56 = src->f56;
    f58 = src->f58;
    f5a = src->f5a;
    f5b = src->f5b;
    f5c = src->f5c;
    f5e = src->f5e;
    f60 = src->f60;
    f62 = src->f62;
    f64 = src->f64;
    f68 = src->f68;
    f6c = src->f6c;
    f6d = src->f6d;
    f6e = src->f6e;
    f70 = src->f70;
    for (j = 0; j < 3; j++)
        f72[j] = src->f72[j];
    for (j = 0; j < 3; j++)
        f78[j] = src->f78[j];
    f84 = src->f84;
    f88 = src->f88;
    f8c = src->f8c;
    for (k = 0; k < 3; k++)
        f90[k] = src->f90[k];
    f93 = src->f93;
    f94 = src->f94;
    f95 = src->f95;
    f96 = src->f96;
    f97 = src->f97;
    f98 = src->f98;
    f99 = src->f99;
    f9a = src->f9a;
    f9b = src->f9b;
    f9c = src->f9c;
    fa0 = src->fa0;
    fa1 = src->fa1;
    fa2 = src->fa2;
    fa4 = src->fa4;
    fa8 = src->fa8;
    fac = src->fac;
    fb0 = src->fb0;
    fb1 = src->fb1;
    fb2 = src->fb2;
    fb3 = src->fb3;
    fb4 = src->fb4;
    fb5 = src->fb5;
    fb8 = src->fb8;
    fbc = src->fbc;
    fc0 = src->fc0;
    f56 = (char)s56;
    src->f56 = 1;
    if (f9b > 0) {
        f9c = (S4781E0Entry*)sub_5F8FF0(f9b, 8);
        for (i = 0; i < f9b; i++) {
            f9c[i].ptr = src->f9c[i].ptr;
            f9c[i].b4 = src->f9c[i].b4;
            f9c[i].b5 = src->f9c[i].b5;
        }
    } else
        f9c = 0;
    buf8 = 0;
    sub_499C40(&buf8, (char*)src->buf8);
    f10 = id10;
    f14 = id14;
    f16 = id16;
    f5a = c5a;
    f5b = c5b;
    fac = ac;
    src->f14 = f10;
#endif
}

// 0x479760 — tech effect on a type attribute: set (same attrs as 0x479830).
MATCH_FUNC(0x479760)
void S4781E0::Set_479760(float v, unsigned char attr)
{
    switch (attr) {
    case 0: f2a = (short)v; break;
    case 1: f2c = v; break;
    case 2: f30 = (char)v; break;
    case 3: f34 = v; break;
    case 4: f38 = v; break;
    case 14: f84 = (short)v; break;
    case 21: f78[0] = (short)v; break;
    }
}

// 0x479830 / 0x479910 — tech effect on a type attribute: add / multiply.
// attr 0 hp, 1 +0x2C, 2 +0x30, 3 +0x34, 4 +0x38, 14 +0x84, 21 +0x78.
extern float g_61c588;   // 0.5f
MATCH_FUNC(0x479830)
void S4781E0::Add_479830(float v, unsigned char attr)
{
    switch (attr) {
    case 0: f2a += (short)v; break;
    case 1: f2c += v; break;
    case 2: f30 += (char)v; break;
    case 3: f34 += v; break;
    case 4: f38 += v; break;
    case 14: f84 += (short)v; break;
    case 21: f78[0] += (short)v; break;
    }
}

MATCH_FUNC(0x479910)
void S4781E0::Mul_479910(float v, unsigned char attr)
{
    switch (attr) {
    case 0: f2a = (short)(f2a * v + g_61c588); break;
    case 1: f2c *= v; break;
    case 2: f30 = (unsigned char)((unsigned char)f30 * v + g_61c588); break;
    case 3: f34 *= v; break;
    case 4: f38 *= v; break;
    case 14: f84 = (short)(f84 * v + g_61c588); break;
    case 21: { float t = f78[0]; t *= v; f78[0] = (short)(t + g_61c588); } break;
    }
}

// 0x479A30 — save the base (type-10) record fields.
MATCH_FUNC(0x479A30)
void S4781E0::Save_479A30(int fd)
{
    sub_4BEBD0(fd, &type, 1);
    sub_4BEBD0(fd, (char*)&f10, 2);
    sub_4BEBD0(fd, (char*)&f12, 2);
    sub_4BEBD0(fd, (char*)&f14, 2);
    sub_4BEBD0(fd, (char*)&f16, 2);
    sub_4BEBD0(fd, (char*)&fac, 4);
    sub_4BEBD0(fd, &f5a, 1);
    sub_4BEBD0(fd, (char*)&f56, 1);
    sub_4BEBD0(fd, (char*)&f2a, 2);
    sub_4BEBD0(fd, (char*)&f2c, 4);
    sub_4BEBD0(fd, &f30, 1);
    sub_4BEBD0(fd, (char*)&f34, 4);
    sub_4BEBD0(fd, (char*)&f38, 4);
    sub_4BEBD0(fd, (char*)&f84, 2);
    sub_4BEBD0(fd, (char*)&f78[0], 4);
    sub_4BEBD0(fd, &f5b, 1);
}

// 0x479B10 — save the full base (type-10) record: the field order of the
// loader 0x4781E0; graphic/sound pointers written as their ids (+0x72 / +0xC,
// -1 when null), the name with its terminator.
struct S479B10Gfx { char pad[0x72]; short id; };
struct S479B10Snd { char pad[0xc]; short id; };
class S4781E0Save : public S4781E0 {
public:
    void SaveAll_479B10(int fd);
};
#include <string.h>
#pragma intrinsic(strlen)
MATCH_FUNC(0x479B10)
void S4781E0Save::SaveAll_479B10(int fd)
{
    short len8 = 0;
    short s2_0 = -1, s2_1 = -1, s2_2 = -1, s2_3 = -1;
    short s3_2 = -1, s3_1 = -1, s3_0 = -1, s3_3 = -1;
    short i;
    if (f44) s3_2 = ((S479B10Snd*)f44)->id;
    if (f40) s3_0 = ((S479B10Snd*)f40)->id;
    if (f48) s3_1 = ((S479B10Snd*)f48)->id;
    if (f4c) s3_3 = ((S479B10Snd*)f4c)->id;
    if (f18) s2_0 = ((S479B10Gfx*)f18)->id;
    if (f1c) s2_1 = ((S479B10Gfx*)f1c)->id;
    if (f20) s2_2 = ((S479B10Gfx*)f20)->id;
    if (f24) s2_3 = ((S479B10Gfx*)f24)->id;
    len8 = (short)strlen((char*)buf8);
    if (len8 > 0)
        len8++;
    sub_4BEBD0(fd, &type, 1);
    sub_4BEBD0(fd, (char*)&len8, 2);
    sub_4BEBD0(fd, (char*)&f10, 2);
    sub_4BEBD0(fd, (char*)&fc, 2);
    sub_4BEBD0(fd, (char*)&fe, 2);
    sub_4BEBD0(fd, (char*)&f16, 2);
    sub_4BEBD0(fd, (char*)&s2_0, 2);
    sub_4BEBD0(fd, (char*)&s2_1, 2);
    sub_4BEBD0(fd, (char*)&s2_2, 2);
    sub_4BEBD0(fd, (char*)&s2_3, 2);
    sub_4BEBD0(fd, &f28, 1);
    sub_4BEBD0(fd, (char*)&f2a, 2);
    sub_4BEBD0(fd, (char*)&f2c, 4);
    sub_4BEBD0(fd, &f30, 1);
    sub_4BEBD0(fd, (char*)&f34, 4);
    sub_4BEBD0(fd, (char*)&f38, 4);
    sub_4BEBD0(fd, (char*)&f3c, 4);
    sub_4BEBD0(fd, (char*)&s3_2, 2);
    sub_4BEBD0(fd, (char*)&s3_3, 2);
    sub_4BEBD0(fd, (char*)&f50, 2);
    sub_4BEBD0(fd, &f52, 1);
    sub_4BEBD0(fd, &f53, 1);
    sub_4BEBD0(fd, (char*)&f54, 2);
    sub_4BEBD0(fd, &f56, 1);
    sub_4BEBD0(fd, (char*)&f58, 2);
    sub_4BEBD0(fd, &f5a, 1);
    sub_4BEBD0(fd, &f5b, 1);
    sub_4BEBD0(fd, (char*)&f5c, 2);
    sub_4BEBD0(fd, (char*)&f5e, 2);
    sub_4BEBD0(fd, (char*)&f60, 2);
    sub_4BEBD0(fd, (char*)&f62, 2);
    sub_4BEBD0(fd, (char*)&f64, 4);
    sub_4BEBD0(fd, (char*)&f68, 4);
    sub_4BEBD0(fd, &f6c, 1);
    sub_4BEBD0(fd, &f6d, 1);
    sub_4BEBD0(fd, (char*)&f6e, 2);
    sub_4BEBD0(fd, &f70, 1);
    sub_4BEBD0(fd, (char*)&f84, 2);
    sub_4BEBD0(fd, (char*)&f88, 4);
    sub_4BEBD0(fd, &f93, 1);
    sub_4BEBD0(fd, &f94, 1);
    sub_4BEBD0(fd, &f95, 1);
    sub_4BEBD0(fd, &f96, 1);
    sub_4BEBD0(fd, &f97, 1);
    sub_4BEBD0(fd, (char*)&f8c, 4);
    sub_4BEBD0(fd, &f98, 1);
    sub_4BEBD0(fd, (char*)&fa4, 4);
    sub_4BEBD0(fd, (char*)&fa8, 4);
    sub_4BEBD0(fd, (char*)&fac, 4);
    sub_4BEBD0(fd, &fb0, 1);
    sub_4BEBD0(fd, &fb1, 1);
    sub_4BEBD0(fd, &fb2, 1);
    sub_4BEBD0(fd, &fb3, 1);
    sub_4BEBD0(fd, &fa0, 1);
    sub_4BEBD0(fd, &fa1, 1);
    sub_4BEBD0(fd, &fa2, 1);
    sub_4BEBD0(fd, &fb4, 1);
    sub_4BEBD0(fd, &fb5, 1);
    sub_4BEBD0(fd, (char*)&fb8, 4);
    sub_4BEBD0(fd, (char*)&fbc, 4);
    sub_4BEBD0(fd, (char*)&fc0, 4);
    for (i = 0; i < 3; i++) {
        sub_4BEBD0(fd, (char*)&f72[i], 2);
        sub_4BEBD0(fd, (char*)&f78[i], 4);
        sub_4BEBD0(fd, &f90[i], 1);
    }
    sub_4BEBD0(fd, (char*)&f9b, 1);
    if (f9b > 0) {
        for (i = 0; i < f9b; i++) {
            if (f9c[i].ptr)
                sub_4BEBD0(fd, (char*)&((S479B10Gfx*)f9c[i].ptr)->id, 2);
            else {
                short e = -1;
                sub_4BEBD0(fd, (char*)&e, 2);
            }
            sub_4BEBD0(fd, &f9c[i].b4, 2);
            sub_4BEBD0(fd, &f9c[i].b5, 1);
        }
    }
    sub_4BEBD0(fd, (char*)&s3_0, 2);
    sub_4BEBD0(fd, (char*)&s3_1, 2);
    sub_4BEBD0(fd, &f99, 1);
    sub_4BEBD0(fd, &f9a, 1);
    if (len8)
        sub_4BEBD0(fd, (char*)buf8, len8);
    sub_4BEBD0(fd, (char*)&f12, 2);
    sub_4BEBD0(fd, (char*)&f14, 2);
}
#pragma function(strlen)
