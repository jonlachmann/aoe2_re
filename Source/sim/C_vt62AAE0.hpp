// C_vt62AAE0 — vtable class 0x62AAE0 (skeleton: Source/skeleton/sim/
// C_vt62AAE0_62AAE0.h): the TRIBE command object (base command 0x43Dxxx:
// submit(buf, size, player) 0x43D4A0; +0x04 the game world). 0x58AAA0
// dispatches received packets (0x58AD40 executes kind 0x64); the
// 0x58Dxxx-0x58Exxx methods build packets (kind byte at +0, calloc 0x5F8FF0).
// Guest-layout view.
#pragma once

#include "Function.hpp"
#include "guest_ptr.hpp"

class T43A3F0 {
public:
    void Init_43A3F0();
};

// The tribe player as seen from the commands (C_vt62B5A0).
class T62AAE0Player { public: void AddCosts_5A3780(int id, int tech); };
class T62AAE0Obj { public: char pad_00[0x220]; int f220; };   // +0x220 order pending
class T62AAE0World {
public:
    T62AAE0Obj* Get_5EA420(int id);
    char pad_00[0x4c];
    GPTR(GPTR(T62AAE0Player)) players_4c;  // +0x4C
};

// Command packets.
struct T62AAE0Cmd64 {             // 0x64, 0x10 bytes
    char kind;                    // +0x00
    char pad1[3];
    int id;                       // +0x04
    unsigned char player;         // +0x08
    char pad9;
    short a;                      // +0x0A
    int b;                        // +0x0C
};
struct T62AAE0Cmd66 {             // 0x66, 0x18 + 4*count bytes
    char kind;                    // +0x00
    unsigned char count;          // +0x01
    unsigned char player;         // +0x02
    char pad3;
    int a5;                       // +0x04
    int a6;                       // +0x08
    short a4;                     // +0x0C
    short pade;
    int a7;                       // +0x10
    char b14;                     // +0x14
    char pad15[3];
    int ids[1];                   // +0x18
};
struct T62AAE0Cmd67 {             // 0x67, 0x10 bytes (sub-kind at +1)
    char kind;                    // +0x00
    char sub;                     // +0x01
    short a;                      // +0x02
    short b;                      // +0x04
    char pad6[2];
    union {
        int i8;                   // +0x08
        float f8;
    };
    short c;                      // +0x0C
    short pade;
};

class C_vt62AAE0 {
public:
    char pad_00[4];
    GPTR(T62AAE0World) world_4;   // +0x04

    void M_58AA90();
    void M_58AAA0(void* c);
    void M_43E480(int id, int a, float x, float y);
    void Do64_58AD40(T62AAE0Cmd64* c);
    void Do66_58B050(T62AAE0Cmd66* c);
    void Do67_58BA90(T62AAE0Cmd67* c);
    class T58B050Obj* Find_43A700(int id);
    void M_43E710(int* ids, int count, int id, float x, float y);
    int Submit_43D4A0(void* p, int size, int player);
    void M_58D8D0(int player, int id, int a, int b);
    void M_58DB40(int player, int* ids, int count, int a4, int a5, int a6, int a7);
    void M_58E030(short a, unsigned char b, short c);
    C_vt62AAE0* D_58AA70(int flags);   // 0x58AA70 scalar deleting dtor
};
