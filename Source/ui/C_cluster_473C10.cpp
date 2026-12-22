#include "Function.hpp"
#include "globals.hpp"   // structure pass 2: named guest data
#include "C_vt620F40.hpp"
#include "C_vt620D6C.hpp"
#include "C_vt621028.hpp"   // type 60 (and type 50 RGE_Master_Combat_Object)

// Genie master object-type record loaders (DAT unit-type chain), cluster
// C_cluster_473C10. Each derived Load_ calls its base loader, then sets the
// type byte (+4) and reads its own fields from fd via sub_4BE980; fields are
// gated on the data version float g_6611fc. Type 20 = 0x4749E0, type 10 =
// 0x4781E0 (S4781E0, below). Callers: load ctors 0x474D10 / 0x476D20 /
// 0x597CE0.

void __cdecl sub_4BE980(int fd, void* buf, int n);
void __cdecl sub_4BEBD0(int fd, void* buf, int n);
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
#include "sim/C_vt62C1E0.hpp"   // game object g_game_6645c4
#include "ui/C_vt621200.hpp"       // type-10 base record (vtable 0x621200)

// Type 30 (moving) = RGE_Master_Moving_Object (ui/C_vt621110.hpp), type 40 (action) =
// RGE_Master_Action_Object (ui/C_vt620C7C.hpp, with its action list TMasterActList).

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
    void LoadCtor10(int fd, RGE_Sprite** tbl2, RGE_Sound** tbl3, int load);
    void LoadCtor20(int fd, RGE_Sprite** tbl2, RGE_Sound** tbl3, int load);
    void LoadCtor30(int fd, RGE_Sprite** tbl2, RGE_Sound** tbl3, int load);
    void LoadCtor40(int fd, RGE_Sprite** tbl2, RGE_Sound** tbl3, int load);
    void LoadCtor50(int fd, RGE_Sprite** tbl2, RGE_Sound** tbl3, int load);
};
#define TMASTER_COPY_BASE(B, FN) \
    class B { public: B(void* src) { ((TMasterCtorCalls*)this)->FN(src, 0); } ~B(); }; \
    B::~B() {}
#define TMASTER_LOAD_BASE(B, FN) \
    class B { public: B(int fd, RGE_Sprite** t2, RGE_Sound** t3) { ((TMasterCtorCalls*)this)->FN(fd, t2, t3, 0); } ~B(); }; \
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
    TMasterLoad20_474840(int fd, RGE_Sprite** tbl2, RGE_Sound** tbl3, int load);
};
class TMasterCopy25_4766F0 : public TMasterCopyBase20 {
public:
    TMasterCopy25_4766F0(void* src, int copy);
    char body_[0xc8];      // the type-25 master record size
};
class TMasterLoad25_476770 : public TMasterLoadBase20 {
public:
    TMasterLoad25_476770(int fd, RGE_Sprite** tbl2, RGE_Sound** tbl3, int load);
};
class TMasterCopy30_477240 : public TMasterCopyBase20 {
public:
    TMasterCopy30_477240(void* src, int copy);
};
class TMasterLoad30_4772F0 : public TMasterLoadBase20 {
public:
    TMasterLoad30_4772F0(int fd, RGE_Sprite** tbl2, RGE_Sound** tbl3, int load);
};
class TMasterCopy40_473C10 : public TMasterCopyBase30 {
public:
    TMasterCopy40_473C10(void* src, int copy);
    char body_[0x11c];     // 0x474390 allocates 0x11C bytes
};
class TMasterLoad40_473CD0 : public TMasterLoadBase30 {
public:
    TMasterLoad40_473CD0(int fd, RGE_Sprite** tbl2, RGE_Sound** tbl3, int load);
};
class TMasterCopy50_474D10 : public TMasterCopyBase40 {
public:
    TMasterCopy50_474D10(void* src, int copy);
    char body_[0x16c];     // 0x475AA0 allocates 0x16C bytes
};
class TMasterLoad50_474D90 : public TMasterLoadBase40 {
public:
    TMasterLoad50_474D90(int fd, RGE_Sprite** tbl2, RGE_Sound** tbl3, int load);
};
class TMasterCopy60_476B30 : public TMasterCopyBase50 {
public:
    TMasterCopy60_476B30(void* src, int copy);
    char body_[0x178];     // 0x477040 allocates 0x178 bytes
};
class TMasterLoad60_476BB0 : public TMasterLoadBase50 {
public:
    TMasterLoad60_476BB0(int fd, RGE_Sprite** tbl2, RGE_Sound** tbl3, int load);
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
        ((RGE_Master_Action_Object*)this)->Copy_473E40((RGE_Master_Action_Object*)src);
}

// 0x473CD0 — type-40 load ctor (vtable 0x620C7C).
MATCH_FUNC(0x473CD0)
TMasterLoad40_473CD0::TMasterLoad40_473CD0(int fd, RGE_Sprite** tbl2, RGE_Sound** tbl3, int load)
    : TMasterLoadBase30(fd, tbl2, tbl3)
{
    *(int*)this = 0x620c7c;
    if (load)
        ((RGE_Master_Action_Object*)this)->Load_473EE0(fd, tbl2, tbl3);
}

// 0x473D40 — type-40 text-read ctor (vtable 0x620C7C).
MATCH_FUNC(0x473D40)
TMasterRead40_473D40::TMasterRead40_473D40(void* f, int a2, int a3, int a4, int rd)
    : TMasterReadBase30(f, a2, a3, a4)
{
    *(int*)this = 0x620c7c;
    if (rd)
        ((RGE_Master_Action_Object*)this)->Read_474050(f, a2, a3, a4);
}

// 0x473DC0 — type-40 table-load ctor (vtable 0x620C7C).
MATCH_FUNC(0x473DC0)
TMasterTbl40_473DC0::TMasterTbl40_473DC0(int fd, void** tbl, int a3, int a4, int ld)
    : TMasterTblBase30(fd, tbl, a3, a4)
{
    *(int*)this = 0x620c7c;
    if (ld)
        ((RGE_Master_Action_Object*)this)->Load_474160(fd, tbl, a3, a4);
}
#endif

// 0x473E40 — copy the type-40 (action) record from src after the base copy.
MATCH_FUNC(0x473E40)
int RGE_Master_Action_Object::Copy_473E40(RGE_Master_Action_Object* src)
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
int RGE_Master_Action_Object::Load_473EE0(int fd, RGE_Sprite** tbl2, RGE_Sound** tbl3)
{
#ifndef MATCHED_NATIVE
    short a;
    short b;

    Load_477570(fd, tbl2, tbl3);
    type = 40;
    sub_4BE980(fd, &default_task_FC, 2);
    sub_4BE980(fd, &search_radius_100, 4);
    sub_4BE980(fd, &work_rate_104, 4);
    sub_4BE980(fd, &drop_site_108, 2);
    sub_4BE980(fd, &drop_site2_10A, 2);
    sub_4BE980(fd, &task_swap_group_10C, 1);
    sub_4BE980(fd, &a, 2);
    if (g_6611fc >= 6.92f)
        sub_4BE980(fd, &b, 2);
    else
        b = a;
    sub_4BE980(fd, &run_pattern_118, 1);
    attack_sound_110 = a >= 0 ? tbl3[a] : 0;
    move_sound_114 = b >= 0 ? tbl3[b] : 0;
    if (g_6611fc < 11.24f) {
        actions_F8 = ((C_vt620D6C_VT*)this)->MakeActList_64();
        actions_F8->Load_58A160(fd, tbl2, tbl3);
        TMasterActList* p = actions_F8;
        if (p) {
            p->Dtor_58A150();
            sub_5F90B0(p);
        }
    }
    actions_F8 = ((TMasterActList**)*(char**)(((char *)g_game_6645c4->world_41C) + 0x18c))[id_10];
    return 1;
#else
    return 1;
#endif
}

// 0x474050 — text-read the type-40 (action) record after the type-30 read;
// the action list comes from the world table, +0xfc = first entry with +4 set.
#include "sim/S589AF0.hpp"   // the action list's entries (RGE task)
MATCH_FUNC(0x474050)
int RGE_Master_Action_Object::Read_474050(void* f, int a2, int a3, int a4)
{
#ifndef MATCHED_NATIVE
    short c10c, a, b, c118;
    RGE_Sound** tbl3 = (RGE_Sound**)a3;

    Read_4776E0(f, a2, a3, a4);
    type = 40;
    ((TMasterScan8b)sub_5FE1FC)(f, g_str_f_f_d_d_d_d_d_d_652D88, &search_radius_100, &work_rate_104, &drop_site_108, &drop_site2_10A, &c10c, &a, &b, &c118);
    task_swap_group_10C = (char)c10c;
    run_pattern_118 = (char)c118;
    attack_sound_110 = a >= 0 ? tbl3[a] : 0;
    move_sound_114 = b >= 0 ? tbl3[b] : 0;
    actions_F8 = ((TMasterActList**)*(char**)(((char *)g_game_6645c4->world_41C) + 0x18c))[id_10];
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
int RGE_Master_Action_Object::Load_474160(int fd, void** tbl, int a3, int a4)
{
    Load_4777D0(fd, tbl, a3, a4);
    RGE_Master_Action_Object* src = (RGE_Master_Action_Object*)tbl[copy_id_12];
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
    actions_F8.va = ((unsigned int*)ADDR(*(unsigned int*)((char*)ADDR(((unsigned int)g_game_6645c4->world_41C)) + 0x18c)))[id_10];
#else
    actions_F8 = ((TMasterActList**)*(char**)(((char *)g_game_6645c4->world_41C) + 0x18c))[id_10];
#endif
    sub_4BE980(fd, &search_radius_100, 4);
    sub_4BE980(fd, &work_rate_104, 4);
    return 1;
}

// 0x474390 — clone: new 0x11C-byte type-40 record copied from this.
MATCH_FUNC(0x474390)
RGE_Master_Action_Object* RGE_Master_Action_Object::Clone_474390()
{
#ifndef MATCHED_NATIVE
    return (RGE_Master_Action_Object*)new TMasterCopy40_473C10(this, 1);
#else
    return 0;
#endif
}

// 0x474430 — find the action-list entry whose id (+6) is `id` (-1: none).
MATCH_FUNC(0x474430)
RGE_Task* RGE_Master_Action_Object::FindAct_474430(int id)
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
void RGE_Master_Action_Object::Save_4745D0(int fd)
{
    Save_477C60(fd);
    sub_4BEBD0(fd, &search_radius_100, 4);
    sub_4BEBD0(fd, &work_rate_104, 4);
}

#ifndef MATCHED_NATIVE
// 0x475980 — type-50 dtor body (vtable 0x620E50): free the two attack arrays,
// then run the type-40 dtor body 0x474250.
#include "types/ui/TMasterDtorCalls.h"

// 0x475E70 — type-50 slot +0x0C: add v to the attribute selected by the low
// byte of id (6 +0xD0, 10 +0x140, 11 +0x146, 12 +0x134, 15 +0x120, 16 +0x144,
// 18 sets +0x130, 20 +0x158, 22 +0x138); ids 8/9 add the low byte of (int)v to
// the attack/armour entry whose class is the next byte. Other ids go to the
// type-40 slot 0x474550 (RGE_Master_Action_Object::Add_474550).

#endif

// 0x476450 — save the type-50 record after the type-40 save 0x474610; the
// +0x11C object is saved as its +0x72 id (-1 when absent).
struct TMasterId72 {
    char pad_00[0x72];
    short id_72;                  // +0x72
};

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
    virtual void M_2EC(RGE_Master_Doppelganger_Object* src, void* world, float x, float y, int a5, void* t); // +0x2EC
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

#endif

#endif

#include "ui/S4781E0Entry.hpp"
#include "ui/C_vt621200.hpp"

// 0x477EA0 — copy the base object-type record (type byte 10) from src.
void __cdecl sub_499C40(void** a1, char* a2);

// 0x4781E0 — load the base object-type record (type byte 10) from fd.
// Called by the vtable-0x621200 load ctor 0x477DF0 and the type-20 loader
// 0x4749E0. Fields gated on the data version float g_6611fc; the two short
// index arrays resolve through tbl2/tbl3 (negative index -> NULL).
void __cdecl sub_4BE980(int fd, void* buf, int n);
extern void* __cdecl sub_5F8FF0(unsigned int a1, int a2);
extern float g_6611fc;
#include "ui/S4781E0Entry.hpp"
#include "ui/C_vt621200.hpp"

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

// 0x479210 — make an object of this type: reuse one from world->pool_8c
// (when +0xB0 is set) via its slot +4, else new a 0xA4-byte object (0x526890).
class T479210Obj {
public:
    virtual void V0();
    virtual void Reuse_04(RGE_Master_Static_Object* type, void* world, int a2, int a3, int a4);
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
    T526890(RGE_Master_Static_Object* type, void* world, int a2, int a3, int a4, int flag);
    char pad[0xa4];
};

// 0x4792E0 — clone: new 0xC4-byte copy via the copy ctor 0x477DA0.
class T477DA0 {
public:
    T477DA0(RGE_Master_Static_Object* src, int flag);
    char pad[0xc4];
};

// 0x479830 / 0x479910 — tech effect on a type attribute: add / multiply.
// attr 0 hp, 1 +0x2C, 2 +0x30, 3 +0x34, 4 +0x38, 14 +0x84, 21 +0x78.
extern float g_61c588;   // 0.5f

// 0x479B10 — save the full base (type-10) record: the field order of the
// loader 0x4781E0; graphic/sound pointers written as their ids (+0x72 / +0xC,
// -1 when null), the name with its terminator.
struct S479B10Gfx { char pad[0x72]; short id; };
struct S479B10Snd { char pad[0xc]; short id; };
#include <string.h>
