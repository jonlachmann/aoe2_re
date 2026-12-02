#include "C_vt627428.hpp"

extern float g_61C584;

MATCH_FUNC(0x52CB50)
int C_vt627428::Get_52CB50()
{
    return *(int*)((char*)this + 0x1a0);
}

MATCH_FUNC(0x52CB60)
int C_vt627428::Get_52CB60()
{
    return *(int*)((char*)this + 0x23c);
}

class App531120 {
public:
    virtual void v00(); virtual void v04(); virtual void v08(); virtual void v0c();
    virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1c();
    virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2c();
    virtual void v30(); virtual void v34(); virtual void v38(); virtual void v3c();
    virtual void Notify_40(int msg, int player, int a, int b, int c);
};
extern App531120* g_6645C4;

struct Res531120 {
    float f[0x148 / 4];
};
class Owner531120 {
public:
    int F_48F970();
    float M_5A5AD0(int id);
    char pad_00[0x9c];
    int id_9c;             // +9C
    char pad_a0[0xa8 - 0xa0];
    Res531120* res_a8;     // +A8
};

class Act531120 {
public:
    Act531120(void* unit, short id, int a, int b);
    char pad[0x50];
};

class Acts531120 {
public:
    virtual void v00(); virtual void v04(); virtual void v08(); virtual void v0c();
    virtual char State_10();
    char pad_04[4];
    int f8;                // +8
    void M_405F00(Act531120* a);
    void Hook_405FD0();
};

#define VS531120(n) virtual void vs_##n();
#define V16_531120(p) VS531120(p##0) VS531120(p##1) VS531120(p##2) VS531120(p##3) VS531120(p##4) VS531120(p##5) VS531120(p##6) VS531120(p##7) VS531120(p##8) VS531120(p##9) VS531120(p##a) VS531120(p##b) VS531120(p##c) VS531120(p##d) VS531120(p##e) VS531120(p##f)
// Slot 0xDB (+0x36C) of the 0x627428 vtable.
class Vt531120 {
public:
    V16_531120(0) V16_531120(1) V16_531120(2) V16_531120(3) V16_531120(4) V16_531120(5) V16_531120(6)
    V16_531120(7) V16_531120(8) V16_531120(9) V16_531120(a) V16_531120(b) V16_531120(c)
    VS531120(d0) VS531120(d1) VS531120(d2) VS531120(d3) VS531120(d4) VS531120(d5) VS531120(d6)
    VS531120(d7) VS531120(d8) VS531120(d9) VS531120(da)
    virtual int Vt_36c(short* a, short* b, short* c, int d, int e);
};


// 0x52F020 — thiscall forwarder to 0x533A60.
class T533A60 {
public:
    void Other_533A60(int a1);
};
class S52F020 {
public:
    void M_52F020(int a1);
};

// 0x532CC0 — thiscall forwarder to 0x537710.
class T537710 {
public:
    void Other_537710(int a1);
};
class S532CC0 {
public:
    void M_532CC0(int a1);
};

// Scalar deleting destructor wrappers.
extern int __cdecl sub_5F90B0(int a1);

class Td52cf70 {
public:
    void Other_52cf70();
};
class Sd52CB70 {
public:
    Sd52CB70* D_52CB70(int flags);
};
MATCH_FUNC(0x52CB70)
Sd52CB70* Sd52CB70::D_52CB70(int flags)
{
    ((Td52cf70*)this)->Other_52cf70();
    if (flags & 1)
        sub_5F90B0((int)this);
    return this;
}
MATCH_FUNC(0x52F020)
void S52F020::M_52F020(int a1)
{
    ((T533A60*)this)->Other_533A60(a1);
}
MATCH_FUNC(0x532CC0)
void S532CC0::M_532CC0(int a1)
{
    ((T537710*)this)->Other_537710(a1);
}

// Per-tick resource/garrison status check: raise or clear the 0x7c/0x7d
// notifications, or queue a 0x546850 action on the action list at +0x1E8.
MATCH_FUNC(0x531120)
void C_vt627428::M_531120()
{
    short a, c, b;
    if (!field_1E6 || !field_1E2)
        return;
    if (((Vt531120*)this)->Vt_36c(&a, &b, &c, 0, 0)) {
        if ((a == 0x66 && !owner_0C->F_48F970()) || a == 0x67 || a == 0x7b || a == 0x7c || a == 0x7d) {
            field_1ED = 1;
            return;
        }
    }
    field_1ED = 0;
    if (acts_1E8->f8 == 0) {
        float r = owner_0C->M_5A5AD0(*id_1DC);
        Res531120* res = owner_0C->res_a8;
        short mode;
        if (res->f[0x2c / 4] + res->f[0x144 / 4] + r > res->f[0x80 / 4])
            mode = 0x20;
        else if (res->f[0x10 / 4] - res->f[0x144 / 4] - r < g_61C584)
            mode = 4;
        else
            mode = -1;
        if (mode != -1) {
            if (owner_0C->F_48F970()) {
                M_531050();
                return;
            }
            if (field_1EE == mode)
                return;
            if (field_1EE != -1)
                g_6645C4->Notify_40(0x7d, owner_0C->id_9c, field_1EE, 0, 0);
            field_1EE = mode;
            g_6645C4->Notify_40(0x7c, owner_0C->id_9c, mode, 0, 0);
            return;
        }
        if (field_1EE != -1) {
            g_6645C4->Notify_40(0x7d, owner_0C->id_9c, field_1EE, 0, 0);
            field_1EE = -1;
        }
        Act531120* n = new Act531120(this, *id_1DC, -1, 0);
        if (n)
            acts_1E8->M_405F00(n);
    }
    char s = acts_1E8->State_10();
    if (s == 3 || s == 2 || s == 1) {
        acts_1E8->Hook_405FD0();
        M_530FA0();
    }
}

MATCH_FUNC(0x531B00)
int C_vt627428::Diff_531B00()
{
    if (field_24 == 0)
        return 0;
    return ((S531B00Node*)field_24)->field_4 - field_1F8;
}

MATCH_FUNC(0x531F00)
int C_vt627428::Get_531F00(int index)
{
    int* v2;
    if (index >= 0 && index < 4 && (v2 = this->table[index]) != 0)
        return *(int*)((char*)v2 + 4);
    else
        return -1;
}

MATCH_FUNC(0x535E70)
bool __stdcall C_vt627428::M_535E70(int id)
{
    if (id == 0x32 || id == 0x2d)
        return true;
    return false;
}

MATCH_FUNC(0x535E90)
char C_vt627428::Check_535E90(int a2)
{
    int* v2 = (int*)this->field_08;
    int v3 = *(__int16*)((char*)v2 + 22);
    char result;
    if (v3 != 9 && v3 != 10 && v3 != 58 || a2 == 4 ||
        *(unsigned char*)((char*)v2 + 4) == 60)
        result = 1;
    else
        result = 0;
    return result;
}

MATCH_FUNC(0x535EC0)
unsigned char C_vt627428::IsOther_535EC0()
{
    int v = ((S535EC0Sub*)field_08)->field_16;
    if (v == 0x15 || v == 2)
        return 0;
    return 1;
}

MATCH_FUNC(0x537D50)
int C_vt627428::Tick_537D50()
{
    ++field_1A0;
    return 1;
}

MATCH_FUNC(0x537D70)
int C_vt627428::Pop_537D70()
{
    if (field_1A0 < 1)
        return 0;
    --field_1A0;
    return 1;
}

MATCH_FUNC(0x537D90)
float C_vt627428::M_537D90()
{
    if (field_1A0 > 0)
        return g_61C584;
    return Sub_48E2D0();
}

MATCH_FUNC(0x530AC0)
void C_vt627428::M_530AC0()
{
    ((T537150*)this)->M_537150();
}
