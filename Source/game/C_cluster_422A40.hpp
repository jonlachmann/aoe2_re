// TChatLog — the chat log object (global 0x664524, comm handler +0x18): the window that
// receives the chat notifications (+0x00), the per-player "chat to" and "hide" flags
// (+0x04 / +0x2C, players 1..9), the 51-line ring (+0x54, index +0x124, wrapped +0x120)
// and the on-screen chat display (+0x128, sim/S58A780.hpp). Structure pass 4 folded
// S422D50 (its base view), T4ED280Global and the callers' views (T4DCB10Snd, T59D370Chat,
// T422A80Chat, T422A80Call2, T4EE340Net, T422DE0, T41C330G524) into it.
// was C_cluster_422A40
#pragma once
#include "ptrint.h"

#include "Function.hpp"

class S58A780;   // chat display object (sim/S58A780.hpp)
class TChatLog {
public:
    PTRINT window_00;                  // +0x00 window that receives the notifications (HWND as int, 0x422D40)
    int chatTo_04[10];              // +0x04 send chat to player i (1..9)
    int hidden_2c[10];              // +0x2C player i's lines stay off the display (1..9)
    char* lines_54[51];             // +0x54 the line ring
    int wrapped_120;                // +0x120 ring wrapped
    int lineIndex_124;              // +0x124 ring index
    S58A780* display_128;           // +0x128 chat display

    TChatLog* Init_422980(PTRINT window);
    void Destroy_422A40();
    S58A780* GetDisplay_422A70();
    int AddLine_422A80(const char* from, const char* text, int player, int priv);  // 0x422A80 add a log/chat line
    char* GetLine_422CE0(int i);
    void ClearLines_422D00();
    void SetWindow_422D40(PTRINT window);
    void SetChatTo_422D50(int i, int v);
    int GetChatTo_422D70(int i);
    void SetHidden_422D90(int i, int v);
    int GetHidden_422DB0(int i);
    void M_422DD0();
    int M_422DE0(PTRINT sound);
    int LineCount_422E00();         // 0x422E00 the ring size (0x32)
    int Wrapped_422E10();
    int LineIndex_438680();         // 0x438680 (linker-folded with TCommSpeedControl::GetBufLeft_438680): +0x124
};
