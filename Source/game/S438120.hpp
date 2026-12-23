// TCommSpeedControl — the 0x1168-byte object the comm handler (TCommunications_Handler, 0x425750)
// news into +0x15F8. Constructor 0x438120; dword setter 0x438620 (+0x118).
#pragma once

#include "Function.hpp"

class S4BEF50;
class TCommunications_Handler;

// was S438120
class TCommSpeedControl {
public:
    char pad_00[0x100];
    S4BEF50* turnTimer_100;           // +0x100
    S4BEF50* frameTimer_104;           // +0x104
    TCommunications_Handler* comm_108;   // +0x108 the comm object
    char pad_10c[0x118 - 0x10c];
    int field_118;                // +0x118 set by 0x438620
    int buf_11c;                // +0x11C
    int pendingBuf_120;                // +0x120
    int bufLeft_124;                // +0x124
    int field_128;                // +0x128
    int gran_12c;                // +0x12C
    int pendingGran_130;                // +0x130
    int field_134;                // +0x134
    int field_138;                // +0x138
    int pad_13c;
    int pendingTurn_140;                // +0x140
    int latency_144[10];              // +0x144
    int arr_16c[10];              // +0x16C
    short arr_194[10];            // +0x194 ?
    short arr_1a8[10];            // +0x1A8
    int playerFrame_1bc[10];              // +0x1BC
    int playerLatency_1e4[10];              // +0x1E4
    int maxLatency_20c;                // +0x20C
    int field_210;                // +0x210
    int optBuf_214;                // +0x214
    int optGran_218;                // +0x218
    int pad_21c;
    int field_220;                // +0x220
    int field_224;                // +0x224
    int field_228;
    int field_22c;
    int field_230;
    int field_234;
    int speedAdjusts_238;
    int field_23c;
    int historyPos_240;                // +0x240
    int latencyHistory_244[10][20];          // +0x244
    char text_564[0xd64 - 0x564]; // +0x564 settings summary (0x4382F0)
    char tmp_d64[0x1168 - 0xd64]; // +0xD64 sprintf scratch (0x4382F0)

    TCommSpeedControl* Init_438120(TCommunications_Handler* a1);
    void Destroy_4382B0();
    char* Summary_4382F0();
    void SetPlayerSpeed_438550(unsigned int player, unsigned char a2, unsigned char a3);
    void SetLatency_438590(unsigned int player, unsigned int a2);
    void ScheduleSpeed_4385F0(int a1, int a2, int a3);
    int GetSpeedAdjusts_438630();
    int M_438640();
    int GetBufLeft_438680();
    int M_438690();
    void ApplyScheduledSpeed_4386A0();
    void StartTurn_438700();
    int M_438730(unsigned int a1);
    void M_438820();
    void AddLatencySample_438840(int a1, int a2);
    int M_438880();                 // 0x438880 [mD]
    int GetLatency_4388F0(unsigned int player); // 0x4388F0 [mD]
    void SetInt_438620(int v);
    int Latency_438910(unsigned int player); // 0x438910 [mD]
    char* MeOptimalText_438A00();               // 0x438A00 [mD]
    char* BufText_438A40(int player);     // 0x438A40 [mD]
    TCommSpeedControl* LatencyText_438950();            // 0x438950 [mD]
    char* PlrSpeedText_438AA0();               // 0x438AA0 [mD]
    int OptimalBuf_438B80();                 // 0x438B80 [mD]
    int M_438C00();                  // 0x438C00 average of the last 50 frame times
    int OptimalGran_438C10();                 // 0x438C10 [mD]
    int AdjustSpeed_438C50(int* a1, int* a2, int a3); // 0x438C50 [mD]
};
