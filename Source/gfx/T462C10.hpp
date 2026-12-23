// TCampaignProgress — campaign progress record (0x11C bytes, no vtable): campaign
// file name, selected scenario (+0x100), scenario count (+0x104) with one
// state byte per scenario (+0x108: 0 locked, 2 next, 1 done), the unlocked
// cursor (+0x10C) and the bound campaign file (+0x110). Owned in the
// items_10c table of a TPlayerProfile player profile. Methods 0x462C10..0x463300.
#pragma once
#include "ptrint.h"

#include "Function.hpp"
#include "game/C_cluster_422460.hpp"   // the bound campaign file (+0x110)

// was T462C10
class TCampaignProgress {
public:
    char name_00[0x100];        // +0x000
    int selected_100;              // +0x100
    int scenario_count_104;              // +0x104
    char* flags_108;            // +0x108 allocated at scenario_count_104 bytes
    int unlocked_10c;              // +0x10C cursor
    TCampaignFile* campaign_110; // +0x110
    int field_114;              // +0x114
    int field_118;              // +0x118

    TCampaignProgress(int fd, PTRINT a2, int a3);
    TCampaignProgress(TCampaignFile* t);
    TCampaignProgress* Init_462E00(TCampaignFile* t);
    void Free_462F00();
    void Save_462F30(int fd);
    int Get_463260();
    char Select_463130(int a1, int a2);
    bool NameIs_463180(char* a1);
    int ScenarioNames_4631D0(PTRINT a1, PTRINT a2);
    void Complete_463270();
    char IsDone_4632D0(int a1);
    int OpenSelected_463300();
    void Rebind_462FD0(PTRINT a1, int a2);
    TCampaignProgress* Init_462C10(int fd, PTRINT a2, int a3);
};
