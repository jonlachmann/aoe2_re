// C_cluster_423AC0 — game cluster anchored at 0x423AC0. This TU carries the
// byte-verified reset pair 0x4241B0/0x4242F0 and their shared caller 0x423AC0.
// Fields +0x00/+0x04/+0x08/+0x14/+0x524/+0x544 are proven across those bodies.
#pragma once

#include "Function.hpp"

class C_cluster_423AC0 {
public:
    int field_0;                  // +0x00
    int field_4;                  // +0x04
    int field_8;                  // +0x08
    int field_c;                  // +0x0C countdown (0x424560)
    int field_10;                 // +0x10 countdown reload
    unsigned char field_14;       // +0x14 sequence byte
    char pad_15[0x18 - 0x15];
    int field_18;                 // +0x18 sequence bytes enabled
    int field_1c;                 // +0x1C log file handle (0x424200)
    char buf_20[0x400];           // +0x20 log line buffer
    char text_420[0x104];         // +0x420 (copied by 0x426420)
    int field_524;                // +0x524
    int field_528;                // +0x528 (0x4F0A50 game screen, via g_664520+0x1610)
    int field_52c;                // +0x52C
    int field_530;                // +0x530
    int field_534;                // +0x534
    int field_538;                // +0x538
    int field_53c;                // +0x53C
    int field_540;                // +0x540 0..3 mode
    int field_544;                // +0x544
    int field_548;                // +0x548

    void M_4241B0();
    int M_424320();
    int M_424350();
    int M_424560(unsigned a1, unsigned a2, unsigned a3);
    int M_424620(int* a1, int* a2, int* a3); // 0x424620
    int M_424720();
    int M_424850(int dt); // 0x424850
    int M_424A60(int a1, int a2, int a3); // 0x424A60
    int M_424AF0(int* a1, int* a2, int* a3); // 0x424AF0
    int M_424430(int* a1, int* a2, int* a3); // 0x424430
    int M_4243A0(int a1, int a2, unsigned int a3); // 0x4243A0
    void M_4242F0();
    void M_423AC0();
    int M_423AE0();               // 0x423AE0 write the file header
    int M_423D70();               // 0x423D70 read the file header
    int M_424240(char* name);     // 0x424240 open for playback
    void M_4240E0();
    int M_424110(char* name);
};

// 0x423A70 ctor view of the same 0x54C object as C_cluster_423AC0 (callers in app/C_vt61DF78.cpp and game/free_game.cpp use this name).
class S423A70 {
public:
    int field_0;
    int field_4;
    int field_8;
    char pad_0c[0x14 - 0x0c];
    unsigned char field_14;
    char pad_15[0x1c - 0x15];
    int field_1c;
    char pad_20[0x420 - 0x20];
    unsigned char field_420;
    char pad_421[0x524 - 0x421];
    int field_524;
    int field_528;
    int field_52c;
    int field_530;
    char pad_534[0x53c - 0x534];
    int field_53c;
    int field_540;
    char pad_544[0x548 - 0x544];
    int field_548;
    S423A70* Init_423A70();
};
