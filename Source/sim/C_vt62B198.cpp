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
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x598AA0)
TRIBE_Master_Combat_Object* TRIBE_Master_Combat_Object::Clone_598AA0()
{
    return (TRIBE_Master_Combat_Object*)new TMasterCopy70_5979C0(this, 1);
}
#endif

// 0x598A20 — slot +0x1C factory: allocate a guest 0x1AC TRIBE_Combat_Object object and
// run ctor 532CD0 with (this, a1, a2, a3, a4, 1).
#ifndef MATCHED_NATIVE
class TNew598A20 {
public:
    char pad_00[0x1ac];           // TRIBE_Combat_Object object size 0x1AC
    TNew598A20(void* owner, int a1, int a2, int a3, int a4, int flag);
};
MATCH_FUNC(0x598A20)
void* TRIBE_Master_Combat_Object::Make_598A20(int a1, int a2, int a3, int a4)
{
    return new TNew598A20(this, a1, a2, a3, a4, 1);
}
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

// 0x5983B0 — copy the type-70 combat block from src after the base copy 0x475B10.
MATCH_FUNC(0x5983B0)
void TRIBE_Master_Combat_Object::Copy_5983B0(TRIBE_Master_Combat_Object* src)
{
    Update_475B10(src);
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

// 0x5984D0 — slot +0x08: set the combat entry/fields selected by the low byte
// of the id (100..107), other ids forward to the base slot 0x475D00.
MATCH_FUNC(0x5984D0)
void TRIBE_Master_Combat_Object::Set_5984D0(float v, int id)
{
    short sel = 0;
    switch (id & 0xff) {
    case 100:
    case 103:
    case 104:
    case 105:
    case 106:
        switch ((id & 0xff) - 100) {
        case 0:
            sel = -1;
            break;
        case 3:
            sel = 0;
            break;
        case 4:
            sel = 1;
            break;
        case 5:
            sel = 3;
            break;
        case 6:
            sel = 2;
            break;
        }
        {
            Ent6* p = ent_16c;
            for (int i = 3; i != 0; i--) {
                if (p->on) {
                    if (sel == -1 || p->type == sel) {
                        p->val = (short)v;
                    }
                }
                p++;
            }
        }
        return;
    case 101:
        f17e = (short)v;
        return;
    case 102:
        f194 = v;
        return;
    case 107:
        f198 = (char)v;
        return;
    default:
        Set_475D00(v, id);
        return;
    }
}

// 0x5985E0 — slot +0x0C: apply a delta to the type's three 6-byte combat
// entries selected by the low byte of the id (100..107), or forward other ids
// to the base slot 0x475E70. Write the switch on the raw id bytes with the
// 100..107 case labels: VC6 then emits the `add eax,-0x64` base subtraction of
// its own.
MATCH_FUNC(0x5985E0)
void TRIBE_Master_Combat_Object::Add_5985E0(float v, int id)
{
    short sel = 0;
    switch (id & 0xff) {
    case 100:
    case 103:
    case 104:
    case 105:
    case 106:
        switch ((id & 0xff) - 100) {
        case 0:
            sel = -1;
            break;
        case 3:
            sel = 0;
            break;
        case 4:
            sel = 1;
            break;
        case 5:
            sel = 3;
            break;
        case 6:
            sel = 2;
            break;
        }
        {
            short* p = (short*)((char*)this + 0x16e);
            for (int i = 3; i != 0; i--) {
                if (*((char*)p + 2)) {
                    if (sel == -1 || *(short*)((char*)p - 2) == sel) {
                        *p = (short)(*p + (short)(int)v);
                    }
                }
                p = (short*)((char*)p + 6);
            }
        }
        return;
    case 101:
        this->f17e += (short)(int)v;
        return;
    case 102:
        this->f194 += v;
        return;
    case 107:
        this->f198 += (char)(int)v;
        return;
    default:
        Add_475E70(v, id);
        return;
    }
}

// 0x598700 — slot +0x10, the scaled counterpart of 5985E0: multiply the
// selected combat entry by v, add the 0.5 rounding constant g_61c588 and
// truncate through __ftol; other ids forward to base slot 0x476090.
extern float g_61c588;   // 0.5f
MATCH_FUNC(0x598700)
void TRIBE_Master_Combat_Object::Mul_598700(float v, int id)
{
    short sel = 0;
    switch (id & 0xff) {
    case 100:
    case 103:
    case 104:
    case 105:
    case 106:
        switch ((id & 0xff) - 100) {
        case 0:
            sel = -1;
            break;
        case 3:
            sel = 0;
            break;
        case 4:
            sel = 1;
            break;
        case 5:
            sel = 3;
            break;
        case 6:
            sel = 2;
            break;
        }
        {
            short* p = (short*)((char*)this + 0x16e);
            for (int i = 3; i != 0; i--) {
                if (*((char*)p + 2)) {
                    if (sel == -1 || *(short*)((char*)p - 2) == sel) {
                        *p = (short)(*p * v + g_61c588);
                    }
                }
                p = (short*)((char*)p + 6);
            }
        }
        return;
    case 101:
        this->f17e = (short)(this->f17e * v + g_61c588);
        return;
    case 102:
        this->f194 *= v;
        return;
    case 107:
        *(unsigned char*)&this->f198 =
            (unsigned char)(*(unsigned char*)&this->f198 * v + g_61c588);
        return;
    default:
        Mul_476090(v, id);
        return;
    }
}

#include "sim/C_vt62C1E0.hpp"   // game object g_game_6645c4

// 0x598850 — slot +0x14: load/serialize the combat block from st a1: first run
// the base load 0x476350 on the parent part, then stream the three 6-byte
// entries at +0x16C, the word at +0x17E, the float at +0x194 and the byte at
// +0x198 through cdecl 0x4BEBD0(a1, dst, size).
extern void __cdecl sub_4BEBD0(int a1, void* a2, int a3);
MATCH_FUNC(0x598850)
void TRIBE_Master_Combat_Object::Write_598850(int a1)
{
    Write_476350(a1);
    char* p = (char*)this + 0x16c;
    for (int i = 3; i != 0; i--) {
        sub_4BEBD0(a1, p, 6);
        p += 6;
    }
    sub_4BEBD0(a1, (char*)this + 0x17e, 2);
    sub_4BEBD0(a1, (char*)this + 0x194, 4);
    sub_4BEBD0(a1, (char*)this + 0x198, 1);
}

// 0x5988C0 — save the type-70 record after the base save 0x476450; the
// pointer at +0x1B4 is written as its id (+0x72) or -1.
MATCH_FUNC(0x5988C0)
void TRIBE_Master_Combat_Object::Save_5988C0(int fd)
{
    int id = -1;
    if (f1b4)
        id = *(short*)(f1b4 + 0x72);
    Save_476450(fd);
    for (int i = 0; i < 3; i++)
        sub_4BEBD0(fd, &ent_16c[i], 6);
    sub_4BEBD0(fd, &f17e, 2);
    sub_4BEBD0(fd, &f180, 2);
    sub_4BEBD0(fd, &f182, 1);
    sub_4BEBD0(fd, &f188, 4);
    sub_4BEBD0(fd, &f18c, 4);
    sub_4BEBD0(fd, &f190, 1);
    sub_4BEBD0(fd, &f1b1, 1);
    sub_4BEBD0(fd, &id, 4);
    sub_4BEBD0(fd, &f194, 4);
    sub_4BEBD0(fd, &f198, 1);
    sub_4BEBD0(fd, &f19c, 4);
    sub_4BEBD0(fd, &f1a0, 4);
    sub_4BEBD0(fd, &f1a4, 4);
    sub_4BEBD0(fd, &f1a8, 4);
    sub_4BEBD0(fd, &f1ac, 4);
    sub_4BEBD0(fd, &f1b0, 1);
    sub_4BEBD0(fd, &f184, 2);
}

// 0x598B10 — creatable-type placement check at (x, y): run the base check
// 0x47A080, then (when a10) scan the map tiles within 8 of the point for an
// overlapping object; returns 6 (blocked; *out = its id) or 9 (blocked by an
// object 0x537330 accepts for the app's current player), 0 for a type with
// no footprint, else the base result.
MATCH_FUNC(0x598B10)
char TRIBE_Master_Combat_Object::Check_598B10(RGE_Player* player, float x, float y, int* out, int a5, int a6, int a7,
                              char a8, char a9, char a10, RGE_Action_Object* skip, char mode)
{
    RGE_Map* map = player->world_8c->map_34;
    char res = ((T47A080*)this)->Check_47A080(player, x, y, out, a5, a6, a7, a8, a9, 0, skip, 0);
    if (a10) {
        float w, h;
        if (a8) {
            w = alt_radius_x_64;
            h = alt_radius_y_68;
        } else {
            w = radius_x_34;
            h = radius_y_38;
        }
        if (w <= 0.0f && h <= 0.0f)
            return 0;
        short x0 = (short)(x - 8.0f);
        short y0 = (short)(y - 8.0f);
        short x1 = (short)(x + 8.0f);
        short y1 = (short)(y + 8.0f);
        if (x0 < 0)
            x0 = 0;
        if (x1 >= map->width)
            x1 = map->width - 1;
        if (y0 < 0)
            y0 = 0;
        if (y1 >= map->height)
            y1 = map->height - 1;
        if (id_10 == 0x3b)
            height_3c = 1.0f;
        if (a9 || height_3c > 0.0f) {
            for (short ty = y0; ty <= y1; ty++) {
                STile98* tile = &((STile98**)map->rows)[ty][x0];
                for (short tx = x0; tx <= x1; tile++, tx++) {
                    for (int i = 0; i < tile->count_d; i++) {
                        RGE_Action_Object* obj = tile->objs_14[i];
                        if (obj == skip)
                            continue;
                        if (obj->object_state_48 >= 7)
                            continue;
                        SObjType98* t = ((SObjType98*)obj->master_08);
                        if (t->f53 == 1)
                            continue;
                        unsigned char kind = t->kind_4;
                        if (kind == 0x50 && t->class_16 != 0x33 && t->class_16 != 0x36 && ((TRIBE_Building_Object*)obj)->field_21D)
                            continue;
                        if (mode == 1) {
                            if (kind == 0x46)
                                continue;
                        } else if (mode == 2) {
                            if (kind == 0x46 && obj->field_A4 > 0.0f)
                                continue;
                        }
                        float orx = t->rx_34;
                        float ory = t->ry_38;
                        float orz = t->rz_3c;
                        if (t->id_10 == 0x3b || (orz == 0.0f && kind == 0x50 && t->id_10 != 0x32))
                            orz = 1.0f;
                        if (orx > 0.0f && ory > 0.0f && orz > 0.0f && height_3c > 0.0f) {
                            float dx = obj->world_x_38 - x;
                            float dy = obj->world_y_3c - y;
                            if (dy < 0.0f)
                                dy = -dy;
                            if (dx < 0.0f)
                                dx = -dx;
                            if (dx < orx + w && ory + h > dy) {
                                if (out)
                                    *out = obj->id_04;
                                if (g_game_6645c4->gameMode_1D8 == 7) {
                                    SObjB98* o = ((SObjB98*)g_game_6645c4->world_41C->GetObject_5EA420(obj->id_04));
                                    int idx = g_game_6645c4->field_424;
                                    if (idx != -1 && o->type_8->kind_4 >= 0x46
                                        && o->CanUse_537330(g_game_6645c4->CurrentPlayer_41F840(), idx, 0) == 1)
                                        return 9;
                                }
                                return 6;
                            }
                        }
                    }
                }
            }
        }
    }
    return res;
}
