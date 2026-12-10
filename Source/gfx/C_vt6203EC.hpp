// C_vt6203EC — vtable class 0x6203EC. Owner header created by the S6 structure pass:
// methods are declared here as their bodies are folded out of TU-local views;
// the field layout and base class are not modelled yet.
#pragma once

#include "Function.hpp"

// The "Vote System Dialog" (drop/resign voting in multiplayer games).
class C_vt6203EC {
public:
    char pad_000[0x8dc];
    unsigned long created_8dc;    // +0x8DC creation time (timeGetTime)
    char pad_8e0[0x8e4 - 0x8e0];
    int state_8e4[9];             // +0x8E4 per-player vote state (4 = resigned)
    char pad_908[0x93c - 0x908];
    void* log_93c;                // +0x93C debug log sink
    unsigned char player_940;     // +0x940 this player

    C_vt6203EC* D_45BDA0(int flags);
    int User_45BDC0(unsigned msg, int player);    // 0x45BDC0 slot +0x64
    int CountHumans_45BE30();     // 0x45BE30 players in state 2
    int CountVoters_45BE60();     // 0x45BE60
    int DropRecommended_45BEE0(int player);   // 0x45BEE0
    void SendVote_45BF80(int status);         // 0x45BF80
    void M_45C2F0(int player, int state);     // 0x45C2F0
    void Close_45C880();          // 0x45C880
    int M_4364F0(int a, int b);   // screen base WM_USER handler (returns 0)
};
