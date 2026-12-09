// C_vt62D080 — vtable class 0x62D080. Owner header created by the S6 structure pass:
// methods are declared here as their bodies are folded out of TU-local views;
// the fields (and vtable slots) present are the ones those views used, placed at
// their offsets; the rest of the layout and the base class are not modelled yet.
#pragma once

#include "Function.hpp"

class C_vt62D080 {
public:
    int vtbl_00;                  // +0x00
    char pad_4[0xc0];
    int field_c4;                 // +0xC4
    char pad_c8[0x2a4];
    void* table_36c;              // +0x36C
    char pad_370[0x4];
    int table_n_374;              // +0x374
    char pad_378[0x538];
    int field_8b0;                // +0x8B0
    int field_8b4;                // +0x8B4
    int field_8b8;                // +0x8B8
    int field_8bc;                // +0x8BC
    int field_8c0;                // +0x8C0
    int field_8c4;                // +0x8C4
    int field_8c8;                // +0x8C8
    int field_8cc;                // +0x8CC
    int field_8d0[10];            // +0x8D0
    int field_8f8[10];            // +0x8F8
    int field_920;                // +0x920
    void Init_5D1F50();
    C_vt62D080* Init_5DEF00();
    void Dtor_5DEFD0();
    C_vt62D080* Delete_5DEFB0(int flags);
};
