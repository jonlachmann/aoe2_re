// C_cluster_4378D0 — the 0x2584-byte DirectPlay service-provider list: 100
// 0x60-byte rows (name +0x00, GUID pointer +0x50, usable flag +0x5C) and the
// row count at +0x2580. Constructor 0x4378D0 enumerates the providers through
// DirectPlayEnumerateA with the callback 0x437AD0; accessors 0x437950..0x437AA0.
// The screen at ui/C_vt6251E4 keeps one at +0x9F8 (its T4F0D70Svc view).
// Bodies are still matched through per-function raw views (moved out of
// free_game.cpp together).
#include "Function.hpp"
#include "globals.hpp"
#include "matched_mem.h"

// 0x4378D0 — clear the +0x2580 field and initialise the 100-record table in
// place: each 0x60-byte record starts with the 0x662BE0 string copied through
// inline strlen/memcpy and four zero header ints at +0x50..+0x5C, then register
// the table with 0x437AD0 and return the object.
class T4378D0Entry {
public:
    char text[0x50];                // +0x00
    int field_50;                   // +0x50
    int field_54;                   // +0x54
    int field_58;                   // +0x58
    int field_5c;                   // +0x5C
};
class S4378D0 {
public:
    T4378D0Entry records[100];      // +0x00..+0x2580
    int field_2580;                 // +0x2580
    S4378D0* M_4378D0();
};
extern void __stdcall sub_5ECE50(void* a1, void* a2);

#pragma intrinsic(strcpy)
MATCH_FUNC(0x4378D0)
S4378D0* S4378D0::M_4378D0()
{
    field_2580 = 0;
    T4378D0Entry* e = records;
    int n = 100;
    do
    {
        strcpy(e->text, g_662be0);
        e->field_50 = 0;
        e->field_5c = 0;
        e->field_58 = 0;
        e->field_54 = 0;
        e++;
    } while (--n);
    sub_5ECE50((void*)0x437ad0, this);
    return this;
}

class S43GetBulk {
public:
    int Get_437950();
};

MATCH_FUNC(0x437950)
int S43GetBulk::Get_437950()
{
    return *(int*)((char*)this + 0x2580);
}

class S437960 {
public:
    char pad_00[0x2580];
    int field_2580;
    int Inc_437960();
};
MATCH_FUNC(0x437960)
int S437960::Inc_437960()
{
    int value = field_2580;
    ++value;
    field_2580 = value;
    return value;
}

// 0x437970 — record array indexed by dword stride 24.
class S437970 {
public:
    char pad_00[0x2580];
    int field_2580;                // count, self[2400]
    char pad_2584[0x2588 - 0x2584];

    int* Get_437970(int a2);
};

MATCH_FUNC(0x437970)
int* S437970::Get_437970(int a2)
{
    if (a2 < 0 || a2 > this->field_2580)
        return 0;
    else
        return (int*)((char*)this + 4 * 24 * a2);
}

// 0x437990/0x4379E0/0x437A70 — the same 0x60-byte row table (rows 0..+0x2580).
struct G4379E0 { int d0, d1, d2, d3; };
struct R437990Row {
    char name_0[0x50];            // +0x00
    G4379E0* guid_50;             // +0x50
    char pad_54[0x5c - 0x54];
    int field_5c;                 // +0x5C
};
class S437990 {
public:
    R437990Row rows[100];         // +0x0000
    int field_2580;               // +0x2580 last row
    int SetName_437990(int i, char* name);
    G4379E0 GetGuid_4379E0(int i);
    int Get5C_437A70(int i);
};

MATCH_FUNC(0x437990)
int S437990::SetName_437990(int i, char* name)
{
    if (i < 0 || i > field_2580)
        return 0;
    strcpy(rows[i].name_0, name);
    return 1;
}

// Out-of-range rows fall back to row 0.
MATCH_FUNC(0x4379E0)
G4379E0 S437990::GetGuid_4379E0(int i)
{
    if (i >= 0 && i <= field_2580)
        return *rows[i].guid_50;
    return *rows[0].guid_50;
}

// Family 0x437A40/0x437AA0: a table of 96-byte entries from +0x50 with two dword
// fields (entry+0 -> +0x50, entry+0xC -> +0x5C). Bounded by field_2580.
struct E437A40 {
    int field_0;
    char pad_04[0xc - 0x04];
    int field_c;
    char pad_10[0x60 - 0x10];
};
class S437A40 {
public:
    char pad_00[0x50];
    E437A40 entries[1];
    char pad_b0[0x2580 - 0xb0];
    int field_2580;

    void M_437A40(int i, int v);
    void M_437AA0(int i, int v);
};

MATCH_FUNC(0x437A40)
void S437A40::M_437A40(int i, int v)
{
    if (i >= 0 && i <= field_2580)
        entries[i].field_0 = v;
}

MATCH_FUNC(0x437A70)
int S437990::Get5C_437A70(int i)
{
    if (i >= 0 && i <= field_2580)
        return rows[i].field_5c;
    return 0;
}

MATCH_FUNC(0x437AA0)
void S437A40::M_437AA0(int i, int v)
{
    if (i >= 0 && i <= field_2580)
        entries[i].field_c = v;
}

// 0x437AD0 — DirectPlayEnumerateA (0x5ECE50) callback registered above:
// append the provider (name, GUID pointer) as the next 0x60-byte row, probe
// it with DirectPlayCreate (0x5ECE4A) into a local that VC6 homes in the
// dead context slot, record whether that worked at +0x5C (releasing the
// probe object), then advance the row count.
class IUnknown437AD0 {
public:
    virtual long __stdcall QueryInterface(void*, void**);
    virtual unsigned long __stdcall AddRef();
    virtual unsigned long __stdcall Release();
};
extern int __stdcall sub_5ECE4A(void* guid, IUnknown437AD0** out, void* outer);
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x437AD0)
int __stdcall Cb_437AD0(void* guid, char* name, int major, int minor, void* ctx)
{
    IUnknown437AD0* dp;
    int n = ((S43GetBulk*)ctx)->Get_437950();
    ((S437990*)ctx)->SetName_437990(n, name);
    ((S437A40*)ctx)->M_437A40(n, (int)guid);
    if (sub_5ECE4A(guid, &dp, 0) == 0)
    {
        ((S437A40*)ctx)->M_437AA0(n, 1);
        dp->Release();
        ((S437960*)ctx)->Inc_437960();
        return 1;
    }
    ((S437A40*)ctx)->M_437AA0(n, 0);
    ((S437960*)ctx)->Inc_437960();
    return 1;
}
#endif
