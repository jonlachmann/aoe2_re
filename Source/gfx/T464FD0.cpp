// RGE_Game_Info — player profile list (app +0x1C; ctor 0x4647C0, methods
// 0x464980..0x465140), moved out of free_gfx.cpp. Layout: gfx/T464FD0.hpp.
#include "Function.hpp"
#include "game/C_global_66451C.hpp"   // structure pass 2: the global
#include "globals.hpp"   // structure pass 2: named guest data
#include "matched_mem.h"
#include "gfx/T464FD0.hpp"
#include "gfx/T463320.hpp"
#include "sim/C_vt62C1E0.hpp"   // game object g_game_6645c4

extern void __cdecl sub_4BE980(int fd, void* buf, int size);
extern void* __cdecl sub_5F8FF0(unsigned int a1, int a2);
extern void __cdecl sub_5F90B0(void* p);
extern void __cdecl sub_499C40(int* slot, char* src);
extern void __cdecl sub_4BEBD0(int fd, void* buf, int n);
typedef void (__cdecl *Fn4378C0_4)(int a1, int a2, int a3, int a4);
extern int g_669558;
extern int g_652a54;   // "1.04"
extern int g_652a5c;   // "1.03"
extern int g_652a64;   // "1.02"
// 0x43FAB0 — the folded "return this" getter, used as a record's name.
#include "game/S43FAB0.hpp"   // T43FAB0

// 0x4647C0 — constructor body (returns this) of the record-table file: clear the header, copy the
// file name to +0x14, open it (0x4BE760, 0x8000), read the version tag and
// accept "1.0x" tags 0x652ACC/0x652A64/0x652A5C/0x652A54. Then read +0x118,
// +0x00 and the record count +0x04, allocate +0x08 (0x5F8FF0) and construct
// count 0x140-byte records (0x463320), logging through the empty 0x4378C0,
// and close the file (0x4BE860). A bad open/tag leaves {-1, 0, 0}.
extern int __cdecl sub_4BE760(char* name, int mode);
extern int __cdecl sub_4BE860(int fd, ...);
extern void __cdecl sub_4378C0(int a1, int a2, int a3, ...);
typedef void (__cdecl *Fn4378C0_3)(int a1, int a2, int a3);
extern int g_652acc;
struct S4647C0App {
    char pad_0000[0x160c];
    int f160c;                  // +0x160C log target
};

#pragma intrinsic(strcpy)
MATCH_FUNC(0x4647C0)
RGE_Game_Info* RGE_Game_Info::Init_4647C0(char* name)
{
    int version;
    count_4 = 0;
    items_8 = 0;
    count_c = 0;
    tables_10 = 0;
    next_id_118 = 0;
    strcpy(name_14, name);
    int fd = sub_4BE760(name, 0x8000);
    if (fd > -1) {
        sub_4BE980(fd, &version, 4);
        if (version == g_652acc || version == g_652a64 || version == g_652a5c
            || version == g_652a54) {
            ((Fn4378C0_3)sub_4378C0)(((S4647C0App*)g_comm_handler_664520)->f160c, 5, 0x652aa4);
            sub_4BE980(fd, &next_id_118, 4);
            sub_4BE980(fd, &index_0, 4);
            sub_4BE980(fd, &count_4, 4);
            int i = 0;
            if (count_4 > 0) {
                items_8 = (char**)sub_5F8FF0(count_4, 4);
                for (; i < count_4; i++)
                    items_8[i] = (char*)new TPlayerProfile(fd, tables_10, count_c, version);
                sub_4378C0(((S4647C0App*)g_comm_handler_664520)->f160c, 5, 0x652a84, i);
                sub_4BE860(fd);
            } else {
                items_8 = 0;
                sub_4BE860(fd);
            }
            return this;
        }
    }
    index_0 = -1;
    count_4 = 0;
    items_8 = 0;
    return this;
}
#pragma function(strcpy)

// ---- RGE_Game_Info (profile list at app +0x1C): 0x464980..0x465070 ----
// Records are TPlayerProfile (0x140 bytes), campaign files are 0x20c-byte objects
// built by 0x422460 and released by the folded 0x462F00 body.
class T464AF0Cpn {
public:
    char pad_000[0x20c];
    T464AF0Cpn(char* fname);
};
typedef void (__cdecl *Fn4378C0_2)(int a1, int a2);
extern int __cdecl sub_4BE7E0(char* name, int flags, int mode);
extern void* __cdecl sub_5F8F60(int n);
typedef int (__cdecl *Sprintf1_464AF0)(char* buf, const char* fmt, char* a);
extern "C" int __cdecl sub_5FCE14_sprintf(char* buf, const char* fmt, ...);
struct Find_464AF0 {
    unsigned attrib;
    int time_create;
    int time_access;
    int time_write;
    unsigned size;
    char name[260];
};
extern "C" int __cdecl _findfirst(const char* spec, Find_464AF0* fd);
extern "C" int __cdecl _findnext(int h, Find_464AF0* fd);

// 0x464980 — save the list (when it has a file name) and release the
// campaign files and the records.
MATCH_FUNC(0x464980)
void RGE_Game_Info::Free_464980()
{
    if (name_14[0])
        Save_464A30(name_14);
    if (tables_10) {
        for (int i = 0; i < count_c; i++) {
            TCampaignProgress* p = (TCampaignProgress*)tables_10[i];
            if (p) {
                p->Free_462F00();
                sub_5F90B0(p);
            }
        }
        sub_5F90B0(tables_10);
        tables_10 = 0;
    }
    if (items_8) {
        for (int i = 0; i < count_4; i++) {
            TPlayerProfile* p = (TPlayerProfile*)items_8[i];
            if (p) {
                p->Free_463D60();
                sub_5F90B0(p);
            }
        }
        sub_5F90B0(items_8);
        items_8 = 0;
    }
}

// 0x464A30 — write the list file: "1.04" tag, next id, selection, count and
// every record (0x463DF0).
#pragma intrinsic(strcpy)
MATCH_FUNC(0x464A30)
void RGE_Game_Info::Save_464A30(char* name)
{
    ((Fn4378C0_2)sub_4378C0)(g_669558, 0x652ad4);
    strcpy(name_14, name);
    int fd = sub_4BE7E0(name, 0x8309, 0x180);
    if (fd != -1) {
        sub_4BEBD0(fd, &g_652a54, 4);
        sub_4BEBD0(fd, &next_id_118, 4);
        sub_4BEBD0(fd, &index_0, 4);
        sub_4BEBD0(fd, &count_4, 4);
        if (count_4 > 0)
            for (int i = 0; i < count_4; i++)
                ((TPlayerProfile*)items_8[i])->Save_463DF0(fd);
        sub_4BE860(fd);
    }
}
#pragma function(strcpy)

// 0x464AF0 — rescan the campaign directory: count the matches, build one
// campaign file object per match and rebind every record to the new list.
MATCH_FUNC(0x464AF0)
void RGE_Game_Info::Scan_464AF0()
{
#ifndef MATCHED_NATIVE   // game object path field is an int
    if (tables_10) {
        for (int i = 0; i < count_c; i++) {
            TCampaignProgress* p = (TCampaignProgress*)tables_10[i];
            if (p) {
                p->Free_462F00();
                sub_5F90B0(p);
            }
        }
        sub_5F90B0(tables_10);
        tables_10 = 0;
    }
    Find_464AF0 fdata;
    char path[260];
    ((Sprintf1_464AF0)sub_5FCE14_sprintf)(path, g_str_s_cpn_652AF4,
                                          g_game_6645c4->progInfo_24->dir_e49);
    int h = _findfirst(path, &fdata);
    count_c = 0;
    if (h != -1) {
        do {
            count_c++;
        } while (_findnext(h, &fdata) != -1);
    }
    if (count_c > 0) {
        tables_10 = (char**)sub_5F8FF0(count_c, 4);
        ((Sprintf1_464AF0)sub_5FCE14_sprintf)(path, g_str_s_cpn_652AF4,
                                              g_game_6645c4->progInfo_24->dir_e49);
        h = _findfirst(path, &fdata);
        if (h != -1) {
            int i = 0;
            for (;;) {
                tables_10[i] = (char*)new T464AF0Cpn(fdata.name);
                if (_findnext(h, &fdata) == -1)
                    break;
                i++;
            }
        }
    } else
        tables_10 = 0;
    for (int j = 0; j < count_4; j++)
        ((TPlayerProfile*)items_8[j])->SetCampaigns_464240((int)tables_10, count_c);
#endif
}

// 0x464CA0 — append a fresh record named `name` (next id, current campaign
// files) and select it.
#pragma intrinsic(memcpy)
MATCH_FUNC(0x464CA0)
char RGE_Game_Info::Add_464CA0(char* name)
{
#ifndef MATCHED_NATIVE   // record ctor (0x463AC0) is guest-only
    next_id_118++;
    char** nb = (char**)sub_5F8FF0(count_4 + 1, 4);
    memcpy(nb, items_8, count_4 * 4);
    sub_5F90B0(items_8);
    items_8 = nb;
    items_8[count_4] = (char*)new TPlayerProfile(name, next_id_118, tables_10, count_c);
    index_0 = count_4;
    count_4++;
#endif
    return 1;
}
#pragma function(memcpy)


MATCH_FUNC(0x464D70)
char RGE_Game_Info::SetName_464D70(char* a1)
{
    int i = index_0;
    if (i < 0)
        return 0;
    ((TPlayerProfile*)items_8[i])->SetName_4642A0(a1);
    return 1;
}

MATCH_FUNC(0x464D90)
bool RGE_Game_Info::Set_464D90(int value)
{
    if (value < count_4) {
        index_0 = value;
        return true;
    }
    index_0 = -1;
    return false;
}


MATCH_FUNC(0x464DB0)
char RGE_Game_Info::SelectCampaign_464DB0(int a1)
{
    int i = index_0;
    if (i < count_4 && i >= 0)
        return ((TPlayerProfile*)items_8[i])->SelectCampaign_4642D0(a1);
    return 0;
}

MATCH_FUNC(0x464DE0)
char RGE_Game_Info::SelectScenario_464DE0(int a1, int a2)
{
    int i = index_0;
    if (i >= 0 && i < count_4)
        return ((TPlayerProfile*)items_8[i])->SelectScenario_4644C0(a1, a2);
    return 0;
}

// 0x464E10 — copy every record name into a new string table at *out and
// report the selection.
MATCH_FUNC(0x464E10)
int RGE_Game_Info::Names_464E10(char*** out, int* sel)
{
    if (count_4 > 0) {
        *out = (char**)sub_5F8FF0(count_4, 4);
        for (int i = 0; i < count_4; i++)
            sub_499C40((int*)&(*out)[i], ((T43FAB0*)items_8[i])->Other_43FAB0());
        *sel = index_0;
    }
    return count_4;
}

// 0x464E80 — copy every campaign file name into a new string table at *out
// and report the selected record's campaign (0x464420).
MATCH_FUNC(0x464E80)
int RGE_Game_Info::Tables_464E80(char*** out, int* sel)
{
    if (count_c > 0) {
        *out = (char**)sub_5F8FF0(count_c, 4);
        for (int i = 0; i < count_c; i++)
            sub_499C40((int*)&(*out)[i], ((TCampaignFile*)tables_10[i])->Name_4228E0());
        int k = index_0;
        if (k < count_4 && k >= 0)
            *sel = ((TPlayerProfile*)items_8[k])->CampaignIndex_464420();
    }
    return count_c;
}

MATCH_FUNC(0x464F00)
int RGE_Game_Info::ScenarioNames_464F00(int a1, int* sel)
{
    int i = index_0;
    if (i < count_4 && i >= 0) {
        *sel = ((TPlayerProfile*)items_8[i])->GetScenario_464490();
        return ((TPlayerProfile*)items_8[index_0])->ScenarioNames_464500(a1, (int)sel);
    }
    *sel = -1;
    return -1;
}

MATCH_FUNC(0x464F50)
int RGE_Game_Info::GetScenario_464F50()
{
    int i = index_0;
    if (i < count_4 && i >= 0)
        return ((TPlayerProfile*)items_8[i])->GetScenario_464490();
    return -1;
}

MATCH_FUNC(0x464F70)
int RGE_Game_Info::CampaignIndex_464F70()
{
    int i = index_0;
    if (i < count_4 && i >= 0)
        return ((TPlayerProfile*)items_8[i])->CampaignIndex_464420();
    return -1;
}

MATCH_FUNC(0x464F90)
int RGE_Game_Info::ScenarioCount_464F90()
{
    int i = index_0;
    if (i < count_4 && i >= 0)
        return ((TCampaignFile*)items_8[i])->Count_5AC760();
    return -1;
}

MATCH_FUNC(0x464FB0)
void RGE_Game_Info::M_464FB0(int v)
{
    int i = index_0;
    if (i < count_4 && i >= 0)
        ((TPlayerProfile*)items_8[i])->SetInt_464480(v);
}

// 0x464FD0/0x464FF0: the current record's name (0x43FAB0, the folded
// "return this" getter: name_00 is at +0) and profile id (0x464290); both
// bail out when the index is negative.


MATCH_FUNC(0x464FD0)
char* RGE_Game_Info::Other_464FD0()
{
    if (index_0 < 0)
        return 0;
    return ((T43FAB0*)items_8[index_0])->Other_43FAB0();
}

MATCH_FUNC(0x464FF0)
int RGE_Game_Info::ProfileId_464FF0()
{
    if (index_0 < 0)
        return -1;
    return ((TPlayerProfile*)items_8[index_0])->Get_464290();
}


MATCH_FUNC(0x465010)
void RGE_Game_Info::CompleteScenario_465010()
{
    int i = index_0;
    if (i < count_4 && i >= 0)
        ((TPlayerProfile*)items_8[i])->CompleteScenario_464530();
    Save_464A30(name_14);
}

MATCH_FUNC(0x465040)
char RGE_Game_Info::IsScenarioDone_465040(int a1)
{
    int i = index_0;
    if (i < count_4 && i >= 0)
        return ((TPlayerProfile*)items_8[i])->IsScenarioDone_464550(a1);
    return 0;
}

MATCH_FUNC(0x465070)
int RGE_Game_Info::OpenScenario_465070()
{
    int i = index_0;
    if (i < count_4 && i >= 0)
        return ((TPlayerProfile*)items_8[i])->OpenScenario_464580();
    return -1;
}

// 0x465090 — delete record `idx` (0x463D60 + free), close the gap in +0x08
// and pull the current index back when it pointed past the new end.
MATCH_FUNC(0x465090)
void RGE_Game_Info::Remove_465090(int idx)
{
    if (idx >= 0 && idx < count_4) {
        TPlayerProfile* it = (TPlayerProfile*)items_8[idx];
        if (it) {
            it->Free_463D60();
            sub_5F90B0(it);
        }
        for (int i = idx; i < count_4 - 1; i++)
            items_8[i] = items_8[i + 1];
        count_4--;
        if (index_0 == count_4)
            index_0 = count_4 - 1;
    }
}

// 0x465100 — dispatch through the array at +8 using the index at +0.
MATCH_FUNC(0x465100)
void RGE_Game_Info::ReadSetup_465100()
{
    ((TPlayerProfile*)items_8[index_0])->Other_4645A0();
}

// 0x465110 — dispatch through the array at +8 using the index at +0.
MATCH_FUNC(0x465110)
void RGE_Game_Info::ApplySetup_465110()
{
    ((TPlayerProfile*)items_8[index_0])->Other_464610();
}

// 0x465120 — dispatch unless the index is -1.
MATCH_FUNC(0x465120)
void RGE_Game_Info::ReadSetup2_465120()
{
    if (index_0 == -1)
        return;
    ((TPlayerProfile*)items_8[index_0])->Other_4646D0();
}


// 0x465140 — apply the current record's game settings (0x464720); with no
// record, apply a default 0x84-byte settings block through the game object
// (0x5BAB10) while keeping its two bytes 0x5BB140/0x5BB150.
MATCH_FUNC(0x465140)
void RGE_Game_Info::Apply_465140()
{
    ((Fn4378C0_4)sub_4378C0)(((S4647C0App*)g_comm_handler_664520)->f160c, 5, 0x652afc, index_0);
    if (index_0 == -1) {
        T463320Slot* s = (T463320Slot*)sub_5F8F60(0x84);
        s->field_00 = 1;
        s->field_04 = 0xd;
        s->field_08 = 0;
        s->field_0c = 1;
        s->field_10 = 1;
        s->field_14 = 0;
        s->field_18 = 0;
        s->b_5e = 1;
        s->b_5f = 0;
        s->b_60 = 0;
        s->b_61 = 0;
        s->field_64 = 0;
        s->field_68 = 0;
        s->b_6c = 0;
        s->b_6d = 0;
        s->b_6e = 0;
        s->b_6f = 0x4b;
        s->name_70[0] = 0;
        for (int i = 0; i < 9; i++) {
            s->b_1c[i] = 0x1e;
            s->f_28[i] = 0x1e;
            s->b_4c[i] = i + 1;
            s->b_55[i] = 0;
        }
        unsigned char b1 = g_game_6645c4->Get_5BB140();
        unsigned char b2 = g_game_6645c4->Get_5BB150();
        g_game_6645c4->M_5BAB10((int)s);
        g_game_6645c4->SetByte_5BB1E0(b1);
        g_game_6645c4->SetByte_5BB1F0(b2);
        sub_5F90B0(s);
        return;
    }
    ((TPlayerProfile*)items_8[index_0])->M_464720();
}
