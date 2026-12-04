#include "ui/S47D9F0.hpp"

// 0x47D9F0 — the map object's +0x08 dword getter.
MATCH_FUNC(0x47D9F0)
int S47D9F0::Get_47D9F0()
{
    return *(int*)((char*)this + 0x8);
}
