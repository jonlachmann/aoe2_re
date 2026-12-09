// C_vt6218FC — vtable class 0x6218FC. Owner header created by the S6 structure pass:
// methods are declared here as their bodies are folded out of TU-local views;
// the fields (and vtable slots) present are the ones those views used, placed at
// their offsets; the rest of the layout and the base class are not modelled yet.
#pragma once

#include "Function.hpp"

class TUGOrder;   // TU-local view in gfx/C_vt620A64.cpp
class C_vt6218FC {
public:
    char pad_0[0xa8];
    TUGOrder* a8;                 // +0xA8
    C_vt6218FC* D_488330(int flags);   // 0x488330 scalar deleting dtor (slot 0)
    void Other_488350();
};
