// TRIBE_Scenario_Header — vtable class 0x62C470. Owner header created by the S6 structure pass:
// methods are declared here as their bodies are folded out of TU-local views;
// the field layout and base class are not modelled yet.
#pragma once

#include "Function.hpp"

// Derives the 0x4CD260/0x4CD320 base (vptr +0x00, own fields from +0x14).
// vtable 0x62C470 (was C_vt62C470)
class TRIBE_Scenario_Header {
public:
    void* vtbl_00;
    int error_4;
    int version_8;
    int timestamp_c;
    char* text_10;
    int f14;                      // +0x14 (master 0x5C21A0)
    int f18;                      // +0x18 (master 0x4CF690)
    void Save_5C0A70(int fd);     // 0x5C0A70 save (base 0x4CD430, then +0x14/+0x18)
    TRIBE_Scenario_Header* D_5C09B0(int flags);   // 0x5C09B0 scalar deleting dtor (slot 0)
    int Size_5C0A60();
    void Dtor_5C09D0();
};
