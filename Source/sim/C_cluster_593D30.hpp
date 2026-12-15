// C_cluster_593D30 — sim-region object-identity cluster (no vtable). The
// methods are thiscall on the object at +0x16C0 of the caller scene; 593D30
// relays a flag from the argument object into 593D50.
#pragma once

#include "Function.hpp"

// Argument object shape (the caller's scene object): byte at +0x155.
class S593D30Arg {
public:
    char pad_00[0x155 - 0x00];
    unsigned char b_155;          // +0x155 relayed flag
};

class C_cluster_593D30 {
public:
    int ApplyCiv_593D30(S593D30Arg* a1);
    int ApplyCivTree_593D50(int a1);             // returns 1
};
