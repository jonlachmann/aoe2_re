// TMusic_System — shared declaration (identical copies were in ui/C_cluster_498AD0.cpp, ui/C_cluster_498E00.cpp, ui/free_ui.cpp)
#pragma once
#include "ptrint.h"
#include "sim/dsound.hpp"

// 0x498DC0 — state-byte setter on the 0x4988E0/0x498AD0 object: unchanged
// state returns the +0x114 value, otherwise resets through 0x498AD0, stores
// the byte, and returns the 0x4988E0 result.
// The 0x4988E0/0x498AD0 object also has the mixer sub-device state behind the
// +0x104 mode byte: opened handles at +0x118/+0x250/+0x248, the +0x258 lookup
// key already declared, and the mixer-control window at +0x3D8.
// was S498DC0
class TMusic_System {
public:
    char pad_00[0x104];
    char mode_104;               // +0x104 state byte
    char pad_105[0x108 - 0x105];
    PTRINT ctor_arg4_108;                // +0x108 ctor arg 4
    PTRINT ctor_arg2_10c;                // +0x10C ctor arg 2
    PTRINT hwnd_110;                // +0x110 ctor arg 3
    int active_114;                // +0x114 gate
    int device_118;                // +0x118 opened audio-device handle
    PTRINT play_parms_11c[3];             // +0x11C MCI play parms (callback, from, to)
    char playing_128;               // +0x128
    char name_129;               // +0x129
    char pad_12a[0x230 - 0x12a];
    int first_230, last_234, current_238, position_23c, loop_240, field_244;  // +0x230..+0x244
    int track_count_248;                // +0x248 mixer-open flag/state word (track count)
    int play_count_24c;                // +0x24C
    int mixer_slot_250;                // +0x250 device slot already reported
    int volume_254;                // +0x254 published value
    int lookup_key_258;                // +0x258 lookup key, reset to -1
    int field_25c, paused_260, deactivated_264, fade_enabled_268;  // +0x25C..+0x268
    int fade_len_26c;                // +0x26C (2000 at init)
    int fading_270;                // +0x270
    int fade_level_274;                // +0x274 fade level (0..-10000)
    int fade_start_278;                // +0x278
    int mixer_open_27c;                // +0x27C case-1/2 gate
    int hmixer_280;                // +0x280 HMIXER (callback first argument)
    TMixLine line_284;             // +0x284
    TMixLineCtrls ctrls_32c;       // +0x32C
    TMixCtrl ctrl_344;             // +0x344
    TMixCtrlDetails details_3d8;   // +0x3D8
    unsigned int level_3f0;        // +0x3F0 the control's value
    int field_3f4;                // +0x3F4
    int field_3f8;                // sizeof 0x3FC
    TMusic_System* Init_498700(char mode, PTRINT a2, PTRINT a3, PTRINT a4, PTRINT a5);
    int OpenMixer_498BF0();
    void Close_498AD0();
    void Dtor_4988D0();
    void CloseMixer_498D80();
    int PlayNamed_498F80(char* name, int a2, int a3);
    int Play_4990E0(int a1, int a2, char* name, int a4, int a5);
    int PlayRange_499020(int from, int to, int a3, int a4, int a5);
    int Pause_499510();
    int Resume_4995B0();
    int PlayTrack_498F00(int a1, int a2, int a3);
    void Forget_499660();
    int Stop_499690();
    void StartFade_499720();
    void FadeTick_499760();
    void EndFade_499850();
    void TrackDone_4999B0();
    int HandleMessage_4998B0(PTRINT a1, int a2, int a3, PTRINT a4);
    int GetState_499A60(char* mode, int* a2, int* a3, int* a4, char* name, int* a6, int* a7);
    int Open_4988E0();
    int SetMode_498DC0(char a1);
    void SetVolume_498E00(int a1, int a2);
};
