// S5BFCC0 — scenario trigger system (0x30 bytes, no vtable): the world's
// +0x298 object (callers load g_game_6645c4->+0x41C->+0x298; the world ticks it
// from 0x5CE62F with its +0xA8 game-speed rate). +0x08 / +0x0C the condition
// (20 types x 16 bytes) and effect (24 types x 23 bytes) field-used tables,
// +0x10/+0x14/+0x18/+0x1C the T5BF470 trigger array / display order / count
// / capacity. Ctor 0x5BFCC0 (callers 0x5CC601 / 0x5CC960); methods
// 0x5BFCC0..0x5C0850.
#pragma once
#include "ptrint.h"

#include "Function.hpp"
#include "sim/T5BF470.hpp"

class T5BFCC0Owner { public: char pad_00[PAD(0xa8, 264)]; float rate_a8; };   // the world
extern double g_scenario_version_65dcf8;
class S5BFCC0 {
public:
    T5BFCC0Owner* owner_00;  // +0x00
    unsigned char flag_04;   // +0x04
    unsigned char** names_08; // +0x08 20 x 16-byte flag rows (0x5C0000)
    unsigned char** names_0c; // +0x0C 24 x 23-byte flag rows
    T5BF470** items_10;      // +0x10
    int* order_14;           // +0x14 display order (indices into items_10)
    int count_18;            // +0x18
    int cap_1c;              // +0x1C
    float accum_20;          // +0x20
    int cur_24;              // +0x24 0x5C0850 iteration: current time
    int pos_28;              // +0x28 next index
    int next_2c;             // +0x2C next larger time (999999 = none)
    S5BFCC0* Init_5BFCC0(T5BFCC0Owner* owner);
    void Init_5C0000();
    S5BFCC0* Load_5BFD10(int fd, T5BFCC0Owner* owner); // 0x5BFD10 load ctor
    void Free_5BFE70();      // 0x5BFE70 dtor body
    void Save_5BFF00(int fd);
    void Tick_5BFF90();
    T5BF470* Add_5C05B0();
    T5BF470* Get_5C06B0(int index);
    void Remove_5C06D0(int index);
    int Move_5C07B0(int from, int to);
    void Restart_5C0840();         // 0x5C0840 restart the 0x5C0850 iteration
    char* Next_5C0850(char* is2);
    unsigned char** Names08_47D9F0();  // 0x47D9F0 folded +0x08 getter
    unsigned char** Names0C_47DA00();  // 0x47DA00 folded +0x0C getter
};

// Views kept under their original names (ui/C_scr_sed.cpp, ui/C_scr_game.cpp
// bind to them): the trigger getter and the +0x18 count getter (both also
// code-folded with unrelated objects).
class S5C06B0 {
public:
    char pad_00[PAD(0x10, 32)];
    PTRINT* array_10;
    char pad_14[PAD(4, 8)];
    int count_18;
    PTRINT Get_5C06B0(int index);
};
class S5C05A0 {
public:
    char pad_00[0x18];
    int Get_5C05A0();
};
