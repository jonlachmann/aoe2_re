#include "C_vt61E9CC.hpp"

// 0x443B00 — panel setup: base 0x4A0460 with the first seven args, keep a9
// at +0x16C, clear +0x168.
MATCH_FUNC(0x443B00)
int C_vt61E9CC::Setup_443B00(int a1, int a2, int a3, int a4, int a5, int a6, int a7,
                             int a8, int a9)
{
    field_16c = a9;
    field_168 = 0;
    Setup_4A0460(a1, a2, a3, a4, a5, a6, a7);
    return 1;
}
