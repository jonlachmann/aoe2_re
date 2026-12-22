// C_vt62094C — vtable class 0x62094C. Owner header created by the S6 structure pass:
// methods are declared here as their bodies are folded out of TU-local views;
// the fields (and vtable slots) present are the ones those views used, placed at
// their offsets; the rest of the layout and the base class are not modelled yet.
#pragma once

#include "Function.hpp"

struct T4629C0Tech;   // TU-local view in gfx/C_vt62094C.cpp
class T4629C0Player;   // TU-local view in gfx/C_vt62094C.cpp
// vtable 0x62094C (was C_vt62094C)
class RGE_Tech {
public:
    void* vtbl;   // +0x0
    T4629C0Tech* techs_04;        // +0x04
    int count_08;                 // +0x08
    RGE_Tech* D_462650(int flags);   // 0x462650 scalar deleting dtor (slot 0)
    RGE_Tech* Init_462500(int fd);
    RGE_Tech* Init_462670(char* name);
    void Dtor_462850();
    void Save_4628C0(int fd);
    void Apply_4629C0(short id, T4629C0Player* p);
    T4629C0Tech* Get_462B20(short id);
};
