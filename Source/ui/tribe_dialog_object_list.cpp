#include "C_vt6234C8.hpp"
#include "crt/crt_callees.hpp"
#include "crt/win32_imports.hpp"
#include "matched_mem.h"

struct T6234C8G { char pad[0x424]; short field_424; };
#include "sim/C_vt62C1E0.hpp"   // game object g_game_6645c4

#ifndef MATCHED_NATIVE   // probe TU: ctor/deleting dtor call out, guest-only
// 0x4BD970 — construct via helper then install vtable 0x6234C8.
extern char g_vt_6234C8;
class Tc44B980 {
public:
    void Other_44B980(int a1);
};

// 0x4BD990 — deleting dtor (slot 0): dtor body 0x4BDB20, then free.
#include "ui/C_vt6234C8.hpp"
#endif

// 0x4BD9B0 — set the +0x81C mode (a4), clear the +0x824/+0x828 name tables,
// fail on the +0xDC error flag or slot +0x16C; load the records (0x4BDDE0,
// 0x4BDE00), copy each of the +0x820 0x66-byte names into a calloc'd
// pointer table at +0x828, then build the dialog through 0x44BAB0.
#ifndef MATCHED_NATIVE   // probe TU: must link natively on its own
class T44BAB0Dlg {
public:
    int Setup_44BAB0(int a1, int a2, int a3, int a4, int a5, int a6, int a7,
                 int a8, int a9, int a10, int a11, int a12, int a13, int a14,
                 char** a15, short a16, short a17, int a18, int a19, int a20,
                 int a21, int a22);
};
#endif

// 0x4BDB20 — dtor body: reinstall the 0x6234C8 vtable, free the copied names
// (+0x828) and the records (+0x824), then the dialog base dtor 0x44BA10.
// 0x4BDBB0 — slot +0x164: id (+0x64) of the selected record, -1 for none.
// 0x4BDBE0 — slot +0x16C: mode 1 fills the records through 0x4BDC00.
// 0x4BDC00 — record 0 is " <None> " (id -1), then one per visible (+0x56 == 0)
// entry of the 0x41F840 list: id = list index, name from string id +0x0C
// (game slot +0x1C) or else the entry's +0x08 name.
// 0x4BDDB0/0x4BDDE0 — sort the records by name (CompareStringA, ignore case).
// 0x4BDE00 — select the record whose id equals slot +0x170 (default row 0).
#ifndef MATCHED_NATIVE   // probe TU: these call out
class T44BA10 {
public:
    void Other_44BA10();
};
#endif

#ifndef MATCHED_NATIVE   // probe TU: these call out

struct T4BDC00Entry {
    char pad_00[8];
    char* name_08;                // +0x08
    short str_0c;                 // +0x0C string id
    char pad_0e[0x56 - 0x0e];
    unsigned char hidden_56;      // +0x56
};
struct T4BDC00List {
    char pad_00[0x70];
    short count_70;               // +0x70
    char pad_72[2];
    T4BDC00Entry** items_74;      // +0x74
};

#endif


#ifndef MATCHED_NATIVE
MATCH_FUNC(0x4BD970)
TRIBE_Dialog_Object_List* TRIBE_Dialog_Object_List::Init_4BD970(int a1)
{
    ((Tc44B980*)this)->Other_44B980(a1);
    *(void**)this = &g_vt_6234C8;
    return this;
}
#endif

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x4BD990)
TRIBE_Dialog_Object_List* TRIBE_Dialog_Object_List::D_4BD990(int flags)
{
    (this)->Destroy_4BDB20();
    if (flags & 1)
        free_5F90B0(this);
    return this;
}
#endif

#ifndef MATCHED_NATIVE
#pragma intrinsic(strlen, strcpy)
MATCH_FUNC(0x4BD9B0)
int TRIBE_Dialog_Object_List::Setup_4BD9B0(int a1, int a2, int a3, int a4, int a5)
{
    mode_81c = a4;
    records_824 = 0;
    names_828 = 0;
    if (error_dc)
        return 0;
    if (Load_16C() == 0)
        return 0;
    Sort_4BDDE0();
    FindCurrent_4BDE00();
    names_828 = (char**)calloc_5F8FF0(count_820, 4);
    if (names_828 == 0)
        return 0;
    for (int i = 0; i < count_820; i++)
    {
        names_828[i] = (char*)calloc_5F8FF0(strlen(records_824 + i * 0x66) + 1, 1);
        if (names_828[i] == 0)
            return 0;
        strcpy(names_828[i], records_824 + i * 0x66);
    }
    if (((T44BAB0Dlg*)this)->Setup_44BAB0(a1, a2, a3, 0x136, 0x190, 10, 10,
        0x122, 0x19, a5, 10, 0x2d, 0x122, 0x131, names_828, count_820,
        current_822, 10, 0xa0, 0x168, 0x8c, 0x1e))
        return 1;
    return 0;
}
#pragma function(strlen, strcpy)
#endif
#pragma intrinsic(strcpy)
#pragma intrinsic(strlen)

#pragma function(strcpy)
#pragma function(strlen)
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x4BDB20)
void TRIBE_Dialog_Object_List::Destroy_4BDB20()
{
    *(void**)this = &g_vt_6234C8;
    if (names_828) {
        for (int i = 0; i < count_820; i++)
            if (names_828[i])
                free_5F90B0(names_828[i]);
        free_5F90B0(names_828);
        names_828 = 0;
    }
    if (records_824) {
        free_5F90B0(records_824);
        records_824 = 0;
    }
    ((T44BA10*)this)->Other_44BA10();
}
#endif
#pragma intrinsic(strcpy)
#pragma intrinsic(strlen)

#pragma function(strcpy)
#pragma function(strlen)
MATCH_FUNC(0x4BDBB0)
short TRIBE_Dialog_Object_List::Sel_4BDBB0()
{
    short s = selected_814;
    if (s == -1)
        return s;
    return *(short*)(records_824 + s * 0x66 + 0x64);
}
#pragma intrinsic(strcpy)
#pragma intrinsic(strlen)

#pragma function(strcpy)
#pragma function(strlen)
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x4BDBE0)
int TRIBE_Dialog_Object_List::Load_4BDBE0()
{
    switch (mode_81c)
    {
    case 1:
        return LoadUnitTypes_4BDC00();
    }
    return 0;
}
#endif
#pragma intrinsic(strcpy)
#pragma intrinsic(strlen)

#pragma function(strcpy)
#pragma function(strlen)
#ifndef MATCHED_NATIVE
#pragma intrinsic(strcpy)
MATCH_FUNC(0x4BDC00)
int TRIBE_Dialog_Object_List::LoadUnitTypes_4BDC00()
{
    T4BDC00List* list = (T4BDC00List*)g_game_6645c4->CurrentPlayer_41F840();
    if (!list)
        return 0;
    count_820 = 1;
    short n = list->count_70;
    short j;
    for (j = 0; j < n; j++)
        if (list->items_74[j] && !list->items_74[j]->hidden_56)
            count_820++;
    if (count_820 == 0)
        return 0;
    records_824 = (char*)calloc_5F8FF0(count_820, 0x66);
    if (!records_824)
        return 0;
    *(short*)(records_824 + 0x64) = -1;
    strcpy(records_824, " <None> ");
    short k = 1;
    for (j = 0; j < n; j++) {
        if (list->items_74[j] && !list->items_74[j]->hidden_56) {
            int o = k * 0x66;
            *(short*)(records_824 + o + 0x64) = j;
            records_824[o] = 0;
            if (list->items_74[j]->str_0c > 0)
                g_game_6645c4->GetMessage_01C(2, list->items_74[j]->str_0c, records_824 + o, 100);
            if (records_824[o] == 0)
                strcpy(records_824 + o, list->items_74[j]->name_08);
            k++;
        }
    }
    return 1;
}
#pragma function(strcpy)
#endif
#pragma intrinsic(strcpy)
#pragma intrinsic(strlen)

#pragma function(strcpy)
#pragma function(strlen)
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x4BDDB0)
int __cdecl TRIBE_Dialog_Object_List::Cmp_4BDDB0(const void* a, const void* b)
{
    int r = CompareStringA(0x400, 1, (const char*)a, -1, (const char*)b, -1);
    if (r == 1)
        return -1;
    return r == 3;
}
#endif
#pragma intrinsic(strcpy)
#pragma intrinsic(strlen)

#pragma function(strcpy)
#pragma function(strlen)
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x4BDDE0)
void TRIBE_Dialog_Object_List::Sort_4BDDE0()
{
    qsort_5FF9BF(records_824, count_820, 0x66, Cmp_4BDDB0);
}
#endif
#pragma intrinsic(strcpy)
#pragma intrinsic(strlen)

#pragma function(strcpy)
#pragma function(strlen)
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x4BDE00)
void TRIBE_Dialog_Object_List::FindCurrent_4BDE00()
{
    current_822 = -1;
    short id = CurrentId_170();
    if (id != -1) {
        short n = count_820;
        for (short i = 0; i < n; i++) {
            if (*(short*)(records_824 + i * 0x66 + 0x64) == id) {
                current_822 = i;
                break;
            }
        }
    }
    if (current_822 == -1)
        current_822 = 0;
}
#endif
#pragma intrinsic(strcpy)
#pragma intrinsic(strlen)

// 0x4BDE70 — switch on the +0x81C mode: case 1 reads the short at +0x424 of
// the object stored in the 0x6645C4 global, otherwise return -1. (A switch,
// not an if: the switch form is what picks eax for the global pointer.)
MATCH_FUNC(0x4BDE70)
short TRIBE_Dialog_Object_List::CurrentId_4BDE70()
{
    switch (mode_81c)
    {
    case 1:
        return ((T6234C8G*)ADDR(g_game_6645c4))->field_424;
    }
    return -1;
}
