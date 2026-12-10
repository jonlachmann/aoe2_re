#include "C_vt62A0C0.hpp"
#include "C_cluster_411D20.hpp"
#include <math.h>

#ifndef MATCHED_NATIVE
class C_vt62A0C0_584C90 : public C_cluster_411D20 {
public:
    C_vt62A0C0_584C90(int a, int b);
    virtual void vslot_00();
};

// 0x584C90 — C_vt62A0C0 constructor: 37-entry type table.
MATCH_FUNC(0x584C90)
C_vt62A0C0_584C90::C_vt62A0C0_584C90(int a, int b) : C_cluster_411D20(a, b)
{
    count_164 = 0x25;
    types_160 = new int[0x25];
    if (types_160) {
        types_160[0] = 3;
        types_160[1] = 7;
        types_160[2] = 8;
        types_160[3] = 9;
        types_160[4] = 0xa;
        types_160[5] = 0xf;
        types_160[6] = 0x11;
        types_160[7] = 0x12;
        types_160[8] = 0x20;
        types_160[9] = 0x21;
        types_160[10] = 0x1b;
        types_160[11] = 0x31;
        types_160[12] = 0x27;
        types_160[13] = 0x34;
        types_160[14] = 0x3a;
        types_160[15] = 0;
        types_160[16] = 4;
        types_160[17] = 0x1a;
        types_160[18] = 0x18;
        types_160[19] = 6;
        types_160[20] = 0x23;
        types_160[21] = 0x19;
        types_160[22] = 0xc;
        types_160[23] = 0x17;
        types_160[24] = 0x24;
        types_160[25] = 0x1c;
        types_160[26] = 0x16;
        types_160[27] = 0x2c;
        types_160[28] = 0x2e;
        types_160[29] = 0x2d;
        types_160[30] = 0x2f;
        types_160[31] = 0x32;
        types_160[32] = 0x34;
        types_160[33] = 0x37;
        types_160[34] = 0x38;
        types_160[35] = 0x39;
        types_160[36] = 0x13;
    }
    f169 = 0;
}
#endif


// 0x584EF0 — slot 9: unit classes this expert handles (7-10, 0xF, 0x20).
MATCH_FUNC(0x584EF0)
int C_vt62A0C0::Handles_584EF0(int cls)
{
    if (cls == 7 || cls == 9 || cls == 0xa || cls == 0xf || cls == 8 || cls == 0x20)
        return 1;
    return 0;
}

// 0x584F20 — slot 22: order object id; classes 9/0xA/0xF through slot 24,
// the rest through the base 0x4157E0.
struct Type584F20 { char pad_00[0x16]; short f16; };
struct Obj584F20 {
    char pad_00[8];
    Type584F20* type_8;           // +0x08
    char pad_0c[0x38 - 0xc];
    float x_38, y_3c, z_40;       // +0x38
};
struct Tbl584F20 { Obj584F20* Find_5EA420(int id); };
struct Info584F20 { char pad_00[0x8c]; Tbl584F20* table_8c; };
struct Unit584F20 {
    char pad_00[0xc];
    Info584F20* info_c;           // +0x0C
    int M_537DE0(int id, int a2);
};
MATCH_FUNC(0x584F20)
int C_vt62A0C0::Order_584F20(int id, int a2)
{
#ifndef MATCHED_NATIVE
    Obj584F20* o = unit_04->info_c->table_8c->Find_5EA420(id);
    if (!o)
        return 0;
    int c = o->type_8->f16;
    if (c == 9 || c == 0xa || c == 0xf)
        return slot_24(id, a2);
    return Base_4157E0(id, a2);
#else
    return 0;
#endif
}

MATCH_FUNC(0x584F80)
int __stdcall C_vt62A0C0::M_584F80(char* p)
{
    if (p == 0)
        return 0;
    char* o = *(char**)(p + 8);
    short id = *(short*)(o + 0x16);
    if (id == 1 || id == 0x2a)
        return 0;
    return 1;
}

// 0x584FB0 — slot 10: unit types this expert handles (0x2C1, 0x2C5, 0x2C9).
MATCH_FUNC(0x584FB0)
int C_vt62A0C0::HandlesType_584FB0(int type)
{
    if (type == 0x2c1 || type == 0x2c5 || type == 0x2c9)
        return 1;
    return 0;
}

// 0x584FE0 — slot 47: group of a unit class, -1 if none.
MATCH_FUNC(0x584FE0)
int C_vt62A0C0::Group_584FE0(int cls)
{
    switch (cls) {
    case 7:
        return 1;
    case 0x20:
        return 4;
    case 8:
        return 3;
    case 0xf:
        return 0;
    case 5: case 0x1f: case 0x21:
        return 2;
    }
    return -1;
}

MATCH_FUNC(0x589AE0)
int C_vt62A0C0::M_589AE0(int unused)
{
    (void)unused;
    return 5;
}

void __cdecl sub_4BE980(int fd, char* buf, int n);

// 0x4C-byte record (ctor 0x589AF0, load 0x589B70).
class T589B70Rec {
public:
    short kind_00;                // +0x00
    short field_02;               // +0x02
    char field_04;                // +0x04
    char pad_05;
    short field_06;               // +0x06
    short field_08;               // +0x08
    short field_0a;               // +0x0A
    char field_0c;                // +0x0C
    char field_0d;                // +0x0D
    short field_0e;               // +0x0E
    char field_10;                // +0x10
    char field_11;                // +0x11
    char field_12;                // +0x12
    char pad_13;
    short field_14;               // +0x14
    short field_16;               // +0x16
    short field_18;               // +0x18
    short field_1a;               // +0x1A
    int field_1c;                 // +0x1C
    int field_20;                 // +0x20
    int field_24;                 // +0x24
    char field_28;                // +0x28
    char pad_29[3];
    int field_2c;                 // +0x2C
    short field_30;               // +0x30
    short field_32;               // +0x32
    void* ref_34;                 // +0x34
    void* ref_38;                 // +0x38
    void* ref_3c;                 // +0x3C
    void* ref_40;                 // +0x40
    void* ref_44;                 // +0x44
    void* ref_48;                 // +0x48

    T589B70Rec* Init_589AF0(short id);
    void Load_589B70(int fd, void** tab_a, void** tab_b);
    void LoadText_589D90(void* f, void** tab_a, void** tab_b);
    void Save_589F20(int fd);
};

extern int __cdecl fscanf_5FE1FC(void* f, const char* fmt, ...);
void __cdecl sub_4BEBD0(int fd, void* buf, int n);

// 0x589AF0 — record constructor: kind 1, id, everything else cleared (-1 ids).
MATCH_FUNC(0x589AF0)
T589B70Rec* T589B70Rec::Init_589AF0(short id)
{
    field_02 = id;
    kind_00 = 1;
    field_04 = 0;
    field_06 = 0;
    field_08 = 0;
    field_0a = 0;
    field_0e = -1;
    field_14 = -1;
    field_16 = -1;
    field_18 = -1;
    field_1a = -1;
    field_1c = 0;
    field_20 = 0;
    field_24 = 0;
    field_28 = 0;
    field_2c = 0;
    field_0c = 0;
    field_0d = 0;
    field_30 = 0;
    field_32 = 0;
    field_10 = 0;
    field_11 = 0;
    field_12 = 0;
    ref_34 = 0;
    ref_38 = 0;
    ref_3c = 0;
    ref_40 = 0;
    ref_44 = 0;
    ref_48 = 0;
    return this;
}

// 0x589B70 — read the record from the cached file fd field by field (0x4BE980),
// then six short ids resolved through tab_a (+0x34..+0x40) and tab_b
// (+0x44, +0x48); id -1 gives null. The record has no vtable: it is the
// 0x4C-byte entry next to C_vt62A0C0 (ctor 0x589AF0), not that class.
MATCH_FUNC(0x589B70)
void T589B70Rec::Load_589B70(int fd, void** tab_a, void** tab_b)
{
    short id;
    sub_4BE980(fd, (char*)&field_02, 2);
    sub_4BE980(fd, (char*)&field_04, 1);
    sub_4BE980(fd, (char*)&field_06, 2);
    sub_4BE980(fd, (char*)&field_08, 2);
    sub_4BE980(fd, (char*)&field_0a, 2);
    sub_4BE980(fd, (char*)&field_0e, 2);
    sub_4BE980(fd, (char*)&field_14, 2);
    sub_4BE980(fd, (char*)&field_16, 2);
    sub_4BE980(fd, (char*)&field_18, 2);
    sub_4BE980(fd, (char*)&field_1a, 2);
    sub_4BE980(fd, (char*)&field_1c, 4);
    sub_4BE980(fd, (char*)&field_20, 4);
    sub_4BE980(fd, (char*)&field_24, 4);
    sub_4BE980(fd, (char*)&field_28, 1);
    sub_4BE980(fd, (char*)&field_2c, 4);
    sub_4BE980(fd, (char*)&field_0c, 1);
    sub_4BE980(fd, (char*)&field_0d, 1);
    sub_4BE980(fd, (char*)&field_30, 2);
    sub_4BE980(fd, (char*)&field_32, 2);
    sub_4BE980(fd, (char*)&field_10, 1);
    sub_4BE980(fd, (char*)&field_11, 1);
    sub_4BE980(fd, (char*)&field_12, 1);
    sub_4BE980(fd, (char*)&id, 2);
    ref_34 = (id == -1) ? 0 : tab_a[id];
    sub_4BE980(fd, (char*)&id, 2);
    ref_38 = (id == -1) ? 0 : tab_a[id];
    sub_4BE980(fd, (char*)&id, 2);
    ref_3c = (id == -1) ? 0 : tab_a[id];
    sub_4BE980(fd, (char*)&id, 2);
    ref_40 = (id == -1) ? 0 : tab_a[id];
    sub_4BE980(fd, (char*)&id, 2);
    ref_44 = (id == -1) ? 0 : tab_b[id];
    sub_4BE980(fd, (char*)&id, 2);
    ref_48 = (id == -1) ? 0 : tab_b[id];
}

// 0x589D90 — text form of 0x589B70: one fscanf line ("%hd ... %f ...", 28
// fields; byte fields go through short temps), then the six ids resolved.
MATCH_FUNC(0x589D90)
void T589B70Rec::LoadText_589D90(void* f, void** tab_a, void** tab_b)
{
    short b04, b0c, b0d, b28, b10, b11, b12;
    short i0, i1, i2, i3, i4, i5;
    fscanf_5FE1FC(f, "%hd %hd %hd %hd %hd %hd %hd %hd %hd %hd %f %f %f %hd %f %hd %hd %hd %hd %hd %hd %hd %hd %hd %hd %hd %hd %hd",
        &field_02, &b04, &field_06, &field_08,
        &field_0a, &field_0e, &field_14, &field_16, &field_18, &field_1a,
        &field_1c, &field_20, &field_24, &b28, &field_2c, &b0c, &b0d,
        &field_30, &field_32, &b10, &b11, &b12,
        &i0, &i1, &i2, &i3, &i4, &i5);
    field_04 = (char)b04;
    field_0c = (char)b0c;
    field_0d = (char)b0d;
    field_28 = (char)b28;
    field_10 = (char)b10;
    field_11 = (char)b11;
    field_12 = (char)b12;
    ref_34 = (i0 == -1) ? 0 : tab_a[i0];
    ref_38 = (i1 == -1) ? 0 : tab_a[i1];
    ref_3c = (i2 == -1) ? 0 : tab_a[i2];
    ref_40 = (i3 == -1) ? 0 : tab_a[i3];
    ref_44 = (i4 == -1) ? 0 : tab_b[i4];
    ref_48 = (i5 == -1) ? 0 : tab_b[i5];
}

// 0x589F20 — write the record (0x4BEBD0) field by field in load order, then
// the six refs as ids (+0x72 on the first four, +0x0C on the last two; -1 = null).
MATCH_FUNC(0x589F20)
void T589B70Rec::Save_589F20(int fd)
{
    short id;
    sub_4BEBD0(fd, &kind_00, 2);
    sub_4BEBD0(fd, &field_02, 2);
    sub_4BEBD0(fd, &field_04, 1);
    sub_4BEBD0(fd, &field_06, 2);
    sub_4BEBD0(fd, &field_08, 2);
    sub_4BEBD0(fd, &field_0a, 2);
    sub_4BEBD0(fd, &field_0e, 2);
    sub_4BEBD0(fd, &field_14, 2);
    sub_4BEBD0(fd, &field_16, 2);
    sub_4BEBD0(fd, &field_18, 2);
    sub_4BEBD0(fd, &field_1a, 2);
    sub_4BEBD0(fd, &field_1c, 4);
    sub_4BEBD0(fd, &field_20, 4);
    sub_4BEBD0(fd, &field_24, 4);
    sub_4BEBD0(fd, &field_28, 1);
    sub_4BEBD0(fd, &field_2c, 4);
    sub_4BEBD0(fd, &field_0c, 1);
    sub_4BEBD0(fd, &field_0d, 1);
    sub_4BEBD0(fd, &field_30, 2);
    sub_4BEBD0(fd, &field_32, 2);
    sub_4BEBD0(fd, &field_10, 1);
    sub_4BEBD0(fd, &field_11, 1);
    sub_4BEBD0(fd, &field_12, 1);
    id = (ref_34 == 0) ? -1 : *(short*)((char*)ref_34 + 0x72);
    sub_4BEBD0(fd, &id, 2);
    id = (ref_38 == 0) ? -1 : *(short*)((char*)ref_38 + 0x72);
    sub_4BEBD0(fd, &id, 2);
    id = (ref_3c == 0) ? -1 : *(short*)((char*)ref_3c + 0x72);
    sub_4BEBD0(fd, &id, 2);
    id = (ref_40 == 0) ? -1 : *(short*)((char*)ref_40 + 0x72);
    sub_4BEBD0(fd, &id, 2);
    id = (ref_44 == 0) ? -1 : *(short*)((char*)ref_44 + 0xc);
    sub_4BEBD0(fd, &id, 2);
    id = (ref_48 == 0) ? -1 : *(short*)((char*)ref_48 + 0xc);
    sub_4BEBD0(fd, &id, 2);
}

// 0x585BB0 — slot 57: take over object id (unless the 0x278 task is already
// set and a2 is 0): when the unit accepts it (0x537DE0), switch to task 0x278
// and record the object's class and position (or -1 / origin if it is gone).
MATCH_FUNC(0x585BB0)
int C_vt62A0C0::Take_585BB0(int id, int a2)
{
#ifndef MATCHED_NATIVE
    if ((a2 != 0 || task_30 != 0x278) && unit_04->M_537DE0(id, a2) == 1) {
        Obj584F20* o = unit_04->info_c->table_8c->Find_5EA420(id);
        SetTask_412BF0(0x278);
        if (!o)
            Note_416DA0(id, -1, 0.0f, 0.0f, 0.0f);
        else
            Note_416DA0(id, o->type_8->f16, o->x_38, o->y_3c, o->z_40);
        return 1;
    }
#endif
    return 0;
}

// 0x585C50 — slot 58: with no task yet (or a forced a), board the nearest
// transport within 10 (class 0x6D, then 0x34) that has room: unit +0x180 =
// 0x2D and order it in (+0x308); otherwise the base 0x416610.
#ifndef MATCHED_NATIVE
class T585C50Unit;
class T585C50Objs {
public:
    T585C50Unit* Find_49A920(int type, float x, float y, int a, int b, void* self);
    T585C50Unit* Find_49AAD0(int type, float x, float y, int a, int b, void* self);
};
struct T585C50Owner {
    char pad_00[0x78];
    T585C50Objs* objs_78;         // +0x78
    char pad_7c[0x9c - 0x7c];
    int id_9c;                    // +0x9C
    int M_48F970();
};
struct T585C50Type { char pad_00[0x30]; unsigned char cap_30; };
struct T585C50Load { int f0; int count_4; };
// local view kept: the expert's unit (+0x04) is only modelled as Unit584F20, which has no
// vptr; this call needs the +0x308 order slot and the transport fields.
class T585C50Unit {
public:
#define S585C50(n) virtual void s##n();
#define S585C50x8(n) S585C50(n##0) S585C50(n##1) S585C50(n##2) S585C50(n##3) S585C50(n##4) \
    S585C50(n##5) S585C50(n##6) S585C50(n##7)
    S585C50x8(a) S585C50x8(b) S585C50x8(c) S585C50x8(d) S585C50x8(e) S585C50x8(f) S585C50x8(g)
    S585C50x8(h) S585C50x8(i) S585C50x8(j) S585C50x8(k) S585C50x8(l) S585C50x8(m) S585C50x8(n)
    S585C50x8(o) S585C50x8(p) S585C50x8(q) S585C50x8(r) S585C50x8(s) S585C50x8(t) S585C50x8(u)
    S585C50x8(v) S585C50x8(w) S585C50x8(x) S585C50(y0) S585C50(y1)
#undef S585C50x8
#undef S585C50
    virtual void Order_308(void* t, float x, float y, float z, int a, int b);   // +0x308
    char pad_04[4];
    T585C50Type* type_8;          // +0x08
    T585C50Owner* owner_c;        // +0x0C
    char pad_10[0x24 - 0x10];
    T585C50Load* load_24;         // +0x24
    char pad_28[0x38 - 0x28];
    float x_38, y_3c, z_40;       // +0x38
    char pad_44[0x180 - 0x44];
    int f180;                     // +0x180
};
#endif
MATCH_FUNC(0x585C50)
int C_vt62A0C0::Board_585C50(int a)
{
#ifndef MATCHED_NATIVE
    if (((T585C50Unit*)unit_04)->owner_c->M_48F970()) {
        if ((f169 == 2 || f169 == 3) && ((T585C50Unit*)unit_04)->owner_c->id_9c != 0)
            return 0;
        if (a == 0 && task_30 != -1)
            return 0;
        float best = 10.0f;
        T585C50Unit* pick = 0;
        T585C50Unit* o = ((T585C50Unit*)unit_04)->owner_c->objs_78->Find_49A920(
            0x6d, ((T585C50Unit*)unit_04)->x_38, ((T585C50Unit*)unit_04)->y_3c, 1, 2, unit_04);
        if (o) {
            float dx = o->x_38 - ((T585C50Unit*)unit_04)->x_38;
            float dy = o->y_3c - ((T585C50Unit*)unit_04)->y_3c;
            float d = (float)sqrt(dy * dy + dx * dx);
            if (d < 10.0f) {
                best = d;
                pick = o;
            }
        }
        o = ((T585C50Unit*)unit_04)->owner_c->objs_78->Find_49AAD0(
            0x34, ((T585C50Unit*)unit_04)->x_38, ((T585C50Unit*)unit_04)->y_3c, 1, 2, unit_04);
        if (o) {
            float dx = o->x_38 - ((T585C50Unit*)unit_04)->x_38;
            float dy = o->y_3c - ((T585C50Unit*)unit_04)->y_3c;
            float d = (float)sqrt(dy * dy + dx * dx);
            if (d < best)
                pick = o;
        }
        int load = (pick && pick->load_24) ? pick->load_24->count_4 : 0;
        if (pick && pick->type_8->cap_30 > load) {
            ((T585C50Unit*)unit_04)->f180 = 0x2d;
            ((T585C50Unit*)unit_04)->Order_308(pick, pick->x_38, pick->y_3c, pick->z_40, 1, 3);
            return 1;
        }
    }
#endif
    return Base_416610(a, -1);
}

MATCH_FUNC(0x585DC0)
int C_vt62A0C0::M_585DC0()
{
    if (*(int*)((char*)this + 0x28) == 0x2bc &&
        *(int*)((char*)this + 0x34) == -1)
        slot_21(0);
    return 9;
}
