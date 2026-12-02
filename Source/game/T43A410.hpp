// T43A410 — neutral name for the receiver of the dword setter at 0x43A410
// (+0x25C0). Its only known caller is 0x5E4610 (through a +0x68 pointer); the
// owning class is not identified yet.
#pragma once

#include "Function.hpp"

class T43A410 {
public:
    char pad_00[0x25c0];
    int field_25c0;               // +0x25C0

    void Other_43A410(int v);
};
