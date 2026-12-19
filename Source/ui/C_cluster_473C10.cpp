#include "Function.hpp"
#include "C_vt620F40.hpp"
#include "C_vt620D6C.hpp"
#include "C_vt621028.hpp"   // type 60 (and type 50 C_vt620E50)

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
typedef int (__cdecl* TMasterScan8)(void* f, char* fmt, short*, short*, float*, short*, short*, short*, float*, short*);
typedef int (__cdecl* TMasterScan8b)(void* f, char* fmt, float*, float*, short*, short*, short*, short*, short*, short*);
typedef int (__cdecl* TMasterScan2)(void* f, char* fmt, short*, short*);
typedef int (__cdecl* TMasterScan18)(void* f, char* fmt, short*, short*, short*, short*, short*,
                                     float*, float*, float*, short*, short*, short*, short*,
                                     float*, float*, float*, short*, float*, float*);
typedef int (__cdecl* TMasterScan6)(void* f, char* fmt, short*, short*, short*, short*, short*, float*);
#include "matched_mem.h"
extern void* __cdecl sub_5F8FF0(unsigned int a1, int a2);
extern "C" void __cdecl sub_5F90B0(void* p);
extern float g_6611fc;
#include "sim/C_vt62C1E0.hpp"   // game object g_6645c4
#include "ui/C_vt621200.hpp"       // type-10 base record (vtable 0x621200)

// Type 30 (moving) = C_vt621110 (ui/C_vt621110.hpp), type 40 (action) =
// C_vt620C7C (ui/C_vt620C7C.hpp, with its action list TMasterActList).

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
    void LoadCtor10(int fd, C_cluster_525610** tbl2, C_cluster_51FB60** tbl3, int load);
    void LoadCtor20(int fd, C_cluster_525610** tbl2, C_cluster_51FB60** tbl3, int load);
    void LoadCtor30(int fd, C_cluster_525610** tbl2, C_cluster_51FB60** tbl3, int load);
    void LoadCtor40(int fd, C_cluster_525610** tbl2, C_cluster_51FB60** tbl3, int load);
    void LoadCtor50(int fd, C_cluster_525610** tbl2, C_cluster_51FB60** tbl3, int load);
};
#define TMASTER_COPY_BASE(B, FN) \
    class B { public: B(void* src) { ((TMasterCtorCalls*)this)->FN(src, 0); } ~B(); }; \
    B::~B() {}
#define TMASTER_LOAD_BASE(B, FN) \
    class B { public: B(int fd, C_cluster_525610** t2, C_cluster_51FB60** t3) { ((TMasterCtorCalls*)this)->FN(fd, t2, t3, 0); } ~B(); }; \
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
    TMasterLoad20_474840(int fd, C_cluster_525610** tbl2, C_cluster_51FB60** tbl3, int load);
};
class TMasterCopy25_4766F0 : public TMasterCopyBase20 {
public:
    TMasterCopy25_4766F0(void* src, int copy);
    char body_[0xc8];      // the type-25 master record size
};
class TMasterLoad25_476770 : public TMasterLoadBase20 {
public:
    TMasterLoad25_476770(int fd, C_cluster_525610** tbl2, C_cluster_51FB60** tbl3, int load);
};
class TMasterCopy30_477240 : public TMasterCopyBase20 {
public:
    TMasterCopy30_477240(void* src, int copy);
};
class TMasterLoad30_4772F0 : public TMasterLoadBase20 {
public:
    TMasterLoad30_4772F0(int fd, C_cluster_525610** tbl2, C_cluster_51FB60** tbl3, int load);
};
class TMasterCopy40_473C10 : public TMasterCopyBase30 {
public:
    TMasterCopy40_473C10(void* src, int copy);
    char body_[0x11c];     // 0x474390 allocates 0x11C bytes
};
class TMasterLoad40_473CD0 : public TMasterLoadBase30 {
public:
    TMasterLoad40_473CD0(int fd, C_cluster_525610** tbl2, C_cluster_51FB60** tbl3, int load);
};
class TMasterCopy50_474D10 : public TMasterCopyBase40 {
public:
    TMasterCopy50_474D10(void* src, int copy);
    char body_[0x16c];     // 0x475AA0 allocates 0x16C bytes
};
class TMasterLoad50_474D90 : public TMasterLoadBase40 {
public:
    TMasterLoad50_474D90(int fd, C_cluster_525610** tbl2, C_cluster_51FB60** tbl3, int load);
};
class TMasterCopy60_476B30 : public TMasterCopyBase50 {
public:
    TMasterCopy60_476B30(void* src, int copy);
    char body_[0x178];     // 0x477040 allocates 0x178 bytes
};
class TMasterLoad60_476BB0 : public TMasterLoadBase50 {
public:
    TMasterLoad60_476BB0(int fd, C_cluster_525610** tbl2, C_cluster_51FB60** tbl3, int load);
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
        ((C_vt620C7C*)this)->Copy_473E40((C_vt620C7C*)src);
}

// 0x473CD0 — type-40 load ctor (vtable 0x620C7C).
MATCH_FUNC(0x473CD0)
TMasterLoad40_473CD0::TMasterLoad40_473CD0(int fd, C_cluster_525610** tbl2, C_cluster_51FB60** tbl3, int load)
    : TMasterLoadBase30(fd, tbl2, tbl3)
{
    *(int*)this = 0x620c7c;
    if (load)
        ((C_vt620C7C*)this)->Load_473EE0(fd, tbl2, tbl3);
}

// 0x473D40 — type-40 text-read ctor (vtable 0x620C7C).
MATCH_FUNC(0x473D40)
TMasterRead40_473D40::TMasterRead40_473D40(void* f, int a2, int a3, int a4, int rd)
    : TMasterReadBase30(f, a2, a3, a4)
{
    *(int*)this = 0x620c7c;
    if (rd)
        ((C_vt620C7C*)this)->Read_474050(f, a2, a3, a4);
}

// 0x473DC0 — type-40 table-load ctor (vtable 0x620C7C).
MATCH_FUNC(0x473DC0)
TMasterTbl40_473DC0::TMasterTbl40_473DC0(int fd, void** tbl, int a3, int a4, int ld)
    : TMasterTblBase30(fd, tbl, a3, a4)
{
    *(int*)this = 0x620c7c;
    if (ld)
        ((C_vt620C7C*)this)->Load_474160(fd, tbl, a3, a4);
}
#endif

// 0x473E40 — copy the type-40 (action) record from src after the base copy.
MATCH_FUNC(0x473E40)
int C_vt620C7C::Copy_473E40(C_vt620C7C* src)
{
    Copy_4774C0(src);
    type = 40;
    default_task_FC = src->default_task_FC;
    search_radius_100 = src->search_radius_100;
    work_rate_104 = src->work_rate_104;
    drop_site_108 = src->drop_site_108;
    drop_site2_10A = src->drop_site2_10A;
    task_swap_group_10C = src->task_swap_group_10C;
    attack_sound_110 = src->attack_sound_110;
    move_sound_114 = src->move_sound_114;
    run_pattern_118 = src->run_pattern_118;
    actions_F8 = src->actions_F8;
    return 1;
}

MATCH_FUNC(0x473EE0)
int C_vt620C7C::Load_473EE0(int fd, C_cluster_525610** tbl2, C_cluster_51FB60** tbl3)
{
#ifndef MATCHED_NATIVE
    short a;
    short b;

    Load_477570(fd, tbl2, tbl3);
    type = 40;
    sub_4BE980(fd, (char*)&default_task_FC, 2);
    sub_4BE980(fd, (char*)&search_radius_100, 4);
    sub_4BE980(fd, (char*)&work_rate_104, 4);
    sub_4BE980(fd, (char*)&drop_site_108, 2);
    sub_4BE980(fd, (char*)&drop_site2_10A, 2);
    sub_4BE980(fd, (char*)&task_swap_group_10C, 1);
    sub_4BE980(fd, (char*)&a, 2);
    if (g_6611fc >= 6.92f)
        sub_4BE980(fd, (char*)&b, 2);
    else
        b = a;
    sub_4BE980(fd, (char*)&run_pattern_118, 1);
    attack_sound_110 = a >= 0 ? (C_cluster_51FB60*)tbl3[a] : 0;
    move_sound_114 = b >= 0 ? (C_cluster_51FB60*)tbl3[b] : 0;
    if (g_6611fc < 11.24f) {
        actions_F8 = ((C_vt620D6C_VT*)this)->MakeActList_64();
        actions_F8->Load_58A160(fd, tbl2, tbl3);
        TMasterActList* p = actions_F8;
        if (p) {
            p->Dtor_58A150();
            sub_5F90B0(p);
        }
    }
    actions_F8 = ((TMasterActList**)*(char**)(*(char**)((char*)g_6645c4 + 0x41c) + 0x18c))[id_10];
    return 1;
#else
    return 1;
#endif
}

// 0x474050 — text-read the type-40 (action) record after the type-30 read;
// the action list comes from the world table, +0xfc = first entry with +4 set.
#include "sim/S589AF0.hpp"   // the action list's entries (RGE task)
MATCH_FUNC(0x474050)
int C_vt620C7C::Read_474050(void* f, int a2, int a3, int a4)
{
#ifndef MATCHED_NATIVE
    short c10c, a, b, c118;
    C_cluster_51FB60** tbl3 = (C_cluster_51FB60**)a3;

    Read_4776E0(f, a2, a3, a4);
    type = 40;
    ((TMasterScan8b)sub_5FE1FC)(f, (char*)ADDR(0x652d88), &search_radius_100, &work_rate_104, &drop_site_108, &drop_site2_10A, &c10c, &a, &b, &c118);
    task_swap_group_10C = (char)c10c;
    run_pattern_118 = (char)c118;
    attack_sound_110 = a >= 0 ? (C_cluster_51FB60*)tbl3[a] : 0;
    move_sound_114 = b >= 0 ? (C_cluster_51FB60*)tbl3[b] : 0;
    actions_F8 = ((TMasterActList**)*(char**)(*(char**)((char*)g_6645c4 + 0x41c) + 0x18c))[id_10];
    default_task_FC = -1;
    for (int i = 0; i < actions_F8->count; i++) {
        if (actions_F8->items[i]->isDefault_04) {
            default_task_FC = i;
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
int C_vt620C7C::Load_474160(int fd, void** tbl, int a3, int a4)
{
    Load_4777D0(fd, tbl, a3, a4);
    C_vt620C7C* src = (C_vt620C7C*)tbl[copy_id_12];
    type = 40;
    if (src) {
        default_task_FC = src->default_task_FC;
        search_radius_100 = src->search_radius_100;
        work_rate_104 = src->work_rate_104;
        drop_site_108 = src->drop_site_108;
        drop_site2_10A = src->drop_site2_10A;
        task_swap_group_10C = src->task_swap_group_10C;
        attack_sound_110 = src->attack_sound_110;
        move_sound_114 = src->move_sound_114;
        run_pattern_118 = src->run_pattern_118;
    }
#ifdef MATCHED_NATIVE
    // world (app +0x41C) action-list table +0x18C, 4-byte guest pointers
    actions_F8.va = ((unsigned int*)ADDR(*(unsigned int*)((char*)ADDR(*(unsigned int*)((char*)g_6645c4 + 0x41c)) + 0x18c)))[id_10];
#else
    actions_F8 = ((TMasterActList**)*(char**)(*(char**)((char*)g_6645c4 + 0x41c) + 0x18c))[id_10];
#endif
    sub_4BE980(fd, (char*)&search_radius_100, 4);
    sub_4BE980(fd, (char*)&work_rate_104, 4);
    return 1;
}

// 0x474390 — clone: new 0x11C-byte type-40 record copied from this.
MATCH_FUNC(0x474390)
C_vt620C7C* C_vt620C7C::Clone_474390()
{
#ifndef MATCHED_NATIVE
    return (C_vt620C7C*)new TMasterCopy40_473C10(this, 1);
#else
    return 0;
#endif
}

// 0x474430 — find the action-list entry whose id (+6) is `id` (-1: none).
MATCH_FUNC(0x474430)
S589AF0* C_vt620C7C::FindAct_474430(int id)
{
    if (id != -1) {
        TMasterActList* l = actions_F8;
        for (int i = 0; i < l->count; i++) {
            if (id == l->items[i]->id_06)
                return l->items[i];
        }
    }
    return 0;
}

// 0x4745D0 — save the type-40 record after the type-30 save 0x477C60.
MATCH_FUNC(0x4745D0)
void C_vt620C7C::Save_4745D0(int fd)
{
    Save_477C60(fd);
    sub_4BEBD0(fd, (char*)&search_radius_100, 4);
    sub_4BEBD0(fd, (char*)&work_rate_104, 4);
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
TMasterLoad20_474840::TMasterLoad20_474840(int fd, C_cluster_525610** tbl2, C_cluster_51FB60** tbl3, int load)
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
    Copy_477EA0(src);
    type = 20;
    speed = src->speed;
    return 1;
}

// 0x4749E0 — load the type-20 record: base load, then the float at +0xc4.
MATCH_FUNC(0x4749E0)
int C_vt620D6C::Load_4749E0(int fd, C_cluster_525610** tbl2, C_cluster_51FB60** tbl3)
{
    Load_4781E0(fd, tbl2, tbl3);
    type = 20;
    sub_4BE980(fd, (char*)&speed, 4);
    return 1;
}

// 0x474A20 — text-read the type-20 record: base read, then the float at +0xc4.
MATCH_FUNC(0x474A20)
int C_vt620D6C::Read_474A20(void* f, int a2, int a3, int a4)
{
    Read_4788C0(f, a2, a3, a4);
    type = 20;
    ((TMasterScanF1)sub_5FE1FC)(f, (char*)ADDR(0x652da8), &speed);
    return 1;
}

// 0x474A70 — table-load the type-20 record: base load, then the float at +0xc4.
MATCH_FUNC(0x474A70)
int C_vt620D6C::Load_474A70(int fd, void** tbl, int a3, int a4)
{
    Load_478DD0(fd, tbl, a3, a4);
    type = 20;
    sub_4BE980(fd, (char*)&speed, 4);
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
    Update_479350(src);
    speed = src->speed;
}

// 0x474C20 — attribute set: 5 sets the float at +0xc4, else the base.
MATCH_FUNC(0x474C20)
void C_vt620D6C::Set_474C20(float v, unsigned char attr)
{
    if (attr != 5) {
        Set_479760(v, attr);
        return;
    }
    speed = v;
}

// 0x474C50 — attribute add: 5 adds to the float at +0xc4, else the base.
MATCH_FUNC(0x474C50)
void C_vt620D6C::Add_474C50(float v, unsigned char attr)
{
    if (attr != 5) {
        Add_479830(v, attr);
        return;
    }
    speed = v + speed;
}

// 0x474C80 — attribute multiply: 5 scales the float at +0xc4, else the base.
MATCH_FUNC(0x474C80)
void C_vt620D6C::Mul_474C80(float v, unsigned char attr)
{
    if (attr != 5) {
        Mul_479910(v, attr);
        return;
    }
    speed = v * speed;
}

#ifndef MATCHED_NATIVE
// 0x474D10 — type-50 copy ctor (vtable 0x620E50).
MATCH_FUNC(0x474D10)
TMasterCopy50_474D10::TMasterCopy50_474D10(void* src, int copy) : TMasterCopyBase40(src)
{
    *(int*)this = 0x620e50;
    if (copy)
        ((C_vt620E50*)this)->Copy_474F00((C_vt620E50*)src);
}

// 0x474D90 — type-50 load ctor (vtable 0x620E50).
MATCH_FUNC(0x474D90)
TMasterLoad50_474D90::TMasterLoad50_474D90(int fd, C_cluster_525610** tbl2, C_cluster_51FB60** tbl3, int load)
    : TMasterLoadBase40(fd, tbl2, tbl3)
{
    *(int*)this = 0x620e50;
    if (load)
        ((C_vt620E50*)this)->Load_4750D0(fd, tbl2, tbl3);
}

// 0x474E00 — type-50 text-read ctor (vtable 0x620E50).
MATCH_FUNC(0x474E00)
TMasterRead50_474E00::TMasterRead50_474E00(void* f, int a2, int a3, int a4, int rd)
    : TMasterReadBase40(f, a2, a3, a4)
{
    *(int*)this = 0x620e50;
    if (rd)
        ((C_vt620E50*)this)->Read_475450(f, a2, a3, a4);
}

// 0x474E80 — type-50 table-load ctor (vtable 0x620E50).
MATCH_FUNC(0x474E80)
TMasterTbl50_474E80::TMasterTbl50_474E80(int fd, void** tbl, int a3, int a4, int ld)
    : TMasterTblBase40(fd, tbl, a3, a4)
{
    *(int*)this = 0x620e50;
    if (ld)
        ((C_vt620E50*)this)->Load_475720(fd, tbl, a3, a4);
}
#endif

// 0x474F00 — copy the type-50 (combat) record from src after the base copy.
#pragma intrinsic(memcpy)
MATCH_FUNC(0x474F00)
int C_vt620E50::Copy_474F00(C_vt620E50* src)
{
#ifndef MATCHED_NATIVE
    Copy_473E40(src);
    type_04 = 50;
    attack_graphic_11c = src->attack_graphic_11c;
    base_armor_120 = src->base_armor_120;
    attack_count_128 = src->attack_count_128;
    if (attack_count_128 > 0) {
        attacks_12c = (TMasterAttack*)sub_5F8FF0(attack_count_128, 4);
        memcpy(attacks_12c, src->attacks_12c, attack_count_128 * 4);
    } else {
        attacks_12c = 0;
    }
    armor_count_122 = src->armor_count_122;
    if (armor_count_122 > 0) {
        armors_124 = (TMasterAttack*)sub_5F8FF0(armor_count_122, 4);
        memcpy(armors_124, src->armors_124, armor_count_122 * 4);
    } else {
        armors_124 = 0;
    }
    terrain_defense_130 = src->terrain_defense_130;
    max_range_134 = src->max_range_134;
    blast_width_138 = src->blast_width_138;
    reload_time_140 = src->reload_time_140;
    projectile_144 = src->projectile_144;
    accuracy_146 = src->accuracy_146;
    tower_mode_148 = src->tower_mode_148;
    frame_delay_14a = src->frame_delay_14a;
    weapon_offset_x_14c = src->weapon_offset_x_14c;
    weapon_offset_y_150 = src->weapon_offset_y_150;
    weapon_offset_z_154 = src->weapon_offset_z_154;
    blast_level_13c = src->blast_level_13c;
    min_range_158 = src->min_range_158;
    displayed_armor_15c = src->displayed_armor_15c;
    displayed_attack_15e = src->displayed_attack_15e;
    displayed_range_160 = src->displayed_range_160;
    displayed_reload_164 = src->displayed_reload_164;
    accuracy_dispersion_168 = src->accuracy_dispersion_168;
#endif
    return 1;
}

MATCH_FUNC(0x4750D0)
int C_vt620E50::Load_4750D0(int fd, C_cluster_525610** tbl2, C_cluster_51FB60** tbl3)
{
#ifndef MATCHED_NATIVE
    short s;
    int i;

    Load_473EE0(fd, tbl2, tbl3);
    type_04 = 50;
    sub_4BE980(fd, (char*)&base_armor_120, 1);
    sub_4BE980(fd, (char*)&attack_count_128, 2);
    if (attack_count_128 > 0) {
        attacks_12c = (TMasterAttack*)sub_5F8FF0(attack_count_128, 4);
        sub_4BE980(fd, (char*)(void*)attacks_12c, attack_count_128 * 4);
    } else {
        attacks_12c = 0;
    }
    sub_4BE980(fd, (char*)&armor_count_122, 2);
    if (armor_count_122 > 0) {
        armors_124 = (TMasterAttack*)sub_5F8FF0(armor_count_122, 4);
        sub_4BE980(fd, (char*)(void*)armors_124, armor_count_122 * 4);
    } else {
        armors_124 = 0;
    }
    sub_4BE980(fd, (char*)&terrain_defense_130, 2);
    sub_4BE980(fd, (char*)&max_range_134, 4);
    sub_4BE980(fd, (char*)&blast_width_138, 4);
    sub_4BE980(fd, (char*)&reload_time_140, 4);
    sub_4BE980(fd, (char*)&projectile_144, 2);
    sub_4BE980(fd, (char*)&accuracy_146, 2);
    sub_4BE980(fd, (char*)&tower_mode_148, 1);
    sub_4BE980(fd, (char*)&frame_delay_14a, 2);
    sub_4BE980(fd, (char*)&weapon_offset_x_14c, 4);
    sub_4BE980(fd, (char*)&weapon_offset_y_150, 4);
    sub_4BE980(fd, (char*)&weapon_offset_z_154, 4);
    sub_4BE980(fd, (char*)&blast_level_13c, 1);
    sub_4BE980(fd, (char*)&min_range_158, 4);
    if (g_6611fc >= 10.36f) {
        sub_4BE980(fd, (char*)&accuracy_dispersion_168, 4);
    } else {
        accuracy_dispersion_168 = accuracy_146;
        accuracy_146 = 0;
    }
    sub_4BE980(fd, (char*)&s, 2);
    attack_graphic_11c = s >= 0 ? (C_cluster_525610*)tbl2[s] : 0;
    if (g_6611fc >= 7.01f) {
        sub_4BE980(fd, (char*)&displayed_armor_15c, 2);
        sub_4BE980(fd, (char*)&displayed_attack_15e, 2);
        sub_4BE980(fd, (char*)&displayed_range_160, 4);
        sub_4BE980(fd, (char*)&displayed_reload_164, 4);
        return 1;
    }
    displayed_armor_15c = -1;
    if (armors_124) {
        for (i = 0; i < armor_count_122; i++) {
            if (armors_124[i].cls == 4 && armors_124[i].amount > displayed_armor_15c)
                displayed_armor_15c = armors_124[i].amount;
        }
    }
    if (displayed_armor_15c == -1) {
        displayed_armor_15c = base_armor_120;
        if (armors_124) {
            for (i = 0; i < armor_count_122; i++) {
                if (armors_124[i].amount > displayed_armor_15c)
                    displayed_armor_15c = armors_124[i].amount;
            }
        }
    }
    displayed_attack_15e = 0;
    if (attacks_12c) {
        for (i = 0; i < attack_count_128; i++) {
            if ((attacks_12c[i].cls == 4 || attacks_12c[i].cls == 3) && attacks_12c[i].amount > displayed_attack_15e)
                displayed_attack_15e = attacks_12c[i].amount;
        }
    }
    if (displayed_attack_15e == 0 && attacks_12c) {
        for (i = 0; i < attack_count_128; i++) {
            if (attacks_12c[i].amount > displayed_attack_15e)
                displayed_attack_15e = attacks_12c[i].amount;
        }
    }
    displayed_range_160 = max_range_134;
    displayed_reload_164 = reload_time_140;
    return 1;
#else
    return 1;
#endif
}

// 0x475450 — text-read the type-50 (combat) record after the type-40 read:
// scalars, then the armour (+0x124) and attack (+0x12c) pair lists, then the
// derived +0x15c/+0x15e maxima as in 0x4750D0.
MATCH_FUNC(0x475450)
int C_vt620E50::Read_475450(void* f, int a2, int a3, int a4)
{
#ifndef MATCHED_NATIVE
    short s, c120, c148, c14a, c13c;
    short i;
    int j;
    C_cluster_525610** tbl2 = (C_cluster_525610**)a2;

    Read_474050(f, a2, a3, a4);
    type_04 = 50;
    ((TMasterScan18)sub_5FE1FC)(f, (char*)ADDR(0x652db4), &s, &c120, &armor_count_122, &attack_count_128, &terrain_defense_130, &max_range_134,
                                &blast_width_138, &reload_time_140, &projectile_144, &accuracy_146, &c148, &c14a, &weapon_offset_x_14c, &weapon_offset_y_150, &weapon_offset_z_154,
                                &c13c, &min_range_158, &accuracy_dispersion_168);
    if (armor_count_122 > 0) {
        armors_124 = (TMasterAttack*)sub_5F8FF0(armor_count_122, 4);
        for (i = 0; i < armor_count_122; i++)
            ((TMasterScan2)sub_5FE1FC)(f, (char*)ADDR(0x652dac), &armors_124[i].cls, &armors_124[i].amount);
    } else {
        armors_124 = 0;
    }
    if (attack_count_128 > 0) {
        attacks_12c = (TMasterAttack*)sub_5F8FF0(attack_count_128, 4);
        for (i = 0; i < attack_count_128; i++)
            ((TMasterScan2)sub_5FE1FC)(f, (char*)ADDR(0x652dac), &attacks_12c[i].cls, &attacks_12c[i].amount);
    } else {
        attacks_12c = 0;
    }
    attack_graphic_11c = s >= 0 ? (C_cluster_525610*)tbl2[s] : 0;
    blast_level_13c = (char)c13c;
    base_armor_120 = (unsigned char)c120;
    tower_mode_148 = (char)c148;
    frame_delay_14a = (unsigned char)c14a;
    displayed_armor_15c = -1;
    if (armors_124) {
        for (j = 0; j < armor_count_122; j++) {
            if (armors_124[j].cls == 4 && armors_124[j].amount > displayed_armor_15c)
                displayed_armor_15c = armors_124[j].amount;
        }
    }
    if (displayed_armor_15c == -1) {
        displayed_armor_15c = base_armor_120;
        if (armors_124) {
            for (j = 0; j < armor_count_122; j++) {
                if (armors_124[j].amount > displayed_armor_15c)
                    displayed_armor_15c = armors_124[j].amount;
            }
        }
    }
    displayed_attack_15e = 0;
    for (j = 0; j < attack_count_128; j++) {
        if (attacks_12c && (attacks_12c[j].cls == 4 || attacks_12c[j].cls == 3) && attacks_12c[j].amount > displayed_attack_15e)
            displayed_attack_15e = attacks_12c[j].amount;
    }
    if (displayed_attack_15e == 0 && attacks_12c) {
        for (j = 0; j < attack_count_128; j++) {
            if (attacks_12c[j].amount > displayed_attack_15e)
                displayed_attack_15e = attacks_12c[j].amount;
        }
    }
    displayed_range_160 = max_range_134;
    displayed_reload_164 = reload_time_140;
#endif
    return 1;
}

// 0x475720 — table-load the type-50 record: base load, copy the scalar type-50
// fields from the same-id record in tbl (if any), then read the attack/armour
// arrays and the overrides from fd.
MATCH_FUNC(0x475720)
int C_vt620E50::Load_475720(int fd, void** tbl, int a3, int a4)
{
#ifndef MATCHED_NATIVE
    Load_474160(fd, tbl, a3, a4);
    C_vt620E50* src = (C_vt620E50*)tbl[copy_id_12];
    type_04 = 50;
    if (src) {
        attack_graphic_11c = src->attack_graphic_11c;
        base_armor_120 = src->base_armor_120;
        terrain_defense_130 = src->terrain_defense_130;
        max_range_134 = src->max_range_134;
        blast_width_138 = src->blast_width_138;
        reload_time_140 = src->reload_time_140;
        projectile_144 = src->projectile_144;
        accuracy_146 = src->accuracy_146;
        tower_mode_148 = src->tower_mode_148;
        frame_delay_14a = src->frame_delay_14a;
        weapon_offset_x_14c = src->weapon_offset_x_14c;
        weapon_offset_y_150 = src->weapon_offset_y_150;
        weapon_offset_z_154 = src->weapon_offset_z_154;
        blast_level_13c = src->blast_level_13c;
        min_range_158 = src->min_range_158;
        displayed_armor_15c = src->displayed_armor_15c;
        displayed_attack_15e = src->displayed_attack_15e;
        displayed_range_160 = src->displayed_range_160;
        displayed_reload_164 = src->displayed_reload_164;
        accuracy_dispersion_168 = src->accuracy_dispersion_168;
    }
    sub_4BE980(fd, (char*)&base_armor_120, 1);
    sub_4BE980(fd, (char*)&attack_count_128, 2);
    if (attack_count_128 > 0) {
        attacks_12c = (TMasterAttack*)sub_5F8FF0(attack_count_128, 4);
        sub_4BE980(fd, (char*)(void*)attacks_12c, attack_count_128 * 4);
    } else {
        attacks_12c = 0;
    }
    sub_4BE980(fd, (char*)&armor_count_122, 2);
    if (armor_count_122 > 0) {
        armors_124 = (TMasterAttack*)sub_5F8FF0(armor_count_122, 4);
        sub_4BE980(fd, (char*)(void*)armors_124, armor_count_122 * 4);
    } else {
        armors_124 = 0;
    }
    sub_4BE980(fd, (char*)&reload_time_140, 4);
    sub_4BE980(fd, (char*)&max_range_134, 4);
    sub_4BE980(fd, (char*)&accuracy_146, 2);
    sub_4BE980(fd, (char*)&projectile_144, 2);
    sub_4BE980(fd, (char*)&terrain_defense_130, 2);
    sub_4BE980(fd, (char*)&max_range_134, 4);
    sub_4BE980(fd, (char*)&blast_width_138, 4);
    sub_4BE980(fd, (char*)&min_range_158, 4);
#endif
    return 1;
}

#ifndef MATCHED_NATIVE
// 0x475980 — type-50 dtor body (vtable 0x620E50): free the two attack arrays,
// then run the type-40 dtor body 0x474250.
#include "types/ui/TMasterDtorCalls.h"
MATCH_FUNC(0x475980)
void C_vt620E50::Dtor_475980()
{
    *(int*)this = 0x620e50;
    if (attacks_12c) {
        sub_5F90B0(attacks_12c);
        attacks_12c = 0;
    }
    if (armors_124) {
        sub_5F90B0(armors_124);
        armors_124 = 0;
    }
    ((TMasterDtorCalls*)this)->Dtor40_474250();
}

// 0x475AA0 — clone: new 0x16C-byte type-50 record copied from this.
MATCH_FUNC(0x475AA0)
void* C_vt620E50::Clone_475AA0()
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
// type-40 slot 0x474550 (C_vt620C7C::Add_474550).

// 0x475B10 — type-50 update-from: type-40 update 0x474480, then copy the
// type-50 fields, reallocating the attack (+0x12C) and armour (+0x124) tables.
MATCH_FUNC(0x475B10)
void C_vt620E50::Update_475B10(C_vt620E50* src)
{
#ifndef MATCHED_NATIVE
    Update_474480(src);
    attack_graphic_11c = src->attack_graphic_11c;
    base_armor_120 = src->base_armor_120;
    attack_count_128 = src->attack_count_128;
    if (attacks_12c)
        sub_5F90B0(attacks_12c);
    if (attack_count_128 > 0) {
        attacks_12c = (TMasterAttack*)sub_5F8FF0(attack_count_128, 4);
        memcpy(attacks_12c, src->attacks_12c, attack_count_128 * 4);
    } else {
        attacks_12c = 0;
    }
    armor_count_122 = src->armor_count_122;
    if (armors_124)
        sub_5F90B0(armors_124);
    if (armor_count_122 > 0) {
        armors_124 = (TMasterAttack*)sub_5F8FF0(armor_count_122, 4);
        memcpy(armors_124, src->armors_124, armor_count_122 * 4);
    } else {
        armors_124 = 0;
    }
    terrain_defense_130 = src->terrain_defense_130;
    max_range_134 = src->max_range_134;
    blast_width_138 = src->blast_width_138;
    reload_time_140 = src->reload_time_140;
    projectile_144 = src->projectile_144;
    accuracy_146 = src->accuracy_146;
    tower_mode_148 = src->tower_mode_148;
    frame_delay_14a = src->frame_delay_14a;
    weapon_offset_x_14c = src->weapon_offset_x_14c;
    weapon_offset_y_150 = src->weapon_offset_y_150;
    weapon_offset_z_154 = src->weapon_offset_z_154;
    blast_level_13c = src->blast_level_13c;
    min_range_158 = src->min_range_158;
    displayed_armor_15c = src->displayed_armor_15c;
    displayed_attack_15e = src->displayed_attack_15e;
    displayed_range_160 = src->displayed_range_160;
    displayed_reload_164 = src->displayed_reload_164;
    accuracy_dispersion_168 = src->accuracy_dispersion_168;
#endif
}

// 0x475D00 — type-50 slot +0x08: set the attribute selected by the low byte of
// id (fields as 0x475E70); ids 8/9 set the armour/attack entry indexed by the
// next byte of (int)v to its low byte. Other ids go to the type-40 slot 0x474510.
MATCH_FUNC(0x475D00)
void C_vt620E50::Set_475D00(float v, int id)
{
    switch ((unsigned char)id) {
    case 8: {
        int iv = (int)v;
        unsigned short i = (unsigned short)((iv >> 8) & 0xff);
        if (armors_124 && i < armor_count_122)
            armors_124[i].amount = (short)(iv & 0xff);
        return;
    }
    case 9: {
        int iv = (int)v;
        unsigned short i = (unsigned short)((iv >> 8) & 0xff);
        if (attacks_12c && i < attack_count_128)
            attacks_12c[i].amount = (short)(iv & 0xff);
        return;
    }
    case 10:
        reload_time_140 = v;
        return;
    case 11:
        accuracy_146 = (short)(int)v;
        return;
    case 12:
        max_range_134 = v;
        return;
    case 15:
        base_armor_120 = (unsigned char)(int)v;
        return;
    case 16:
        projectile_144 = (unsigned char)(int)v;
        return;
    case 18:
        terrain_defense_130 = (short)(int)v;
        return;
    case 20:
        min_range_158 = v;
        return;
    case 22:
        blast_width_138 = v;
        return;
    default:
        Set_474510(v, id);
        return;
    }
}

MATCH_FUNC(0x475E70)
void C_vt620E50::Add_475E70(float v, int id)
{
    switch ((unsigned char)id) {
    case 8: {
        int iv = (int)v;
        unsigned short cls = (iv >> 8) & 0xff;
        if (armors_124) {
            for (unsigned short i = 0; i < armor_count_122; i++) {
                if (armors_124[i].cls == cls) {
                    armors_124[i].amount += iv & 0xff;
                    return;
                }
            }
        }
        return;
    }
    case 9: {
        int iv = (int)v;
        unsigned short cls = (iv >> 8) & 0xff;
        if (attacks_12c) {
            for (unsigned short i = 0; i < attack_count_128; i++) {
                if (attacks_12c[i].cls == cls) {
                    attacks_12c[i].amount += iv & 0xff;
                    return;
                }
            }
        }
        return;
    }
    case 6:
        turn_speed_D0 += v;
        return;
    case 10:
        reload_time_140 += v;
        return;
    case 11:
        accuracy_146 += (short)(int)v;
        return;
    case 12:
        max_range_134 += v;
        return;
    case 15:
        base_armor_120 += (unsigned char)(int)v;
        return;
    case 16:
        projectile_144 += (short)(int)v;
        return;
    case 18:
        terrain_defense_130 = (short)(int)v;
        return;
    case 20:
        min_range_158 += v;
        return;
    case 22:
        blast_width_138 += v;
        return;
    default:
        Add_474550(v, id);
        return;
    }
}

// 0x476090 — type-50 slot +0x10: the multiply counterpart of 0x475E70
// (integer fields rounded with +0.5; ids 8/9 scale the entry by the low byte
// of (int)v in percent). Other ids go to the type-40 slot 0x474590.
// The float temps pct/fb give the original's fild + fmulp (no fimul) and its
// shared tail between cases 8 and 9.
MATCH_FUNC(0x476090)
void C_vt620E50::Mul_476090(float v, int id)
{
    int iv;
    unsigned short i;
    switch ((unsigned char)id) {
    case 8: {
        iv = (int)v;
        unsigned short cls = (iv >> 8) & 0xff;
        if (armors_124) {
            for (i = 0; i < armor_count_122; i++) {
                if (armors_124[i].cls == cls) {
                    short* p = &armors_124[i].amount;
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
        if (attacks_12c) {
            for (i = 0; i < attack_count_128; i++) {
                if (attacks_12c[i].cls == cls) {
                    short* p = &attacks_12c[i].amount;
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
        turn_speed_D0 *= v;
        return;
    case 10:
        reload_time_140 *= v;
        return;
    case 11:
        accuracy_146 = (short)(accuracy_146 * v + 0.5f);
        return;
    case 12:
        max_range_134 *= v;
        return;
    case 15:
        base_armor_120 = (unsigned char)(base_armor_120 * v + 0.5f);
        return;
    case 16:
        projectile_144 = (short)(projectile_144 * v + 0.5f);
        return;
    case 18:
        terrain_defense_130 = (short)(terrain_defense_130 * v + 0.5f);
        return;
    case 20:
        min_range_158 *= v;
        return;
    case 22:
        blast_width_138 *= v;
        return;
    default:
        Mul_474590(v, id);
        return;
    }
}
#endif

// 0x476350 — write the type-50 record after the type-40 part (0x4745D0):
// armour byte, attack and armour tables (count + entries), then the combat
// scalars (+0x134 twice, as in the original).
MATCH_FUNC(0x476350)
void C_vt620E50::Write_476350(int fd)
{
    Save_4745D0(fd);
    sub_4BEBD0(fd, (char*)&base_armor_120, 1);
    sub_4BEBD0(fd, (char*)&attack_count_128, 2);
    if (attack_count_128 > 0)
        sub_4BEBD0(fd, (char*)(void*)attacks_12c, attack_count_128 * 4);
    sub_4BEBD0(fd, (char*)&armor_count_122, 2);
    if (armor_count_122 > 0)
        sub_4BEBD0(fd, (char*)(void*)armors_124, armor_count_122 * 4);
    sub_4BEBD0(fd, (char*)&reload_time_140, 4);
    sub_4BEBD0(fd, (char*)&max_range_134, 4);
    sub_4BEBD0(fd, (char*)&accuracy_146, 2);
    sub_4BEBD0(fd, (char*)&projectile_144, 2);
    sub_4BEBD0(fd, (char*)&terrain_defense_130, 2);
    sub_4BEBD0(fd, (char*)&max_range_134, 4);
    sub_4BEBD0(fd, (char*)&blast_width_138, 4);
    sub_4BEBD0(fd, (char*)&min_range_158, 4);
}

// 0x476450 — save the type-50 record after the type-40 save 0x474610; the
// +0x11C object is saved as its +0x72 id (-1 when absent).
struct TMasterId72 {
    char pad_00[0x72];
    short id_72;                  // +0x72
};
MATCH_FUNC(0x476450)
void C_vt620E50::Save_476450(int fd)
{
    short id;
    Save_474610(fd);
    if (attack_graphic_11c)
        id = ((TMasterId72*)(void*)attack_graphic_11c)->id_72;
    else
        id = -1;
    sub_4BEBD0(fd, (char*)&base_armor_120, 1);
    sub_4BEBD0(fd, (char*)&attack_count_128, 2);
    if (attacks_12c)
        sub_4BEBD0(fd, (char*)(void*)attacks_12c, attack_count_128 * 4);
    sub_4BEBD0(fd, (char*)&armor_count_122, 2);
    if (armors_124)
        sub_4BEBD0(fd, (char*)(void*)armors_124, armor_count_122 * 4);
    sub_4BEBD0(fd, (char*)&terrain_defense_130, 2);
    sub_4BEBD0(fd, (char*)&max_range_134, 4);
    sub_4BEBD0(fd, (char*)&blast_width_138, 4);
    sub_4BEBD0(fd, (char*)&reload_time_140, 4);
    sub_4BEBD0(fd, (char*)&projectile_144, 2);
    sub_4BEBD0(fd, (char*)&accuracy_146, 2);
    sub_4BEBD0(fd, (char*)&tower_mode_148, 1);
    sub_4BEBD0(fd, (char*)&frame_delay_14a, 2);
    sub_4BEBD0(fd, (char*)&weapon_offset_x_14c, 4);
    sub_4BEBD0(fd, (char*)&weapon_offset_y_150, 4);
    sub_4BEBD0(fd, (char*)&weapon_offset_z_154, 4);
    sub_4BEBD0(fd, (char*)&blast_level_13c, 1);
    sub_4BEBD0(fd, (char*)&min_range_158, 4);
    sub_4BEBD0(fd, (char*)&accuracy_dispersion_168, 4);
    sub_4BEBD0(fd, (char*)&id, 2);
    sub_4BEBD0(fd, (char*)&displayed_armor_15c, 2);
    sub_4BEBD0(fd, (char*)&displayed_attack_15e, 2);
    sub_4BEBD0(fd, (char*)&displayed_range_160, 4);
    sub_4BEBD0(fd, (char*)&displayed_reload_164, 4);
}

// 0x476620 — damage this type takes from an attacker type: for each attack
// entry, (attack - matching armour, default +0x120) when positive, summed;
// at least 1.
MATCH_FUNC(0x476620)
int C_vt620E50::Damage_476620(C_vt620E50* att)
{
    float total = 0.0f;
    int n = att->attack_count_128;
    TMasterAttack* atk = att->attacks_12c;
    if (atk && 0 < n) {
        for (int i = 0; i < n; i++) {
            int armour = base_armor_120;
            int m;
            if (armors_124 && (m = armor_count_122) > 0) {
                for (int j = 0; j < m; j++) {
                    if (armors_124[j].cls == atk[i].cls)
                        armour = armors_124[j].amount;
                }
            }
            float d = (float)atk[i].amount - armour;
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
TMasterLoad25_476770::TMasterLoad25_476770(int fd, C_cluster_525610** tbl2, C_cluster_51FB60** tbl3, int load)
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
    fog_visibility_6d = 3;
    return 1;
}

// 0x476900 — load the type-25 record (the type-20 load, retyped).
MATCH_FUNC(0x476900)
int C_vt620F40::Load_476900(int fd, C_cluster_525610** tbl2, C_cluster_51FB60** tbl3)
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
    recyclable_b0 = 1;
    return 1;
}

// 0x476970 — table-load the type-25 record (type-20 load, +0x6d forced to 3).
MATCH_FUNC(0x476970)
int C_vt620F40::Load_476970(int fd, void** tbl, int a3, int a4)
{
    Load_474A70(fd, tbl, a3, a4);
    type = 25;
    fog_visibility_6d = 3;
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
    if (recyclable_b0) {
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
        ((C_vt621028*)this)->Copy_476D20((C_vt621028*)src);
}

// 0x476BB0 — type-60 load ctor (vtable 0x621028).
MATCH_FUNC(0x476BB0)
TMasterLoad60_476BB0::TMasterLoad60_476BB0(int fd, C_cluster_525610** tbl2, C_cluster_51FB60** tbl3, int load)
    : TMasterLoadBase50(fd, tbl2, tbl3)
{
    *(int*)this = 0x621028;
    if (load)
        ((C_vt621028*)this)->Load_476D90(fd, tbl2, tbl3);
}

// 0x476C20 — type-60 text-read ctor (vtable 0x621028).
MATCH_FUNC(0x476C20)
TMasterRead60_476C20::TMasterRead60_476C20(void* f, int a2, int a3, int a4, int rd)
    : TMasterReadBase50(f, a2, a3, a4)
{
    *(int*)this = 0x621028;
    if (rd)
        ((C_vt621028*)this)->Read_476E20(f, a2, a3, a4);
}

// 0x476CA0 — type-60 table-load ctor (vtable 0x621028).
MATCH_FUNC(0x476CA0)
TMasterTbl60_476CA0::TMasterTbl60_476CA0(int fd, void** tbl, int a3, int a4, int ld)
    : TMasterTblBase50(fd, tbl, a3, a4)
{
    *(int*)this = 0x621028;
    if (ld)
        ((C_vt621028*)this)->Load_476EC0(fd, tbl, a3, a4);
}
#endif

// 0x476D20 — copy the type-60 record from src after the base copy.
MATCH_FUNC(0x476D20)
int C_vt621028::Copy_476D20(C_vt621028* src)
{
    Copy_474F00(src);
    type_04 = 60;
    projectile_type_16c = src->projectile_type_16c;
    smart_mode_16d = src->smart_mode_16d;
    drop_anim_mode_16e = src->drop_anim_mode_16e;
    penetration_mode_16f = src->penetration_mode_16f;
    area_effect_170 = src->area_effect_170;
    projectile_arc_174 = src->projectile_arc_174;
    return 1;
}

// 0x476D90 — load the type-60 record after the base load.
MATCH_FUNC(0x476D90)
int C_vt621028::Load_476D90(int fd, C_cluster_525610** tbl2, C_cluster_51FB60** tbl3)
{
    Load_4750D0(fd, tbl2, tbl3);
    type_04 = 60;
    sub_4BE980(fd, &projectile_type_16c, 1);
    sub_4BE980(fd, &smart_mode_16d, 1);
    sub_4BE980(fd, &drop_anim_mode_16e, 1);
    sub_4BE980(fd, &penetration_mode_16f, 1);
    sub_4BE980(fd, &area_effect_170, 1);
    sub_4BE980(fd, (char*)&projectile_arc_174, 4);
    return 1;
}

// 0x476E20 — text-read the type-60 record after the base read.
MATCH_FUNC(0x476E20)
int C_vt621028::Read_476E20(void* f, int a2, int a3, int a4)
{
    short c16c, c16d, c16e, c16f, c170;
    Read_475450(f, a2, a3, a4);
    recyclable_b0 = 1;
    type_04 = 60;
    ((TMasterScan6)sub_5FE1FC)(f, (char*)ADDR(0x652df4), &c16c, &c16d, &c16e, &c16f, &c170, &projectile_arc_174);
    smart_mode_16d = (char)c16d;
    drop_anim_mode_16e = (char)c16e;
    penetration_mode_16f = (char)c16f;
    area_effect_170 = (char)c170;
    projectile_type_16c = (char)c16c;
    return 1;
}

// 0x476EC0 — table-load the type-60 record: base load, then copy the type-60
// fields from the same-id record in tbl (if any) and read byte +0x16d.
MATCH_FUNC(0x476EC0)
int C_vt621028::Load_476EC0(int fd, void** tbl, int a3, int a4)
{
    Load_475720(fd, tbl, a3, a4);
    C_vt621028* src = (C_vt621028*)tbl[copy_id_12];
    type_04 = 60;
    if (src) {
        projectile_type_16c = src->projectile_type_16c;
        smart_mode_16d = src->smart_mode_16d;
        drop_anim_mode_16e = src->drop_anim_mode_16e;
        penetration_mode_16f = src->penetration_mode_16f;
        area_effect_170 = src->area_effect_170;
        projectile_arc_174 = src->projectile_arc_174;
    }
    sub_4BE980(fd, &smart_mode_16d, 1);
    return 1;
}

// 0x477040 — clone: new 0x178-byte type-60 record copied from this.
MATCH_FUNC(0x477040)
C_vt621028* C_vt621028::Clone_477040()
{
#ifndef MATCHED_NATIVE
    return (C_vt621028*)new TMasterCopy60_476B30(this, 1);
#else
    return 0;
#endif
}

// 0x4770B0 — type-60 update-from: base update 0x475B10, then the type-60 fields.
MATCH_FUNC(0x4770B0)
void C_vt621028::Update_4770B0(C_vt621028* src)
{
    Update_475B10(src);
    projectile_type_16c = src->projectile_type_16c;
    smart_mode_16d = src->smart_mode_16d;
    drop_anim_mode_16e = src->drop_anim_mode_16e;
    penetration_mode_16f = src->penetration_mode_16f;
    area_effect_170 = src->area_effect_170;
    projectile_arc_174 = src->projectile_arc_174;
}

// 0x477110 — type-60 slot +0x08 (set): id 19 also sets byte +0x16d.
MATCH_FUNC(0x477110)
void C_vt621028::Set_477110(float v, int id)
{
    if ((unsigned char)id == 19)
        smart_mode_16d = (char)v;
    Set_475D00(v, id);
}

// 0x477140 — type-60 slot +0x0C (add): id 19 also sets byte +0x16d.
MATCH_FUNC(0x477140)
void C_vt621028::Add_477140(float v, int id)
{
    if ((unsigned char)id == 19)
        smart_mode_16d = (char)v;
    Add_475E70(v, id);
}

// 0x477170 — type-60 slot +0x10 (mul): id 19 also sets byte +0x16d.
MATCH_FUNC(0x477170)
void C_vt621028::Mul_477170(float v, int id)
{
    if ((unsigned char)id == 19)
        smart_mode_16d = (char)v;
    Mul_476090(v, id);
}

// 0x4771D0 — save the type-60 record after the base save 0x476450.
MATCH_FUNC(0x4771D0)
void C_vt621028::Save_4771D0(int fd)
{
    Save_476450(fd);
    sub_4BEBD0(fd, &projectile_type_16c, 1);
    sub_4BEBD0(fd, &smart_mode_16d, 1);
    sub_4BEBD0(fd, &drop_anim_mode_16e, 1);
    sub_4BEBD0(fd, &penetration_mode_16f, 1);
    sub_4BEBD0(fd, &area_effect_170, 1);
    sub_4BEBD0(fd, (char*)&projectile_arc_174, 4);
}

#ifndef MATCHED_NATIVE
// 0x477240 — type-30 copy ctor (vtable 0x621110): range defaults, then copy.
MATCH_FUNC(0x477240)
TMasterCopy30_477240::TMasterCopy30_477240(void* src, int copy) : TMasterCopyBase20(src)
{
    C_vt621110* self = (C_vt621110*)this;
    self->turn_radius_speed_E8 = 3.402823466e+38F;
    self->max_yaw_moving_EC = 3.402823466e+38F;
    self->max_yaw_stationary_F4 = 3.402823466e+38F;
    self->turn_radius_E4 = 0;
    self->stationary_yaw_time_F0 = 0;
    *(int*)this = 0x621110;
    if (copy)
        self->Copy_4774C0((C_vt621110*)src);
}

// 0x4772F0 — type-30 load ctor (vtable 0x621110): range defaults, then load.
MATCH_FUNC(0x4772F0)
TMasterLoad30_4772F0::TMasterLoad30_4772F0(int fd, C_cluster_525610** tbl2, C_cluster_51FB60** tbl3, int load)
    : TMasterLoadBase20(fd, tbl2, tbl3)
{
    C_vt621110* self = (C_vt621110*)this;
    self->turn_radius_speed_E8 = 3.402823466e+38F;
    self->max_yaw_moving_EC = 3.402823466e+38F;
    self->max_yaw_stationary_F4 = 3.402823466e+38F;
    self->turn_radius_E4 = 0;
    self->stationary_yaw_time_F0 = 0;
    *(int*)this = 0x621110;
    if (load)
        self->Load_477570(fd, tbl2, tbl3);
}

// 0x477380 — type-30 text-read ctor (vtable 0x621110): range defaults, then read.
MATCH_FUNC(0x477380)
TMasterRead30_477380::TMasterRead30_477380(void* f, int a2, int a3, int a4, int rd)
    : TMasterReadBase20(f, a2, a3, a4)
{
    C_vt621110* self = (C_vt621110*)this;
    self->turn_radius_speed_E8 = 3.402823466e+38F;
    self->max_yaw_moving_EC = 3.402823466e+38F;
    self->max_yaw_stationary_F4 = 3.402823466e+38F;
    self->turn_radius_E4 = 0;
    self->stationary_yaw_time_F0 = 0;
    *(int*)this = 0x621110;
    if (rd)
        self->Read_4776E0(f, a2, a3, a4);
}

// 0x477420 — type-30 table-load ctor (vtable 0x621110): range defaults, then load.
MATCH_FUNC(0x477420)
TMasterTbl30_477420::TMasterTbl30_477420(int fd, void** tbl, int a3, int a4, int ld)
    : TMasterTblBase20(fd, tbl, a3, a4)
{
    C_vt621110* self = (C_vt621110*)this;
    self->turn_radius_speed_E8 = 3.402823466e+38F;
    self->max_yaw_moving_EC = 3.402823466e+38F;
    self->max_yaw_stationary_F4 = 3.402823466e+38F;
    self->turn_radius_E4 = 0;
    self->stationary_yaw_time_F0 = 0;
    *(int*)this = 0x621110;
    if (ld)
        self->Load_4777D0(fd, tbl, a3, a4);
}
#endif

// 0x4774C0 — copy the type-30 (moving) record from src after the base copy;
// the range floats reset to their defaults and v50 recomputes them.
MATCH_FUNC(0x4774C0)
int C_vt621110::Copy_4774C0(C_vt621110* src)
{
    Copy_4749B0(src);
    type = 30;
    walk_graphic_C8 = src->walk_graphic_C8;
    run_graphic_CC = src->run_graphic_CC;
    turn_speed_D0 = src->turn_speed_D0;
    old_size_class_D4 = src->old_size_class_D4;
    trail_unit_D6 = src->trail_unit_D6;
    trail_options_D8 = src->trail_options_D8;
    trail_spacing_DC = src->trail_spacing_DC;
    old_move_algorithm_E0 = src->old_move_algorithm_E0;
    turn_radius_E4 = 0;
    turn_radius_speed_E8 = 3.402823466e+38F;
    max_yaw_moving_EC = 3.402823466e+38F;
    stationary_yaw_time_F0 = 0;
    max_yaw_stationary_F4 = 3.402823466e+38F;
    ((C_vt620D6C_VT*)this)->InitTurning_50();
    return 1;
}

MATCH_FUNC(0x477570)
int C_vt621110::Load_477570(int fd, C_cluster_525610** tbl2, C_cluster_51FB60** tbl3)
{
#ifndef MATCHED_NATIVE
    short a;
    short b;

    Load_4749E0(fd, tbl2, tbl3);
    type = 30;
    sub_4BE980(fd, (char*)&a, 2);
    sub_4BE980(fd, (char*)&b, 2);
    sub_4BE980(fd, (char*)&turn_speed_D0, 4);
    sub_4BE980(fd, (char*)&old_size_class_D4, 1);
    sub_4BE980(fd, (char*)&trail_unit_D6, 2);
    sub_4BE980(fd, (char*)&trail_options_D8, 1);
    sub_4BE980(fd, (char*)&trail_spacing_DC, 4);
    sub_4BE980(fd, (char*)&old_move_algorithm_E0, 1);
    walk_graphic_C8 = a >= 0 ? (C_cluster_525610*)tbl2[a] : 0;
    run_graphic_CC = b >= 0 ? (C_cluster_525610*)tbl2[b] : 0;
    if (g_6611fc >= 10.28f) {
        sub_4BE980(fd, (char*)&turn_radius_E4, 4);
        sub_4BE980(fd, (char*)&turn_radius_speed_E8, 4);
        sub_4BE980(fd, (char*)&max_yaw_moving_EC, 4);
        sub_4BE980(fd, (char*)&stationary_yaw_time_F0, 4);
        sub_4BE980(fd, (char*)&max_yaw_stationary_F4, 4);
        return 1;
    }
    turn_radius_E4 = 0;
    turn_radius_speed_E8 = 3.402823466e+38F;
    max_yaw_moving_EC = 3.402823466e+38F;
    stationary_yaw_time_F0 = 0;
    max_yaw_stationary_F4 = 3.402823466e+38F;
    ((C_vt620D6C_VT*)this)->InitTurning_50();
    return 1;
#else
    return 1;
#endif
}

// 0x4776E0 — text-read the type-30 (moving) record after the type-20 read;
// the range floats reset to their defaults and v50 recomputes them.
MATCH_FUNC(0x4776E0)
int C_vt621110::Read_4776E0(void* f, int a2, int a3, int a4)
{
#ifndef MATCHED_NATIVE
    short a, b, c, d, e;
    void** tbl = (void**)a2;

    Read_474A20(f, a2, a3, a4);
    type = 30;
    ((TMasterScan8)sub_5FE1FC)(f, (char*)ADDR(0x652e0c), &a, &b, &turn_speed_D0, &c, &trail_unit_D6, &d, &trail_spacing_DC, &e);
    old_size_class_D4 = (char)c;
    old_move_algorithm_E0 = (char)e;
    trail_options_D8 = (char)d;
    walk_graphic_C8 = a >= 0 ? (C_cluster_525610*)tbl[a] : 0;
    run_graphic_CC = b >= 0 ? (C_cluster_525610*)tbl[b] : 0;
    turn_radius_E4 = 0;
    turn_radius_speed_E8 = 3.402823466e+38F;
    max_yaw_moving_EC = 3.402823466e+38F;
    stationary_yaw_time_F0 = 0;
    max_yaw_stationary_F4 = 3.402823466e+38F;
    ((C_vt620D6C_VT*)this)->InitTurning_50();
#endif
    return 1;
}

// 0x4777D0 — table-load the type-30 record: base load, copy the type-30
// fields from the same-id record in tbl (if any), reset the ranges, v50, then
// read +0xd0.
MATCH_FUNC(0x4777D0)
int C_vt621110::Load_4777D0(int fd, void** tbl, int a3, int a4)
{
    Load_474A70(fd, tbl, a3, a4);
    C_vt621110* src = (C_vt621110*)tbl[copy_id_12];
    type = 30;
    if (src) {
        walk_graphic_C8 = src->walk_graphic_C8;
        run_graphic_CC = src->run_graphic_CC;
        turn_speed_D0 = src->turn_speed_D0;
        old_size_class_D4 = src->old_size_class_D4;
        trail_unit_D6 = src->trail_unit_D6;
        trail_options_D8 = src->trail_options_D8;
        trail_spacing_DC = src->trail_spacing_DC;
        old_move_algorithm_E0 = src->old_move_algorithm_E0;
    }
    turn_radius_E4 = 0;
    turn_radius_speed_E8 = 3.402823466e+38F;
    max_yaw_moving_EC = 3.402823466e+38F;
    stationary_yaw_time_F0 = 0;
    max_yaw_stationary_F4 = 3.402823466e+38F;
    ((C_vt620D6C_VT*)this)->InitTurning_50();
    sub_4BE980(fd, (char*)&turn_speed_D0, 4);
    return 1;
}
#include "ui/S4781E0Entry.hpp"
#include "ui/C_vt621200.hpp"

// 0x477DA0 — type-10 copy ctor (vtable 0x621200; no base, no EH frame).
MATCH_FUNC(0x477DA0)
C_vt621200* C_vt621200::Ctor_477DA0(C_vt621200* src, int copy)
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
C_vt621200* C_vt621200::Ctor_477DF0(int fd, C_cluster_525610** tbl2, C_cluster_51FB60** tbl3, int load)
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
C_vt621200* C_vt621200::Ctor_477E20(void* f, int a2, int a3, int a4, int rd)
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
C_vt621200* C_vt621200::Ctor_477E60(int fd, void** tbl, int a3, int a4, int ld)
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
int C_vt621200::Copy_477EA0(C_vt621200* src)
{
#ifndef MATCHED_NATIVE
    short i;
    type = 10;
    recyclable_b0 = src->recyclable_b0;
    lang_name_0c = src->lang_name_0c;
    lang_creation_0e = src->lang_creation_0e;
    copy_id_12 = id_10 = src->id_10;
    base_id_14 = id_10;
    cls_16 = src->cls_16;
    standing_graphic_18 = src->standing_graphic_18;
    standing_graphic2_1c = src->standing_graphic2_1c;
    dying_graphic_20 = src->dying_graphic_20;
    undead_graphic_24 = src->undead_graphic_24;
    death_mode_28 = src->death_mode_28;
    hit_points_2a = src->hit_points_2a;
    line_of_sight_2c = src->line_of_sight_2c;
    garrison_capacity_30 = src->garrison_capacity_30;
    radius_x_34 = src->radius_x_34;
    radius_y_38 = src->radius_y_38;
    height_3c = src->height_3c;
    train_sound_44 = src->train_sound_44;
    damage_sound_4c = src->damage_sound_4c;
    dead_unit_id_50 = src->dead_unit_id_50;
    sort_number_52 = src->sort_number_52;
    can_be_built_on_53 = src->can_be_built_on_53;
    icon_id_54 = src->icon_id_54;
    hide_in_editor_56 = src->hide_in_editor_56;
    portrait_58 = src->portrait_58;
    enabled_5a = src->enabled_5a;
    disabled_5b = src->disabled_5b;
    border_terrain_a_5C = src->border_terrain_a_5C;
    border_terrain_b_5E = src->border_terrain_b_5E;
    foundation_a_60 = src->foundation_a_60;
    foundation_b_62 = src->foundation_b_62;
    alt_radius_x_64 = src->alt_radius_x_64;
    alt_radius_y_68 = src->alt_radius_y_68;
    terrain_mode_6C = src->terrain_mode_6C;
    fog_visibility_6d = src->fog_visibility_6d;
    terrain_table_6E = src->terrain_table_6E;
    fly_mode_70 = src->fly_mode_70;
    resource_capacity_84 = src->resource_capacity_84;
    resource_decay_88 = src->resource_decay_88;
    blast_level_93 = src->blast_level_93;
    combat_level_94 = src->combat_level_94;
    interaction_mode_95 = src->interaction_mode_95;
    minimap_mode_96 = src->minimap_mode_96;
    interface_kind_97 = src->interface_kind_97;
    multiple_attribute_mode_8c = src->multiple_attribute_mode_8c;
    selection_sound_40 = src->selection_sound_40;
    dying_sound_48 = src->dying_sound_48;
    attack_reaction_99 = src->attack_reaction_99;
    convert_terrain_9a = src->convert_terrain_9a;
    minimap_color_98 = src->minimap_color_98;
    lang_help_a4 = src->lang_help_a4;
    lang_hotkey_text_a8 = src->lang_hotkey_text_a8;
    hotkey_ac = src->hotkey_ac;
    auto_gather_b1 = src->auto_gather_b1;
    doppelganger_b2 = src->doppelganger_b2;
    gather_group_b3 = src->gather_group_b3;
    selection_effect_b4 = src->selection_effect_b4;
    editor_color_b5 = src->editor_color_b5;
    outline_x_b8 = src->outline_x_b8;
    outline_y_bc = src->outline_y_bc;
    outline_z_c0 = src->outline_z_c0;
    occlusion_mode_a0 = src->occlusion_mode_a0;
    obstruction_type_a1 = src->obstruction_type_a1;
    obstruction_class_a2 = src->obstruction_class_a2;
    for (i = 0; i < 3; i++)
    {
        resource_type_72[i] = src->resource_type_72[i];
        resource_amount_78[i] = src->resource_amount_78[i];
        resource_mode_90[i] = src->resource_mode_90[i];
    }
    damage_graphic_count_9b = src->damage_graphic_count_9b;
    if (damage_graphic_count_9b > 0)
    {
        damage_graphics_9c = (S4781E0Entry*)sub_5F8FF0(damage_graphic_count_9b, 8);
        for (i = 0; i < damage_graphic_count_9b; i++)
        {
            damage_graphics_9c[i].graphic_00 = src->damage_graphics_9c[i].graphic_00;
            damage_graphics_9c[i].damage_percent_04 = src->damage_graphics_9c[i].damage_percent_04;
            damage_graphics_9c[i].apply_mode_05 = src->damage_graphics_9c[i].apply_mode_05;
        }
    }
    else
        damage_graphics_9c = 0;
    name_08 = 0;
    sub_499C40(&name_08, (char*)src->name_08);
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
#include "ui/C_vt621200.hpp"

MATCH_FUNC(0x4781E0)
int C_vt621200::Load_4781E0(int fd, C_cluster_525610** tbl2, C_cluster_51FB60** tbl3)
{
#ifndef MATCHED_NATIVE
    short len8;
    short s3_0, s3_1, s3_2, s3_3;
    short s2_0, s2_1, s2_2, s2_3;
    short e;
    short i;

    type = 10;
    sub_4BE980(fd, (char*)&len8, 2);
    sub_4BE980(fd, (char*)&id_10, 2);
    sub_4BE980(fd, (char*)&lang_name_0c, 2);
    if (g_6611fc >= 10.34f)
        sub_4BE980(fd, (char*)&lang_creation_0e, 2);
    else
        lang_creation_0e = -1;
    sub_4BE980(fd, (char*)&cls_16, 2);
    sub_4BE980(fd, (char*)&s2_0, 2);
    sub_4BE980(fd, (char*)&s2_1, 2);
    sub_4BE980(fd, (char*)&s2_2, 2);
    sub_4BE980(fd, (char*)&s2_3, 2);
    sub_4BE980(fd, (char*)&death_mode_28, 1);
    sub_4BE980(fd, (char*)&hit_points_2a, 2);
    sub_4BE980(fd, (char*)&line_of_sight_2c, 4);
    sub_4BE980(fd, (char*)&garrison_capacity_30, 1);
    sub_4BE980(fd, (char*)&radius_x_34, 4);
    sub_4BE980(fd, (char*)&radius_y_38, 4);
    sub_4BE980(fd, (char*)&height_3c, 4);
    sub_4BE980(fd, (char*)&s3_2, 2);
    sub_4BE980(fd, (char*)&s3_3, 2);
    sub_4BE980(fd, (char*)&dead_unit_id_50, 2);
    sub_4BE980(fd, (char*)&sort_number_52, 1);
    sub_4BE980(fd, (char*)&can_be_built_on_53, 1);
    sub_4BE980(fd, (char*)&icon_id_54, 2);
    sub_4BE980(fd, (char*)&hide_in_editor_56, 1);
    sub_4BE980(fd, (char*)&portrait_58, 2);
    sub_4BE980(fd, (char*)&enabled_5a, 1);
    if (g_6611fc >= 11.48f)
        sub_4BE980(fd, (char*)&disabled_5b, 1);
    else
        disabled_5b = 0;
    sub_4BE980(fd, (char*)&border_terrain_a_5C, 2);
    sub_4BE980(fd, (char*)&border_terrain_b_5E, 2);
    sub_4BE980(fd, (char*)&foundation_a_60, 2);
    sub_4BE980(fd, (char*)&foundation_b_62, 2);
    sub_4BE980(fd, (char*)&alt_radius_x_64, 4);
    sub_4BE980(fd, (char*)&alt_radius_y_68, 4);
    sub_4BE980(fd, (char*)&terrain_mode_6C, 1);
    sub_4BE980(fd, (char*)&fog_visibility_6d, 1);
    sub_4BE980(fd, (char*)&terrain_table_6E, 2);
    sub_4BE980(fd, (char*)&fly_mode_70, 1);
    sub_4BE980(fd, (char*)&resource_capacity_84, 2);
    sub_4BE980(fd, (char*)&resource_decay_88, 4);
    sub_4BE980(fd, (char*)&blast_level_93, 1);
    sub_4BE980(fd, (char*)&combat_level_94, 1);
    sub_4BE980(fd, (char*)&interaction_mode_95, 1);
    sub_4BE980(fd, (char*)&minimap_mode_96, 1);
    sub_4BE980(fd, (char*)&interface_kind_97, 1);
    sub_4BE980(fd, (char*)&multiple_attribute_mode_8c, 4);
    sub_4BE980(fd, (char*)&minimap_color_98, 1);
    sub_4BE980(fd, (char*)&lang_help_a4, 4);
    sub_4BE980(fd, (char*)&lang_hotkey_text_a8, 4);
    sub_4BE980(fd, (char*)&hotkey_ac, 4);
    sub_4BE980(fd, (char*)&recyclable_b0, 1);
    sub_4BE980(fd, (char*)&auto_gather_b1, 1);
    sub_4BE980(fd, (char*)&doppelganger_b2, 1);
    sub_4BE980(fd, (char*)&gather_group_b3, 1);
    if (g_6611fc >= 9.15f)
        sub_4BE980(fd, (char*)&occlusion_mode_a0, 1);
    else
        occlusion_mode_a0 = 0;
    if (g_6611fc >= 9.53f)
        sub_4BE980(fd, (char*)&obstruction_type_a1, 1);
    else
        obstruction_type_a1 = 0;
    if (g_6611fc >= 9.56f)
        sub_4BE980(fd, (char*)&obstruction_class_a2, 1);
    else
        obstruction_class_a2 = 0;
    if (g_6611fc >= 7.04f) {
        sub_4BE980(fd, (char*)&selection_effect_b4, 1);
        sub_4BE980(fd, (char*)&editor_color_b5, 1);
        sub_4BE980(fd, (char*)&outline_x_b8, 4);
        sub_4BE980(fd, (char*)&outline_y_bc, 4);
        sub_4BE980(fd, (char*)&outline_z_c0, 4);
    } else {
        selection_effect_b4 = 0;
        editor_color_b5 = 0;
        outline_x_b8 = radius_x_34;
        outline_y_bc = radius_y_38;
        outline_z_c0 = height_3c;
    }
    for (i = 0; i < 3; i++) {
        sub_4BE980(fd, (char*)&resource_type_72[i], 2);
        sub_4BE980(fd, (char*)&resource_amount_78[i], 4);
        sub_4BE980(fd, (char*)&resource_mode_90[i], 1);
    }
    sub_4BE980(fd, (char*)&damage_graphic_count_9b, 1);
    if (damage_graphic_count_9b > 0) {
        damage_graphics_9c = (S4781E0Entry*)sub_5F8FF0(damage_graphic_count_9b, 8);
        for (i = 0; i < damage_graphic_count_9b; i++) {
            sub_4BE980(fd, (char*)&e, 2);
            sub_4BE980(fd, (char*)&damage_graphics_9c[i].damage_percent_04, 2);
            sub_4BE980(fd, (char*)&damage_graphics_9c[i].apply_mode_05, 1);
            damage_graphics_9c[i].graphic_00 = e >= 0 ? tbl2[e] : 0;
        }
    } else {
        damage_graphics_9c = 0;
    }
    sub_4BE980(fd, (char*)&s3_0, 2);
    sub_4BE980(fd, (char*)&s3_1, 2);
    sub_4BE980(fd, (char*)&attack_reaction_99, 1);
    sub_4BE980(fd, (char*)&convert_terrain_9a, 1);
    if (len8 > 0) {
        name_08 = sub_5F8FF0(len8, 1);
        sub_4BE980(fd, (char*)name_08, len8);
    } else {
        name_08 = 0;
    }
    if (g_6611fc >= 7.12f)
        sub_4BE980(fd, (char*)&copy_id_12, 2);
    else
        copy_id_12 = id_10;
    if (g_6611fc >= 9.49f)
        sub_4BE980(fd, (char*)&base_id_14, 2);
    else
        base_id_14 = id_10;
    selection_sound_40 = s3_0 >= 0 ? tbl3[s3_0] : 0;
    dying_sound_48 = s3_1 >= 0 ? tbl3[s3_1] : 0;
    train_sound_44 = s3_2 >= 0 ? tbl3[s3_2] : 0;
    damage_sound_4c = s3_3 >= 0 ? tbl3[s3_3] : 0;
    standing_graphic_18 = (C_cluster_525610*)(s2_0 >= 0 ? tbl2[s2_0] : 0);
    standing_graphic2_1c = s2_1 >= 0 ? tbl2[s2_1] : 0;
    dying_graphic_20 = s2_2 >= 0 ? tbl2[s2_2] : 0;
    undead_graphic_24 = s2_3 >= 0 ? tbl2[s2_3] : 0;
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
int C_vt621200::Read_4788C0(void* f, int a2, int a3, int a4)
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
    C_cluster_525610** tbl2 = (C_cluster_525610**)a2;
    C_cluster_51FB60** tbl3 = (C_cluster_51FB60**)a3;

    type = 10;
    id_10 = (short)a4;
    ((TMasterScan53)sub_5FE1FC)(f, (char*)ADDR(0x652e68), name, &lang_name_0c, &lang_creation_0e, &cls_16,
        &s2_0, &s2_1, &s2_2, &s2_3, &b28, &hit_points_2a, &line_of_sight_2c, &b30, &radius_x_34, &radius_y_38, (float*)&height_3c,
        &dead_unit_id_50, &b52, &b53, &icon_id_54, &b56, &portrait_58, &b5a, &border_terrain_a_5C, &border_terrain_b_5E, &foundation_a_60, &foundation_b_62,
        (float*)&alt_radius_x_64, (float*)&alt_radius_y_68, &b6c, &b6d, &b6e, &s3_2, &b70, &resource_capacity_84,
        (float*)&multiple_attribute_mode_8c, (float*)&resource_decay_88, &b93, &b94, &b95, &b96, &b97, &b98,
        &lang_help_a4, &lang_hotkey_text_a8, &hotkey_ac, &bb1, &bb2, &bb3, &bb4, &bb5, &outline_x_b8, &outline_y_bc, (float*)&outline_z_c0);
    for (i = 0; i < 3; i++) {
        ((TMasterScan3m)sub_5FE1FC)(f, (char*)ADDR(0x652e5c), &resource_type_72[i], &resource_amount_78[i], &t90);
        resource_mode_90[i] = (char)t90;
    }
    ((TMasterScan1)sub_5FE1FC)(f, (char*)ADDR(0x652e58), &cnt);
    damage_graphic_count_9b = (unsigned char)cnt;
    if (damage_graphic_count_9b > 0) {
        damage_graphics_9c = (S4781E0Entry*)sub_5F8FF0(damage_graphic_count_9b, 8);
        for (i = 0; i < damage_graphic_count_9b; i++) {
            ((TMasterScan3)sub_5FE1FC)(f, (char*)ADDR(0x652e4c), &e, &e4, &e5);
            damage_graphics_9c[i].graphic_00 = e >= 0 ? tbl2[e] : 0;
            damage_graphics_9c[i].damage_percent_04 = (char)e4;
            damage_graphics_9c[i].apply_mode_05 = (char)e5;
        }
    } else {
        damage_graphics_9c = 0;
    }
    ((TMasterScan8s)sub_5FE1FC)(f, (char*)ADDR(0x652e2c), &s3_0, &s3_1, &b99, &b9a, &s3_3,
        &ba0, &ba1, &ba2);
    selection_sound_40 = s3_0 >= 0 ? tbl3[s3_0] : 0;
    dying_sound_48 = s3_1 >= 0 ? tbl3[s3_1] : 0;
    train_sound_44 = s3_2 >= 0 ? tbl3[s3_2] : 0;
    damage_sound_4c = s3_3 >= 0 ? tbl3[s3_3] : 0;
    occlusion_mode_a0 = (char)ba0;
    obstruction_type_a1 = (char)ba1;
    obstruction_class_a2 = (char)ba2;
    standing_graphic_18 = (C_cluster_525610*)(s2_0 >= 0 ? tbl2[s2_0] : 0);
    standing_graphic2_1c = s2_1 >= 0 ? tbl2[s2_1] : 0;
    dying_graphic_20 = s2_2 >= 0 ? tbl2[s2_2] : 0;
    undead_graphic_24 = s2_3 >= 0 ? tbl2[s2_3] : 0;
    terrain_mode_6C = (char)b6c;
    fog_visibility_6d = (char)b6d;
    garrison_capacity_30 = (char)b30;
    sort_number_52 = (char)b52;
    can_be_built_on_53 = (char)b53;
    enabled_5a = (char)b5a;
    fly_mode_70 = (char)b70;
    blast_level_93 = (char)b93;
    combat_level_94 = (char)b94;
    interaction_mode_95 = (char)b95;
    minimap_mode_96 = (char)b96;
    interface_kind_97 = (char)b97;
    terrain_table_6E = (unsigned char)b6e;
    death_mode_28 = (char)b28;
    hide_in_editor_56 = (char)b56;
    attack_reaction_99 = (char)b99;
    convert_terrain_9a = (char)b9a;
    minimap_color_98 = (char)b98;
    auto_gather_b1 = (char)bb1;
    doppelganger_b2 = (char)bb2;
    gather_group_b3 = (char)bb3;
    selection_effect_b4 = (char)bb4;
    editor_color_b5 = (char)bb5;
    if (outline_x_b8 == 0.0f)
        outline_x_b8 = radius_x_34;
    if (outline_y_bc == 0.0f)
        outline_y_bc = radius_y_38;
    if (*(float*)&outline_z_c0 == 0.0f)
        outline_z_c0 = height_3c;
    copy_id_12 = id_10;
    base_id_14 = id_10;
    recyclable_b0 = 0;
    disabled_5b = 0;
    if ((short)strlen(name) > 0) {
        name_08 = 0;
        sub_499C40(&name_08, name);
    }
#endif
    return 1;
}

// 0x478DD0 — table-load: read the ids, copy the base record tbl[f12] (if any),
// then read the per-type overrides (hp, speeds, ...) on top.
MATCH_FUNC(0x478DD0)
int C_vt621200::Load_478DD0(int fd, void** tbl, int a3, int a4)
{
#ifndef MATCHED_NATIVE
    short i;
    C_vt621200* src;
    sub_4BE980(fd, (char*)&id_10, 2);
    sub_4BE980(fd, (char*)&copy_id_12, 2);
    sub_4BE980(fd, (char*)&base_id_14, 2);
    sub_4BE980(fd, (char*)&cls_16, 2);
    src = (C_vt621200*)tbl[copy_id_12];
    type = 10;
    if (src) {
        recyclable_b0 = src->recyclable_b0;
        lang_name_0c = src->lang_name_0c;
        lang_creation_0e = src->lang_creation_0e;
        standing_graphic_18 = src->standing_graphic_18;
        standing_graphic2_1c = src->standing_graphic2_1c;
        dying_graphic_20 = src->dying_graphic_20;
        undead_graphic_24 = src->undead_graphic_24;
        death_mode_28 = src->death_mode_28;
        height_3c = src->height_3c;
        train_sound_44 = src->train_sound_44;
        damage_sound_4c = src->damage_sound_4c;
        dead_unit_id_50 = src->dead_unit_id_50;
        sort_number_52 = src->sort_number_52;
        can_be_built_on_53 = src->can_be_built_on_53;
        icon_id_54 = src->icon_id_54;
        portrait_58 = src->portrait_58;
        enabled_5a = src->enabled_5a;
        disabled_5b = src->disabled_5b;
        border_terrain_a_5C = src->border_terrain_a_5C;
        border_terrain_b_5E = src->border_terrain_b_5E;
        foundation_a_60 = src->foundation_a_60;
        foundation_b_62 = src->foundation_b_62;
        alt_radius_x_64 = src->alt_radius_x_64;
        alt_radius_y_68 = src->alt_radius_y_68;
        terrain_mode_6C = src->terrain_mode_6C;
        fog_visibility_6d = src->fog_visibility_6d;
        terrain_table_6E = src->terrain_table_6E;
        fly_mode_70 = src->fly_mode_70;
        resource_capacity_84 = src->resource_capacity_84;
        resource_decay_88 = src->resource_decay_88;
        blast_level_93 = src->blast_level_93;
        combat_level_94 = src->combat_level_94;
        interaction_mode_95 = src->interaction_mode_95;
        minimap_mode_96 = src->minimap_mode_96;
        interface_kind_97 = src->interface_kind_97;
        multiple_attribute_mode_8c = src->multiple_attribute_mode_8c;
        selection_sound_40 = src->selection_sound_40;
        dying_sound_48 = src->dying_sound_48;
        attack_reaction_99 = src->attack_reaction_99;
        convert_terrain_9a = src->convert_terrain_9a;
        minimap_color_98 = src->minimap_color_98;
        lang_help_a4 = src->lang_help_a4;
        lang_hotkey_text_a8 = src->lang_hotkey_text_a8;
        auto_gather_b1 = src->auto_gather_b1;
        doppelganger_b2 = src->doppelganger_b2;
        gather_group_b3 = src->gather_group_b3;
        selection_effect_b4 = src->selection_effect_b4;
        editor_color_b5 = src->editor_color_b5;
        outline_x_b8 = src->outline_x_b8;
        outline_y_bc = src->outline_y_bc;
        outline_z_c0 = src->outline_z_c0;
        occlusion_mode_a0 = src->occlusion_mode_a0;
        obstruction_type_a1 = src->obstruction_type_a1;
        obstruction_class_a2 = src->obstruction_class_a2;
        for (i = 0; i < 3; i++)
        {
            resource_type_72[i] = src->resource_type_72[i];
            resource_amount_78[i] = src->resource_amount_78[i];
            resource_mode_90[i] = src->resource_mode_90[i];
        }
        damage_graphic_count_9b = src->damage_graphic_count_9b;
        if (damage_graphic_count_9b > 0)
        {
            damage_graphics_9c = (S4781E0Entry*)sub_5F8FF0(damage_graphic_count_9b, 8);
            for (i = 0; i < damage_graphic_count_9b; i++)
            {
                damage_graphics_9c[i].graphic_00 = src->damage_graphics_9c[i].graphic_00;
                damage_graphics_9c[i].damage_percent_04 = src->damage_graphics_9c[i].damage_percent_04;
                damage_graphics_9c[i].apply_mode_05 = src->damage_graphics_9c[i].apply_mode_05;
            }
        }
        else
            damage_graphics_9c = 0;
        name_08 = 0;
        sub_499C40(&name_08, (char*)src->name_08);
    }
    sub_4BE980(fd, (char*)&hotkey_ac, 4);
    sub_4BE980(fd, (char*)&enabled_5a, 1);
    sub_4BE980(fd, (char*)&hide_in_editor_56, 1);
    sub_4BE980(fd, (char*)&hit_points_2a, 2);
    sub_4BE980(fd, (char*)&line_of_sight_2c, 4);
    sub_4BE980(fd, (char*)&garrison_capacity_30, 1);
    sub_4BE980(fd, (char*)&radius_x_34, 4);
    sub_4BE980(fd, (char*)&radius_y_38, 4);
    sub_4BE980(fd, (char*)&resource_capacity_84, 2);
    sub_4BE980(fd, (char*)&resource_amount_78[0], 4);
    if (g_6611fc >= 11.48f)
        sub_4BE980(fd, (char*)&disabled_5b, 1);
    else
        disabled_5b = 0;
#endif
    return 1;
}

// 0x4791D0 — destructor body: free the +0x08 buffer and the +0x9C entry array.
MATCH_FUNC(0x4791D0)
void C_vt621200::Dtor_4791D0()
{
#ifndef MATCHED_NATIVE
    *(int*)this = 0x621200;
#endif
    if (name_08) {
        sub_5F90B0(name_08);
        name_08 = 0;
    }
    if (damage_graphics_9c) {
        sub_5F90B0(damage_graphics_9c);
        damage_graphics_9c = 0;
    }
}

// 0x479210 — make an object of this type: reuse one from world->pool_8c
// (when +0xB0 is set) via its slot +4, else new a 0xA4-byte object (0x526890).
class T479210Obj {
public:
    virtual void V0();
    virtual void Reuse_04(C_vt621200* type, void* world, int a2, int a3, int a4);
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
    T526890(C_vt621200* type, void* world, int a2, int a3, int a4, int flag);
    char pad[0xa4];
};
MATCH_FUNC(0x479210)
void* C_vt621200::Make_479210(void* world, int a2, int a3, int a4)
{
    if (recyclable_b0) {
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
    T477DA0(C_vt621200* src, int flag);
    char pad[0xc4];
};
MATCH_FUNC(0x4792E0)
void* C_vt621200::Clone_4792E0()
{
    return new T477DA0(this, 1);
}

// 0x479350 — re-base this type on src: memberwise copy of every field (vptr
// kept), keeping this type's ids, hp and flags; src gets f56 = 1.
MATCH_FUNC(0x479350)
void C_vt621200::Update_479350(C_vt621200* src)
{
#ifndef MATCHED_NATIVE
    short id10 = id_10;
    short id14 = base_id_14;
    short id16 = cls_16;
    int ac = hotkey_ac;
    char c5a = enabled_5a;
    char c5b = disabled_5b;
    short s56 = (unsigned char)hide_in_editor_56;
    int i, j;
    unsigned int k;
    if (name_08)
        sub_5F90B0(name_08);
    if (damage_graphics_9c) {
        sub_5F90B0(damage_graphics_9c);
        damage_graphics_9c = 0;
    }
    type = src->type;
    name_08 = src->name_08;
    lang_name_0c = src->lang_name_0c;
    lang_creation_0e = src->lang_creation_0e;
    id_10 = src->id_10;
    copy_id_12 = src->copy_id_12;
    base_id_14 = src->base_id_14;
    cls_16 = src->cls_16;
    standing_graphic_18 = src->standing_graphic_18;
    standing_graphic2_1c = src->standing_graphic2_1c;
    dying_graphic_20 = src->dying_graphic_20;
    undead_graphic_24 = src->undead_graphic_24;
    death_mode_28 = src->death_mode_28;
    hit_points_2a = src->hit_points_2a;
    line_of_sight_2c = src->line_of_sight_2c;
    garrison_capacity_30 = src->garrison_capacity_30;
    radius_x_34 = src->radius_x_34;
    radius_y_38 = src->radius_y_38;
    height_3c = src->height_3c;
    selection_sound_40 = src->selection_sound_40;
    train_sound_44 = src->train_sound_44;
    dying_sound_48 = src->dying_sound_48;
    damage_sound_4c = src->damage_sound_4c;
    dead_unit_id_50 = src->dead_unit_id_50;
    sort_number_52 = src->sort_number_52;
    can_be_built_on_53 = src->can_be_built_on_53;
    icon_id_54 = src->icon_id_54;
    hide_in_editor_56 = src->hide_in_editor_56;
    portrait_58 = src->portrait_58;
    enabled_5a = src->enabled_5a;
    disabled_5b = src->disabled_5b;
    border_terrain_a_5C = src->border_terrain_a_5C;
    border_terrain_b_5E = src->border_terrain_b_5E;
    foundation_a_60 = src->foundation_a_60;
    foundation_b_62 = src->foundation_b_62;
    alt_radius_x_64 = src->alt_radius_x_64;
    alt_radius_y_68 = src->alt_radius_y_68;
    terrain_mode_6C = src->terrain_mode_6C;
    fog_visibility_6d = src->fog_visibility_6d;
    terrain_table_6E = src->terrain_table_6E;
    fly_mode_70 = src->fly_mode_70;
    for (j = 0; j < 3; j++)
        resource_type_72[j] = src->resource_type_72[j];
    for (j = 0; j < 3; j++)
        resource_amount_78[j] = src->resource_amount_78[j];
    resource_capacity_84 = src->resource_capacity_84;
    resource_decay_88 = src->resource_decay_88;
    multiple_attribute_mode_8c = src->multiple_attribute_mode_8c;
    for (k = 0; k < 3; k++)
        resource_mode_90[k] = src->resource_mode_90[k];
    blast_level_93 = src->blast_level_93;
    combat_level_94 = src->combat_level_94;
    interaction_mode_95 = src->interaction_mode_95;
    minimap_mode_96 = src->minimap_mode_96;
    interface_kind_97 = src->interface_kind_97;
    minimap_color_98 = src->minimap_color_98;
    attack_reaction_99 = src->attack_reaction_99;
    convert_terrain_9a = src->convert_terrain_9a;
    damage_graphic_count_9b = src->damage_graphic_count_9b;
    damage_graphics_9c = src->damage_graphics_9c;
    occlusion_mode_a0 = src->occlusion_mode_a0;
    obstruction_type_a1 = src->obstruction_type_a1;
    obstruction_class_a2 = src->obstruction_class_a2;
    lang_help_a4 = src->lang_help_a4;
    lang_hotkey_text_a8 = src->lang_hotkey_text_a8;
    hotkey_ac = src->hotkey_ac;
    recyclable_b0 = src->recyclable_b0;
    auto_gather_b1 = src->auto_gather_b1;
    doppelganger_b2 = src->doppelganger_b2;
    gather_group_b3 = src->gather_group_b3;
    selection_effect_b4 = src->selection_effect_b4;
    editor_color_b5 = src->editor_color_b5;
    outline_x_b8 = src->outline_x_b8;
    outline_y_bc = src->outline_y_bc;
    outline_z_c0 = src->outline_z_c0;
    hide_in_editor_56 = (char)s56;
    src->hide_in_editor_56 = 1;
    if (damage_graphic_count_9b > 0) {
        damage_graphics_9c = (S4781E0Entry*)sub_5F8FF0(damage_graphic_count_9b, 8);
        for (i = 0; i < damage_graphic_count_9b; i++) {
            damage_graphics_9c[i].graphic_00 = src->damage_graphics_9c[i].graphic_00;
            damage_graphics_9c[i].damage_percent_04 = src->damage_graphics_9c[i].damage_percent_04;
            damage_graphics_9c[i].apply_mode_05 = src->damage_graphics_9c[i].apply_mode_05;
        }
    } else
        damage_graphics_9c = 0;
    name_08 = 0;
    sub_499C40(&name_08, (char*)src->name_08);
    id_10 = id10;
    base_id_14 = id14;
    cls_16 = id16;
    enabled_5a = c5a;
    disabled_5b = c5b;
    hotkey_ac = ac;
    src->base_id_14 = id_10;
#endif
}

// 0x479760 — tech effect on a type attribute: set (same attrs as 0x479830).
MATCH_FUNC(0x479760)
void C_vt621200::Set_479760(float v, unsigned char attr)
{
    switch (attr) {
    case 0: hit_points_2a = (short)v; break;
    case 1: line_of_sight_2c = v; break;
    case 2: garrison_capacity_30 = (char)v; break;
    case 3: radius_x_34 = v; break;
    case 4: radius_y_38 = v; break;
    case 14: resource_capacity_84 = (short)v; break;
    case 21: resource_amount_78[0] = (short)v; break;
    }
}

// 0x479830 / 0x479910 — tech effect on a type attribute: add / multiply.
// attr 0 hp, 1 +0x2C, 2 +0x30, 3 +0x34, 4 +0x38, 14 +0x84, 21 +0x78.
extern float g_61c588;   // 0.5f
MATCH_FUNC(0x479830)
void C_vt621200::Add_479830(float v, unsigned char attr)
{
    switch (attr) {
    case 0: hit_points_2a += (short)v; break;
    case 1: line_of_sight_2c += v; break;
    case 2: garrison_capacity_30 += (char)v; break;
    case 3: radius_x_34 += v; break;
    case 4: radius_y_38 += v; break;
    case 14: resource_capacity_84 += (short)v; break;
    case 21: resource_amount_78[0] += (short)v; break;
    }
}

MATCH_FUNC(0x479910)
void C_vt621200::Mul_479910(float v, unsigned char attr)
{
    switch (attr) {
    case 0: hit_points_2a = (short)(hit_points_2a * v + g_61c588); break;
    case 1: line_of_sight_2c *= v; break;
    case 2: garrison_capacity_30 = (unsigned char)((unsigned char)garrison_capacity_30 * v + g_61c588); break;
    case 3: radius_x_34 *= v; break;
    case 4: radius_y_38 *= v; break;
    case 14: resource_capacity_84 = (short)(resource_capacity_84 * v + g_61c588); break;
    case 21: { float t = resource_amount_78[0]; t *= v; resource_amount_78[0] = (short)(t + g_61c588); } break;
    }
}

// 0x479A30 — save the base (type-10) record fields.
MATCH_FUNC(0x479A30)
void C_vt621200::Save_479A30(int fd)
{
    sub_4BEBD0(fd, &type, 1);
    sub_4BEBD0(fd, (char*)&id_10, 2);
    sub_4BEBD0(fd, (char*)&copy_id_12, 2);
    sub_4BEBD0(fd, (char*)&base_id_14, 2);
    sub_4BEBD0(fd, (char*)&cls_16, 2);
    sub_4BEBD0(fd, (char*)&hotkey_ac, 4);
    sub_4BEBD0(fd, &enabled_5a, 1);
    sub_4BEBD0(fd, (char*)&hide_in_editor_56, 1);
    sub_4BEBD0(fd, (char*)&hit_points_2a, 2);
    sub_4BEBD0(fd, (char*)&line_of_sight_2c, 4);
    sub_4BEBD0(fd, (char*)&garrison_capacity_30, 1);
    sub_4BEBD0(fd, (char*)&radius_x_34, 4);
    sub_4BEBD0(fd, (char*)&radius_y_38, 4);
    sub_4BEBD0(fd, (char*)&resource_capacity_84, 2);
    sub_4BEBD0(fd, (char*)&resource_amount_78[0], 4);
    sub_4BEBD0(fd, &disabled_5b, 1);
}

// 0x479B10 — save the full base (type-10) record: the field order of the
// loader 0x4781E0; graphic/sound pointers written as their ids (+0x72 / +0xC,
// -1 when null), the name with its terminator.
struct S479B10Gfx { char pad[0x72]; short id; };
struct S479B10Snd { char pad[0xc]; short id; };
#include <string.h>
#pragma intrinsic(strlen)
MATCH_FUNC(0x479B10)
void C_vt621200::SaveAll_479B10(int fd)
{
    short len8 = 0;
    short s2_0 = -1, s2_1 = -1, s2_2 = -1, s2_3 = -1;
    short s3_2 = -1, s3_1 = -1, s3_0 = -1, s3_3 = -1;
    short i;
    if (train_sound_44) s3_2 = ((S479B10Snd*)(void*)train_sound_44)->id;
    if (selection_sound_40) s3_0 = ((S479B10Snd*)(void*)selection_sound_40)->id;
    if (dying_sound_48) s3_1 = ((S479B10Snd*)(void*)dying_sound_48)->id;
    if (damage_sound_4c) s3_3 = ((S479B10Snd*)(void*)damage_sound_4c)->id;
    if (standing_graphic_18) s2_0 = ((S479B10Gfx*)(void*)standing_graphic_18)->id;
    if (standing_graphic2_1c) s2_1 = ((S479B10Gfx*)(void*)standing_graphic2_1c)->id;
    if (dying_graphic_20) s2_2 = ((S479B10Gfx*)(void*)dying_graphic_20)->id;
    if (undead_graphic_24) s2_3 = ((S479B10Gfx*)(void*)undead_graphic_24)->id;
    len8 = (short)strlen((char*)(void*)name_08);
    if (len8 > 0)
        len8++;
    sub_4BEBD0(fd, &type, 1);
    sub_4BEBD0(fd, (char*)&len8, 2);
    sub_4BEBD0(fd, (char*)&id_10, 2);
    sub_4BEBD0(fd, (char*)&lang_name_0c, 2);
    sub_4BEBD0(fd, (char*)&lang_creation_0e, 2);
    sub_4BEBD0(fd, (char*)&cls_16, 2);
    sub_4BEBD0(fd, (char*)&s2_0, 2);
    sub_4BEBD0(fd, (char*)&s2_1, 2);
    sub_4BEBD0(fd, (char*)&s2_2, 2);
    sub_4BEBD0(fd, (char*)&s2_3, 2);
    sub_4BEBD0(fd, &death_mode_28, 1);
    sub_4BEBD0(fd, (char*)&hit_points_2a, 2);
    sub_4BEBD0(fd, (char*)&line_of_sight_2c, 4);
    sub_4BEBD0(fd, (char*)&garrison_capacity_30, 1);
    sub_4BEBD0(fd, (char*)&radius_x_34, 4);
    sub_4BEBD0(fd, (char*)&radius_y_38, 4);
    sub_4BEBD0(fd, (char*)&height_3c, 4);
    sub_4BEBD0(fd, (char*)&s3_2, 2);
    sub_4BEBD0(fd, (char*)&s3_3, 2);
    sub_4BEBD0(fd, (char*)&dead_unit_id_50, 2);
    sub_4BEBD0(fd, &sort_number_52, 1);
    sub_4BEBD0(fd, (char*)&can_be_built_on_53, 1);
    sub_4BEBD0(fd, (char*)&icon_id_54, 2);
    sub_4BEBD0(fd, &hide_in_editor_56, 1);
    sub_4BEBD0(fd, (char*)&portrait_58, 2);
    sub_4BEBD0(fd, &enabled_5a, 1);
    sub_4BEBD0(fd, &disabled_5b, 1);
    sub_4BEBD0(fd, (char*)&border_terrain_a_5C, 2);
    sub_4BEBD0(fd, (char*)&border_terrain_b_5E, 2);
    sub_4BEBD0(fd, (char*)&foundation_a_60, 2);
    sub_4BEBD0(fd, (char*)&foundation_b_62, 2);
    sub_4BEBD0(fd, (char*)&alt_radius_x_64, 4);
    sub_4BEBD0(fd, (char*)&alt_radius_y_68, 4);
    sub_4BEBD0(fd, (char*)&terrain_mode_6C, 1);
    sub_4BEBD0(fd, (char*)&fog_visibility_6d, 1);
    sub_4BEBD0(fd, (char*)&terrain_table_6E, 2);
    sub_4BEBD0(fd, (char*)&fly_mode_70, 1);
    sub_4BEBD0(fd, (char*)&resource_capacity_84, 2);
    sub_4BEBD0(fd, (char*)&resource_decay_88, 4);
    sub_4BEBD0(fd, &blast_level_93, 1);
    sub_4BEBD0(fd, (char*)&combat_level_94, 1);
    sub_4BEBD0(fd, (char*)&interaction_mode_95, 1);
    sub_4BEBD0(fd, (char*)&minimap_mode_96, 1);
    sub_4BEBD0(fd, (char*)&interface_kind_97, 1);
    sub_4BEBD0(fd, (char*)&multiple_attribute_mode_8c, 4);
    sub_4BEBD0(fd, (char*)&minimap_color_98, 1);
    sub_4BEBD0(fd, (char*)&lang_help_a4, 4);
    sub_4BEBD0(fd, (char*)&lang_hotkey_text_a8, 4);
    sub_4BEBD0(fd, (char*)&hotkey_ac, 4);
    sub_4BEBD0(fd, &recyclable_b0, 1);
    sub_4BEBD0(fd, (char*)&auto_gather_b1, 1);
    sub_4BEBD0(fd, (char*)&doppelganger_b2, 1);
    sub_4BEBD0(fd, (char*)&gather_group_b3, 1);
    sub_4BEBD0(fd, (char*)&occlusion_mode_a0, 1);
    sub_4BEBD0(fd, (char*)&obstruction_type_a1, 1);
    sub_4BEBD0(fd, (char*)&obstruction_class_a2, 1);
    sub_4BEBD0(fd, (char*)&selection_effect_b4, 1);
    sub_4BEBD0(fd, (char*)&editor_color_b5, 1);
    sub_4BEBD0(fd, (char*)&outline_x_b8, 4);
    sub_4BEBD0(fd, (char*)&outline_y_bc, 4);
    sub_4BEBD0(fd, (char*)&outline_z_c0, 4);
    for (i = 0; i < 3; i++) {
        sub_4BEBD0(fd, (char*)&resource_type_72[i], 2);
        sub_4BEBD0(fd, (char*)&resource_amount_78[i], 4);
        sub_4BEBD0(fd, (char*)&resource_mode_90[i], 1);
    }
    sub_4BEBD0(fd, (char*)&damage_graphic_count_9b, 1);
    if (damage_graphic_count_9b > 0) {
        for (i = 0; i < damage_graphic_count_9b; i++) {
            if (damage_graphics_9c[i].graphic_00)
                sub_4BEBD0(fd, (char*)&((S479B10Gfx*)(void*)damage_graphics_9c[i].graphic_00)->id, 2);
            else {
                short e = -1;
                sub_4BEBD0(fd, (char*)&e, 2);
            }
            sub_4BEBD0(fd, &damage_graphics_9c[i].damage_percent_04, 2);
            sub_4BEBD0(fd, &damage_graphics_9c[i].apply_mode_05, 1);
        }
    }
    sub_4BEBD0(fd, (char*)&s3_0, 2);
    sub_4BEBD0(fd, (char*)&s3_1, 2);
    sub_4BEBD0(fd, &attack_reaction_99, 1);
    sub_4BEBD0(fd, &convert_terrain_9a, 1);
    if (len8)
        sub_4BEBD0(fd, (char*)(void*)name_08, len8);
    sub_4BEBD0(fd, (char*)&copy_id_12, 2);
    sub_4BEBD0(fd, (char*)&base_id_14, 2);
}
#pragma function(strlen)
