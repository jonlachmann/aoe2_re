// T462C10 — campaign progress record (methods 0x462C10..0x463300), moved out
// of free_gfx.cpp. Layout and notes: gfx/T462C10.hpp.
#include "Function.hpp"
#include "matched_mem.h"
#include "gfx/T462C10.hpp"

// sub_4BE980 = read(fd, buf, size), cdecl.
extern void __cdecl sub_4BE980(int fd, void* buf, int size);
extern void* __cdecl sub_5F8FF0(unsigned int a1, int a2);
extern void __cdecl sub_499C40(int* slot, char* src);
extern void __cdecl sub_5F90B0(void* p);

// 0x462C10 — read a campaign progress record from fd (name, selection,
// count, cursor, two dwords, then count flag bytes) and bind it to the
// matching scenario table in list[0..n): when the table's scenario count
// differs, the flag array is cut down (never grown) and the cursor and
// selection are clamped.
extern void* __cdecl sub_5F8FF0(unsigned int a1, int a2);
#pragma intrinsic(strcmp, memcpy)
MATCH_FUNC(0x462C10)
T462C10* T462C10::Init_462C10(int fd, int a2, int a3)
{
#ifndef MATCHED_NATIVE   // stores the table pointer in the int field_110
    C_cluster_422460** list = (C_cluster_422460**)a2;
    sub_4BE980(fd, name_00, 0xff);
    sub_4BE980(fd, &selected_100, 4);
    sub_4BE980(fd, &scenario_count_104, 4);
    sub_4BE980(fd, &unlocked_10c, 4);
    sub_4BE980(fd, &field_114, 4);
    sub_4BE980(fd, &field_118, 4);
    if (scenario_count_104 > 0) {
        flags_108 = (char*)sub_5F8FF0(scenario_count_104, 1);
        sub_4BE980(fd, flags_108, scenario_count_104);
    } else
        flags_108 = 0;
    campaign_110 = 0;
    for (int i = 0; i < a3; i++) {
        if (strcmp(list[i]->Name_4228E0(), name_00) == 0) {
            campaign_110 = (int)list[i];
            if (scenario_count_104 != ((C_cluster_422460*)campaign_110)->Count_5AC760()) {
                if (scenario_count_104 > ((C_cluster_422460*)campaign_110)->Count_5AC760()) {
                    char* nb = (char*)sub_5F8FF0(((C_cluster_422460*)campaign_110)->Count_5AC760(), 1);
                    if (scenario_count_104 < ((C_cluster_422460*)campaign_110)->Count_5AC760())
                        memcpy(nb, flags_108, scenario_count_104);
                    else
                        memcpy(nb, flags_108, ((C_cluster_422460*)campaign_110)->Count_5AC760());
                    sub_5F90B0(flags_108);
                    flags_108 = nb;
                }
                scenario_count_104 = ((C_cluster_422460*)campaign_110)->Count_5AC760();
                if (unlocked_10c >= scenario_count_104)
                    unlocked_10c = scenario_count_104 - 1;
                if (selected_100 > unlocked_10c)
                    selected_100 = unlocked_10c;
            }
        }
    }
#endif
    return this;
}
#ifdef MATCHED_NATIVE
T462C10::T462C10(int fd, int a2, int a3)
{
    Init_462C10(fd, a2, a3);
}
#endif

// 0x462E00 — fresh record for scenario table t (or an empty one when t is
// 0): name from the table, every scenario flag clear except the first (2).
extern char g_662be0[];
MATCH_FUNC(0x462E00)
T462C10* T462C10::Init_462E00(C_cluster_422460* t)
{
#ifndef MATCHED_NATIVE   // stores the table pointer in the int field_110
    if (t != 0) {
        campaign_110 = (int)t;
        strcpy(name_00, t->Name_4228E0());
        scenario_count_104 = ((C_cluster_422460*)campaign_110)->Count_5AC760();
        if (scenario_count_104 > 0) {
            field_114 = 1;
            selected_100 = 0;
            field_118 = 0;
            unlocked_10c = 0;
            flags_108 = (char*)sub_5F8FF0(scenario_count_104, 1);
            flags_108[0] = 2;
            return this;
        }
        selected_100 = -1;
        unlocked_10c = -1;
        flags_108 = 0;
        return this;
    }
    campaign_110 = 0;
    strcpy(name_00, g_662be0);
    selected_100 = 0;
    unlocked_10c = 0;
    scenario_count_104 = 0;
    flags_108 = 0;
#endif
    return this;
}
#pragma function(strcmp, memcpy)

// 0x462F00 — release the flag array (destructor body).
MATCH_FUNC(0x462F00)
void T462C10::Free_462F00()
{
    if (flags_108) {
        sub_5F90B0(flags_108);
        flags_108 = 0;
    }
}

// 0x462F30 — log and write the record to fd (the 0x462C10 layout).
extern void __cdecl sub_4BEBD0(int fd, void* buf, int n);
extern void __cdecl sub_4378C0(int a1, int a2, int a3, ...);
typedef void (__cdecl *Fn4378C0_4)(int a1, int a2, int a3, int a4);
extern int g_669558;
MATCH_FUNC(0x462F30)
void T462C10::Save_462F30(int fd)
{
    ((Fn4378C0_4)sub_4378C0)(g_669558, (int)"  (PIF)Saving campaign - (%d) %s",
                             unlocked_10c, (int)name_00);
    sub_4BEBD0(fd, name_00, 0xff);
    sub_4BEBD0(fd, &selected_100, 4);
    sub_4BEBD0(fd, &scenario_count_104, 4);
    sub_4BEBD0(fd, &unlocked_10c, 4);
    sub_4BEBD0(fd, &field_114, 4);
    sub_4BEBD0(fd, &field_118, 4);
    if (scenario_count_104 > 0)
        sub_4BEBD0(fd, flags_108, scenario_count_104);
}

// 0x462FD0 — rebind to the matching scenario table in list[0..n) and resize
// the flag array to its scenario count, clamping cursor and selection.
#pragma intrinsic(strcmp, memcpy)
MATCH_FUNC(0x462FD0)
void T462C10::Rebind_462FD0(int a1, int a2)
{
#ifndef MATCHED_NATIVE   // stores the table pointer in the int field_110
    C_cluster_422460** list = (C_cluster_422460**)a1;
    campaign_110 = 0;
    for (int i = 0; i < a2; i++) {
        if (strcmp(list[i]->Name_4228E0(), name_00) == 0) {
            campaign_110 = (int)list[i];
            if (scenario_count_104 != ((C_cluster_422460*)campaign_110)->Count_5AC760()) {
                char* nb = (char*)sub_5F8FF0(((C_cluster_422460*)campaign_110)->Count_5AC760(), 1);
                if (scenario_count_104 < ((C_cluster_422460*)campaign_110)->Count_5AC760())
                    memcpy(nb, flags_108, scenario_count_104);
                else
                    memcpy(nb, flags_108, ((C_cluster_422460*)campaign_110)->Count_5AC760());
                sub_5F90B0(flags_108);
                flags_108 = nb;
            }
            scenario_count_104 = ((C_cluster_422460*)campaign_110)->Count_5AC760();
            if (unlocked_10c >= scenario_count_104)
                unlocked_10c = scenario_count_104 - 1;
            if (selected_100 > unlocked_10c)
                selected_100 = unlocked_10c;
        }
    }
#endif
}
#pragma function(strcmp, memcpy)

// 0x463130 — select index a1 into field_100 for this record when a1 is inside
// [field_104) and, for the flagged form (a2 == 0), the flag byte is 1; the
// cursor field_10c caps the stored index.
MATCH_FUNC(0x463130)
char T462C10::Select_463130(int a1, int a2)
{
    if (a2 == 0)
    {
        if (a1 >= scenario_count_104 || flags_108[a1] == 0)
            return 0;
        if (a1 > unlocked_10c)
        {
            selected_100 = unlocked_10c;
            return 1;
        }
    }
    else
    {
        if (a1 < scenario_count_104)
        {
            selected_100 = a1;
            return 1;
        }
        return 0;
    }
    selected_100 = a1;
    return 1;
}

// 0x463180 — true when this record's name_00 equals a1 (intrinsic strcmp;
// the if/return form gives the bare `sete al` tail).
#pragma intrinsic(strcmp)
MATCH_FUNC(0x463180)
bool T462C10::NameIs_463180(char* a1)
{
    if (strcmp(name_00, a1) == 0)
        return true;
    return false;
}
#pragma function(strcmp)

// 0x4631D0 — allocate the +0x10c+1 path-pointer table at the caller's out
// pointer, fill entries 0..field_10c from the +0x110 string table, then report
// the selected index (+0x100) in the other out slot and return count+1.
MATCH_FUNC(0x4631D0)
int T462C10::ScenarioNames_4631D0(int a1, int a2)
{
    if (campaign_110 != 0)
    {
        *(int*)a1 = (int)sub_5F8FF0(unlocked_10c + 1, 4);
        for (int i = 0; i <= unlocked_10c; i++)
        {
            char* p = ((C_cluster_422460*)campaign_110)->EntryName_422960(i);
            sub_499C40(&(*(int**)a1)[i], p);
        }
        *(int*)a2 = selected_100;
        return unlocked_10c + 1;
    }
    *(int*)a2 = -1;
    return -1;
}
MATCH_FUNC(0x463260)
int T462C10::Get_463260()
{
    return selected_100;
}


// 0x463270 — commit the current selection: flag it 1, advance the cursor
// field_10c through 0x463130 and then either flag the cursor 2 or pull the
// cursor back to field_104 - 1.
MATCH_FUNC(0x463270)
void T462C10::Complete_463270()
{
    if (selected_100 <= -1)
        return;
    flags_108[selected_100] = 1;
    int i = selected_100;
    if (unlocked_10c <= i)
    {
        i++;
        unlocked_10c = i;
        Select_463130(i, 0);
    }
    int c;
    c = unlocked_10c;
    if (c >= scenario_count_104)
        unlocked_10c = scenario_count_104 - 1;
    else
        flags_108[c] = 2;
}

// 0x4632D0 — report whether index a1 is inside [field_104) and its flag is 1.
MATCH_FUNC(0x4632D0)
char T462C10::IsDone_4632D0(int a1)
{
    if (a1 > -1 && a1 < scenario_count_104 && flags_108[a1] == 1)
        return 1;
    return 0;
}

// 0x463300 — forward the selected index to the +0x110 string table, -1 when
// no index is selected.
MATCH_FUNC(0x463300)
int T462C10::OpenSelected_463300()
{
    int i = selected_100;
    if (i > -1)
        return ((C_cluster_422460*)campaign_110)->OpenEntry_422860(i);
    return -1;
}
