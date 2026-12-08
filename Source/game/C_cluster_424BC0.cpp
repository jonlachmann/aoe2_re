// C_cluster_424BC0 — the 8-byte DirectPlay error reporter: the window handle
// (+0x00) and a last-error slot (+0x04). Ctor 0x424BC0; the report method
// 0x424C20 (hr, where) is called by the comm object (its +0x1604, see
// C_global_66451C.cpp / C_cluster_42AEE0.cpp) and the lobby (C_lobby_433550 +0x1C).
// The lobby still uses its T433550Node / T433550Rep views.
#include "game/C_cluster_424BC0.hpp"

MATCH_FUNC(0x424BC0)
S424BC0* S424BC0::Init_424BC0(int v)
{
    field_0 = v;
    field_4 = 0;
    return this;
}
