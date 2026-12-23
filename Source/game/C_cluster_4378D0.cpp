// TServiceProviderList — the 0x2584-byte DirectPlay service-provider list: 100
// 0x60-byte rows (name +0x00, GUID pointer +0x50, usable flag +0x5C) and the
// row count at +0x2580. Constructor 0x4378D0 enumerates the providers through
// DirectPlayEnumerateA with the callback 0x437AD0; accessors 0x437950..0x437AA0.
// The screen at ui/C_vt6251E4 keeps one at +0x9F8 (its T4F0D70Svc view).
#include "ptrint.h"
#include "Function.hpp"
#include "globals.hpp"
#include "matched_mem.h"
#include "C_cluster_4378D0.hpp"

// 0x4378D0 — clear the +0x2580 field and initialise the 100-record table in
// place: each 0x60-byte record starts with the 0x662BE0 string copied through
// inline strlen/memcpy and four zero header ints at +0x50..+0x5C, then register
// the table with 0x437AD0 and return the object.
extern void __stdcall sub_5ECE50(void* a1, void* a2);

#pragma intrinsic(strcpy)
MATCH_FUNC(0x4378D0)
TServiceProviderList* TServiceProviderList::EnumProviders_4378D0()
{
    count_2580 = 0;
    R437990Row* e = rows;
    int n = 100;
    do
    {
        strcpy(e->name_0, g_str_empty_662BE0);
        e->guid_50 = 0;
        e->usable_5c = 0;
        e->field_58 = 0;
        e->field_54 = 0;
        e++;
    } while (--n);
    sub_5ECE50((void*)0x437ad0, this);
    return this;
}

MATCH_FUNC(0x437950)
int TServiceProviderList::GetCount_437950()
{
    return count_2580;
}

MATCH_FUNC(0x437960)
int TServiceProviderList::Inc_437960()
{
    int value = count_2580;
    ++value;
    count_2580 = value;
    return value;
}

// 0x437970 — record array indexed by dword stride 24.
MATCH_FUNC(0x437970)
int* TServiceProviderList::Get_437970(int a2)
{
    if (a2 < 0 || a2 > this->count_2580)
        return 0;
    else
        return (int*)((char*)this + 4 * 24 * a2);
}

// 0x437990/0x4379E0/0x437A70 — the same 0x60-byte row table (rows 0..+0x2580).
MATCH_FUNC(0x437990)
int TServiceProviderList::SetName_437990(int i, char* name)
{
    if (i < 0 || i > count_2580)
        return 0;
    strcpy(rows[i].name_0, name);
    return 1;
}

// Out-of-range rows fall back to row 0.
MATCH_FUNC(0x4379E0)
G4379E0 TServiceProviderList::GetGuid_4379E0(int i)
{
    if (i >= 0 && i <= count_2580)
        return *rows[i].guid_50;
    return *rows[0].guid_50;
}

// Family 0x437A40/0x437AA0: a table of 96-byte entries from +0x50 with two dword
// fields (entry+0 -> +0x50, entry+0xC -> +0x5C). Bounded by field_2580.
MATCH_FUNC(0x437A40)
void TServiceProviderList::SetGuid_437A40(int i, PTRINT v)
{
    if (i >= 0 && i <= count_2580)
        rows[i].guid_50 = (G4379E0*)v;
}

MATCH_FUNC(0x437A70)
int TServiceProviderList::GetUsable_437A70(int i)
{
    if (i >= 0 && i <= count_2580)
        return rows[i].usable_5c;
    return 0;
}

MATCH_FUNC(0x437AA0)
void TServiceProviderList::SetUsable_437AA0(int i, int v)
{
    if (i >= 0 && i <= count_2580)
        rows[i].usable_5c = v;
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
    int n = ((TServiceProviderList*)ctx)->GetCount_437950();
    ((TServiceProviderList*)ctx)->SetName_437990(n, name);
    ((TServiceProviderList*)ctx)->SetGuid_437A40(n, (PTRINT)guid);
    if (sub_5ECE4A(guid, &dp, 0) == 0)
    {
        ((TServiceProviderList*)ctx)->SetUsable_437AA0(n, 1);
        dp->Release();
        ((TServiceProviderList*)ctx)->Inc_437960();
        return 1;
    }
    ((TServiceProviderList*)ctx)->SetUsable_437AA0(n, 0);
    ((TServiceProviderList*)ctx)->Inc_437960();
    return 1;
}
#endif
