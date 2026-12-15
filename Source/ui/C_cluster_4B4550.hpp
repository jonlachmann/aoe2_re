// C_cluster_4B4550 — cluster anchored at 0x4B4550 (ui region).
// This TU carries the single byte-verified IME status forwarder.
#pragma once

#include "Function.hpp"

class C_cluster_4B4550 {
public:
    char pad_00[0x164];
    void* himc_164;             // +0x164

    int GetImeOpenStatus_4B4550();
    void ImmGetOpenStatus_5ED9E8();
};
