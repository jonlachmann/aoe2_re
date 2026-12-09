// C_vt61E15C — vtable class 0x61E15C. Owner header created by the S6 structure pass:
// methods are declared here as their bodies are folded out of TU-local views;
// the fields (and vtable slots) present are the ones those views used, placed at
// their offsets; the rest of the layout and the base class are not modelled yet.
#pragma once

#include "Function.hpp"

class C_vt61E15C {
public:
    int field_00;                 // +0x00 vtable word
    char pad_4[0x4];
    void* field_08;               // +0x08 palette map
    C_vt61E15C* D_423360(int flags);   // 0x423360 scalar deleting dtor (slot 0)
    void Other_4235c0();
};
