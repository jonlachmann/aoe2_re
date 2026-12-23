// C_cluster_437410 — class. Owner header created by the S6 structure pass:
// methods are declared here as their bodies are folded out of TU-local views;
// the fields (and vtable slots) present are the ones those views used, placed at
// their offsets; the rest of the layout and the base class are not modelled yet.
#pragma once

#include "Function.hpp"

class T437420Entry;   // TU-local view in game/C_cluster_437410.cpp
class C_cluster_437410 {
public:
    char pad_0[0x4];
    unsigned int entry_count_04;          // +0x04 entry count
    char pad_8[0x10c];
    T437420Entry* entries_114;        // +0x114 table base
    void MarkRecord_437740(unsigned int a1);
    int M_437420(unsigned int a1, unsigned int a2);
    int M_437410();               // 0x437410 M_437420(0, 0): every entry
};
