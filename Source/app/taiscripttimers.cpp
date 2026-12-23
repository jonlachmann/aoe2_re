// TAIScriptTimers — the AI timer table (methods 0x411A40..0x411B40), moved out of
// free_app.cpp. Layout and notes: app/S411A40.hpp.
#include "ptrint.h"
#include "Function.hpp"
#include "app/S411A40.hpp"

extern void __cdecl sub_4BE980(int fd, void* buf, int n);
extern void __cdecl sub_4BEBD0(int a1, void* a2, int a3);

// 0x411A40 — ctor: the world in +0x00, all 80 timers off.
MATCH_FUNC(0x411A40)
TAIScriptTimers* TAIScriptTimers::Init_411A40(PTRINT v)
{
    world_0 = v;
    for (int i = 0; i < 0x50; i++)
        timers_4[i] = -1;
    return this;
}

// 0x411A60 — load ctor: 8 x 10 timers from the save file.
MATCH_FUNC(0x411A60)
TAIScriptTimers* TAIScriptTimers::Load_411A60(int fd, PTRINT owner)
{
    world_0 = owner;
    for (int i = 0; i < 8; i++)
        for (int j = 0; j < 10; j++)
            sub_4BE980(fd, &((int (*)[10])timers_4)[i][j], 4);
    return this;
}

MATCH_FUNC(0x411AB0)
int TAIScriptTimers::Save_411AB0(int fd)
{
    int* p = timers_4;
    for (int i = 0; i < 8; i++)
        for (int j = 0; j < 10; j++) {
            sub_4BEBD0(fd, p, 4);
            p++;
        }
    return 1;
}

// 0x411AF0 / 0x411B10 / 0x411B40 — disable / set (world time + c * 1000) /
// test timer b of player a (callers load ecx = [0x741F58]).
MATCH_FUNC(0x411AF0)
void TAIScriptTimers::DisableTimer_411AF0(int a, int b)
{
    int idx = b + a * 10;
    *(int*)((char*)this + idx * 4 - OFF(TAIScriptTimers, 0x28, 0x24)) = -1;
}

MATCH_FUNC(0x411B10)
void TAIScriptTimers::EnableTimer_411B10(int a, int b, int c)
{
    *(int*)((char*)this + (b + a * 10) * 4 - OFF(TAIScriptTimers, 0x28, 0x24)) = (*(T411B40**)this)->field_10 + c * 1000;
}

MATCH_FUNC(0x411B40)
int TAIScriptTimers::TimerTriggered_411B40(int a, int b)
{
    unsigned int v = *(unsigned int*)((char*)this + (b + a * 10) * 4 - OFF(TAIScriptTimers, 0x28, 0x24));
    if (v == (unsigned int)-1)
        return 0;
    return (*(T411B40**)this)->field_10 >= v;
}
