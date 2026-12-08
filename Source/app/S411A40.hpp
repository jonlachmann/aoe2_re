// S411A40 — the AI timer table (0x144 bytes, no vtable; the global at
// 0x741F58, new'd at 0x55A110 / 0x55A1D0 by the AI glue): +0x00 the world
// (time at +0x10), then 8 players x 10 timers (ints, -1 = off; timer b of
// player a lives at +((a * 10 + b) * 4 - 0x28), both 1-based). Methods
// 0x411A40..0x411B40.
#pragma once

#include "Function.hpp"

struct T411B40 { char pad_00[0x10]; unsigned int field_10; };   // world: +0x10 time
class S411A40 {
public:
    int field_0;                  // +0x00 world (T411B40*)
    int array_4[0x50];            // +0x04..+0x143 timers
    S411A40* Init_411A40(int v);
    S411A40* Load_411A60(int fd, int owner);
    int Save_411AB0(int fd);
    void M_411AF0(int a, int b);          // disable timer
    void M_411B10(int a, int b, int c);   // set timer to now + c seconds
    int M_411B40(int a, int b);           // timer elapsed
};
