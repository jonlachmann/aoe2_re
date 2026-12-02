#include "C_vt6234C8.hpp"
#include "matched_mem.h"

struct T6234C8G { char pad[0x424]; short field_424; };
#include "sim/C_vt62C1E0.hpp"   // game object g_6645c4

// 0x4BDE70 — switch on the +0x81C mode: case 1 reads the short at +0x424 of
// the object stored in the 0x6645C4 global, otherwise return -1. (A switch,
// not an if: the switch form is what picks eax for the global pointer.)
MATCH_FUNC(0x4BDE70)
short C_vt6234C8::M_4BDE70()
{
    switch (field_81C)
    {
    case 1:
        return ((T6234C8G*)ADDR(g_6645c4))->field_424;
    }
    return -1;
}
