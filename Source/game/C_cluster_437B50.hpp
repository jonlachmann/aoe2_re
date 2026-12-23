// TSessionList — DirectPlay session list (0x4B58C bytes): a count at +0
// and 501 0x268-byte session records filled by the EnumSessions callback
// 0x438080 -> Add_437D90. Constructor 0x437B50 also caches the comm object
// (g_comm_handler_665378), its IDirectPlay4 (g_session_dp_66537C) and its two GUIDs (+0x12DC ->
// 0x665390, +0x12EC -> 0x665380, the application GUID used by 0x437FD0).
// Accessors 0x437CA0/0x437CC0/0x437CE0 (free_game.cpp S437CA0) read
// records' +0x200/+0x204/+0x228 fields.
#pragma once
#include "ptrint.h"

#include "Function.hpp"

class TCommunications_Handler;

struct G437B50 {
    unsigned int Data1;
    NPAD(4, 4)
    unsigned short Data2;
    unsigned short Data3;
    NPAD(8, 4)
    unsigned char Data4[8];
};

struct R437B50 {
    char name_0[0xff];            // +0x000 session name
    char password_ff[0x101];      // +0x0FF password
    int field_200;                // +0x200 name decoded by 0x42E120
    int field_204;                // +0x204
    G437B50 app_208;              // +0x208 guidApplication
    G437B50 inst_218;             // +0x218 guidInstance
    char text_228[0x250 - 0x228]; // +0x228
    int cur_250;                  // +0x250 dwCurrentPlayers
    int max_254;                  // +0x254 dwMaxPlayers
    int user_258;                 // +0x258 dwUser1..4 (all stored here)
    char pad_25c[0x268 - 0x25c];
};

// was C_cluster_437B50
class TSessionList {
public:
    int count_0;                  // +0x00 last record index
    R437B50 rec[501];             // +0x04
    int field_4b58c[5];           // +0x4B58C (the menu allocates 0x4B5A0 bytes)

    TSessionList* Init_437B50(TCommunications_Handler* comm);
    void Log_437BF0();
    void Clear_437C10();
    R437B50* Get_437C60(int i);
    int Get200_437CA0(int i);
    int Get204_437CC0(int i);
    char* Text_437CE0(int i);
    G437B50* GetInst_437D00(int i);
    int Inc_437D60();
    int Add_437D90(G437B50 inst, G437B50 app, int max, PTRINT cur, char* name,
                   char* password, int u1, int u2, int u3, int u4);
    int Enum_437FD0(int all, int fast);
};
