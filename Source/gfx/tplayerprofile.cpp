// tplayerprofile.cpp: TU084 of the original link order (0x463320-0x464A30), high confidence; name: inferred: 20 of its 22 functions are TPlayerProfile methods (no name string).
// Classes: nv:0x43C050
// Assembled by Scripts/tu_move.py from Source/gfx/T463320.cpp, Source/gfx/T464FD0.cpp; functions in address order (docs/source_layout.md).

// ---- from Source/gfx/T463320.cpp
// TPlayerProfile — player profile record (methods 0x463320..0x464610), moved out
// of free_gfx.cpp. Layout and notes: gfx/T463320.hpp.
#include "Function.hpp"
#include "matched_mem.h"
#include "gfx/T463320.hpp"

// 0x463320 — record read from file handle fd: 0xff-byte name, three dwords,
// count_108 sub-records (0x462C10, 0x11c bytes each), then two 0x84-byte
// slot blocks. version is compared (as a dword) against the "1.02"/"1.03"/
// "1.04" tags at 0x652A64/0x652A5C/0x652A54; older data gets defaults.
// sub_4BE980 = read(fd, buf, size), cdecl.
extern void __cdecl sub_4BE980(int fd, void* buf, int size);
extern void* __cdecl sub_5F8FF0(unsigned int a1, int a2);
extern void __cdecl sub_5F90B0(void* p);
extern void __cdecl sub_4BEBD0(int fd, void* buf, int n);
extern void __cdecl sub_4378C0(int a1, int a2, int a3, ...);
extern int g_669558;
extern int g_652a54;   // "1.04"
extern int g_652a5c;   // "1.03"
extern int g_652a64;   // "1.02"

// 0x463AC0 — empty campaign record named `name`: no progress records and
// both slot blocks at their defaults (as 0x463320 does for old files).
extern void* __cdecl sub_5F8F60(int n);

// 0x463DF0 — log and write the record to fd (the 0x463320 layout, newest
// "1.04" form: progress records, both slot blocks and the trailing bytes).
typedef void (__cdecl *Fn4378C0_3s)(int a1, int a2, char* a3);

// ---- 0x4645A0 / 0x464610: game-setup read-back / apply through the game
// object g_game_6645c4 (formerly matched as THotkeyTable methods in
// game/C_global_6645C4.cpp; RGE_Game_Info calls them on its TPlayerProfile items).
// Guest-only: slot_134 is passed to the game object as a 32-bit int.
#ifndef MATCHED_NATIVE
#include "sim/C_vt62C1E0.hpp"   // game object g_game_6645c4

#endif

// ---- from Source/gfx/T464FD0.cpp
// RGE_Game_Info — player profile list (app +0x1C; ctor 0x4647C0, methods
// 0x464980..0x465140), moved out of free_gfx.cpp. Layout: gfx/T464FD0.hpp.
#include "Function.hpp"
#include "game/C_global_66451C.hpp"   // structure pass 2: the global
#include "globals.hpp"   // structure pass 2: named guest data
#include "matched_mem.h"
#include "gfx/T464FD0.hpp"
#include "gfx/T463320.hpp"
#include "sim/C_vt62C1E0.hpp"   // game object g_game_6645c4

extern void __cdecl sub_499C40(int* slot, char* src);
typedef void (__cdecl *Fn4378C0_4)(int a1, int a2, int a3, int a4);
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
typedef void (__cdecl *Fn4378C0_3)(int a1, int a2, int a3);
extern int g_652acc;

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

// 0x464FD0/0x464FF0: the current record's name (0x43FAB0, the folded
// "return this" getter: name_00 is at +0) and profile id (0x464290); both
// bail out when the index is negative.


MATCH_FUNC(0x463320)
TPlayerProfile* TPlayerProfile::Init_463320(int fd, int a2, int a3, int version)
{
    campaign_count_110 = a3;
    campaigns_114 = a2;
    field_104 = -1;
    sub_4BE980(fd, name_00, 0xff);
    sub_4BE980(fd, &profile_id_118, 4);
    sub_4BE980(fd, &selected_100, 4);
    sub_4BE980(fd, &count_108, 4);
    if (count_108 > 0) {
        items_10c = (TCampaignProgress**)sub_5F8FF0(count_108, 4);
        for (int i = 0; i < count_108; i++)
            items_10c[i] = new TCampaignProgress(fd, campaigns_114, campaign_count_110);
    } else {
        items_10c = 0;
    }
    slot_134 = new T463320Slot;
    slot_138 = new T463320Slot;
    if (version == g_652a64 || version == g_652a5c || version == g_652a54) {
        sub_4BE980(fd, &slot_134->field_00, 4);
        sub_4BE980(fd, &slot_134->field_04, 4);
        sub_4BE980(fd, &slot_134->field_08, 4);
        sub_4BE980(fd, &slot_134->field_0c, 4);
        sub_4BE980(fd, &slot_134->field_10, 4);
        sub_4BE980(fd, &slot_134->field_14, 4);
        sub_4BE980(fd, &slot_134->field_18, 4);
        sub_4BE980(fd, &slot_134->b_5e, 1);
        sub_4BE980(fd, &slot_134->b_5f, 1);
        sub_4BE980(fd, &slot_134->b_60, 1);
        sub_4BE980(fd, &slot_134->b_61, 1);
        sub_4BE980(fd, &slot_134->field_64, 4);
        sub_4BE980(fd, &slot_134->field_68, 4);
        sub_4BE980(fd, &slot_134->b_6c, 1);
        sub_4BE980(fd, &slot_134->b_6d, 1);
        sub_4BE980(fd, &slot_134->b_6e, 1);
        sub_4BE980(fd, &slot_134->b_6f, 1);
        sub_4BE980(fd, slot_134->name_70, 0x14);
        for (int i = 0; i < 9; i++) {
            sub_4BE980(fd, &slot_134->b_1c[i], 1);
            sub_4BE980(fd, &slot_134->f_28[i], 4);
            sub_4BE980(fd, &slot_134->b_4c[i], 1);
            sub_4BE980(fd, &slot_134->b_55[i], 1);
            sub_4BE980(fd, &flags_128[i], 1);
        }
        sub_4BE980(fd, &field_11c, 4);
        sub_4BE980(fd, &field_120, 4);
        if (version == g_652a54)
            sub_4BE980(fd, &b_13c, 1);
        else
            b_13d = 0;
        sub_4BE980(fd, &slot_138->field_00, 4);
        sub_4BE980(fd, &slot_138->field_04, 4);
        sub_4BE980(fd, &slot_138->field_08, 4);
        sub_4BE980(fd, &slot_138->field_0c, 4);
        sub_4BE980(fd, &slot_138->field_10, 4);
        sub_4BE980(fd, &slot_138->field_14, 4);
        sub_4BE980(fd, &slot_138->field_18, 4);
        sub_4BE980(fd, &slot_138->b_5e, 1);
        sub_4BE980(fd, &slot_138->b_5f, 1);
        sub_4BE980(fd, &slot_138->b_60, 1);
        sub_4BE980(fd, &slot_138->b_61, 1);
        sub_4BE980(fd, &slot_138->field_64, 4);
        sub_4BE980(fd, &slot_138->field_68, 4);
        sub_4BE980(fd, &slot_138->b_6c, 1);
        sub_4BE980(fd, &slot_138->b_6d, 1);
        sub_4BE980(fd, &slot_138->b_6e, 1);
        sub_4BE980(fd, &slot_138->b_6f, 1);
        sub_4BE980(fd, slot_138->name_70, 0x14);
        for (int j = 0; j < 9; j++) {
            sub_4BE980(fd, &slot_138->b_1c[j], 1);
            sub_4BE980(fd, &slot_138->f_28[j], 4);
            sub_4BE980(fd, &slot_138->b_4c[j], 1);
            sub_4BE980(fd, &slot_138->b_55[j], 1);
        }
        if (version == g_652a5c || version == g_652a54)
            sub_4BE980(fd, &field_124, 4);
        else
            field_124 = 3;
        if (version == g_652a54) {
            sub_4BE980(fd, &b_13d, 1);
            sub_4BE980(fd, &b_13e, 1);
        } else {
            b_13d = 0;
            b_13e = 0;
        }
    } else {
        slot_134->field_00 = 1;
        slot_134->field_04 = 0xd;
        slot_134->field_08 = 0;
        slot_134->field_0c = 1;
        slot_134->field_10 = 1;
        slot_134->field_14 = 0;
        slot_134->field_18 = 0;
        slot_134->b_5e = 1;
        slot_134->b_5f = 0;
        slot_134->b_60 = 0;
        slot_134->b_61 = 0;
        slot_134->field_64 = 0;
        slot_134->field_68 = 0;
        slot_134->b_6c = 0;
        slot_134->b_6d = 0;
        slot_134->b_6e = 0;
        slot_134->b_6f = 0x4b;
        slot_134->name_70[0] = 0;
        for (int i = 0; i < 9; i++) {
            slot_134->b_1c[i] = 0x1e;
            slot_134->f_28[i] = 0x1e;
            slot_134->b_4c[i] = i + 1;
            slot_134->b_55[i] = 0;
            flags_128[i] = 1;
        }
        field_11c = 3;
        field_120 = 3;
        slot_138->field_00 = 1;
        slot_138->field_04 = 0xd;
        slot_138->field_08 = 0;
        slot_138->field_0c = 1;
        slot_138->field_10 = 1;
        slot_138->field_14 = 0;
        slot_138->field_18 = 0;
        slot_138->b_5e = 1;
        slot_138->b_5f = 0;
        slot_138->b_60 = 0;
        slot_138->b_61 = 0;
        slot_138->field_64 = 0;
        slot_138->field_68 = 0;
        slot_138->b_6c = 0;
        slot_138->b_6d = 0;
        slot_138->b_6e = 0;
        slot_138->b_6f = 0x4b;
        slot_138->name_70[0] = 0;
        for (int j = 0; j < 9; j++) {
            slot_138->b_1c[j] = 0x1e;
            slot_138->f_28[j] = 0x1e;
            slot_138->b_4c[j] = j + 1;
            slot_138->b_55[j] = 0;
        }
        field_124 = 3;
    }
    return this;
}

MATCH_FUNC(0x463AC0)
TPlayerProfile* TPlayerProfile::Init_463AC0(char* name, int a2, int a3, int a4)
{
    strcpy(name_00, name);
    selected_100 = -1;
    field_104 = -1;
    count_108 = 0;
    items_10c = 0;
    campaign_count_110 = a4;
    campaigns_114 = a3;
    profile_id_118 = a2;
    slot_134 = (T463320Slot*)sub_5F8F60(0x84);
    slot_138 = (T463320Slot*)sub_5F8F60(0x84);
    slot_134->field_00 = 1;
    slot_134->field_04 = 0xd;
    slot_134->field_08 = 0;
    slot_134->field_0c = 1;
    slot_134->field_10 = 1;
    slot_134->field_14 = 0;
    slot_134->field_18 = 0;
    slot_134->b_5e = 1;
    slot_134->b_5f = 0;
    slot_134->b_60 = 0;
    slot_134->b_61 = 0;
    slot_134->field_64 = 0;
    slot_134->field_68 = 0;
    slot_134->b_6c = 0;
    slot_134->b_6d = 0;
    slot_134->b_6e = 0;
    slot_134->b_6f = 0x4b;
    slot_134->name_70[0] = 0;
    for (int i = 0; i < 9; i++) {
        slot_134->b_1c[i] = 0x1e;
        slot_134->f_28[i] = 0x1e;
        slot_134->b_4c[i] = i + 1;
        slot_134->b_55[i] = 0;
        flags_128[i] = 1;
    }
    b_13c = 0;
    field_11c = 3;
    field_120 = 3;
    slot_138->field_00 = 1;
    slot_138->field_04 = 0xd;
    slot_138->field_08 = 0;
    slot_138->field_0c = 1;
    slot_138->field_10 = 1;
    slot_138->field_14 = 0;
    slot_138->field_18 = 0;
    slot_138->b_5e = 1;
    slot_138->b_5f = 0;
    slot_138->b_60 = 0;
    slot_138->b_61 = 0;
    slot_138->field_64 = 0;
    slot_138->field_68 = 0;
    slot_138->b_6c = 0;
    slot_138->b_6d = 0;
    slot_138->b_6e = 0;
    slot_138->b_6f = 0x4b;
    slot_138->name_70[0] = 0;
    for (int j = 0; j < 9; j++) {
        slot_138->b_1c[j] = 0x1e;
        slot_138->f_28[j] = 0x1e;
        slot_138->b_4c[j] = j + 1;
        slot_138->b_55[j] = 0;
    }
    field_124 = 3;
    b_13d = 0;
    b_13e = 0;
    return this;
}

// 0x463D60 — release the progress records and both slot blocks.
MATCH_FUNC(0x463D60)
void TPlayerProfile::Free_463D60()
{
    if (items_10c) {
        for (int i = 0; i < count_108; i++) {
            TCampaignProgress* p = items_10c[i];
            if (p) {
                p->Free_462F00();
                sub_5F90B0(p);
            }
        }
        sub_5F90B0(items_10c);
        items_10c = 0;
        count_108 = 0;
    }
    sub_5F90B0(slot_134);
    sub_5F90B0(slot_138);
}

MATCH_FUNC(0x463DF0)
void TPlayerProfile::Save_463DF0(int fd)
{
    ((Fn4378C0_3s)sub_4378C0)(g_669558, 0x652a6c, name_00);
    sub_4BEBD0(fd, name_00, 0xff);
    sub_4BEBD0(fd, &profile_id_118, 4);
    sub_4BEBD0(fd, &selected_100, 4);
    sub_4BEBD0(fd, &count_108, 4);
    for (int i = 0; i < count_108; i++)
        items_10c[i]->Save_462F30(fd);
    sub_4BEBD0(fd, &slot_134->field_00, 4);
    sub_4BEBD0(fd, &slot_134->field_04, 4);
    sub_4BEBD0(fd, &slot_134->field_08, 4);
    sub_4BEBD0(fd, &slot_134->field_0c, 4);
    sub_4BEBD0(fd, &slot_134->field_10, 4);
    sub_4BEBD0(fd, &slot_134->field_14, 4);
    sub_4BEBD0(fd, &slot_134->field_18, 4);
    sub_4BEBD0(fd, &slot_134->b_5e, 1);
    sub_4BEBD0(fd, &slot_134->b_5f, 1);
    sub_4BEBD0(fd, &slot_134->b_60, 1);
    sub_4BEBD0(fd, &slot_134->b_61, 1);
    sub_4BEBD0(fd, &slot_134->field_64, 4);
    sub_4BEBD0(fd, &slot_134->field_68, 4);
    sub_4BEBD0(fd, &slot_134->b_6c, 1);
    sub_4BEBD0(fd, &slot_134->b_6d, 1);
    sub_4BEBD0(fd, &slot_134->b_6e, 1);
    sub_4BEBD0(fd, &slot_134->b_6f, 1);
    sub_4BEBD0(fd, slot_134->name_70, 0x14);
    for (int j = 0; j < 9; j++) {
        sub_4BEBD0(fd, &slot_134->b_1c[j], 1);
        sub_4BEBD0(fd, &slot_134->f_28[j], 4);
        sub_4BEBD0(fd, &slot_134->b_4c[j], 1);
        sub_4BEBD0(fd, &slot_134->b_55[j], 1);
        sub_4BEBD0(fd, &flags_128[j], 1);
    }
    sub_4BEBD0(fd, &field_11c, 4);
    sub_4BEBD0(fd, &field_120, 4);
    sub_4BEBD0(fd, &b_13c, 1);
    sub_4BEBD0(fd, &slot_138->field_00, 4);
    sub_4BEBD0(fd, &slot_138->field_04, 4);
    sub_4BEBD0(fd, &slot_138->field_08, 4);
    sub_4BEBD0(fd, &slot_138->field_0c, 4);
    sub_4BEBD0(fd, &slot_138->field_10, 4);
    sub_4BEBD0(fd, &slot_138->field_14, 4);
    sub_4BEBD0(fd, &slot_138->field_18, 4);
    sub_4BEBD0(fd, &slot_138->b_5e, 1);
    sub_4BEBD0(fd, &slot_138->b_5f, 1);
    sub_4BEBD0(fd, &slot_138->b_60, 1);
    sub_4BEBD0(fd, &slot_138->b_61, 1);
    sub_4BEBD0(fd, &slot_138->field_64, 4);
    sub_4BEBD0(fd, &slot_138->field_68, 4);
    sub_4BEBD0(fd, &slot_138->b_6c, 1);
    sub_4BEBD0(fd, &slot_138->b_6d, 1);
    sub_4BEBD0(fd, &slot_138->b_6e, 1);
    sub_4BEBD0(fd, &slot_138->b_6f, 1);
    sub_4BEBD0(fd, slot_138->name_70, 0x14);
    for (int k = 0; k < 9; k++) {
        sub_4BEBD0(fd, &slot_138->b_1c[k], 1);
        sub_4BEBD0(fd, &slot_138->f_28[k], 4);
        sub_4BEBD0(fd, &slot_138->b_4c[k], 1);
        sub_4BEBD0(fd, &slot_138->b_55[k], 1);
    }
    sub_4BEBD0(fd, &field_124, 4);
    sub_4BEBD0(fd, &b_13d, 1);
    sub_4BEBD0(fd, &b_13e, 1);
}

// 0x464240 — store the two forwarded args at +0x110/+0x114 and pass them to
// every record in the items table.
MATCH_FUNC(0x464240)
void TPlayerProfile::SetCampaigns_464240(int a1, int a2)
{
    campaign_count_110 = a2;
    campaigns_114 = a1;
    for (int i = 0; i < count_108; i++)
        items_10c[i]->Rebind_462FD0(campaigns_114, campaign_count_110);
}

MATCH_FUNC(0x464290)
int TPlayerProfile::Get_464290()
{
    return profile_id_118;
}

// 0x4642A0 — copy the caller's string into this record's 0xff-byte name at
// +0x00 with VC6's inline strcpy (scan + rep movsd/movsb).
#pragma intrinsic(strcpy)
MATCH_FUNC(0x4642A0)
void TPlayerProfile::SetName_4642A0(char* src)
{
    strcpy(name_00, src);
}
#pragma function(strcpy)

#pragma function(strcpy)
// 0x4642D0 — select the progress record for campaign file `idx` of the
// shared table (+0x114, count +0x110), appending a fresh one (0x462E00)
// when none carries its name.
#pragma intrinsic(memcpy)
MATCH_FUNC(0x4642D0)
char TPlayerProfile::SelectCampaign_4642D0(int idx)
{
#ifndef MATCHED_NATIVE   // the campaign table pointer is kept in int field_114
    if (idx < 0 || idx >= campaign_count_110 || ((TCampaignFile**)campaigns_114)[idx] == 0)
        return 0;
    for (int i = 0; i < count_108; i++) {
        if (items_10c[i]->NameIs_463180(((TCampaignFile**)campaigns_114)[idx]->Name_4228E0())) {
            selected_100 = i;
            return 1;
        }
    }
    TCampaignProgress** nb = (TCampaignProgress**)sub_5F8FF0(count_108 + 1, 4);
    if (items_10c)
        memcpy(nb, items_10c, count_108 * 4);
    sub_5F90B0(items_10c);
    items_10c = nb;
    items_10c[count_108] = new TCampaignProgress(((TCampaignFile**)campaigns_114)[idx]);
    selected_100 = count_108;
    count_108++;
#endif
    return 1;
}
#pragma function(memcpy)
#pragma intrinsic(strcpy)

#pragma function(memcpy)
#pragma function(strcpy)
// 0x464420 — index in the shared campaign table of the selected progress
// record's campaign, -1 when nothing matches.
MATCH_FUNC(0x464420)
int TPlayerProfile::CampaignIndex_464420()
{
#ifndef MATCHED_NATIVE   // the campaign table pointer is kept in int field_114
    if (selected_100 >= 0 && selected_100 < count_108) {
        for (int i = 0; i < campaign_count_110; i++)
            if (items_10c[selected_100]->NameIs_463180(((TCampaignFile**)campaigns_114)[i]->Name_4228E0()))
                return i;
    }
#endif
    return -1;
}
#pragma intrinsic(memcpy)
#pragma intrinsic(strcpy)

#pragma function(memcpy)
#pragma function(strcpy)
MATCH_FUNC(0x464480)
void TPlayerProfile::SetInt_464480(int v)
{
    field_104 = v;
}
#pragma intrinsic(memcpy)
#pragma intrinsic(strcpy)

#pragma function(memcpy)
#pragma function(strcpy)
// 0x464490..0x464580 — forwarders to the selected progress record
// items_10c[field_100]; 0x464490/0x4644C0 also require a non-zero
// campaign-table slot (+0x114)[field_100].
MATCH_FUNC(0x464490)
int TPlayerProfile::GetScenario_464490()
{
    int i = selected_100;
    if (i <= -1)
        return -1;
    if (((int*)campaigns_114)[i] == 0)
        return -1;
    return items_10c[i]->Get_463260();
}
#pragma intrinsic(memcpy)
#pragma intrinsic(strcpy)

#pragma function(memcpy)
#pragma function(strcpy)
MATCH_FUNC(0x4644C0)
char TPlayerProfile::SelectScenario_4644C0(int a1, int a2)
{
    int i = selected_100;
    if (i > -1 && ((int*)campaigns_114)[i] != 0)
        return items_10c[i]->Select_463130(a1, a2);
    return 0;
}
#pragma intrinsic(memcpy)
#pragma intrinsic(strcpy)

#pragma function(memcpy)
#pragma function(strcpy)
MATCH_FUNC(0x464500)
int TPlayerProfile::ScenarioNames_464500(int a1, int a2)
{
    int i = selected_100;
    if (i > -1)
        return items_10c[i]->ScenarioNames_4631D0(a1, a2);
    return 0;
}
#pragma intrinsic(memcpy)
#pragma intrinsic(strcpy)

#pragma function(memcpy)
#pragma function(strcpy)
MATCH_FUNC(0x464530)
void TPlayerProfile::CompleteScenario_464530()
{
    int i = selected_100;
    if (i > -1)
        items_10c[i]->Complete_463270();
}
#pragma intrinsic(memcpy)
#pragma intrinsic(strcpy)

#pragma function(memcpy)
#pragma function(strcpy)
MATCH_FUNC(0x464550)
char TPlayerProfile::IsScenarioDone_464550(int a1)
{
    int i = selected_100;
    if (i > -1)
        return items_10c[i]->IsDone_4632D0(a1);
    return 0;
}
#pragma intrinsic(memcpy)
#pragma intrinsic(strcpy)

#pragma function(memcpy)
#pragma function(strcpy)
// 0x464580 — tail-forward the selected record's 0x463300 string-table access,
// or -1 when no index is selected.
MATCH_FUNC(0x464580)
int TPlayerProfile::OpenScenario_464580()
{
    int i = selected_100;
    if (i > -1)
        return items_10c[i]->OpenSelected_463300();
    return -1;
}
#pragma intrinsic(memcpy)
#pragma intrinsic(strcpy)

#pragma function(memcpy)
#pragma function(strcpy)
#ifndef MATCHED_NATIVE
// 0x4645A0 — read-back counterpart of 0x464610: run 0x5BAC30 on +0x134, then
// copy the game object's +0x9B3/+0x9BE ints, the nine +0x9C0 bytes and
// condition CA into +0x11C/+0x120/+0x128[]/+0x13C.
MATCH_FUNC(0x4645A0)
void TPlayerProfile::Other_4645A0()
{
    g_game_6645c4->ReadSettings_5BAC30((int)slot_134);
    field_11c = g_game_6645c4->Get9B3_4219F0();
    field_120 = g_game_6645c4->Get9BE_4219E0();
    for (int i = 0; i < 9; i++)
    {
        flags_128[i] = g_game_6645c4->GetIndexed9C0_421A00(i);
    }
    b_13c = g_game_6645c4->GetCA_421D60();
}
#endif
#pragma intrinsic(memcpy)
#pragma intrinsic(strcpy)

#pragma function(memcpy)
#pragma function(strcpy)
#ifndef MATCHED_NATIVE
// 0x464610 — sync the game object's read/write bytes and nine-cell table:
// read +0x123D/+0x123E (0x5BB140/0x5BB150), run 0x5BAB10 on +0x134, write the
// two bytes back (0x5BB1E0/0x5BB1F0), set +0x9B3/+0x9BE from +0x11C/+0x120
// (0x421B90/0x421C20), copy +0x128[0..8] into the +0x9C0 table (0x421C30,
// zero-extended), and condition CA from +0x13C (0x421D90).
MATCH_FUNC(0x464610)
void TPlayerProfile::Other_464610()
{
    unsigned char a = g_game_6645c4->Get_5BB140();
    unsigned char b = g_game_6645c4->Get_5BB150();
    g_game_6645c4->M_5BAB10((int)slot_134);
    g_game_6645c4->SetByte_5BB1E0(a);
    g_game_6645c4->SetByte_5BB1F0(b);
    g_game_6645c4->Set9B3_421B90(field_11c);
    g_game_6645c4->Set9BE_421C20(field_120);
    for (int i = 0; i < 9; i++)
    {
        g_game_6645c4->Set_421C30(i, (unsigned char)flags_128[i]);
    }
    g_game_6645c4->ConditionCA_421D90(b_13c);
}
#endif
#pragma intrinsic(memcpy)
#pragma intrinsic(strcpy)

#pragma function(memcpy)
#pragma function(strcpy)
#ifndef MATCHED_NATIVE
// 0x4646D0 — read back the second setup slot: run 0x5BAC30 on +0x138, then
// copy the game object's +0x9BE int and conditions CA/C9 into +0x124/+0x13D/+0x13E.
MATCH_FUNC(0x4646D0)
void TPlayerProfile::Other_4646D0()
{
    g_game_6645c4->ReadSettings_5BAC30((int)slot_138);
    field_124 = g_game_6645c4->Get9BE_4219E0();
    b_13d = g_game_6645c4->GetCA_421D60();
    b_13e = g_game_6645c4->GetC9_421D50();
}
#endif
#pragma intrinsic(memcpy)
#pragma intrinsic(strcpy)

#pragma function(memcpy)
#pragma function(strcpy)
#ifndef MATCHED_NATIVE
// 0x464720 — apply the second setup slot (+0x138) like 0x464610: keep the
// +0x123D/+0x123E bytes across 0x5BAB10, set +0x9BE from +0x124 and
// conditions C9/CA from +0x13E/+0x13D.
MATCH_FUNC(0x464720)
void TPlayerProfile::M_464720()
{
    unsigned char a = g_game_6645c4->Get_5BB140();
    unsigned char b = g_game_6645c4->Get_5BB150();
    g_game_6645c4->M_5BAB10((int)slot_138);
    g_game_6645c4->SetByte_5BB1E0(a);
    g_game_6645c4->SetByte_5BB1F0(b);
    g_game_6645c4->Set9BE_421C20(field_124);
    g_game_6645c4->ConditionC9_421D70(b_13e);
    g_game_6645c4->ConditionCA_421D90(b_13d);
}
#endif
#pragma intrinsic(memcpy)
#pragma intrinsic(strcpy)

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
            ((Fn4378C0_3)sub_4378C0)(g_comm_handler_664520->log_160c, 5, 0x652aa4);
            sub_4BE980(fd, &next_id_118, 4);
            sub_4BE980(fd, &index_0, 4);
            sub_4BE980(fd, &count_4, 4);
            int i = 0;
            if (count_4 > 0) {
                items_8 = (char**)sub_5F8FF0(count_4, 4);
                for (; i < count_4; i++)
                    items_8[i] = (char*)new TPlayerProfile(fd, tables_10, count_c, version);
                sub_4378C0(g_comm_handler_664520->log_160c, 5, 0x652a84, i);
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

#pragma function(strcpy)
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
#pragma intrinsic(strcpy)
