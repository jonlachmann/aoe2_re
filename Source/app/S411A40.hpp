// TAIScriptTimers — the AI timer table (0x144 bytes, no vtable; the global at
// 0x741F58, new'd at 0x55A110 / 0x55A1D0 by the AI glue): +0x00 the world
// (time at +0x10), then 8 players x 10 timers (ints, -1 = off; timer b of
// player a lives at +((a * 10 + b) * 4 - 0x28), both 1-based). Methods
// 0x411A40..0x411B40.
#pragma once
#include "ptrint.h"

#include "Function.hpp"

struct T411B40 { char pad_00[PAD(0x10, 24)]; unsigned int field_10; };   // world: +0x10 time
// engine: AI script timer table ("enable-timer" / "disable-timer" / "timer-triggered")
// was S411A40
class TAIScriptTimers {
public:
    PTRINT world_0;                  // +0x00 world (T411B40*)
    int timers_4[0x50];            // +0x04..+0x143 timers
    TAIScriptTimers* Init_411A40(PTRINT v);
    TAIScriptTimers* Load_411A60(int fd, PTRINT owner);
    int Save_411AB0(int fd);
    void DisableTimer_411AF0(int a, int b);          // disable timer
    void EnableTimer_411B10(int a, int b, int c);   // set timer to now + c seconds
    int TimerTriggered_411B40(int a, int b);           // timer elapsed
};
