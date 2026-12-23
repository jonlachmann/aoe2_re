// C_cluster_53D4A0 — class. Owner header created by the S6 structure pass:
// methods are declared here as their bodies are folded out of TU-local views;
// the fields (and vtable slots) present are the ones those views used, placed at
// their offsets; the rest of the layout and the base class are not modelled yet.
#pragma once
#include "ptrint.h"

#include "Function.hpp"

class T53Obj;   // TU-local view in sim/C_cluster_53D4A0.cpp
class TRIBE_Player;   // TU-local view in sim/C_cluster_53D4A0.cpp
class C_cluster_53D4A0 {
public:
    char pad_0[PAD(0x8, 16)];
    PTRINT field_08;                 // +8
    void M_53D4A0(PTRINT a1);
    void NotifyNearby_53D4C0(T53Obj* a1, TRIBE_Player* a2, int a3);
};
