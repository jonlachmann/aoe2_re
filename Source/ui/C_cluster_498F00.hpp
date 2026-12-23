// C_cluster_498F00 — the 0x498F00 UI cluster (0x4998B0 message dispatch, +0x24C..+0x270 state).
#pragma once
#include "ptrint.h"

class C_cluster_498F00 {
public:
    char pad_00[0x104];
    unsigned char field_104;      // +0x104 state byte
    char pad_105[0x128 - 0x105];
    unsigned char field_128;      // +0x128 one-shot byte
    char pad_129_2[0x11F];
    int track_248;  // +0x248 aka track_count_248
    int playCount_24c;                // +0x24C counter
    char pad_250[0x25c - 0x250];
    int field_25c;                // +0x25C
    int field_260;                // +0x260
    int field_264;                // +0x264
    char pad_268[0x270 - 0x268];
    int field_270;                // +0x270 gate
    void TrackDone_4999B0();
    void FadeTick_499760();
    void Resume_4995B0();
    void Pause_499510();
    int HandleMessage_4998B0(PTRINT a1, int a2, int a3, PTRINT a4);
};
