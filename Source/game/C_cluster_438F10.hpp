// TSavedGameList — game-side cluster (anchor 0x438F10).
#pragma once

#include "Function.hpp"
#include "ptrint.h"

// 16-byte header block read from each *.mgs file (copied by 0x438FA0).
struct R438F10Data {
    int d[4];
};

// File time, copied and cleared by halves (0x439030).
struct R438F10Time {
    unsigned int lo;
    unsigned int hi;
};

// One saved-game listing record (0x20 bytes), filled by 0x439030.
struct R438F10 {
    char* fileName_0;                // +0x00 heap-copied file name
    int field_4;                  // +0x04
    R438F10Time time_8;           // +0x08 FILETIME ftLastWriteTime (lo, hi)
    R438F10Data data_10;          // +0x10 first 16 bytes of the file
};

// 0x14-byte saved-game header record read by 0x438FD0's formatter.
struct R438FD0Data {
    int field_0;                  // +0x00
    unsigned short field_4;       // +0x04
    unsigned short field_6;       // +0x06
    unsigned char field_8;        // +0x08
    unsigned char field_9;        // +0x09
    unsigned char field_a;        // +0x0A
    unsigned char field_b;        // +0x0B
    unsigned char field_c;        // +0x0C
    unsigned char field_d;        // +0x0D
    unsigned char field_e;        // +0x0E
    unsigned char field_f;        // +0x0F
    unsigned char field_10;       // +0x10
};

// 16-byte GUID compared field by field by 0x4396F0.
struct G4396F0 {
    unsigned int d1;             // +0x00
    unsigned short d2;            // +0x04
    unsigned short d3;            // +0x06
    unsigned char d4[8];          // +0x08
};

// 0xA0-byte player record of the saved-game header, indexed by player number
// (record 0 at header +0x5C4 is never read; 0x4F3560, 0x4F4300, 0x4F4500).
struct R439840Player {
    int used_00;                  // +0x00 slot used
    int type_04;                  // +0x04 player type (1..4)
    char pad_08[0x10 - 0x08];
    char name_10[0x84];           // +0x10
    int colour_94;                // +0x94
    int civ_98;                   // +0x98
    int team_9c;                  // +0x9C
};

// 0xE48-byte saved-game file header (read 0x439840, written 0x439620).
struct R439840Hdr {
    G4396F0 guid_0;               // +0x000 game GUID
    int version_10;                 // +0x010 version (0x11)
    int field_14;                 // +0x014
    int valid_18;                 // +0x018 valid flag (0x439780)
    char name_1c[0x58c - 0x1c];   // +0x01C file name
    int field_58c;                // +0x58C
    int me_590;                // +0x590 own player number (index into players_5c4)
    char pad_594[0x5c4 - 0x594];
    R439840Player players_5c4[9]; // +0x5C4
    char pad_b64[0xc04 - 0xb64];
    int scenario_game_c04;                // +0xC04 scenario game
    char text_c08[0xdfc - 0xc08]; // +0xC08 scenario name
    int field_dfc;                // +0xDFC
    int field_e00;                // +0xE00
    int field_e04;                // +0xE04
    int field_e08;                // +0xE08 (game settings shown by 0x4F3830)
    int field_e0c;                // +0xE0C
    int field_e10;                // +0xE10 (7 / 8 pick the +0xE14 target)
    int field_e14;                // +0xE14
    int field_e18;                // +0xE18
    int field_e1c;                // +0xE1C
    int field_e20;                // +0xE20
    int field_e24;                // +0xE24
    int field_e28;                // +0xE28
    int field_e2c;                // +0xE2C
    int field_e30;                // +0xE30
    int field_e34;                // +0xE34
    int field_e38;                // +0xE38
    float field_e3c;              // +0xE3C
    int field_e40;                // +0xE40
    int field_e44;                // +0xE44
};

// was C_cluster_438F10
class TSavedGameList {
public:
    class TCommunications_Handler* comm_0; // +0x00
    PTRINT log_4;                    // +0x04 the comm object's debug log
    int field_8;                  // +0x08
    R439840Hdr header_c;          // +0x0C the defaults (0x439410)
    R438F10* records_E54;           // +0xE54 0x20-stride record array
    int count_E58;                // +0xE58 record count

    TSavedGameList* Init_438ED0(TCommunications_Handler* comm);
    void Setup_439950();          // 0x439950 log, list and default header
    void LogSpeed_438EB0(PTRINT a1);
    void M_438F10();
    void Dtor_438F00();           // 0x438F00 forwards to 0x438F10
    void Copy_438FA0(R438F10Data* dst, R438F10Data* src);
    void M_438FD0(char* dst, R438FD0Data* src);
    void Scan_439030();
    char* Dir_439610();
    void GetName_4393A0(int i, char* out);
    void Default_439410(R439840Hdr* h);
    int FindGuid_439460(G4396F0* guid, int v, char* out);
    int FindText_439530(char* text, int v, char* out);
    int Save_439620(R439840Hdr* h, char* name);
    int GuidEq_4396F0(G4396F0* a, G4396F0* b);
    int FindValid_439780(G4396F0* guid, char* out);
    int Load_439840(R439840Hdr* h, char* name);
    int Load_439C90(R439840Hdr* h, char* name);
    int FreeSlot_439980(char* out);
    void Delete_439A70(char* name);
    void DeleteTemp_439AE0(G4396F0* guid);
    int SaveAuto_439BD0(R439840Hdr* h);
};
