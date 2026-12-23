// TRIBE_Dialog_Vote — vtable class 0x6203EC (89 slots), the "Vote System Dialog"
// (drop/resign voting in multiplayer games). Derives from the 0x6225E0 panel_ez
// screen base TDialogPanel (its dtor body 0x45C8B0 calls 0x4B11A0, the TDialogPanel
// dtor); own fields from +0x800.
#pragma once
#include "ptrint.h"

#include "Function.hpp"
#include "ui/C_vt6225E0.hpp"
#include "ui/C_pnl_lst.hpp"
#include "ui/C_pnl_btn.hpp"
#include "ui/C_pnl_edit.hpp"
#include "ui/T51E7F0Entry.hpp"

// vtable 0x6203EC (was C_vt6203EC)
class TRIBE_Dialog_Vote : public TDialogPanel {
public:
    void* child_800;              // +0x800 child slot destroyed by 0x45C8B0
    void* child_804;              // +0x804
    void* child_808;              // +0x808
    void* child_80c;              // +0x80C
    void* arr_810[8];             // +0x810 child slot array (dtor 0x45C8B0)
    void* arr_830[8];             // +0x830 child slot array
    TButtonPanel* buttons_850[8];    // +0x850 per-row vote buttons
    TButtonPanel* btnAbstain_870;    // +0x870 vote state 0 button
    TButtonPanel* btnYes_874;        // +0x874 vote state 2 button
    TButtonPanel* btnNo_878;         // +0x878 vote state 3 button
    TButtonPanel* btnDrop_87c;       // +0x87C drop-player button
    void* field_880;              // +0x880 child slot
    TEditPanel* chatEdit_884;     // +0x884 chat text edit control
    void* field_888;              // +0x888 child slot
    void* field_88c;              // +0x88C child slot
    TListPanel* list_890;          // +0x890 chat history list
    void* field_894;              // +0x894 child slot
    TShape* entry_898;      // +0x898 vote entry shape
    int players_89c[8];           // +0x89C per-row player index
    int voter_8bc[8];             // +0x8BC per-row player index (0 = no vote)
    unsigned long created_8dc;    // +0x8DC creation time (timeGetTime)
    char pad_8e0[0x8e4 - 0x8e0];
    int state_8e4[9];             // +0x8E4 per-player vote state (4 = resigned)
    char pad_908[0x90c - 0x908];
    int saved_90c[9];             // +0x90C vote state before PROBLEM (0x45C100)
    char pad_930[0x938 - 0x930];
    int humans_938;               // +0x938 player count when opened
    PTRINT log_93c;               // +0x93C debug log sink (the comm handler's +0x160C)
    int player_940;               // +0x940 this player (read as a byte by 45BF80)
    char name_944[0xa48 - 0x944]; // +0x944 text/name buffer (0x104 bytes)
    int status_a48;                // +0xA48 status value returned through out
    unsigned int time_a4c;        // +0xA4C last vote-row refresh time

    TRIBE_Dialog_Vote* D_45BDA0(int flags);
    int User_45BDC0(unsigned msg, int player);    // 0x45BDC0 slot +0x64
    int CountHumans_45BE30();     // 0x45BE30 players in state 2
    int CountVoters_45BE60();     // 0x45BE60
    int DropRecommended_45BEE0(int player);   // 0x45BEE0
    void SendVote_45BF80(int status);         // 0x45BF80
    void RefreshRows_45BFD0();                // 0x45BFD0 per-row latency text
    void SetVote_45C2F0(int player, int state);     // 0x45C2F0
    void Close_45C880();          // 0x45C880
    int Notify_45CBA0(TPanel* who, int a2, int a3, int a4); // 0x45CBA0 button notify
    int ChatEdit_Inline_45CBA0(int a2);      // inlined chat-edit branch of 0x45CBA0
    int VoteButtons_Inline_45CBA0(TPanel* who, int a2); // inlined button branch
    int CanSave_45C6E0(char* buffer, int* out);   // 0x45C6E0 can-save status
    int IsHostOrCandidate_45C790();         // 0x45C790 host/candidate test
    void DrawRows_45CD80();              // 0x45CD80 draw the vote rows
    void AddChat_45CE10(int a1);        // 0x45CE10 append player chat line
    int M_4364F0(PTRINT a, PTRINT b);   // screen base WM_USER handler (returns 0)
    void Tick_45C100();           // 0x45C100 per-tick PROBLEM/close check
    int CanContinue_45C4E0();     // 0x45C4E0 game-can-continue status
    int Row_45C100(int player)    // row of `player` (inlined in 0x45C100)
    {
        for (int k = 0; k < 8; k++) {
            if (players_89c[k] == player)
                return k;
        }
        return -1;
    }
};
