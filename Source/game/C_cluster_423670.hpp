// C_cluster_423670 — class. Owner header created by the S6 structure pass:
// methods are declared here as their bodies are folded out of TU-local views;
// the fields (and vtable slots) present are the ones those views used, placed at
// their offsets; the rest of the layout and the base class are not modelled yet.
#pragma once

#include "Function.hpp"

struct R423670;   // TU-local view in game/C_cluster_423670.cpp
class C_cluster_423670 {
public:
    int field_00;                 // +0x00
    char wsa_04[0x214 - 4];       // +0x04 WSADATA
    int wsa_214;                  // +0x214
    unsigned int count_218;       // +0x218 address count
    char pad_21c[0x4];
    R423670* recs_220;            // +0x220
    C_cluster_423670* Ctor_423670(int owner);
    void Reset_423A30();
    char* M_423810();
    int Resolve_423830(char* out);
    int Resolve_423930(char* out);
    void Dtor_4237B0();
    char* M_4238D0(unsigned int i);   // address i: host name (or 0)
    char* M_423900(unsigned int i);   // address i: dotted address (or 0)
};
