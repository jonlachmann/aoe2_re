// C_cluster_52C740 — class; layout promoted from the TU-local view C_cluster_52C740
// (sim/C_cluster_52C740.cpp) by the S6 structure pass.
#pragma once

#include "Function.hpp"

struct T52C740Node;   // sim/C_cluster_52C740.cpp
struct T52C740Value;   // sim/C_cluster_52C740.cpp

class C_cluster_52C740 {
public:
    unsigned int field_00;        // +0x00 bucket count
    T52C740Node** field_04;       // +0x04 buckets

    C_cluster_52C740* Init_52C6B0(int n);
    void Free_52C6F0();
    int Hash_52C740(const char* key);
    T52C740Value* Find_52C7B0(const char* key, T52C740Value* v);
    T52C740Value* Get_52C8C0(const char* key, char kind);
};
