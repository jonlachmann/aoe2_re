#include "C_vt62B198.hpp"
#include "sim/C_vt627428.hpp"   // downcasts of folded views

#ifndef MATCHED_NATIVE
// 0x5979C0 — type-70 copy ctor (vtable 0x62B198), written as a real C++ ctor
// for the EH frame: type-50 copy ctor 0x474D10 with 0 (state 0), the literal
// vtable store, then the type-70 copy 0x597BB0 when the flag is set. The base
// dtor is an empty stand-in for the unwind path.
class T474D10Calls {
public:
    void CopyCtor50(void* src, int copy);
};
class TMasterCopyBase50s {
public:
    TMasterCopyBase50s(void* src) { ((T474D10Calls*)this)->CopyCtor50(src, 0); }
    ~TMasterCopyBase50s();
};
TMasterCopyBase50s::~TMasterCopyBase50s() {}
class TMasterCopy70_5979C0 : public TMasterCopyBase50s {
public:
    TMasterCopy70_5979C0(void* src, int copy);
    char pad_01[0x1b8];           // guest object size 0x1B8
};
MATCH_FUNC(0x5979C0)
TMasterCopy70_5979C0::TMasterCopy70_5979C0(void* src, int copy) : TMasterCopyBase50s(src)
{
    *(int*)this = 0x62b198;
    if (copy)
        ((TRIBE_Master_Combat_Object*)this)->Copy_597BB0((TRIBE_Master_Combat_Object*)src);
}
#endif

// 0x598AA0 — clone this type object: allocate a guest 0x1B8-byte copy and run
// the type-70 copy ctor 5979C0 with the copy flag set.

// 0x598A20 — slot +0x1C factory: allocate a guest 0x1AC TRIBE_Combat_Object object and
// run ctor 532CD0 with (this, a1, a2, a3, a4, 1).
#ifndef MATCHED_NATIVE
class TNew598A20 {
public:
    char pad_00[0x1ac];           // TRIBE_Combat_Object object size 0x1AC
    TNew598A20(void* owner, int a1, int a2, int a3, int a4, int flag);
};
#endif

// Scalar deleting destructor wrappers.
extern void __cdecl sub_5F90B0(void* p);

MATCH_FUNC(0x597A20)
TRIBE_Master_Combat_Object* TRIBE_Master_Combat_Object::D_597A20(int flags)
{
    Init_598350();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

#ifndef MATCHED_NATIVE
// 0x597A40 — type-70 load ctor (vtable 0x62B198): type-50 load ctor 0x474D90
// (a1, a2, a3, 0) as the EH base, the literal vtable store, then the type-70
// load 0x597CE0 when the flag is set.
#include "types/sim/TMasterLoad50_474D90.h"
class TMasterLoadBase50s {
public:
    TMasterLoadBase50s(int a1, int a2, int a3) { ((TMasterLoadCall50_474D90*)this)->Ctor50_474D90(a1, a2, a3, 0); }
    ~TMasterLoadBase50s();
};
TMasterLoadBase50s::~TMasterLoadBase50s() {}
class TMasterLoad70_597A40 : public TMasterLoadBase50s {
public:
    TMasterLoad70_597A40(int a1, int a2, int a3, int load);
};
MATCH_FUNC(0x597A40)
TMasterLoad70_597A40::TMasterLoad70_597A40(int a1, int a2, int a3, int load)
    : TMasterLoadBase50s(a1, a2, a3)
{
    *(int*)this = 0x62b198;
    if (load)
        ((TRIBE_Master_Combat_Object*)this)->Load_597CE0(a1, (RGE_Sprite**)a2, (RGE_Sound**)a3);
}
#endif

#ifndef MATCHED_NATIVE
// 0x597AB0 / 0x597B30 — type-70 text-read and table-load ctors (vtable
// 0x62B198): type-50 ctor 0x474E00 / 0x474E80 with 0 as the EH base, the
// literal vtable store, then the type-70 read 0x597FC0 / load 0x5981A0.
class T70CtorCalls {
public:
    void ReadCtor50(void* f, int a2, int a3, int a4, int rd);
    void TblCtor50(int fd, void** tbl, int a3, int a4, int ld);
};
class TMasterReadBase50s {
public:
    TMasterReadBase50s(void* f, int a2, int a3, int a4) { ((T70CtorCalls*)this)->ReadCtor50(f, a2, a3, a4, 0); }
    ~TMasterReadBase50s();
};
TMasterReadBase50s::~TMasterReadBase50s() {}
class TMasterRead70_597AB0 : public TMasterReadBase50s {
public:
    TMasterRead70_597AB0(void* f, int a2, int a3, int a4, int rd);
};
MATCH_FUNC(0x597AB0)
TMasterRead70_597AB0::TMasterRead70_597AB0(void* f, int a2, int a3, int a4, int rd)
    : TMasterReadBase50s(f, a2, a3, a4)
{
    *(int*)this = 0x62b198;
    if (rd)
        ((TRIBE_Master_Combat_Object*)this)->Read_597FC0(f, a2, a3, a4);
}
class TMasterTblBase50s {
public:
    TMasterTblBase50s(int fd, void** tbl, int a3, int a4) { ((T70CtorCalls*)this)->TblCtor50(fd, tbl, a3, a4, 0); }
    ~TMasterTblBase50s();
};
TMasterTblBase50s::~TMasterTblBase50s() {}
class TMasterTbl70_597B30 : public TMasterTblBase50s {
public:
    TMasterTbl70_597B30(int fd, void** tbl, int a3, int a4, int ld);
};
MATCH_FUNC(0x597B30)
TMasterTbl70_597B30::TMasterTbl70_597B30(int fd, void** tbl, int a3, int a4, int ld)
    : TMasterTblBase50s(fd, tbl, a3, a4)
{
    *(int*)this = 0x62b198;
    if (ld)
        ((TRIBE_Master_Combat_Object*)this)->Load_5981A0(fd, tbl, a3, a4);
}
#endif

// 0x597FC0 — text-read the type-70 combat block after the base read 0x475450,
// then derive +0x184 / +0x15C as the largest type-3 / type-4 entry of the
// base's (type, value) list at +0x124 (count +0x122).
extern int __cdecl fscanf_5FE1FC(void* f, const char* fmt, ...);
MATCH_FUNC(0x597FC0)
int TRIBE_Master_Combat_Object::Read_597FC0(void* f, int a2, int a3, int a4)
{
#ifndef MATCHED_NATIVE
    short c182;
    short c190;
    int b1b0;
    short flag;
    short idx;
    Read_475450(f, a2, a3, a4);
    type_04 = 0x46;
    int i;
    for (i = 0; i < 3; i++) {
        fscanf_5FE1FC(f, "%hd %hd %hd", &ent_16c[i].type, &ent_16c[i].val, &a4);
        ent_16c[i].on = (char)a4;
    }
    fscanf_5FE1FC(f, "%hd %hd %hd %f %f %hd %f %hd %f %f %f %d %d %d %d %d",
                  &f17e, &f180, &c182, &f188, &f18c, &c190, &f194, &f198, &f19c, &f1a0,
                  &f1a4, &f1a8, &f1ac, &b1b0, &flag, &idx);
    if (flag == 1)
        f1b1 = 1;
    else
        f1b1 = 0;
    if (b1b0 < 0)
        f1b0 = 0;
    else
        f1b0 = (char)b1b0;
    f1b0 = 0;
    f1b4 = idx >= 0 ? ((char**)a2)[idx] : 0;
    f182 = (char)c182;
    f190 = (char)c190;
    f184 = -1;
    if (armors_124) {
        for (i = 0; i < armor_count_122; i++) {
            if (armors_124[i].cls == 3 && armors_124[i].amount > f184)
                f184 = armors_124[i].amount;
        }
    }
    if (f184 == -1)
        f184 = base_armor_120;
    displayed_armor_15c = 0;
    if (armors_124) {
        for (i = 0; i < armor_count_122; i++) {
            if (armors_124[i].cls == 4 && armors_124[i].amount > displayed_armor_15c)
                displayed_armor_15c = armors_124[i].amount;
        }
    }
    return 1;
#else
    return 1;
#endif
}

// 0x5981A0 — table-load: base load 0x475720, then copy the combat block from
// the template tbl[+0x12] when present, then read the entries, +0x17E, +0x194
// and (version >= 11.49) the byte +0x198.
extern float g_6611fc;
void __cdecl sub_4BE980(int fd, void* buf, int n);
MATCH_FUNC(0x5981A0)
int TRIBE_Master_Combat_Object::Load_5981A0(int fd, void** tbl, int a3, int a4)
{
    Load_475720(fd, tbl, a3, a4);
    TRIBE_Master_Combat_Object* src = (TRIBE_Master_Combat_Object*)tbl[this->copy_id_12];
    type_04 = 0x46;
    if (src) {
        for (int i = 0; i < 3; i++)
            ent_16c[i] = src->ent_16c[i];
        f17e = src->f17e;
        f180 = src->f180;
        f182 = src->f182;
        f184 = src->f184;
        f188 = src->f188;
        f18c = src->f18c;
        f190 = src->f190;
        f194 = src->f194;
        f198 = src->f198;
        f19c = src->f19c;
        f1a0 = src->f1a0;
        f1a4 = src->f1a4;
        f1a8 = src->f1a8;
        f1ac = src->f1ac;
        f1b0 = src->f1b0;
        f1b1 = src->f1b1;
        f1b4 = src->f1b4;
    }
    for (int j = 0; j < 3; j++)
        sub_4BE980(fd, &ent_16c[j], 6);
    sub_4BE980(fd, &f17e, 2);
    sub_4BE980(fd, &f194, 4);
    if (g_6611fc >= 11.49f)
        sub_4BE980(fd, &f198, 1);
    return 1;
}

MATCH_FUNC(0x598350)
void TRIBE_Master_Combat_Object::Init_598350()
{
    *(int*)((char*)this) = 0x62b198;
    Dtor_475980();
}

// 0x598700 — slot +0x10, the scaled counterpart of 5985E0: multiply the
// selected combat entry by v, add the 0.5 rounding constant g_61c588 and
// truncate through __ftol; other ids forward to base slot 0x476090.
extern float g_61c588;   // 0.5f

#include "sim/C_vt62C1E0.hpp"   // game object g_game_6645c4

// 0x598850 — slot +0x14: load/serialize the combat block from st a1: first run
// the base load 0x476350 on the parent part, then stream the three 6-byte
// entries at +0x16C, the word at +0x17E, the float at +0x194 and the byte at
// +0x198 through cdecl 0x4BEBD0(a1, dst, size).
extern void __cdecl sub_4BEBD0(int a1, void* a2, int a3);
