// TSyncChecker — the 0x7F4-byte object the comm handler (TCommunications_Handler, 0x425750)
// news into +0x15FC. Constructor 0x439CB0; dword setters 0x43A070..0x43A0B0
// (same this: 0x425650 calls 43A0A0 then 43A090 on +0x15FC, 0x425680/0x4266B0
// call 43A0B0 on it).
#pragma once
#include "ptrint.h"

#include "Function.hpp"

// 0x24-byte record, 0x37 of them from +0x38 (cleared by 0x439CB0).
struct R439CB0Rec {
    int player_0;                  // +0x00
    int field_4;                  // +0x04
    int field_8;                  // +0x08
    int field_c;                  // +0x0C
    int field_10;                 // +0x10
    int field_14;                 // +0x14
    int field_18;                 // +0x18
    int field_1c;                 // +0x1C
    int field_20;                 // +0x20
};

class TCommunications_Handler;
// was Sc439CB0
class TSyncChecker {
public:
    TCommunications_Handler* comm_0;                  // +0x00 owner (the comm handler)
    int field_4;                  // +0x04 = 1000
    int nextCheck_8;                  // +0x08 = 10
    int field_c;                  // +0x0C set by 0x43A090
    int field_10;                 // +0x10 set by 0x43A0A0
    int field_14;                 // +0x14 set by 0x43A0B0
    int field_18;                 // +0x18
    int field_1c;                 // +0x1C
    int recIndex_20;                 // +0x20
    int enabled_24;                 // +0x24
    int field_28;                 // +0x28 set by 0x43A070
    int field_2c;                 // +0x2C
    int field_30;                 // +0x30
    int interval_34;                 // +0x34 = 0x28
    R439CB0Rec recs_38[0x37];     // +0x38..+0x7F4
    // sizeof == 0x7F4 (operator new size at 0x425750)

    TSyncChecker* Init_439CB0(PTRINT a1);
    int* Clear_439D40();
    void SetInt_43A070(int v);
    void Nop_43A080(int, int, int, int, int, int, int, int, int);
    void SetInt_43A090(int v);
    void SetInt_43A0A0(int v);
    void SetInt_43A0B0(int v);
    int AddRecord_439D70(int a1, unsigned a2, unsigned a3, int a4, unsigned a5,
                 int a6, int a7, int a8, int a9);
    int Compare_439E50(int a1, unsigned a2, unsigned a3, int a4, unsigned a5,
                       int a6, int a7, int a8, int a9);
    int Tick_439F40(unsigned now);
    int Compare_43A0C0(int id, int turn);
    int StateBits_43A1F0();
    int SumPlayers_43A300();
};
