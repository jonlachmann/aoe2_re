// TPlayerProfile — player profile record (0x140 bytes, no vtable): name, selected
// progress record (+0x100), the count_108/items_10c table of TCampaignProgress
// campaign progress records, the shared campaign file table (+0x114, count
// +0x110), and the two 0x84-byte game-setup slot blocks (+0x134/+0x138).
// Ctors 0x463320 (load from fd) / 0x463AC0 (new), methods up to 0x464720.
// Owned in the items_8 table of RGE_Game_Info (the profile list at app +0x1C).
#pragma once
#include "ptrint.h"

#include "Function.hpp"
#include "gfx/T462C10.hpp"

struct T463320Slot {
    int field_00;          // +0x00
    int field_04;          // +0x04
    int field_08;          // +0x08
    int field_0c;          // +0x0c
    int field_10;          // +0x10
    int field_14;          // +0x14
    int field_18;          // +0x18
    char b_1c[9];          // +0x1c
    int f_28[9];           // +0x28
    char b_4c[9];          // +0x4c
    char b_55[9];          // +0x55
    char b_5e;             // +0x5e
    char b_5f;             // +0x5f
    char b_60;             // +0x60
    char b_61;             // +0x61
    int field_64;          // +0x64
    int field_68;          // +0x68
    char b_6c;             // +0x6c
    char b_6d;             // +0x6d
    char b_6e;             // +0x6e
    char b_6f;             // +0x6f
    char name_70[0x14];    // +0x70
};

// was T463320
class TPlayerProfile {
public:
    char name_00[0x100];        // +0x000
    int selected_100;              // +0x100
    int field_104;              // +0x104
    int count_108;              // +0x108
    TCampaignProgress** items_10c;        // +0x10c
    int campaign_count_110;              // +0x110 campaign file count
    PTRINT campaigns_114;              // +0x114 campaign file table (TCampaignFile**)
    int profile_id_118;              // +0x118 profile id
    int field_11c;              // +0x11c
    int field_120;              // +0x120
    int field_124;              // +0x124
    char flags_128[9];          // +0x128
    T463320Slot* slot_134;      // +0x134
    T463320Slot* slot_138;      // +0x138
    char b_13c;                 // +0x13c
    char b_13d;                 // +0x13d
    char b_13e;                 // +0x13e

    // Real ctors (guest-only); their bodies are the Init_ forms below.
    TPlayerProfile(int fd, char** tables, int count, int version);
    TPlayerProfile(char* name, int id, char** tables, int count);
    TPlayerProfile* Init_463320(int fd, int a2, int a3, int version);
    TPlayerProfile* Init_463AC0(char* name, int a2, int a3, int a4);
    void Free_463D60();
    void Save_463DF0(int fd);
    void SetCampaigns_464240(PTRINT a1, int a2);
    int Get_464290();             // +0x118
    void SetName_4642A0(char* src);     // copy name_00
    char SelectCampaign_4642D0(int idx);
    int CampaignIndex_464420();
    void SetInt_464480(int v);    // +0x104
    int GetScenario_464490();
    char SelectScenario_4644C0(int a1, int a2);
    int ScenarioNames_464500(PTRINT a1, PTRINT a2);
    void CompleteScenario_464530();
    char IsScenarioDone_464550(int a1);
    int OpenScenario_464580();
    void Other_4645A0();          // read back the game setup (guest-only)
    void Other_464610();          // apply the game setup (guest-only)
    void Other_4646D0();
    void M_464720();
};
