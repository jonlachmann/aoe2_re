// C_cluster_542410 — class. Owner header created by the S6 structure pass:
// methods are declared here as their bodies are folded out of TU-local views;
// the fields (and vtable slots) present are the ones those views used, placed at
// their offsets; the rest of the layout and the base class are not modelled yet.
#pragma once

#include "Function.hpp"

class T542410Unit;   // TU-local view in sim/C_cluster_542410.cpp
class C_cluster_542410 {
public:
    char pad_0[PAD(0x8, 16)];
    T542410Unit* unit_08;         // +0x08
    PTRINT Rate_542410();
    PTRINT M_542660();
    PTRINT M_542680();
};
