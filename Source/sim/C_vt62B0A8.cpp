#include "C_vt62B0A8.hpp"
#include "C_vt62B198.hpp"

void __cdecl sub_4BE980(int fd, char* buf, int n);
extern float g_6611fc;


// 0x596C30 — thiscall forwarder to 0x598700 with two stacked arguments.
class T598700 {
public:
    void Other_598700(int a1, int a2);
};
class S596C30 {
public:
    void M_596C30(int a1, int a2);
};

// Scalar deleting destructor wrappers.
extern void __cdecl sub_5F90B0(void* p);

class Td596a60 {
public:
    void Other_596a60();
};
class Sd596190 {
public:
    Sd596190* D_596190(int flags);
};

// 0x53DA60 — helper call then three-argument call on the subobject at +0x40.
extern void __cdecl sub_4BEBD0(int a1, void* a2, int a3);

// 0x596C50 — helper call then three-argument call on the subobject at +0x1c2.
class Ta598850 {
public:
    void Other_598850(int a1);
};
class Sb596C50 {
public:
    void M_596C50(int a1);
};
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
class T597A40LoadCalls {
public:
    void Ctor70_597A40(int a1, void** tbl2, void** tbl3, int a4);
};
class TMasterLoadBase70 {
public:
    TMasterLoadBase70(int a1, void** tbl2, void** tbl3) { ((T597A40LoadCalls*)this)->Ctor70_597A40(a1, tbl2, tbl3, 0); }
    ~TMasterLoadBase70();
};
TMasterLoadBase70::~TMasterLoadBase70() {}
class TMasterLoad80_5961B0 : public TMasterLoadBase70 {
public:
    TMasterLoad80_5961B0(int a1, void** tbl2, void** tbl3, int load);
    char pad_01[0x214];           // guest object size 0x214
};
MATCH_FUNC(0x5961B0)
TMasterLoad80_5961B0::TMasterLoad80_5961B0(int a1, void** tbl2, void** tbl3, int load)
    : TMasterLoadBase70(a1, tbl2, tbl3)
{
    *(int*)this = 0x62b0a8;
    if (load)
        ((C_vt62B0A8*)this)->Load_596480(a1, tbl2, tbl3);
}
#endif

MATCH_FUNC(0x596190)
Sd596190* Sd596190::D_596190(int flags)
{
    ((Td596a60*)this)->Other_596a60();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}
MATCH_FUNC(0x596C30)
void S596C30::M_596C30(int a1, int a2)
{
    ((T598700*)this)->Other_598700(a1, a2);
}
MATCH_FUNC(0x596C50)
void Sb596C50::M_596C50(int a1)
{
    ((Ta598850*)this)->Other_598850(a1);
    sub_4BEBD0(a1, (char*)this + 0x1c2, 2);
}

// 0x596320 — copy the type-80 (building) record from src after the type-70
// copy 0x597BB0.
class T597BB0Calls {
public:
    int Copy_597BB0(void* src);
};
MATCH_FUNC(0x596320)
int C_vt62B0A8::Copy_596320(C_vt62B0A8* src)
{
    int i;
    ((T597BB0Calls*)this)->Copy_597BB0(src);
    type_4 = 80;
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
int C_vt62B0A8::Load_596480(int fd, void** tbl2, void** tbl3)
{
    short a, b, c;
    int i;
#ifdef MATCHED_NATIVE
    return 1;
#else
    ((S7CE0*)this)->Load_597CE0(fd, tbl2, tbl3);
    type_4 = 0x50;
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
            sub_4BE980(fd, &f20e[i], 1);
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
    int M_47A930(int a1, int a2, int a3, int a4);
};
MATCH_FUNC(0x597210)
int C_vt62B0A8::M_597210(int a1, int a2, int a3, int a4)
{
    (void)a4;
    return ((S47A930Fwd*)this)->M_47A930(a1, a2, a3, 1);
}

// 0x597230 — building-type (0x50) placement check override. Classes 0x33 /
// 0x36 defer entirely to the creatable check 0x598B10; otherwise run it with
// a reduced argument set, then scan tiles within 8 of (x, y) for an
// overlapping object, skipping allied buildings and (class 0x27) own class
// 0x1B objects. Returns 6 (*out = blocking id), the base result, or 0.
MATCH_FUNC(0x597230)
char C_vt62B0A8::Check_597230(SPlayer98* player, float x, float y, int* out, int a5, int a6, int a7,
                            char a8, char a9, char a10, SObj98* skip, char mode)
{
    SMap98* map = player->world_8c->map_34;
    if (class_16 == 0x36 || class_16 == 0x33)
        return Check_598B10(player, x, y, out, a5, a6, a7, a8, a9, a10, skip, mode);
    char res = Check_598B10(player, x, y, out, a5, a6, a7, a8, 0, mode, skip, 0);
    if (res || !a10)
        return res;
    float w, h;
    if (a8) {
        w = cx_64;
        h = cy_68;
    } else {
        w = rx_34;
        h = ry_38;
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
                SObj98* obj = tile->objs_14[i];
                if (obj == skip)
                    continue;
                if (obj->state_48 >= 7)
                    continue;
                if (id_10 == 0x32 && obj->type_8->kind_4 >= 0x1e && obj->type_8->fc4 > 0.0f)
                    continue;
                if (class_16 == 0x27 && obj->type_8->class_16 == 0x1b && obj->owner_c == player)
                    continue;
                if (obj->type_8->kind_4 == 0x50 && obj->type_8->class_16 != 0x33
                    && obj->type_8->class_16 != 0x36 && obj->f21d) {
                    if (!player->V1C(obj->owner_c->id_9c))
                        continue;
                    if (!obj->owner_c->V1C(player->id_9c))
                        continue;
                }
                if (obj->type_8->kind_4 >= 0x1e && obj->state_48 == 2 && obj->type_8->fc4 > 0.0f) {
                    if (player->V1C(obj->owner_c->id_9c) && obj->owner_c->V1C(player->id_9c))
                        continue;
                    if (obj->owner_c->id_9c == 0)
                        continue;
                }
                SObjType98* t = obj->type_8;
                if (t->f53 == 1)
                    continue;
                if (t->class_16 == 0xf && obj->f30 <= 1.0f)
                    continue;
                float orz = t->rz_3c;
                float orx = t->rx_34;
                float ory = t->ry_38;
                if (orz == 0.0f && t->kind_4 == 0x50 && t->id_10 != 0x32)
                    orz = 1.0f;
                if (orx > 0.0f && ory > 0.0f) {
                    if (orz > 0.0f || t->id_10 == 0x32 || t->id_10 == 0x3b) {
                        float dx = obj->x_38 - x;
                        float dy = obj->y_3c - y;
                        if (dy < 0.0f)
                            dy = -dy;
                        if (dx < 0.0f)
                            dx = -dx;
                        if (dx < orx + w && ory + h > dy) {
                            if (out)
                                *out = obj->id_4;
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
void* C_vt62B0A8::Vt_596E50(int a1, int a2, int a3, int a4, int a5)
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
void* C_vt62B0A8::Vt_596ED0(int a1, int a2, int a3, int a4)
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
