#include "C_vt622368.hpp"

MATCH_FUNC(0x4AA5D0)
void C_vt622368::M_4AA5D0(int a, int b, int c)
{
    (void)a; (void)b; (void)c;
}


// 0x4ADF40 — reset four trailing short slots to -1.
class S4ADF40 {
public:
    char pad_00[202*2];
    __int16 field_194;            // self[202], word stride
    __int16 field_196;            // self[203]
    __int16 field_198;            // self[204]
    __int16 field_19a;            // self[205]

    int Reset_4ADF40();
};

// 0x49ADC0 — pass the dword at +0 to the CRT-backed helper.
extern int __cdecl sub_5F90B0(int a1);

// 0x4AB240 — increment the dword at +0x10.
class S4AB240 {
public:
    char pad_00[0x10];
    int count_10;

    void Inc_4AB240();
};

// 0x4AE910 — forward 1 through the object at +0x88.
class T5DDB90 {
public:
    int Other_5DDB90(int a1);
};
class S4AE910 {
public:
    char pad_00[0x88];
    T5DDB90* field_88;

    int M_4AE910();
};

class Td4aab20 {
public:
    void Other_4aab20();
};
class Sd4AA5E0 {
public:
    Sd4AA5E0* D_4AA5E0(int flags);
};
MATCH_FUNC(0x4AA5E0)
Sd4AA5E0* Sd4AA5E0::D_4AA5E0(int flags)
{
    ((Td4aab20*)this)->Other_4aab20();
    if (flags & 1)
        sub_5F90B0((int)this);
    return this;
}
MATCH_FUNC(0x4AB240)
void S4AB240::Inc_4AB240()
{
    ++count_10;
}

MATCH_FUNC(0x4ADF40)
int S4ADF40::Reset_4ADF40()
{
    int result = -1;
    this->field_194 = -1;
    this->field_196 = -1;
    this->field_198 = -1;
    this->field_19a = -1;
    return result;
}
MATCH_FUNC(0x4AE910)
int S4AE910::M_4AE910()
{
    return field_88->Other_5DDB90(1);
}

MATCH_FUNC(0x4AAFC0)
void C_vt622368::M_4AAFC0(int a, int b, int c, int d, int e)
{
    (void)a; (void)b; (void)c; (void)d; (void)e;
}

MATCH_FUNC(0x4AC9F0)
void C_vt622368::Call_4AC9F0(int v)
{
    ((S4AC9Sub*)field_84)->V3(v);
}

MATCH_FUNC(0x4ADF90)
int __stdcall C_vt622368::M_4ADF90(int a1, int a2, int a3, int a4, int a5,
                                   int* p6, int* p7)
{
    (void)a1; (void)a2; (void)a3; (void)a4; (void)a5;
    *p6 = 0;
    *p7 = 0;
    return 0;
}

MATCH_FUNC(0x4AE900)
void C_vt622368::M_4AE900(int a, int b, int c, int d, int e, int f)
{
    (void)a; (void)b; (void)c; (void)d; (void)e; (void)f;
}

// 0x4AEA70 — add delta to the +0x2D0 counters for type id: resolve the base
// type (+0x12 unless +0x97 is 2/10), follow a type-0x50 redirect (+0x1C6),
// bump the per-type and (when 0<=class<100 and counted) per-class word, then
// the +0x1018/+0x101A totals for type >= 0x46 outside classes 27/39.
// Indexing the member table directly (no cached local) is what matches.
MATCH_FUNC(0x4AEA70)
void C_vt622368::Count_4AEA70(int id, int delta)
{
    if (id < 0 || id >= 750)
        return;
    if (!objs[id])
        return;
    char k = objs[id]->b97;
    if (k != 2 && k != 10)
        id = objs[id]->s12;
    S622368Obj* o = objs[id];
    if (!o)
        return;
    int counts = 1;
    if (o->type == 0x50) {
        short u = o->s1c6;
        if (u != -1) {
            id = u;
            if (!objs[id])
                return;
        }
        if (o->s1f8 != -1 && o->s1d0 == -1)
            counts = 0;
    }
    field_2d0[id] += delta;
    int cls = objs[id]->s16;
    if (cls < 0 || cls >= 100 || !counts)
        return;
    field_8ac[cls] += delta;
    S622368Obj* o2 = objs[id];
    if (o2->type < 0x46 || cls == 27 || cls == 39)
        return;
    if (o2->s180 == 0x76)
        field_101a += delta;
    else if (o2->s180 != -1)
        field_1018 += delta;
}

// 0x4AEB80 — add delta to the +0x974 counters for type id: resolve the base
// type (+0x12 unless +0x97 is 2/10), follow a type-0x50 redirect (+0x1C6),
// bump the per-type and (when 0<=class<100 and counted) per-class word, then
// the +0x101C/+0x101E totals for type >= 0x46 outside classes 27/39.
// Indexing the member table directly (no cached local) is what matches.
MATCH_FUNC(0x4AEB80)
void C_vt622368::Count_4AEB80(int id, int delta)
{
    if (id < 0 || id >= 750)
        return;
    if (!objs[id])
        return;
    char k = objs[id]->b97;
    if (k != 2 && k != 10)
        id = objs[id]->s12;
    S622368Obj* o = objs[id];
    if (!o)
        return;
    int counts = 1;
    if (o->type == 0x50) {
        short u = o->s1c6;
        if (u != -1) {
            id = u;
            if (!objs[id])
                return;
        }
        if (o->s1f8 != -1 && o->s1d0 == -1)
            counts = 0;
    }
    field_974[id] += delta;
    int cls = objs[id]->s16;
    if (cls < 0 || cls >= 100 || !counts)
        return;
    field_f50[cls] += delta;
    S622368Obj* o2 = objs[id];
    if (o2->type < 0x46 || cls == 27 || cls == 39)
        return;
    if (o2->s180 == 0x76)
        field_101e += delta;
    else if (o2->s180 != -1)
        field_101c += delta;
}

// 0x4AD530 — set the seven +0x194 shorts to -1, zero +0x24C and +0x1A4, and
// clear the +0x1A8 int[40] and +0x250 char[0x7F] arrays. Matched with plain
// loops (VC6 turns them into rep stosd / stosw / stosb); memset on the char
// array schedules `mov ecx, 0x1f` before the `lea edi` and misses.
MATCH_FUNC(0x4AD530)
void C_vt622368::M_4AD530()
{
    field_194[0] = -1;
    field_194[1] = -1;
    field_194[2] = -1;
    field_194[3] = -1;
    field_194[4] = -1;
    field_194[5] = -1;
    field_194[6] = -1;
    field_24c = 0;
    field_1a4 = 0;
    int i;
    for (i = 0; i < 40; i++)
        field_1a8[i] = 0;
    for (i = 0; i < 0x7f; i++)
        field_250[i] = 0;
}
