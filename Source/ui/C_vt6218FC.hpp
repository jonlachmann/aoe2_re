// C_vt6218FC — vtable class 0x6218FC. Owner header created by the S6 structure pass:
// methods are declared here as their bodies are folded out of TU-local views;
// the fields (and vtable slots) present are the ones those views used, placed at
// their offsets; the rest of the layout and the base class are not modelled yet.
#pragma once

#include "ptrint.h"
#include "Function.hpp"
#include "app/C_vt61CE24.hpp"     // Vector3

class TUGOrder;   // authoritative view in ui/TUGOrder.hpp
class C_vt6218FC {
public:
    char pad_00[PAD(0x10, 20)];            // +0x00 vptr + pad
    Vector3 vec_10;               // +0x10
    Vector3 vec_1c;               // +0x1C
    Vector3 vec_28;               // +0x28
    char pad_34[0x40 - 0x34];
    Vector3 vec_40;               // +0x40
    Vector3 vec_4c;               // +0x4C
    Vector3 vec_58;               // +0x58
    char pad_64[0xa8 - 0x64];
    TUGOrder* a8;                 // +0xA8
    C_vt6218FC* D_488330(int flags);   // 0x488330 scalar deleting dtor (slot 0)
    void Other_488350();
    int M_488380(Vector3 a, Vector3 b, int c);   // 0x488380 basis build (slot +0x98 call)
};
