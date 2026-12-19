#include "C_vt62B750.hpp"
#include "ui/C_vt622368.hpp"
#include "engine-late/C_vt62D238.hpp"

// The +0x1C5C list (C_vt621EC8, ui/C_vt621EC8.cpp): short count at +0x08.
class T62B750List {
public:
    char pad_00[4];
    void* field_04;               // +0x04
    short count_8;                // +0x08
    char pad_a[2];
    void* field_c;                // +0x0C
    T62B750List();                // 0x499CA0
    void D_499CC0();              // list destructor 0x499CC0
    void* AddHead_499D90(S622368Ent* data);
    void Remove_499DD0(S622368Ent* data, void* node);
    void MoveAfter_49A0E0(S622368Ent* data, int index);
};
extern "C" int __cdecl rand(void);
extern int g_62B570;
extern void* __cdecl sub_5F8F60(int n);

// 0x5A4350 — vtable-0x62B750 constructor: the C_vt62B5A0 base ctor with ten
// args, then the +0x1C34 tail (five 0x10-byte list records, timing fields,
// the 18-float -1 table and two -1 sentinels).
class B5A4350 {
public:
    char pad_00[0x1C34];
    B5A4350(int a1, int a2, int a3, int a4, int a5, int a6,
            int a7, int a8, int a9, int a10);
    ~B5A4350();                   // gives the ctor its EH unwind frame
};
struct R5A4350 {
    T62B750List* list_0;          // +0x00
    float one_4;                  // +0x04
    int zero_8;                   // +0x08
    int lim_c;                    // +0x0C
};
class C_vt62B750_5A4350 : public B5A4350 {
public:
    float time_1C34;              // +0x1C34
    int field_1C38;               // +0x1C38 0x3B
    R5A4350 recs_1C3C[5];         // +0x1C3C..+0x1C8C
    unsigned char b_1C8C;         // +0x1C8C
    int field_1C90;               // +0x1C90 0
    int field_1C94;               // +0x1C94 1000
    int field_1C98;               // +0x1C98 random timing
    int field_1C9C;               // +0x1C9C g_62B570
    float arr_1CA0[18];           // +0x1CA0..+0x1CE8 all -1.0f
    int field_1CE8;               // +0x1CE8 0
    char pad_1CEC[0x1D14 - 0x1CEC];
    int field_1D14;               // +0x1D14 -1
    char pad_1D18[0x1EAC - 0x1D18];
    int field_1EAC;               // +0x1EAC -1
    C_vt62B750_5A4350(int a1, int a2, int a3, int a4, int a5);
};

// 0x5A44B0 — class destructor: loop the five 0x10-byte list records from
// +0x1C3C, destroy (0x499CC0) and free each list, then the base dtor 0x59CBE0.
class S5A44B0Base {
public:
    virtual void Vt_00();          // polymorphic by +0; dtor stays non-virtual
    ~S5A44B0Base();               // non-virtual base dtor call (masked)
    char pad_04[0x1C34 - 4];
};
class C_vt62B750_5A44B0 : public S5A44B0Base {
public:
    float time_1C34;              // +0x1C34
    int field_1C38;               // +0x1C38
    R5A4350 recs_1C3C[5];         // +0x1C3C..+0x1C8C
    ~C_vt62B750_5A44B0();
};


// 0x5A40D0 — vtable-0x62B750 load constructor: the C_vt62B5A0 load ctor
// (0x59BC60), then the +0x1C34 tail read field by field, gated by the data
// file version g_6611fc (<= 9.07: two dropped dwords and zeroed records;
// >= 9.97: timing block and the -1 table; > 9.98: the +0x1CE8.. block).
class B5A40D0 {
public:
    char pad_00[0xa0];
    unsigned char b_a0;           // +0xA0
    char pad_a1[0x1C34 - 0xa1];
    B5A40D0(int fd, int a2, int a3);   // 0x59BC60
    ~B5A40D0();                   // gives the ctor its EH unwind frame
};
class C_vt62B750_5A40D0 : public B5A40D0 {
public:
    float time_1C34;              // +0x1C34
    int field_1C38;               // +0x1C38
    R5A4350 recs_1C3C[5];         // +0x1C3C..+0x1C8C
    unsigned char b_1C8C;         // +0x1C8C
    int field_1C90;               // +0x1C90
    int field_1C94;               // +0x1C94
    int field_1C98;               // +0x1C98
    int field_1C9C;               // +0x1C9C
    float arr_1CA0[9];            // +0x1CA0
    float arr_1CC4[9];            // +0x1CC4
    int field_1CE8;               // +0x1CE8
    char buf_1CEC[0x28];          // +0x1CEC
    int field_1D14;               // +0x1D14
    int field_1D18;               // +0x1D18
    char buf_1D1C[0xc8];          // +0x1D1C
    char pad_1DE4[0x1EAC - 0x1DE4];
    int field_1EAC;               // +0x1EAC
    char buf_1EB0[0x28];          // +0x1EB0
    C_vt62B750_5A40D0(int fd, int a2, int a3);
};
extern float g_6611fc;            // data file version
extern void __cdecl sub_4BE980(int fd, void* p, int n);   // read
MATCH_FUNC(0x5A40D0)
C_vt62B750_5A40D0::C_vt62B750_5A40D0(int fd, int a2, int a3)
    : B5A40D0(fd, a2, a3)
{
    *(int*)this = 0x62B750;
    b_a0 = 2;
    b_1C8C = 0;
    sub_4BE980(fd, &time_1C34, 4);
    sub_4BE980(fd, &field_1C38, 4);
    if (g_6611fc <= 9.07f) {
        sub_4BE980(fd, &a2, 4);
        sub_4BE980(fd, &a2, 4);
    }
    for (int i = 0; i < 5; i++) {
        recs_1C3C[i].list_0 = new T62B750List();
        if (g_6611fc > 9.07f) {
            sub_4BE980(fd, &recs_1C3C[i].one_4, 4);
            sub_4BE980(fd, &recs_1C3C[i].zero_8, 4);
            sub_4BE980(fd, &recs_1C3C[i].lim_c, 4);
        } else {
            recs_1C3C[i].one_4 = 0.0f;
            recs_1C3C[i].lim_c = 0;
        }
    }
    if (g_6611fc >= 9.97f) {
        sub_4BE980(fd, &field_1C90, 4);
        sub_4BE980(fd, &field_1C94, 4);
        sub_4BE980(fd, &field_1C98, 4);
        sub_4BE980(fd, &field_1C9C, 4);
        sub_4BE980(fd, arr_1CA0, 0x24);
        sub_4BE980(fd, arr_1CC4, 0x24);
        field_1CE8 = 0;
        field_1D14 = -1;
        field_1EAC = -1;
    }
    if (g_6611fc > 9.98f) {
        sub_4BE980(fd, &field_1CE8, 4);
        sub_4BE980(fd, buf_1CEC, 0x28);
        sub_4BE980(fd, &field_1D14, 4);
        sub_4BE980(fd, &field_1D18, 4);
        sub_4BE980(fd, buf_1D1C, 0xc8);
        sub_4BE980(fd, &field_1EAC, 4);
        sub_4BE980(fd, buf_1EB0, 0x28);
    }
}

// Scalar deleting destructor wrappers.
extern void __cdecl sub_5F90B0(void* p);

class Td5a44b0 {
public:
    void Other_5a44b0();
};
MATCH_FUNC(0x5A4330)
C_vt62B750* C_vt62B750::D_5A4330(int flags)
{
    ((Td5a44b0*)this)->Other_5a44b0();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

// 0x5A4350 — vtable-0x62B750 constructor. The body follows the lifted stores:
// literal vtable, byte +0xA0 = 2, then five 0x10-byte list records each
// {new C_vt621EC8 list, 1.0f, 0, 100}, then +0x1C90..+0x1C9C timing/global,
// the 18-float -1 table from +0x1CA0, and the two +0x1D14/+0x1EAC sentinels.
MATCH_FUNC(0x5A4350)
C_vt62B750_5A4350::C_vt62B750_5A4350(int a1, int a2, int a3, int a4, int a5)
    : B5A4350(a1, a2, a3, a4, a5, 0, 1, 0, 0, 0)
{
    *(int*)this = 0x62B750;
    *(unsigned char*)((char*)this + 0xa0) = 2;
    b_1C8C = 0;
    time_1C34 = 0.0f;
    field_1C38 = 0x3b;
    for (int i = 0; i < 5; i++)
    {
        T62B750List* l = new T62B750List();
        recs_1C3C[i].list_0 = l;
        recs_1C3C[i].one_4 = 1.0f;
        recs_1C3C[i].zero_8 = 0;
        recs_1C3C[i].lim_c = 100;
    }
    field_1C90 = 0;
    field_1C94 = 1000;
    field_1C98 = (rand() * 360 / 32767 + 0x528) * 1000;
    field_1C9C = g_62B570;
    float* p = (float*)((char*)this + 0x1cc4);
    int n = 9;
    do
    {
        *(p - 9) = -1.0f;
        *p = -1.0f;
        p++;
        n--;
    } while (n);
    field_1D14 = -1;
    field_1EAC = -1;
    field_1CE8 = 0;
}

// 0x5A44B0 — class destructor: destroy/free the five list slots, base dtor.
MATCH_FUNC(0x5A44B0)
C_vt62B750_5A44B0::~C_vt62B750_5A44B0()
{
    R5A4350* r = recs_1C3C;
    int n = 5;
    do
    {
        T62B750List* l = r->list_0;
        if (l != 0)
        {
            l->D_499CC0();
            sub_5F90B0(l);
        }
        r = (R5A4350*)((char*)r + 0x10);
        n--;
    } while (n);
}

// 0x5A4530 — save: the C_vt62B5A0 save (0x59CE70), then the +0x1C34 tail
// in the layout the 0x5A40D0 load constructor reads back.
extern void __cdecl sub_4BEBD0(int fd, void* buf, int n);   // write
MATCH_FUNC(0x5A4530)
void C_vt62B750::Save_5A4530(int fd)
{
    Save_59CE70(fd);
    sub_4BEBD0(fd, &time_1C34, 4);
    sub_4BEBD0(fd, &field_1C38, 4);
    for (int i = 0; i < 5; i++) {
        sub_4BEBD0(fd, (char*)this + 0x1c40 + i * 0x10, 4);
        sub_4BEBD0(fd, (char*)this + 0x1c44 + i * 0x10, 4);
        sub_4BEBD0(fd, (char*)this + 0x1c48 + i * 0x10, 4);
    }
    if (g_6611fc >= 9.97f) {
        sub_4BEBD0(fd, &field_1C90, 4);
        sub_4BEBD0(fd, &field_1C94, 4);
        sub_4BEBD0(fd, &field_1C98, 4);
        sub_4BEBD0(fd, &field_1C9C, 4);
        sub_4BEBD0(fd, arr_1CA0, 0x24);
        sub_4BEBD0(fd, arr_1CC4, 0x24);
    }
    if (g_6611fc > 9.98f) {
        sub_4BEBD0(fd, &field_1CE8, 4);
        sub_4BEBD0(fd, buf_1CEC, 0x28);
        sub_4BEBD0(fd, &field_1D14, 4);
        sub_4BEBD0(fd, &field_1D18, 4);
        sub_4BEBD0(fd, buf_1D1C, 0xc8);
        sub_4BEBD0(fd, &field_1EAC, 4);
        sub_4BEBD0(fd, buf_1EB0, 0x28);
    }
}

// 0x5A46A0 — accumulate the world's frame seconds (+0x1C34), then the
// player's update (0x4AC440).
MATCH_FUNC(0x5A46A0)
void C_vt62B750::Update_5A46A0()
{
    time_1C34 = ((C_vt62D238*)world_8c)->delta_sec_a8 + time_1C34;
    ((C_vt622368*)this)->C_vt622368::M_4AC440();
}

// 0x5A46C0 — clear five consecutive (offset pair) dwords from 0x1C40 through
// 0x1C58 and return the first dword past the cleared tail (0x1C5C).
MATCH_FUNC(0x5A46C0)
int* C_vt62B750::ClearTail_5A46C0()
{
    int* result = (int*)this + 1810;
    int v2 = 5;
    do {
        *(result - 2) = 0;
        *result = 0;
        result += 4;
        --v2;
    } while (v2);
    return result;
}

// 0x5A46E0 — object added: a type-0x7E object goes on the +0x1C5C list at a
// random position, then the base handler (0x5A0F60).
MATCH_FUNC(0x5A46E0)
void C_vt62B750::Added_5A46E0(S622368Ent* e, int a2, int a3)
{
    if (e->rec_8->id_10 == 0x7e) {
        list_1C5C->AddHead_499D90(e);
        list_1C5C->MoveAfter_49A0E0(e, rand() * (list_1C5C->count_8 - 1) / 0x7fff);
    }
    AddObject_5A0F60(e, a2, a3);
}

// 0x5A4750 — object removed: drop a type-0x7E object from the +0x1C5C list,
// then the base handler (0x5A1020).
MATCH_FUNC(0x5A4750)
void C_vt62B750::Removed_5A4750(S622368Ent* e, int a2, int a3, int a4)
{
    if (e->rec_8->id_10 == 0x7e)
        list_1C5C->Remove_499DD0(e, 0);
    Remove_5A1020((TB5Obj*)e, a2, a3, a4);
}
