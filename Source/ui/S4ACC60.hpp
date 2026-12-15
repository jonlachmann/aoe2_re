// S4ACC60 — shared declaration (identical copies were in ui/C_cluster_4ACB80.cpp, ui/free_ui.cpp)
#pragma once
#include "ui/S4ACC84.hpp"

class S4ACC60World;
class S4ACC60 {
public:
    virtual void V0();
    virtual void V1(int);
    char pad_04[0x84 - 4];
    S4ACC84* field_84;
    char pad_88[0x8c - 0x88];
    S4ACC60World* world_8c;       // +0x8C world (player_count/players_4c)
    char pad_90[0x9c - 0x90];
    int player_id;                // +0x9C owner player slot
    char pad_a0[0xa2 - 0xa0];
    unsigned char field_a2;       // +0xA2 paused/reset gate
    char pad_a3[0xd4 - 0xa3];
    char* table_d4;               // +0xD4 byte table indexed by 4AD440
    char pad_d8[0x154 - 0xd8];
    unsigned char valid_154;      // +0x154 per-player valid flag
    void SetOne_4ACB80();
    void SetTwo_4ACBA0();
    void M_4ACBC0();
    bool Check_4ACC60();
    char M_4ACC80(int* out);      // 0x4ACC80 (167 bytes; owner of +0x8C/+0xD4 layout)
    char Stance_4AD440(int index);
};
