#include "C_vt61E328.hpp"

extern float g_61c598;
extern float g_61C584;
extern float g_61c5a8;
extern int __cdecl Rand_5FCA45();   // rand

// Helper views used by 0x435AD0 (visibility/conversion tick).
struct T435AD0Tbl { int count; int pad; int xy[1]; };
struct T435AD0Map { char pad[0x8edc]; T435AD0Tbl** tbl_8edc; };
class T435AD0Player { public: int Get_48F970(); };
class T435AD0World {
public:
    char pad_00[0x34]; T435AD0Map* map_34;
    char pad_38[0x48 - 0x38]; short count_48; short pad_4a;
    T435AD0Player** players_4c;
    char pad_50[0xa8 - 0x50]; float dt_a8;
    int Has_5E68A0(int id);
    int Get_5E68C0(int id);
};
struct T435AD0Owner { char pad[0x8c]; T435AD0World* world_8c; char pad90[0x9c - 0x90]; int id_9c; };
struct S436B50Ent { short a; short v; };
struct T435AD0Type {
    char pad[4]; unsigned char kind_4; char pad5[0x10 - 5]; short w_10;
    char pad_12[0x16 - 0x12]; short w_16;
    int field_18;                 // +0x18
    char pad_1c[0xc8 - 0x1c];
    int task_c8;                  // +0xC8
    int task_cc;                  // +0xCC
    char pad_d0[0x11c - 0xd0];
    int field_11c;                // +0x11C
    char pad_120[0x128 - 0x120];
    short count_128;              // +0x128
    short pad_12a;
    S436B50Ent* ents_12c;         // +0x12C
    char pad_130[0x138 - 0x130];
    float f138;                   // +0x138
    char pad_13c[0x144 - 0x13c];
    short w_144;                  // +0x144
    short w_146;                  // +0x146
};
class T435AD0Obj6c {
public:
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3(); virtual void s4();
    virtual int V_14(int a1, int a2, int a3, int a4, int a5, int a6);   // +0x14
    virtual void s6(); virtual void s7(); virtual void s8(); virtual void s9();
    virtual void s10(); virtual void s11(); virtual void s12(); virtual void s13();
    virtual void s14(); virtual void s15(); virtual void s16(); virtual void s17();
    virtual void s18(); virtual void s19(); virtual void s20();
    virtual void V_54(int a);                                          // +0x54
    void M_412C30(int v);
    void F_416D20();
};
class T435AD0Vis { public: void M_5DCEF0(int a, int b, int x, int y, int c, int d, unsigned int o, unsigned int n, void* p); };
class T435AD0Snd { public: void M_5D3AA0(int a, int b, int c, int d); };
#include "sim/C_vt62C1E0.hpp"   // game object g_6645c4
extern T435AD0Vis* g_772278;
extern unsigned int* g_77227c[];

// Views for the task queue at +0x130 and its current task (0x4363xx-0x436Cxx).
struct S436C70Res { char pad_00[4]; int field_4; };   // +0x04 result id
class T406170Task {
public:
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3();
    virtual void s4(); virtual void s5();
    virtual short Kind_18();                                           // +0x18
    virtual void s7(); virtual void s8(); virtual void s9(); virtual void s10(); virtual void s11();
    virtual int Retarget_30(C_vt61E328* o, float x, float y, float z); // +0x30
    virtual void Move_34(int a, float x, float y, int c);              // +0x34
    virtual void s14(); virtual void s15(); virtual void s16(); virtual void s17();
    virtual void s18();
    virtual S436C70Res* V_4C();                                        // +0x4C
    float Get_409DE0();
    float Get_409DF0();
    float Get_409E00();
};
class T4060A0Queue {
public:
    void M_4058C0();
    unsigned char M_4060A0();
    T406170Task* M_406170();
};
class T4073F0Task {
public:
    T4073F0Task(C_vt61E328* o, float x, float y, float z, int a, int t);
    ~T4073F0Task();
    char body[0x44];
};
class T4039E0Task {
public:
    T4039E0Task(C_vt61E328* o, int a, float x, float y, int c);
    ~T4039E0Task();
    char body[0x40];
};
// 0x61D1D8-vtable entry built by 0x408F00; kind word at +0x04 is 0xc.
class T408F00Task {
public:
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3();
    virtual void s4(); virtual void s5(); virtual void s6(); virtual void s7();
    virtual void s8(); virtual void s9(); virtual void s10(); virtual void s11();
    virtual void s12();
    virtual void Move_34(int a, float x, float y, int c);              // +0x34
    char pad_04[0x40 - 0x04];
    T408F00Task(C_vt61E328* o, int a2, float x, float y, int c);
};
struct S436D50Spr { char pad[6]; unsigned char x_6; unsigned char y_7; };
class T436DD0Vis { public: char Get_5DDB50(int x, int y); };
class T436DD0Player {
public:
    char pad_00[0x88]; T436DD0Vis* vis_88;
    char pad_8c[0x120 - 0x8c]; unsigned int mask_120; unsigned int mask_124;
};
class T435E30Owner {
public:
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual void s14();
    virtual void s15();
    virtual void s16();
    virtual void s17();
    virtual void s18();
    virtual void s19();
    virtual void s20();
    virtual void s21();
    virtual void s22();
    virtual void s23();
    virtual void s24();
    virtual void s25();
    virtual void s26();
    virtual void s27();
    virtual void s28();
    virtual void s29();
    virtual void s30();
    virtual void s31();
    virtual void s32();
    virtual void s33();
    virtual void s34();
    virtual void s35();
    virtual void s36();
    virtual void s37();
    virtual void s38();
    virtual void s39();
    virtual void s40();
    virtual void s41();
    virtual void s42();
    virtual void s43();
    virtual void s44();
    virtual void s45();
    virtual void s46();
    virtual void s47();
    virtual void s48();
    virtual void s49();
    virtual void s50();
    virtual void s51();
    virtual void s52();
    virtual void s53();
    virtual void s54();
    virtual void s55();
    virtual void s56();
    virtual void s57();
    virtual void s58();
    virtual void s59();
    virtual void s60();
    virtual void s61();
    virtual void s62();
    virtual void s63();
    virtual void s64();
    virtual void s65();
    virtual void s66();
    virtual void s67();
    virtual void s68();
    virtual void s69();
    virtual void s70();
    virtual void V_11C(int a1, int a2, int a3, int a4, int a5, int a6); // +0x11C
};
extern float g_61c5a8;

#ifndef MATCHED_NATIVE
// 0x434740 — ctor: base (0x407AA0) then the 0x61E328 vptr; a6 != 0 runs Init.
class T434740Base {
public:
    T434740Base(int a1, int a2, int a3, int a4, int a5, int a6);
    ~T434740Base();
    virtual void slot_000();
};
class C_vt61E328_434740 : public T434740Base {
public:
    C_vt61E328_434740(int a1, int a2, int a3, int a4, int a5, int a6);
    int Init_434970(int a1, int a2, int a3, int a4, int a5);
};
MATCH_FUNC(0x434740)
C_vt61E328_434740::C_vt61E328_434740(int a1, int a2, int a3, int a4, int a5, int a6)
    : T434740Base(a1, a2, a3, a4, a5, 0)
{
    if (a6)
        Init_434970(a1, a2, a3, a4, a5);
}

// 0x4347D0 — scalar deleting destructor: the 0x434860 dtor, then free when
// flags & 1 (raw-offset Sd4347D0 view).
extern void __cdecl sub_5F90B0(void* p);
class Td434860 {
public:
    void Other_434860();
};
class Sd4347D0 {
public:
    Sd4347D0* D_4347D0(int flags);
};
MATCH_FUNC(0x4347D0)
Sd4347D0* Sd4347D0::D_4347D0(int flags)
{
    ((Td434860*)this)->Other_434860();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

// 0x4347F0 — stream ctor: base (0x407D50) then the 0x61E328 vptr; a3 != 0
// loads the rest (0x4349F0).
class T4347F0Base {
public:
    T4347F0Base(int a1, int a2, int a3);
    ~T4347F0Base();
    virtual void slot_000();
};
class C_vt61E328_4347F0 : public T4347F0Base {
public:
    C_vt61E328_4347F0(int a1, int a2, int a3);
    int Load_4349F0(int a1, int a2);
};
MATCH_FUNC(0x4347F0)
C_vt61E328_4347F0::C_vt61E328_4347F0(int a1, int a2, int a3)
    : T4347F0Base(a1, a2, 0)
{
    if (a3)
        Load_4349F0(a1, a2);
}

// 0x434860 — dtor: move the attached sprites off the visibility map
// (0x5DCEF0, old mask vis_15c -> 0), then the base dtor (0x407DC0).
class C_vt61E328_434860 : public T4347F0Base {
public:
    int field_04;                 // +0x04, object id
    T435AD0Type* field_08;        // +0x08
    T435AD0Owner* owner_0c;       // +0x0C
    char pad_10[0x38 - 0x10];
    float x_38;                   // +0x38
    float y_3c;                   // +0x3C
    char pad_40[0x138 - 0x40];
    S436D50Spr* field_138[9];     // +0x138
    unsigned int vis_15c;         // +0x15C
    unsigned char radius_160;     // +0x160
    unsigned char field_161;      // +0x161
    ~C_vt61E328_434860();
};
MATCH_FUNC(0x434860)
C_vt61E328_434860::~C_vt61E328_434860()
{
    if (field_04 >= 0)
        g_772278->M_5DCEF0(field_04, owner_0c->id_9c, (int)x_38, (int)y_3c, field_161,
                           field_08->w_16, vis_15c, 0, field_138);
}
#endif

MATCH_FUNC(0x434970)
int C_vt61E328::Init_434970(int a1, int a2, int a3, int a4, int a5)
{
#ifndef MATCHED_NATIVE
    for (int i = 0; i < 9; i++)
        field_138[i] = 0;
    radius_160 = 0;
    vis_15c = 0;
    field_161 = 0;
    field_16d = 0;
    field_16e = 0;
    field_16f = 0;
    field_164 = 0;
    Init_407E80(a1, a2, a3, a4, a5);
    field_4e = 0x32;
    field_168 = 0;
    field_16c = 0;
#endif
    return 1;
}

MATCH_FUNC(0x434BC0)
void C_vt61E328::M_434BC0()
{
#ifndef MATCHED_NATIVE
    M_4088A0();
    if (field_6c) {
        field_6c->V_54(0);
        field_6c->F_416D20();
    }
#endif
}

MATCH_FUNC(0x434BE0)
float C_vt61E328::Get_434BE0(int unused)
{
    (void)unused;
    return g_61c598;
}

MATCH_FUNC(0x434BF0)
void C_vt61E328::M_434BF0(int a)
{
#ifndef MATCHED_NATIVE
    if (field_04 >= 0)
        g_772278->M_5DCEF0(field_04, owner_0c->id_9c, (int)x_38, (int)y_3c, field_161,
                           ((T435AD0Type*)field_08)->w_16, vis_15c, 0, field_138);
    M_408010(a);
    if (field_04 >= 0)
        g_772278->M_5DCEF0(field_04, owner_0c->id_9c, (int)x_38, (int)y_3c, field_161,
                           ((T435AD0Type*)field_08)->w_16, 0, vis_15c, field_138);
#endif
}

// 0x435DF0 — re-target gate: when this's +0x10 matches the subobject's +0x11C,
// forward a non-null target +0x11C through slot +0x40, then run the base update 408990.
MATCH_FUNC(0x435DF0)
void C_vt61E328::M_435DF0(C_vt61E328* a1)
{
#ifndef MATCHED_NATIVE
    if (field_10 == ((T435AD0Type*)field_08)->field_11c) {
        int v = *(int*)((char*)a1 + 0x11c);
        if (v)
            Vat_40(v);
    }
    M_408990(a1);
#endif
}

// 0x4354E0 — base placement/target guard (6 args). WIP diff: the draw block's
// float argument materialisation. Original keeps the V_10C*a6 result in ST0 while
// preloading a2/g, pushes 1/a2/owner, then spills it to the dead arg1 home
// (fstp [esp+0x18]; mov ecx,[esp+0x18]; push ecx). Ours gets the same preload
// order but VC6 reserves a placeholder push and fstp [esp] instead (5 bytes shorter),
// shifting the tail labels. Tried: named float r (spills too early, fmul hoisted),
// split V_10C + r*=a6, inline f*a6 argument, owner local (duplicated epilogue),
// a2/g locals before the float (ebx frame). Only this materialisation/idiom differs.
WIP_FUNC(0x4354E0)
#ifndef MATCHED_NATIVE
bool C_vt61E328::M_4354E0(C_vt61E328* target, int a2, int a3, int a4, int a5, float a6)
{
    if (!target)
        return false;
    if (((T435AD0Type*)field_08)->f138 > g_61C584) {
        V_330(a3, a4, a5, a2, 0, target);
        return true;
    }
    if (((T435AD0Type*)field_08)->w_10 != 0x49 &&
        ((T435AD0Type*)field_08)->w_10 != 0x22f)
        V_170(field_04, field_04, 0x200, 0x258,
              *(int*)((char*)target + 4), 0);
    int q = Rand_5FCA45() * 100 / 32767;
    if (q > ((T435AD0Type*)field_08)->w_146 &&
        ((T435AD0Type*)field_08)->w_144 < 0)
        return true;
    float f = V_10C(target);
    int arg2 = a2;
    T435AD0Type* g = (T435AD0Type*)field_08;
    target->V_78(g->count_128, (int)g->ents_12c, f * a6, owner_0c, arg2, 1);
    return true;
}
#endif

MATCH_FUNC(0x435810)
unsigned char C_vt61E328::M_435810()
{
    if (field_168 > g_61C584)
        return 0;
    else
        return 1;
}

// sub_435830 (VA 0x435830, 0xF bytes) - member: copies the float at
// [+8]->+0x140 into this +0x168.
class S435830 {
public:
    void M_435830();
};

MATCH_FUNC(0x435830)
void S435830::M_435830()
{
    float* src = *(float**)((char*)this + 8);
    float t = *(float*)((char*)src + 0x140);
    *(float*)((char*)this + 0x168) = t;
}

MATCH_FUNC(0x4359B0)
void C_vt61E328::M_4359B0(int* a, int* b)
{
    *a = *(int*)((char*)field_08 + 0x134);
    *b = *(int*)((char*)field_08 + 0x160);
}

MATCH_FUNC(0x4359E0)
void C_vt61E328::M_4359E0(int* a, int* b)
{
    *a = *(int*)((char*)field_08 + 0x140);
    *b = *(int*)((char*)field_08 + 0x164);
}

MATCH_FUNC(0x435A10)
void C_vt61E328::M_435A10(C_vt61E328* o)
{
#ifndef MATCHED_NATIVE
    M_41A410(o);
    if (o->field_04 >= 0)
        V_170(o->field_04, field_04, 0x2bb, ((T435AD0Type*)o->field_08)->w_16, 0, 0);
#endif
}

// 0x435A50 — update the attached object (`persist` via 52AE50), then if the
// object is alive move its sprites off the visibility map and clear the mask.
MATCH_FUNC(0x435A50)
void C_vt61E328::M_435A50(int a1, int a2)
{
#ifndef MATCHED_NATIVE
    M_52AE50(a1, a2);
    if (field_20 && field_04 >= 0) {
        g_772278->M_5DCEF0(field_04, owner_0c->id_9c, (int)x_38, (int)y_3c, field_161,
                           ((T435AD0Type*)field_08)->w_16, vis_15c, 0, field_138);
        vis_15c = 0;
    }
#endif
}

MATCH_FUNC(0x435AD0)
unsigned char C_vt61E328::M_435AD0()
{
#ifndef MATCHED_NATIVE
    if (field_168 > g_61C584) {
        field_168 -= owner_0c->world_8c->dt_a8;
        if (field_168 < g_61C584)
            field_168 = 0;
    }
    unsigned char r = M_4088C0();
    if (field_04 >= 0 && field_1c != 0) {
        int x, y;
        unsigned int old;
        C_vt61E328* p;
        if (((T435AD0Type*)field_08)->kind_4 == 0x50 && (p = field_1c4) != 0) {
            x = (int)p->x_38;
            y = (int)p->y_3c;
            old = vis_15c;
            vis_15c = g_77227c[y][x];
            if (p->radius_160 > 0) {
                T435AD0Tbl* t = owner_0c->world_8c->map_34->tbl_8edc[p->radius_160 - 1];
                int n = t->count;
                if (n >= 1) {
                    int* q = t->xy;
                    do {
                        vis_15c |= g_77227c[q[1] + y][q[0] + x];
                        q += 2;
                    } while (--n);
                }
            }
        } else {
            x = (int)x_38;
            y = (int)y_3c;
            old = vis_15c;
            vis_15c = g_77227c[y][x];
            if (radius_160 > 0) {
                T435AD0Tbl* t = owner_0c->world_8c->map_34->tbl_8edc[radius_160 - 1];
                int n = t->count;
                if (n >= 1) {
                    int* q = t->xy;
                    do {
                        vis_15c |= g_77227c[q[1] + y][q[0] + x];
                        q += 2;
                    } while (--n);
                }
            }
        }
        unsigned int nv = vis_15c;
        if (nv != old) {
            g_772278->M_5DCEF0(field_04, owner_0c->id_9c, x, y, field_161,
                               ((T435AD0Type*)field_08)->w_16, old, nv, field_138);
            if (field_16c) {
                T435AD0World* w = owner_0c->world_8c;
                int found = -1;
                int i;
                for (i = 1; i < w->count_48; i++) {
                    if (i != owner_0c->id_9c && (nv & (1 << i)) > 0) {
                        found = i;
                        break;
                    }
                }
                if (found >= 0 && !w->players_4c[found]->Get_48F970()) {
                    T435AD0Player* pl = owner_0c->world_8c->players_4c[found];
                    SetOwner_4c(pl);
                    if (pl == (T435AD0Player*)g_6645c4->M_41F840()) {
                        if (((T435AD0Type*)field_08)->kind_4 != 0x50 || field_1c4 == 0) {
                            g_6645c4->M_4222C0(0x26, 0, 0);
                            T435AD0Snd* s = (T435AD0Snd*)g_6645c4->slot_011();
                            if (s)
                                s->M_5D3AA0(field_04, 0x5dc, 2, 4);
                        }
                    }
                    if (field_16c == 1)
                        field_16c = 0;
                }
            }
        }
    }
    if (field_6c && owner_0c->world_8c->Has_5E68A0(owner_0c->id_9c))
        field_6c->M_412C30(owner_0c->world_8c->Get_5E68C0(owner_0c->id_9c));
    return r;
#else
    return 0;
#endif
}

MATCH_FUNC(0x435E30)
void C_vt61E328::M_435E30(int a1, int a2, int a3, int a4, int a5, int a6)
{
    if (field_48 == 2 || (field_48 == 0 && a3 == 0x1f4)) {
        if (field_6c == 0 || !field_6c->V_14(a1, a2, a3, a4, a5, a6)) {
            if (a3 != 0x2bb)
                ((T435E30Owner*)owner_0c)->V_11C(a1, a2, a3, a4, a5, a6);
        }
    }
}

MATCH_FUNC(0x436370)
int C_vt61E328::M_436370(float a1, float a2, float a3, int a4, int a5, int a6)
{
#ifndef MATCHED_NATIVE
    if (!a5 && field_130->M_4060A0() == 1 &&
        field_130->M_406170()->Get_409DE0() == a1 &&
        field_130->M_406170()->Get_409DF0() == a2 &&
        field_130->M_406170()->Get_409E00() == a3 &&
        field_130->M_406170()->Kind_18() == 1)
        return 1;
    if (field_130->M_4060A0() == 1 &&
        field_130->M_406170()->Retarget_30(this, a1, a2, a3) == 1)
        return 1;
    int t;
    if (a6) {
        t = ((T435AD0Type*)field_08)->task_c8;
    } else {
        t = ((T435AD0Type*)field_08)->task_cc;
        if (!t)
            t = ((T435AD0Type*)field_08)->task_c8;
    }
    T4073F0Task* task = new T4073F0Task(this, a1, a2, a3, a4, t);
    if (!task)
        return 0;
    field_130->M_4058C0();
    V_318(task);
#endif
    return 1;
}

MATCH_FUNC(0x436690)
int C_vt61E328::M_436690(int a1, int a2, int a3)
{
#ifndef MATCHED_NATIVE
    if (!a3 && field_130->M_4060A0() == 1 && field_130->M_406170()->Kind_18() == 4)
        return 1;
    if (field_130->M_4060A0() == 1 && field_130->M_406170()->Kind_18() == 4) {
        field_130->M_406170()->Move_34(0, (float)a1, (float)a2, field_40);
        return 1;
    }
    T4039E0Task* task = new T4039E0Task(this, 0, (float)a1, (float)a2, field_40);
    if (!task)
        return 0;
    field_130->M_4058C0();
    V_318(task);
#endif
    return 1;
}

// 0x436900 — existing kind-0xC task moves to the caller's position; otherwise
// build a 0x61D1D8 kind-0xC entry and move that instead.
MATCH_FUNC(0x436900)
int C_vt61E328::M_436900(float x, float y, int c, int d)
{
#ifndef MATCHED_NATIVE
    if (field_130->M_4060A0() == 1) {
        T406170Task* t = field_130->M_406170();
        if (t->Kind_18() == 0xc) {
            t = field_130->M_406170();
            t->Move_34(0, x, y, c);
            return 1;
        }
    }
    T408F00Task* task = new T408F00Task(this, 0, x, y, c);
    if (!task)
        return 0;
    field_130->M_4058C0();
    V_318(task);
    ((T406170Task*)task)->Move_34((int)this, x, y, c);
    return 1;
#else
    return 0;
#endif
}

// 0x4369F0 — same kind-0xC move, but the new entry uses this's stored x/y/c and
// the existing-task arm moves to this's stored x/y/c.
MATCH_FUNC(0x4369F0)
int C_vt61E328::M_4369F0(int a1, float x, float y, int c)
{
#ifndef MATCHED_NATIVE
    if (field_130->M_4060A0() == 1) {
        T406170Task* t = field_130->M_406170();
        if (t->Kind_18() == 0xc) {
            t = field_130->M_406170();
            t->Move_34((int)this, x_38, y_3c, field_40);
            return 1;
        }
    }
    T408F00Task* task = new T408F00Task(this, 0, x_38, y_3c, field_40);
    if (!task)
        return 0;
    field_130->M_4058C0();
    V_318(task);
    ((T406170Task*)task)->Move_34((int)this, x, y, c);
    return 1;
#else
    return 0;
#endif
}

MATCH_FUNC(0x436AF0)
int C_vt61E328::M_436AF0()
{
#ifndef MATCHED_NATIVE
    field_130->M_4058C0();
    if (field_48 == 2)
        Vat_40(((S436B20Sub*)field_08)->field_18);
#endif
    return 1;
}

MATCH_FUNC(0x436B20)
int C_vt61E328::M_436B20()
{
    Vat_40(((S436B20Sub*)field_08)->field_18);
    return 1;
}

MATCH_FUNC(0x436B40)
float C_vt61E328::Get_436B40()
{
    return *(float*)((char*)field_08 + 0x140);
}

MATCH_FUNC(0x436B50)
float C_vt61E328::Sum_436B50()
{
    float r = g_61C584;
    T435AD0Type* t = (T435AD0Type*)field_08;
    S436B50Ent* e = t->ents_12c;
    int n;
    if (e && (n = t->count_128) > 0) {
        for (int i = 0; i < n; i++) {
            float v = (float)e[i].v;
            if (v > g_61C584)
                r += v;
        }
    }
    return r;
}

// 0x436BA0 — project a target's entry list into this's +0x7C slot with the
// target's V_10C(this) distance scaled by the target's master list.
MATCH_FUNC(0x436BA0)
void C_vt61E328::M_436BA0(C_vt61E328* target)
{
    float f = target->V_10C(this);
    T435AD0Type* g = (T435AD0Type*)target->field_08;
    V_7C(g->count_128, (int)g->ents_12c, f, target->owner_0c, target);
}

MATCH_FUNC(0x436BE0)
int C_vt61E328::M_436BE0(int a, int* out)
{
#ifndef MATCHED_NATIVE
    float d = Dist_52B460(a);
    *out = Get_12C() > d;
    if (Get_128() >= d && *out == 0)
        return 1;
#endif
    return 0;
}

MATCH_FUNC(0x436C50)
float C_vt61E328::Get_436C50()
{
    return *(float*)((char*)field_08 + 0x134);
}

MATCH_FUNC(0x436C60)
float C_vt61E328::Get_436C60()
{
    return *(float*)((char*)field_08 + 0x158);
}

// 0x436C70 — current-task id: queue must be active, task +0x4C must be non-null.
MATCH_FUNC(0x436C70)
int C_vt61E328::M_436C70()
{
#ifndef MATCHED_NATIVE
    if (field_130->M_4060A0() == 1) {
        T406170Task* t = field_130->M_406170();
        if (t->V_4C()) {
            t = field_130->M_406170();
            return t->V_4C()->field_4;
        }
    }
    return -1;
#else
    return 0;
#endif
}

MATCH_FUNC(0x436CC0)
float C_vt61E328::Get_436CC0()
{
#ifndef MATCHED_NATIVE
    if (field_130->M_4060A0() == 1)
        return field_130->M_406170()->Get_409DE0();
    return g_61c5a8;
#else
    return 0;
#endif
}

// 0x436CF0 — current task's 409DF0 value, or the 0x61C5A8 default.
MATCH_FUNC(0x436CF0)
float C_vt61E328::Get_436CF0()
{
#ifndef MATCHED_NATIVE
    if (field_130->M_4060A0() == 1)
        return field_130->M_406170()->Get_409DF0();
    return g_61c5a8;
#else
    return 0;
#endif
}

// 0x436D20 — current task's 409E00 value, or the 0x61C5A8 default.
MATCH_FUNC(0x436D20)
float C_vt61E328::Get_436D20()
{
#ifndef MATCHED_NATIVE
    if (field_130->M_4060A0() == 1)
        return field_130->M_406170()->Get_409E00();
    return g_61c5a8;
#else
    return 0;
#endif
}

MATCH_FUNC(0x436D50)
void C_vt61E328::M_436D50(float a, float b, float c)
{
#ifndef MATCHED_NATIVE
    int ox = (int)x_38;
    int oy = (int)y_3c;
    SetLocation_48CF00(a, b, c);
    if (field_04 >= 0) {
        int nx = (int)x_38;
        int ny = (int)y_3c;
        if (nx != ox || ny != oy) {
            for (int i = 0; i < 9; i++) {
                S436D50Spr* sp = field_138[i];
                if (sp) {
                    sp->x_6 = nx;
                    sp->y_7 = ny;
                }
            }
        }
    }
#endif
}

MATCH_FUNC(0x436DD0)
char C_vt61E328::M_436DD0(T436DD0Player* p)
{
#ifndef MATCHED_NATIVE
    char v = p->vis_88->Get_5DDB50((int)x_38, (int)y_3c);
    if (v != 0xf && radius_160) {
        if (vis_15c & p->mask_124)
            return 0xf;
        if (p->mask_120 & vis_15c)
            return (char)0x80;
    }
    return v;
#else
    return 0;
#endif
}

MATCH_FUNC(0x436220)
void C_vt61E328::M_436220(int a, int b)
{
    Vat_180(a, 1.0f, b);
}
