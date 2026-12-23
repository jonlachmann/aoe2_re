// T43A410 — view of the RGE command object (vtable 0x61E8A0, the world's
// +0x68 sim; TCommand61E8A0 in game/C_vt61E8A0.cpp, which defines 0x43A410):
// the dword setter of its +0x25C0 comm pointer, called from 0x5E4610.
#pragma once
#include "ptrint.h"

#include "Function.hpp"

class T43A410 {
public:
    char pad_00[PAD(0x25c0, 9680)];
    PTRINT comm_25c0;               // +0x25C0

    void SetComm_43A410(PTRINT v);
};
