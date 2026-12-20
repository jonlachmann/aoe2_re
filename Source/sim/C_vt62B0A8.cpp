#include "C_vt62B0A8.hpp"
#include "sim/C_vt627428.hpp"   // downcasts of folded views
#include "C_vt62B198.hpp"

void __cdecl sub_4BE980(int fd, char* buf, int n);
extern float g_6611fc;


// 0x596C30 — thiscall forwarder to 0x598700 with two stacked arguments.
class T598700 {
public:
    void Mul_598700(int a1, int a2);
};

// Scalar deleting destructor wrappers.
extern void __cdecl sub_5F90B0(void* p);


// 0x53DA60 — helper call then three-argument call on the subobject at +0x40.
extern void __cdecl sub_4BEBD0(int a1, void* a2, int a3);

// 0x596C50 — helper call then three-argument call on the subobject at +0x1c2.
#include "sim/C_vt62B198.hpp"
#ifndef MATCHED_NATIVE
// 0x596130 — type-80 copy ctor (vtable 0x62B0A8), written as a real C++ ctor
// for the EH frame: type-70 copy ctor 0x5979C0 with 0 (state 0), the literal
// vtable store, then Copy_596320 when the flag is set. The base dtor is an
// empty stand-in for the unwind path.
class T5979C0Calls {
public:
    void CopyCtor70(void* src, int copy);
};
class TMasterCopyBase70 {
public:
    TMasterCopyBase70(void* src) { ((T5979C0Calls*)this)->CopyCtor70(src, 0); }
    ~TMasterCopyBase70();
};
TMasterCopyBase70::~TMasterCopyBase70() {}
class TMasterCopy80_596130 : public TMasterCopyBase70 {
public:
    TMasterCopy80_596130(void* src, int copy);
    char pad_01[0x214];           // guest object size 0x214
};
MATCH_FUNC(0x596130)
TMasterCopy80_596130::TMasterCopy80_596130(void* src, int copy) : TMasterCopyBase70(src)
{
    *(int*)this = 0x62b0a8;
    if (copy)
        ((C_vt62B0A8*)this)->Copy_596320((C_vt62B0A8*)src);
}
// 0x5961B0 — type-80 load ctor (vtable 0x62B0A8): type-70 load ctor 0x597A40
// (a1, a2, a3, 0) as the EH base, the literal vtable store, then Load_596480
// when the fourth flag is set.
#include "types/sim/TMasterLoad70_597A40.h"
class TMasterLoadBase70 {
public:
    TMasterLoadBase70(int a1, C_cluster_525610** tbl2, C_cluster_51FB60** tbl3) { ((TMasterLoad70_597A40*)this)->Ctor70_597A40(a1, tbl2, tbl3, 0); }
    ~TMasterLoadBase70();
};
TMasterLoadBase70::~TMasterLoadBase70() {}
class TMasterLoad80_5961B0 : public TMasterLoadBase70 {
public:
    TMasterLoad80_5961B0(int a1, C_cluster_525610** tbl2, C_cluster_51FB60** tbl3, int load);
    char pad_01[0x214];           // guest object size 0x214
};
MATCH_FUNC(0x5961B0)
TMasterLoad80_5961B0::TMasterLoad80_5961B0(int a1, C_cluster_525610** tbl2, C_cluster_51FB60** tbl3, int load)
    : TMasterLoadBase70(a1, tbl2, tbl3)
{
    *(int*)this = 0x62b0a8;
    if (load)
        ((C_vt62B0A8*)this)->Load_596480(a1, tbl2, tbl3);
}

// 0x596220 / 0x5962A0 — type-80 text-read and table-load ctors (vtable
// 0x62B0A8): type-70 ctor 0x597AB0 / 0x597B30 with 0 as the EH base, the
// literal vtable store, then the type-80 read 0x596720 / load 0x5968C0.
class T80CtorCalls {
public:
    void ReadCtor70(void* f, int a2, int a3, int a4, int rd);
    void TblCtor70(int fd, void** tbl, int a3, int a4, int ld);
    int Read_596720(void* f, int a2, int a3, int a4);
    int Load_5968C0(int fd, void** tbl, int a3, int a4);
};
class TMasterReadBase70 {
public:
    TMasterReadBase70(void* f, int a2, int a3, int a4) { ((T80CtorCalls*)this)->ReadCtor70(f, a2, a3, a4, 0); }
    ~TMasterReadBase70();
};
TMasterReadBase70::~TMasterReadBase70() {}
class TMasterRead80_596220 : public TMasterReadBase70 {
public:
    TMasterRead80_596220(void* f, int a2, int a3, int a4, int rd);
};
MATCH_FUNC(0x596220)
TMasterRead80_596220::TMasterRead80_596220(void* f, int a2, int a3, int a4, int rd)
    : TMasterReadBase70(f, a2, a3, a4)
{
    *(int*)this = 0x62b0a8;
    if (rd)
        ((T80CtorCalls*)this)->Read_596720(f, a2, a3, a4);
}
class TMasterTblBase70 {
public:
    TMasterTblBase70(int fd, void** tbl, int a3, int a4) { ((T80CtorCalls*)this)->TblCtor70(fd, tbl, a3, a4, 0); }
    ~TMasterTblBase70();
};
TMasterTblBase70::~TMasterTblBase70() {}
class TMasterTbl80_5962A0 : public TMasterTblBase70 {
public:
    TMasterTbl80_5962A0(int fd, void** tbl, int a3, int a4, int ld);
};
MATCH_FUNC(0x5962A0)
TMasterTbl80_5962A0::TMasterTbl80_5962A0(int fd, void** tbl, int a3, int a4, int ld)
    : TMasterTblBase70(fd, tbl, a3, a4)
{
    *(int*)this = 0x62b0a8;
    if (ld)
        ((T80CtorCalls*)this)->Load_5968C0(fd, tbl, a3, a4);
}
#endif

MATCH_FUNC(0x596190)
C_vt62B0A8* C_vt62B0A8::D_596190(int flags)
{
    Init_596A60();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}
// 0x596720 — text-read the type-80 fields after the type-70 read 0x597FC0;
// the three object ids resolve through the tables a2/a3 (id > -1).
extern int __cdecl fscanf_5FE1FC(void* f, const char* fmt, ...);
MATCH_FUNC(0x596720)
int C_vt62B0A8::Read_596720(void* f, int a2, int a3, int a4)
{
#ifndef MATCHED_NATIVE
    short s1c0;
    short s1c4;
    short s1bc;
    short s1ce;
    short s1fc;
    short s1b8;
    short s200;
    Read_597FC0(f, a2, a3, a4);
    type_04 = 0x50;
    fscanf_5FE1FC(f, "%hd %hd %hd %hd %hd %hd %hd %hd %hd",
                  &s1bc, &s1c0, &f1c2, &s1c4, &f1c6, &f1c8, &f1ca, &f1cc, &s1ce);
    int i;
    for (i = 0; i < 4; i++)
        fscanf_5FE1FC(f, "%hd %f %f", &f1d0[i], &f1d8[i], &f1e8[i]);
    fscanf_5FE1FC(f, "%hd %hd %hd %hd %hd %f %f %hd",
                  &f1f8, &f1fa, &s1fc, &s1b8, &s200, &f204, &f208, &f20c);
    for (i = 0; i < 6; i++) {
        fscanf_5FE1FC(f, "%hd", &a4);
        f20e[i] = (char)a4;
    }
    f1c0 = (char)s1c0;
    f1c4 = (char)s1c4;
    f1fc = s1fc > -1 ? ((void**)a3)[s1fc] : 0;
    f1bc = s1bc > -1 ? ((void**)a2)[s1bc] : 0;
    f1b8 = s1b8 > -1 ? ((void**)a3)[s1b8] : 0;
    f1ce = (char)s1ce;
    f200 = (char)s200;
    return 1;
#else
    return 1;
#endif
}

// 0x5968C0 — table-load: type-70 load 0x5981A0, copy the type-80 fields from
// the template tbl[+0x12] when present, then read the word at +0x1C2.
void __cdecl sub_4BE980(int fd, char* buf, int n);
MATCH_FUNC(0x5968C0)
int C_vt62B0A8::Load_5968C0(int fd, void** tbl, int a3, int a4)
{
    Load_5981A0(fd, tbl, a3, a4);
    C_vt62B0A8* src = (C_vt62B0A8*)tbl[this->copy_id_12];
    type_04 = 0x50;
    if (src) {
        f1bc = src->f1bc;
        f1c0 = src->f1c0;
        f1c2 = src->f1c2;
        f1c4 = src->f1c4;
        f1c6 = src->f1c6;
        f1c8 = src->f1c8;
        f1ca = src->f1ca;
        f1cc = src->f1cc;
        f1ce = src->f1ce;
        for (int i = 0; i < 4; i++) {
            f1d0[i] = src->f1d0[i];
            f1d8[i] = src->f1d8[i];
            f1e8[i] = src->f1e8[i];
        }
        f1f8 = src->f1f8;
        f1fa = src->f1fa;
        f1fc = src->f1fc;
        f1b8 = src->f1b8;
        f200 = src->f200;
        f204 = src->f204;
        f208 = src->f208;
        f20c = src->f20c;
        for (int j = 0; j < 6; j++)
            f20e[j] = src->f20e[j];
    }
    sub_4BE980(fd, (char*)&f1c2, 2);
    return 1;
}

// 0x596A70 — copy the type-80 fields from src after the type-70 copy 0x5983B0.
MATCH_FUNC(0x596A70)
void C_vt62B0A8::Copy_596A70(C_vt62B0A8* src)
{
    Copy_5983B0(src);
    f1bc = src->f1bc;
    f1b8 = src->f1b8;
    f1c0 = src->f1c0;
    f1c2 = src->f1c2;
    f1c4 = src->f1c4;
    f1c6 = src->f1c6;
    f1c8 = src->f1c8;
    f1ca = src->f1ca;
    f1cc = src->f1cc;
    f1ce = src->f1ce;
    for (int i = 0; i < 4; i++) {
        f1d0[i] = src->f1d0[i];
        f1d8[i] = src->f1d8[i];
        f1e8[i] = src->f1e8[i];
    }
    f1f8 = src->f1f8;
    f1fa = src->f1fa;
    f1fc = src->f1fc;
    f200 = src->f200;
    f204 = src->f204;
    f208 = src->f208;
    f20c = src->f20c;
    for (int j = 0; j < 6; j++)
        f20e[j] = src->f20e[j];
}

// 0x596BD0 — slot +0x08 (set): id 17 sets the word at +0x1C2, others go to
// the type-70 set 0x5984D0.
MATCH_FUNC(0x596BD0)
void C_vt62B0A8::Set_596BD0(float v, int id)
{
    if ((char)id != 17)
        Set_5984D0(v, id);
    else
        f1c2 = (short)v;
}

// 0x596C00 — slot +0x0C (add): id 17 adds to the word at +0x1C2, others go
// to the type-70 add 0x5985E0.
MATCH_FUNC(0x596C00)
void C_vt62B0A8::Add_596C00(float v, int id)
{
    if ((char)id != 17)
        Add_5985E0(v, id);
    else
        f1c2 += (short)v;
}

MATCH_FUNC(0x596C30)
void C_vt62B0A8::M_596C30(int a1, int a2)
{
    ((T598700*)this)->Mul_598700(a1, a2);
}
MATCH_FUNC(0x596C50)
void C_vt62B0A8::M_596C50(int a1)
{
    ((C_vt62B198*)this)->Write_598850(a1);
    sub_4BEBD0(a1, (char*)this + 0x1c2, 2);
}

// 0x596C80 — save the type-80 record after the type-70 save 0x5988C0; the
// pointers at +0x1BC/+0x1B8/+0x1FC are written as their ids or -1 (the
// +0x1FC id before the +0x1B8 one, the order the loaders read them in).
MATCH_FUNC(0x596C80)
void C_vt62B0A8::Save_596C80(int fd)
{
    Save_5988C0(fd);
    short id1bc;
    short id1b8;
    short id1fc;
    id1bc = f1bc ? *(short*)((char*)(void*)f1bc + 0x72) : -1;
    id1b8 = f1b8 ? *(short*)((char*)(void*)f1b8 + 0xc) : -1;
    id1fc = f1fc ? *(short*)((char*)(void*)f1fc + 0xc) : -1;
    sub_4BEBD0(fd, &id1bc, 2);
    sub_4BEBD0(fd, &f1c0, 1);
    sub_4BEBD0(fd, &f1c2, 2);
    sub_4BEBD0(fd, &f1c4, 1);
    sub_4BEBD0(fd, &f1c6, 2);
    sub_4BEBD0(fd, &f1c8, 2);
    sub_4BEBD0(fd, &f1ca, 2);
    sub_4BEBD0(fd, &f1cc, 2);
    sub_4BEBD0(fd, &f1ce, 1);
    for (int i = 0; i < 4; i++) {
        sub_4BEBD0(fd, &f1d0[i], 2);
        sub_4BEBD0(fd, &f1d8[i], 4);
        sub_4BEBD0(fd, &f1e8[i], 4);
    }
    sub_4BEBD0(fd, &f1f8, 2);
    sub_4BEBD0(fd, &f1fa, 2);
    sub_4BEBD0(fd, &id1fc, 2);
    sub_4BEBD0(fd, &id1b8, 2);
    sub_4BEBD0(fd, &f200, 1);
    sub_4BEBD0(fd, &f204, 4);
    sub_4BEBD0(fd, &f208, 4);
    sub_4BEBD0(fd, &f20c, 2);
    for (int j = 0; j < 6; j++)
        sub_4BEBD0(fd, &f20e[j], 1);
}

// 0x596320 — copy the type-80 (building) record from src after the type-70
// copy 0x597BB0.
#include "types/ui/C_cluster_473C10.h"
MATCH_FUNC(0x596320)
int C_vt62B0A8::Copy_596320(C_vt62B0A8* src)
{
    int i;
    ((C_cluster_473C10*)this)->Copy_597BB0(src);
    type_04 = 80;
    f1bc = src->f1bc;
    f1c0 = src->f1c0;
    f1c2 = src->f1c2;
    f1c4 = src->f1c4;
    f1c6 = src->f1c6;
    f1c8 = src->f1c8;
    f1ca = src->f1ca;
    f1cc = src->f1cc;
    f1ce = src->f1ce;
    for (i = 0; i < 4; i++) {
        f1d0[i] = src->f1d0[i];
        f1d8[i] = src->f1d8[i];
        f1e8[i] = src->f1e8[i];
    }
    f1f8 = src->f1f8;
    f1fa = src->f1fa;
    f1fc = src->f1fc;
    f1b8 = src->f1b8;
    f200 = src->f200;
    f204 = src->f204;
    f208 = src->f208;
    f20c = src->f20c;
    for (i = 0; i < 6; i++)
        f20e[i] = src->f20e[i];
    return 1;
}

// 0x596480 — load the type-0x50 object-type record from fd: the type-0x46
// base part via 0x597CE0, then the +0x1B8..+0x213 fields. Fields gated on the
// data version float g_6611fc; the 9.06..9.26 format carries five unused
// short pairs. Called by the load ctor 0x5961B0.
MATCH_FUNC(0x596480)
int C_vt62B0A8::Load_596480(int fd, C_cluster_525610** tbl2, C_cluster_51FB60** tbl3)
{
    short a, b, c;
    int i;
#ifdef MATCHED_NATIVE
    return 1;
#else
    Load_597CE0(fd, tbl2, tbl3);
    type_04 = 0x50;
    sub_4BE980(fd, (char*)&b, 2);
    sub_4BE980(fd, (char*)&f1c0, 1);
    sub_4BE980(fd, (char*)&f1c2, 2);
    sub_4BE980(fd, (char*)&f1c4, 1);
    sub_4BE980(fd, (char*)&f1c6, 2);
    sub_4BE980(fd, (char*)&f1c8, 2);
    sub_4BE980(fd, (char*)&f1ca, 2);
    sub_4BE980(fd, (char*)&f1cc, 2);
    sub_4BE980(fd, (char*)&f1ce, 1);
    for (i = 0; i < 4; i++) {
        sub_4BE980(fd, (char*)&f1d0[i], 2);
        sub_4BE980(fd, (char*)&f1d8[i], 4);
        sub_4BE980(fd, (char*)&f1e8[i], 4);
    }
    if (g_6611fc >= 9.89f)
        sub_4BE980(fd, (char*)&f1f8, 2);
    else
        f1f8 = -1;
    sub_4BE980(fd, (char*)&f1fa, 2);
    sub_4BE980(fd, (char*)&a, 2);
    sub_4BE980(fd, (char*)&c, 2);
    sub_4BE980(fd, (char*)&f200, 1);
    sub_4BE980(fd, (char*)&f204, 4);
    sub_4BE980(fd, (char*)&f208, 4);
    if (g_6611fc >= 9.26f) {
        sub_4BE980(fd, (char*)&f20c, 2);
        for (i = 0; i < 6; i++)
            sub_4BE980(fd, (char*)&f20e[i], 1);
    } else if (g_6611fc >= 9.06f) {
        short t0;
        sub_4BE980(fd, (char*)&f20c, 2);
        for (i = 0; i < 5; i++) {
            sub_4BE980(fd, (char*)&t0, 2);
            sub_4BE980(fd, (char*)&t0, 2);
        }
        for (i = 0; i < 6; i++)
            f20e[i] = 0;
    } else {
        f20c = -1;
        for (i = 0; i < 6; i++)
            f20e[i] = 0;
    }
    f1fc = a > -1 ? tbl3[a] : 0;
    f1bc = b > -1 ? tbl2[b] : 0;
    f1b8 = c > -1 ? tbl3[c] : 0;
    return 1;
#endif
}

MATCH_FUNC(0x596A60)
void C_vt62B0A8::Init_596A60()
{
    *(int*)((char*)this) = 0x62b0a8;
    ((C_vt62B198*)this)->Init_598350();
}

// 0x597210 — forward three args plus the constant 1 to 0x47A930 on the same
// `this` (ecx passes through; the callee pops the four 4-byte args).
class S47A930Fwd {
public:
    int Snap_47A930(int a1, int a2, int a3, int a4);
};
MATCH_FUNC(0x597210)
int C_vt62B0A8::M_597210(int a1, int a2, int a3, int a4)
{
    (void)a4;
    return ((S47A930Fwd*)this)->Snap_47A930(a1, a2, a3, 1);
}

// 0x597230 — building-type (0x50) placement check override. Classes 0x33 /
// 0x36 defer entirely to the creatable check 0x598B10; otherwise run it with
// a reduced argument set, then scan tiles within 8 of (x, y) for an
// overlapping object, skipping allied buildings and (class 0x27) own class
// 0x1B objects. Returns 6 (*out = blocking id), the base result, or 0.
MATCH_FUNC(0x597230)
char C_vt62B0A8::Check_597230(C_vt622368* player, float x, float y, int* out, int a5, int a6, int a7,
                            char a8, char a9, char a10, C_vt61CE24* skip, char mode)
{
    SMap98* map = ((SMap98*)player->world_8c->map_34);
    if (cls_16 == 0x36 || cls_16 == 0x33)
        return Check_598B10(player, x, y, out, a5, a6, a7, a8, a9, a10, skip, mode);
    char res = Check_598B10(player, x, y, out, a5, a6, a7, a8, 0, mode, skip, 0);
    if (res || !a10)
        return res;
    float w, h;
    if (a8) {
        w = alt_radius_x_64;
        h = alt_radius_y_68;
    } else {
        w = radius_x_34;
        h = radius_y_38;
    }
    short x0 = (short)(x - 8.0f);
    short y0 = (short)(y - 8.0f);
    short x1 = (short)(x + 8.0f);
    short y1 = (short)(y + 8.0f);
    if (x0 < 0)
        x0 = 0;
    if (x1 >= map->w_8)
        x1 = map->w_8 - 1;
    if (y0 < 0)
        y0 = 0;
    if (y1 >= map->h_c)
        y1 = map->h_c - 1;
    for (short ty = y0; ty <= y1; ty++) {
        STile98* tile = &map->rows_8e8c[ty][x0];
        for (short tx = x0; tx <= x1; tile++, tx++) {
            for (int i = 0; i < tile->count_d; i++) {
                C_vt61CE24* obj = tile->objs_14[i];
                if (obj == skip)
                    continue;
                if (obj->object_state_48 >= 7)
                    continue;
                if (id_10 == 0x32 && ((SObjType98*)obj->master_08)->kind_4 >= 0x1e && ((SObjType98*)obj->master_08)->fc4 > 0.0f)
                    continue;
                if (cls_16 == 0x27 && ((SObjType98*)obj->master_08)->class_16 == 0x1b && obj->owner_0c == player)
                    continue;
                if (((SObjType98*)obj->master_08)->kind_4 == 0x50 && ((SObjType98*)obj->master_08)->class_16 != 0x33
                    && ((SObjType98*)obj->master_08)->class_16 != 0x36 && ((C_vt627428*)obj)->field_21D) {
                    if (!player->IsSelf_4AAEE0(obj->owner_0c->player_id))
                        continue;
                    if (!obj->owner_0c->IsSelf_4AAEE0(player->player_id))
                        continue;
                }
                if (((SObjType98*)obj->master_08)->kind_4 >= 0x1e && obj->object_state_48 == 2 && ((SObjType98*)obj->master_08)->fc4 > 0.0f) {
                    if (player->IsSelf_4AAEE0(obj->owner_0c->player_id) && obj->owner_0c->IsSelf_4AAEE0(player->player_id))
                        continue;
                    if (obj->owner_0c->player_id == 0)
                        continue;
                }
                SObjType98* t = ((SObjType98*)obj->master_08);
                if (t->f53 == 1)
                    continue;
                if (t->class_16 == 0xf && obj->hp_30 <= 1.0f)
                    continue;
                float orz = t->rz_3c;
                float orx = t->rx_34;
                float ory = t->ry_38;
                if (orz == 0.0f && t->kind_4 == 0x50 && t->id_10 != 0x32)
                    orz = 1.0f;
                if (orx > 0.0f && ory > 0.0f) {
                    if (orz > 0.0f || t->id_10 == 0x32 || t->id_10 == 0x3b) {
                        float dx = obj->world_x_38 - x;
                        float dy = obj->world_y_3c - y;
                        if (dy < 0.0f)
                            dy = -dy;
                        if (dx < 0.0f)
                            dx = -dx;
                        if (dx < orx + w && ory + h > dy) {
                            if (out)
                                *out = obj->id_04;
                            return 6;
                        }
                    }
                }
            }
        }
    }
    return 0;
}

// 0x596E50 — slot factory: allocate a guest 0x258-byte object and run ctor
// 52C930 with (this, a1, a2, a3, a4, a5, 1).
#ifndef MATCHED_NATIVE
class TNew596E50 {
public:
    char pad_00[0x258];           // guest object size 0x258
    TNew596E50(void* owner, int a1, int a2, int a3, int a4, int a5, int flag);
};
MATCH_FUNC(0x596E50)
void* C_vt62B0A8::Make_596E50(int a1, int a2, int a3, int a4, int a5)
{
    return new TNew596E50(this, a1, a2, a3, a4, a5, 1);
}

// 0x596ED0 — slot factory: allocate a guest 0x258-byte object and run ctor
// 52CB90 with (this, a1, a2, a3, a4, 1).
class TNew596ED0 {
public:
    char pad_00[0x258];           // guest object size 0x258
    TNew596ED0(void* owner, int a1, int a2, int a3, int a4, int flag);
};
MATCH_FUNC(0x596ED0)
void* C_vt62B0A8::Make_596ED0(int a1, int a2, int a3, int a4)
{
    return new TNew596ED0(this, a1, a2, a3, a4, 1);
}
#endif

// 0x596F50 — clone this type object: allocate a guest 0x214-byte copy and run
// the type-80 copy ctor 596130 with the copy flag set.
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x596F50)
C_vt62B0A8* C_vt62B0A8::Clone_596F50()
{
    return (C_vt62B0A8*)new TMasterCopy80_596130(this, 1);
}
#endif

// 0x596FC0 — vtable +0x38: draw the building's graphic (+0x18; frame from
// +0x1C2, or a5 - 1 / 2 when +0x1C0 is set) at (sx, sy), then (when +0x1C6
// is set) each extra sub-graphic of the graphic's +0x38 list at its offset
// with the draw-order bias 0x7407A0 raised by the y offset; then when outline
// is set queue the +0x34/+0x38 footprint diamond on the 0x7407B0 draw list.
struct T596FC0Sprite;
struct T596FC0Part {
    int f0;
    T596FC0Sprite* sprite_4;      // +0x04
    short dx_8;                   // +0x08
    short dy_a;                   // +0x0A
    int fc;
};
struct T596FC0Sprite {
    char pad_00[0x36];
    short count_36;               // +0x36
    T596FC0Part* parts_38;        // +0x38
    int Draw_525D20(int frame, int a2, int x1, int y1, int x0, int y0, void* pal, void* area,
                    unsigned char a9);
    T596FC0Part* Part(short i) { return i < count_36 ? &parts_38[i] : 0; }
};
class T596FC0Map {
public:
    void ToScreen_482270(short* sx, short* sy, float x, float y, float z, short ox, short oy);
};
#include "engine-late/C_vt62D238.hpp"   // folded: C_cluster_483790_World, C_cluster_5EA420, C_vt61D5A8_Table, CC40World, DiamMapGameWorld, E5E2Table, EJ_World55A010, G4D70World, G68A0Map, GWorld55D580, O5AADGm, O5AADWld2, ObjTab_496480, RmsWorld6239A8, S412C30World, S417A40World, S418930List, S4655B0World, S47A080World, S4873F0World, S48BWorld, S4ACC60World, S537710World, S57BAC0World, S595FC0World, S622368World, S62AWorld, ScoreWorld5C30C0, SGGame_4E43A0, SObjList98, SWorld98, T402AF0World, T407650World, T408A00World, T435AD0World, T440760World, T47AC40World, T47C270World, T48CC70World, T48D580Tab, T48DA30World, T48DC00World, T48E120World, T48E6A0World, T48E9F0World, T48F860World, T4926B0World, T4AB9A0World, T4ABBD0World, T505C60World, T507160World, T50A060World, T513EE0World, T514980World, T51E060World, T51E690World, T52F030World, T5306A0Mid, T530770World, T5308World, T531F60World, T533170Tables, T538150World, T53DAC0World, T53E1C0World, T53E790Objs, T53ECA0World, T53FE60World, T53World, T540C10World, T540E70World, T542410World, T542E00World, T543ED0World, T544AE0World, T5464C0World, T546CC0World, T547470World, T548BC0World, T54B2B0World, T54B9D0World, T54C3D0World, T54CAB0Tab, T54D820World, T577D20Objects, T583930World, T584300World, T585060World, T58BA90World, T58EA60World, T58EF30World, T5940C0World, T596FC0World, T5995D0World, T59DF30World, T5A02F0World, T5A2800World, T5AB8B0World, T5B4B10World, T5B7D90World, T5B9240World, T5B9740World, T5BEA60World, T5C2100World, T5E10World, T6205D0World, T621518World, T627094GroupWorld, T627094World, T6280B4World, T628368World, T6288B8World, T628B7CWorld, T628E24World, T628FE4World, T6290C4World, T629EF4World, T62A544World, T662World, T7409F4World, Table56C0A0, TArrWorld, Tbl584F20, Tbl62A1AC, TCmdWorld, TObWorld, TPathWorld_4A83B0, TrkWorld45DB, TWorld492040, U5410E0World, U544EA0World, U628D40World, W403FC0, W416D50, W54D120, W61C524, World_4954F0, World2_55F200, World524C10, World52C240, World52E420, World530460, World531470, World531550, World533B00, World533FF0, World55D4E0, World55D580, World55F200, World55F850, World5671F0, World56BE30
struct T596FC0Game { char pad_00[0x41c]; C_vt62D238* world_41c; };
class T596FC0List {
public:
    void* Add_5DC8F0(int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8, int a9,
                     int a10, int a11, int a12, int a13);
};
extern T596FC0Game* g_6645c4_596FC0;
extern T596FC0List* g_7407b0_596FC0;
extern int g_7407a8_596FC0;
extern int g_7407a0_596FC0;
// WIP (240 diff lines): frame/register layout. The original keeps the frame
// in ebx and `this` in ebp (saved at [esp+0x20]), reuses the dead frame
// param's home as the part-offset induction variable and a1's for -h; ours
// spills the frame and gets a 0x24 frame. Same shape as base 0x47AC40 (WIP).
// W9-4: ralog: this prio 43 (ebx) beats f 32, so f lives in memory and the
// frame param's home can't be reused; `f = frame - 1` arm, no s local in the
// loop: unchanged (233). Original also spills this around the part loop.
// WIP: 154 instructions differ (was 183; permute: if_negate_swap f branch, --f pre, inlined h=radius_y_38 reads, reordered nh/nw decls; cleaned blank line and formatting/parens). Left: register/scheduling differences.
// logic-check 2026-12-16: imms 1/1 = codegen: frame size (0x14 vs ours 0x24)
// slots 2026-12-18: frame fixed (0x14): the outline shorts x0..y3 in their own
// block let n/save/i share their slots, frame home reused for the part offset
// (153 -> 147). Left: f must outrank this (orig f ebx, this ebp split around the
// part-loop call; ralog f 34 vs this 79); f-form variants, float w/h locals: no gain.
WIP_FUNC(0x596FC0)
void C_vt62B0A8::Draw_596FC0(void* area, short sx, short sy, void* pal, int frame, int a6,
                             int outline, unsigned char color)
{
    T596FC0Sprite* spr = *(T596FC0Sprite**)((char*)this + 0x18);
    if (!spr)
        return;
    int f = f1c2;
    if (f1c0) {
        f = frame;
        if (!f) {
            f = 2;
        } else {
            --f;
        }
    }
    spr->Draw_525D20(f, a6, sx, sy, sx, sy, pal, area, 10);
    if (f1c6 != -1 && *(T596FC0Sprite**)((char*)this + 0x18)) {
        short n = (*(T596FC0Sprite**)((char*)this + 0x18))->count_36;
        if (n > 1) {
            int save = g_7407a0_596FC0;
            for (short i = 0; i < n; i++) {
                T596FC0Sprite* s = *(T596FC0Sprite**)((char*)this + 0x18);
                T596FC0Part* p = s->Part(i);
                if (!p || p->sprite_4 == s)
                    continue;
                int dy = p->dy_a;
                if (!dy)
                    continue;
                g_7407a0_596FC0 = save + dy;
                int y = dy + sy;
                int x = p->dx_8 + sx;
                p->sprite_4->Draw_525D20(f, a6, x, y, x, y, pal, area, 10);
            }
            g_7407a0_596FC0 = save;
        }
    }
    if (outline) {
    short x0, y0, x1, y1, x2, y2, x3, y3;
    T596FC0Map* map = ((T596FC0Map*)g_6645c4_596FC0->world_41c->map_34);
    float w = radius_x_34;
    float nw = -w;
    float nh = -radius_y_38;
    map->ToScreen_482270(&x0, &y0, w, nh, 0.0f, sx, sy);
    map->ToScreen_482270(&x1, &y1, w, radius_y_38, 0.0f, sx, sy);
    map->ToScreen_482270(&x2, &y2, nw, radius_y_38, 0.0f, sx, sy);
    map->ToScreen_482270(&x3, &y3, nw, nh, 0.0f, sx, sy);
    g_7407b0_596FC0->Add_5DC8F0(1, sy, x0, y0, x1, y1, x2, y2, x3, y3, 0xb, color, g_7407a8_596FC0);
    }
}

// 0x597680 — make room for a building of this type at (x, y): every object
// overlapping the footprint (tiles within 8; not self/skip, not dead, no
// allied completed walls/buildings, solid types only) is pushed out of it
// (0x492350) unless it is the builder's own target; returns 6 when any
// object was in the way, else 0.
#include "app/C_vt61CE24.hpp"   // folded: T597680Obj
MATCH_FUNC(0x597680)
char C_vt62B0A8::Clear_597680(C_vt622368* player, float x, float y, C_vt61CE24* self, C_vt61CE24* skip)
{
    SMap98* map = ((SMap98*)player->world_8c->map_34);
    char hit = 0;
    float w = radius_x_34;
    float h = radius_y_38;
    short x0 = (short)(x - 8.0f);
    short y0 = (short)(y - 8.0f);
    short x1 = (short)(x + 8.0f);
    short y1 = (short)(y + 8.0f);
    if (x0 < 0)
        x0 = 0;
    if (x1 >= map->w_8)
        x1 = map->w_8 - 1;
    if (y0 < 0)
        y0 = 0;
    if (y1 >= map->h_c)
        y1 = map->h_c - 1;
    for (short ty = y0; ty <= y1; ty++) {
        STile98* tile = &map->rows_8e8c[ty][x0];
        for (short tx = x0; tx <= x1; tile++, tx++) {
            for (int i = 0; i < tile->count_d; i++) {
                C_vt61CE24* obj = tile->objs_14[i];
                if (obj == self || obj == skip)
                    continue;
                if (obj->object_state_48 >= 7)
                    continue;
                if (id_10 == 0x32 && ((SObjType98*)obj->master_08)->kind_4 >= 0x1e && ((SObjType98*)obj->master_08)->fc4 > 0.0f)
                    continue;
                if (((SObjType98*)obj->master_08)->kind_4 == 0x50 && ((C_vt627428*)obj)->field_21D) {
                    if (!player->IsSelf_4AAEE0(obj->owner_0c->player_id))
                        continue;
                    if (!obj->owner_0c->IsSelf_4AAEE0(player->player_id))
                        continue;
                }
                SObjType98* t = ((SObjType98*)obj->master_08);
                if (t->f53 == 1)
                    continue;
                if (!(t->rx_34 > 0.0f) || !(t->ry_38 > 0.0f))
                    continue;
                if (!(t->rz_3c > 0.0f) && t->id_10 != 0x32 && t->id_10 != 0x3b)
                    continue;
                float dx = obj->world_x_38 - x;
                float dy = obj->world_y_3c - y;
                if (dy < 0.0f)
                    dy = -dy;
                if (dx < 0.0f)
                    dx = -dx;
                if (dx < w && dy < h) {
                    if (((C_vt61CE24*)obj->ActionTarget_408A90()) != self && ((SObjType98*)obj->master_08)->kind_4 >= 0x1e
                        && obj->object_state_48 == 2)
                        obj->Goto_492350((int)(x - w - 2.0f), (int)(y - h - 1.0f),
                                                        (int)(w + x + 1.0f), (int)(h + y + 1.0f));
                    hit = 1;
                }
            }
        }
    }
    if (hit)
        return 6;
    return 0;
}
