// C_vt61D1D8 — unit action class 0x61D1D8 (action type 0xC; base: the
// 0x4095A0/0x409600 action in app/S409600). This TU carries the load-ctor
// wrapper 0x408ED0 and the five-argument ctor 0x408F00, moved out of
// app/free_app.cpp.
#include "Function.hpp"
#include "app/Tc4095A0.hpp"

// 0x408ED0 — three-argument constructor wrapper with type word 0xc.
extern char g_vt_61D1D8;
class Sc408ED0 {
public:
    int vtable_00;                // +0
    short type_04;                // +4
    Sc408ED0* Init_408ED0(int a1, int a2);
};
MATCH_FUNC(0x408ED0)
Sc408ED0* Sc408ED0::Init_408ED0(int a1, int a2)
{
    ((Tc4095A0*)this)->Other_4095A0(a1, a2, 1);
    *(void**)this = &g_vt_61D1D8;
    this->type_04 = 0xc;
    return this;
}

extern void __stdcall sub_409600(int a1, int a2);
// 0x408F00 — five-argument constructor wrapper with fields at +0x20..+0x30.
extern char g_vt_61D1D8f;
class Sc408F00 {
public:
    int vtable_00;                // +0
    short type_04;                // +4
    char pad_06[0x1a];
    int field_20;                 // +0x20
    int field_24;                 // +0x24
    int field_28;                 // +0x28
    char pad_2c[4];
    int field_30;                 // +0x30
    Sc408F00* Init_408F00(int a1, int a2, int a3, int a4, int a5);
};
MATCH_FUNC(0x408F00)
Sc408F00* Sc408F00::Init_408F00(int a1, int a2, int a3, int a4, int a5)
{
    sub_409600(a1, 1);
    this->field_30 = a2;
    *(void**)this = &g_vt_61D1D8f;
    this->type_04 = 0xc;
    this->field_20 = a3;
    this->field_24 = a4;
    this->field_28 = a5;
    return this;
}

class V61D1D8Unit {
public:
    char pad_00[0x40];
    int field_40;                 // +0x40
    float Dist_52B510(float x, float y, int a3);
    unsigned char Zone_52BDB0(int x, int y);
    int M_52BF20(int zone, float r);
};

// Type-0xC action slots (vtable 0x61D1D8): +0x1C start (0x408F40), +0x30
// set target point (0x4092B0), +0x34 move to (0x4092E0); slot +0x5C sets the
// action state.
class V61D1D8 {
public:
#define V4(n) virtual void v##n##_0(); virtual void v##n##_1(); virtual void v##n##_2(); virtual void v##n##_3();
    V4(0) V4(1) V4(2) V4(3) V4(4)
#undef V4
    virtual void v20(); virtual void v21(); virtual void v22();
    virtual void SetState(unsigned char st);    // +0x5C
    short type_04;                // +0x04
    char pad_06[2];
    V61D1D8Unit* unit_08;         // +0x08
    char pad_0c[0x1c - 0xc];
    int field_1c;                 // +0x1C
    float x_20;                   // +0x20
    float y_24;                   // +0x24
    float z_28;                   // +0x28
    void Start_408F40(char a1);
    int SetPoint_4092B0(int a1, float x, float y, float z);
    int MoveTo_4092E0(void* unit, float x, float y, float z);
};

// 0x408F40 — slot +0x1C: state 0xB when the point is valid (x, y >= 0), else 2.
MATCH_FUNC(0x408F40)
void V61D1D8::Start_408F40(char a1)
{
    if (a1) {
        if (x_20 >= 0.0f && y_24 >= 0.0f)
            SetState(0xb);
        else
            SetState(2);
    } else {
        SetState(2);
    }
}

// 0x408F90 — slot +0x5C set state: 4/11 queue a 0x44-byte move-to-point
// action (0x4073F0, radius 0.3) to the stored point on the +0x34 list, giving
// up with state 2; 2 restarts the actor's slot +0x40 with its master +0x18.
#ifndef MATCHED_NATIVE
class N408F90 {
public:
    N408F90(void* unit, float x, float y, float z, float r, int a6);   // 0x4073F0
    void SetByte_409E10(unsigned char v);
    char pad_00[0x44];
};
class L408F90 { public: void Clear_4058C0(); void Add_405F00(N408F90* a); };
struct M408F90 { char pad_00[0x18]; int field_18; };
class U408F90 {
public:
#define V4(n) virtual void v##n##_0(); virtual void v##n##_1(); virtual void v##n##_2(); virtual void v##n##_3();
    V4(0) V4(1) V4(2) V4(3)
#undef V4
    virtual void V_40(int v);                   // +0x40
    char pad_04[4];
    M408F90* master_08;           // +0x08
};
struct O408F90 { char pad_00[0x34]; int field_34; };
class V408F90 {
public:
#define V4(n) virtual void v##n##_0(); virtual void v##n##_1(); virtual void v##n##_2(); virtual void v##n##_3();
    V4(0) V4(1) V4(2) V4(3) V4(4)
#undef V4
    virtual void v20(); virtual void v21(); virtual void v22();
    virtual void SetState(unsigned char st);    // +0x5C
    char pad_04[4];
    U408F90* unit_08;             // +0x08
    unsigned char state_0c;       // +0x0C
    char pad_0d[0x20 - 0xd];
    float x_20;                   // +0x20
    float y_24;                   // +0x24
    float z_28;                   // +0x28
    char pad_2c[4];
    O408F90* obj_30;              // +0x30
    L408F90* list_34;             // +0x34
    void SetState_408F90(unsigned char st);
};
MATCH_FUNC(0x408F90)
void V408F90::SetState_408F90(unsigned char st)
{
    list_34->Clear_4058C0();
    state_0c = st;
    switch (st) {
    case 4:
    case 11: {
        N408F90* a;
        if (obj_30)
            a = new N408F90(unit_08, x_20, y_24, z_28, 0.3f, obj_30->field_34);
        else
            a = new N408F90(unit_08, x_20, y_24, z_28, 0.3f, unit_08->master_08->field_18);
        if (a == 0) {
            SetState(2);
            return;
        }
        list_34->Add_405F00(a);
        a->SetByte_409E10(1);
        return;
    }
    case 2:
        unit_08->V_40(unit_08->master_08->field_18);
        return;
    }
}
#endif

#ifndef MATCHED_NATIVE
// 0x4090D0 — slot: per-state update. 11/4 poll the +0x34 move list (done ->
// state 2 / 6), 6 checks the reached point (zone, terrain 1/0x16/0x17 or slot
// +0x60 with 0x52B840) and notifies the owner 0x206/0x207, 13 notifies 0x1F9.
#define V8(p, n) virtual void p##n##_0(); virtual void p##n##_1(); virtual void p##n##_2(); virtual void p##n##_3(); \
    virtual void p##n##_4(); virtual void p##n##_5(); virtual void p##n##_6(); virtual void p##n##_7();
class L4090D0 {
public:
    virtual void l0(); virtual void l1(); virtual void l2(); virtual void l3();
    virtual unsigned char Poll_10();      // +0x10
};
class Map4090D0 { public: char M_481740(int x, int y); };
struct W4090D0 { char pad_00[0x34]; Map4090D0* map_34; };
class O4090D0 {
public:
    V8(o, 0) V8(o, 1) V8(o, 2) V8(o, 3) V8(o, 4) V8(o, 5) V8(o, 6) V8(o, 7)
    virtual void o9_0(); virtual void o9_1(); virtual void o9_2(); virtual void o9_3();
    virtual void o9_4(); virtual void o9_5(); virtual void o9_6();
    virtual void Notify_11C(int a, int b, int msg, int c, int d, int e);   // +0x11C
    char pad_04[0x8c - 4];
    W4090D0* world_8c;            // +0x8C
};
struct G4090D0 { int field_0; int count_4; };
class U4090D0 {
public:
    V8(u, 0) V8(u, 1) V8(u, 2) V8(u, 3) V8(u, 4) V8(u, 5) V8(u, 6) V8(u, 7)
    V8(u, 8) V8(u, 9) V8(u, 10)
    virtual void ub_0(); virtual void ub_1(); virtual void ub_2(); virtual void ub_3();
    virtual void Notify_170(int a, int b, int msg, int c, int d, int e);   // +0x170
    int id_04;                    // +0x04
    char pad_08[4];
    O4090D0* owner_0c;            // +0x0C
    char pad_10[0x24 - 0x10];
    G4090D0* field_24;            // +0x24
    char M_52B840(int zone);
    int M_52BF20(int zone, float r);
};
#undef V8
class A4090D0 {
public:
    virtual void a0(); virtual void a1(); virtual void a2(); virtual void a3();
    virtual void a4(); virtual void a5(); virtual void a6(); virtual void a7();
    virtual void a8(); virtual void a9(); virtual void a10(); virtual void a11();
    virtual void a12(); virtual void a13(); virtual void a14(); virtual void a15();
    virtual void a16(); virtual void a17(); virtual void a18(); virtual void a19();
    virtual void a20(); virtual void a21(); virtual void a22();
    virtual void SetState(unsigned char st);    // +0x5C
    virtual int V_60();                         // +0x60
    char pad_04[4];
    U4090D0* unit_08;             // +0x08
    unsigned char state_0c;       // +0x0C
    char pad_0d[0x20 - 0xd];
    float x_20;                   // +0x20
    float y_24;                   // +0x24
    char pad_28[0x34 - 0x28];
    L4090D0* list_34;             // +0x34
    int M_409560();
    char Update_4090D0();
};
MATCH_FUNC(0x4090D0)
char A4090D0::Update_4090D0()
{
    switch (state_0c) {
    case 11: {
        unsigned char r = list_34->Poll_10();
        if (r > 0 && r <= 5)
            SetState(2);
        break;
    }
    case 4: {
        unsigned char r = list_34->Poll_10();
        if (r > 0 && r <= 5) {
            SetState(6);
            return 0;
        }
        break;
    }
    case 6: {
        int zone = M_409560();
        if (zone == -1 || unit_08->M_52BF20(zone, 2.0f)) {
            if (unit_08->field_24 && unit_08->field_24->count_4 > 0) {
                if (V_60()) {
                    if (unit_08->M_52B840(M_409560())) {
                        if (unit_08->field_24 && unit_08->field_24->count_4 > 0)
                            unit_08->owner_0c->Notify_11C(unit_08->id_04, unit_08->id_04, 0x206, 0x266, 0, 0);
                    } else
                        unit_08->owner_0c->Notify_11C(unit_08->id_04, unit_08->id_04, 0x207, 0x266, 0, 0);
                } else {
                    Map4090D0* map = unit_08->owner_0c->world_8c->map_34;
                    if (x_20 == -1.0f ||
                        (map->M_481740((int)x_20, (int)y_24) != 1 &&
                         map->M_481740((int)x_20, (int)y_24) != 0x16 &&
                         map->M_481740((int)x_20, (int)y_24) != 0x17))
                        unit_08->owner_0c->Notify_11C(unit_08->id_04, unit_08->id_04, 0x207, 0x266, 0, 0);
                }
            }
        } else
            unit_08->owner_0c->Notify_11C(unit_08->id_04, unit_08->id_04, 0x207, 0x266, 0, 0);
        SetState(2);
        return 0;
    }
    case 1:
        return 1;
    case 13:
        unit_08->Notify_170(unit_08->id_04, unit_08->id_04, 0x1f9, 0x266, 0, 0);
        SetState(2);
        return 3;
    }
    return 0;
}
#endif

// 0x4092B0 — slot +0x30: new target point, clear +0x1C, state 0xB.
MATCH_FUNC(0x4092B0)
int V61D1D8::SetPoint_4092B0(int a1, float x, float y, float z)
{
    x_20 = x;
    y_24 = y;
    field_1c = 0;
    z_28 = z;
    SetState(0xb);
    return 1;
}

// 0x4092E0 — slot +0x34: move to (x, y, z): state 6 when the point is within
// 2.0 and its zone passes the unit's 0x52BF20 test; else, for a valid point,
// state 4 (unit == the actor) or 0xB.
MATCH_FUNC(0x4092E0)
int V61D1D8::MoveTo_4092E0(void* unit, float x, float y, float z)
{
    field_1c = 1;
    int zone = unit_08->Zone_52BDB0((int)x, (int)y);
    float d = unit_08->Dist_52B510(x, y, unit_08->field_40);
    if (zone != -1 && unit_08->M_52BF20(zone, 2.0f) == 1 && d <= 2.0f) {
        x_20 = x;
        y_24 = y;
        z_28 = z;
        SetState(6);
        return 1;
    }
    if (x < 0.0 || y < 0.0)
        return 1;
    x_20 = x;
    y_24 = y;
    z_28 = z;
    if (unit != unit_08)
        SetState(0xb);
    else
        SetState(4);
    return 1;
}

#ifndef MATCHED_NATIVE
// 0x4093F0 — slot: is the target reached? (no-target object done; else any
// tile in the unit's footprint grown by 2.0 lies in the target zone, or with
// no zone is terrain 2 or 4).
struct MapT4093F0 {
    char pad_00[8];
    int w_08;                     // +0x08
    int h_0c;                     // +0x0C
    char M_481740(int x, int y);
};
struct W4093F0 { char pad_00[0x34]; MapT4093F0* map_34; };
struct O4093F0 { char pad_00[0x8c]; W4093F0* world_8c; };
struct M4093F0 { char pad_00[0x34]; float size_34; float size_38; };
class U4093F0 {
public:
    char pad_00[8];
    M4093F0* master_08;           // +0x08
    O4093F0* owner_0c;            // +0x0C
    char pad_10[0x38 - 0x10];
    float x_38;                   // +0x38
    float y_3c;                   // +0x3C
    unsigned char Zone_52BDB0(int x, int y);
};
struct T4093F0 { char pad_00[0xe]; short field_0e; };
class A4093F0 {
public:
    char pad_00[8];
    U4093F0* unit_08;             // +0x08
    char pad_0c[0x20 - 0xc];
    float x_20;                   // +0x20
    float y_24;                   // +0x24
    char pad_28[0x30 - 0x28];
    T4093F0* obj_30;              // +0x30
    int M_409560();
    int Reached_4093F0();
};
MATCH_FUNC(0x4093F0)
int A4093F0::Reached_4093F0()
{
    if (obj_30 && obj_30->field_0e == -1)
        return 1;
    U4093F0* u = unit_08;
    M4093F0* m = u->master_08;
    int x0 = (int)(u->x_38 - m->size_34 - 2.0f);
    int y0 = (int)(u->y_3c - m->size_38 - 2.0f);
    int x1 = (int)(m->size_34 + u->x_38 + 2.0f);
    int y1 = (int)(u->y_3c + m->size_38 + 2.0f);
    MapT4093F0* map = u->owner_0c->world_8c->map_34;
    if (x0 < 0)
        x0 = 0;
    if (x1 >= map->w_08)
        x1 = map->w_08 - 1;
    if (y0 < 0)
        y0 = 0;
    if (y1 >= map->h_0c)
        y1 = map->h_0c - 1;
    int zone = M_409560();
    if (x_20 != -1.0f)
        zone = unit_08->Zone_52BDB0((int)x_20, (int)y_24);
    for (int y = y0; y <= y1; y++) {
        for (int x = x0; x <= x1; x++) {
            if (zone != -1) {
                if (unit_08->Zone_52BDB0(x, y) == zone)
                    return 1;
            } else {
                if (map->M_481740(x, y) == 2)
                    return 1;
                if (map->M_481740(x, y) == 4)
                    return 1;
            }
        }
    }
    return 0;
}
#endif
