// S422D50 — shared declaration (identical copies were in game/C_cluster_422A40.cpp, game/free_game.cpp)
#pragma once

// Family 0x422D*: three int arrays in one object:
//   +0x04 : 10 entries (indices 1..9 used by the setters/getters)
//   +0x2C : 10 entries (indices 1..9)
//   +0x54 : 51 entries (indices 0..0x32)
// Setters check i in [1,9]; getters check [0,9] / [0,0x32] and return 0 out of
// range.
class S422D50 {
public:
    char pad_00[4];
    int chatTo_04[10];           // +0x04
    int arr_2c[10];           // +0x2C
    int lines_54[51];           // +0x54

    void AddLine_422A80(char* from, char* text, int a3, int a4); // 0x422A80 add a log/chat line
    void ClearLines_422D00();          // 0x422D00
    void M_422D40(int v);     // 0x422D40
    void SetChatTo_422D50(int i, int v);
    void M_422D90(int i, int v);
    int GetChatTo_422D70(int i);
    int M_422DB0(int i);
    int GetLine_422CE0(int i);
    int Get_422E10();         // 0x422E10 chat ring wrapped
    int GetBufLeft_438680();         // 0x438680 chat line count
};
