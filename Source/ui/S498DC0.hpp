// S498DC0 — shared declaration (identical copies were in ui/C_cluster_498AD0.cpp, ui/C_cluster_498E00.cpp, ui/free_ui.cpp)
#pragma once

// 0x498DC0 — state-byte setter on the 0x4988E0/0x498AD0 object: unchanged
// state returns the +0x114 value, otherwise resets through 0x498AD0, stores
// the byte, and returns the 0x4988E0 result.
// The 0x4988E0/0x498AD0 object also has the mixer sub-device state behind the
// +0x104 mode byte: opened handles at +0x118/+0x250/+0x248, the +0x258 lookup
// key already declared, and the mixer-control window at +0x3D8.
class S498DC0 {
public:
    char pad_00[0x104];
    char field_104;               // +0x104 state byte
    char pad_105[0x108 - 0x105];
    int field_108;                // +0x108 ctor arg 4
    int field_10c;                // +0x10C ctor arg 2
    int field_110;                // +0x110 ctor arg 3
    int field_114;                // +0x114 gate
    int field_118;                // +0x118 opened audio-device handle
    int field_11c[3];             // +0x11C MCI play parms (callback, from, to)
    char field_128;               // +0x128
    char field_129;               // +0x129
    char pad_12a[0x230 - 0x12a];
    int field_230, field_234, field_238, field_23c, field_240, field_244;  // +0x230..+0x244
    int field_248;                // +0x248 mixer-open flag/state word (track count)
    int field_24c;                // +0x24C
    int field_250;                // +0x250 device slot already reported
    int field_254;                // +0x254 published value
    int field_258;                // +0x258 lookup key, reset to -1
    int field_25c, field_260, field_264, field_268;  // +0x25C..+0x268
    int field_26c;                // +0x26C (2000 at init)
    int field_270;                // +0x270
    int field_274;                // +0x274 fade level (0..-10000)
    int field_278;                // +0x278
    int field_27c;                // +0x27C case-1/2 gate
    int field_280;                // +0x280 HMIXER (callback first argument)
    int field_284;                // +0x284 MIXERLINE.cbStruct (0xA8 bytes)
    char pad_288[0x290 - 0x288];
    int field_290;                // +0x290 MIXERLINE.dwLineID
    char pad_294[0x29c - 0x294];
    int field_29c;                // +0x29C MIXERLINE.dwComponentType
    char pad_2a0[0x32c - 0x2a0];
    int field_32c;                // +0x32C MIXERLINECONTROLS.cbStruct (0x18 bytes)
    int field_330;                // +0x330 dwLineID
    int field_334;                // +0x334 dwControlType
    int field_338;                // +0x338 cControls
    int field_33c;                // +0x33C cbmxctrl
    int* field_340;               // +0x340 pamxctrl
    int field_344;                // +0x344 MIXERCONTROL.cbStruct (0x94 bytes)
    int field_348;                // +0x348 dwControlID
    char pad_34c[0x3a8 - 0x34c];
    int field_3a8;                // +0x3A8 span start
    int field_3ac;                // +0x3AC span end
    char pad_3b0[0x3d8 - 0x3b0];
    int field_3d8;                // +0x3D8 MIXERCONTROLDETAILS.cbStruct (0x18 bytes)
    int field_3dc;                // +0x3DC dwControlID
    int field_3e0;                // +0x3E0 cChannels
    int field_3e4;                // +0x3E4 cMultipleItems
    int field_3e8;                // +0x3E8 cbDetails
    int* field_3ec;               // +0x3EC paDetails
    int field_3f0;                // +0x3F0 scaled result
    int field_3f4;                // +0x3F4
    S498DC0* Init_498700(char mode, int a2, int a3, int a4, int a5);
    int M_498BF0();
    void M_498AD0();
    void M_498D80();
    int M_498F80(char* name, int a2, int a3);
    int M_4990E0(int a1, int a2, char* name, int a4, int a5);
    int M_499020(int from, int to, int a3, int a4, int a5);
    int M_499510();
    int M_4995B0();
    int M_498F00(int a1, int a2, int a3);
    void M_499660();
    int M_499690();
    void M_499720();
    void M_499760();
    void M_499850();
    void M_4999B0();
    int M_499A60(char* mode, int* a2, int* a3, int* a4, char* name, int* a6, int* a7);
    int M_4988E0();
    int M_498DC0(char a1);
    void M_498E00(int a1, int a2);
};
