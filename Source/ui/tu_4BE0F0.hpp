// tu_4BE0F0.hpp — the resource-file helpers of ui/tu_4BE0F0.cpp other TUs call (structure pass 4:
// one prototype per callee; the TUs had declared 0x4BE550 with int* / void** outputs).
#pragma once
#include "ptrint.h"

// 0x4BE550 — extract resource (tag, id) to a temp file named into `name`, opened into *out.
PTRINT __cdecl sub_4BE550(int tag, int id, char* name, void** out);
