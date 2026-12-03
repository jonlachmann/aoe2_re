// C_global_66451C — the 0x47C4-byte game-communications object (anchored at
// the global 0x66451C; skeleton Source/skeleton/game/C_global_66451C_66451C.h).
// Constructor 0x425750 (still the raw-offset S47C4Screen view in free_game.cpp,
// because the native host builds it with the guest layout). The app object
// keeps it at +0x1B0 (0x4207A1 calls 0x428460 on it, 0x420450 calls 0x427120).
// Authoritative layout: merged from the old C_global_66451C, T669558, S_42DEC0 (0x42D5B0/0x42DEC0) (0x428460/
// 0x428470), C_cluster_42AEE0 (0x42AE50/0x42AF40/0x42AF60), S42D1D0
// (0x42AE00/0x42D1D0), S432Accessors (0x432060..0x432CB0), S431680 and the
// +0x15F8/+0x15FC forwarders (0x425650..0x4266B0) views.
// Guest pointer fields use GPTR() so the native host keeps guest offsets.
#pragma once

#include "Function.hpp"
#include "guest_ptr.hpp"

class C_cluster_423AC0;
class C_cluster_437740;
class S438120;
class Sc439CB0;
class S434530;

// 0x38-byte row, 0x1F6 of them under +0x1DD8.
struct S42AF60Row {
    int field_0;                  // +0x00
    int field_4;                  // +0x04
    int field_8;                  // +0x08 heap block
    int field_c;                  // +0x0C
    int slot_10[(0x38 - 0x10) / 4]; // +0x10..+0x38
};

// 0x18-byte row, 0x1F5 of them under +0x1DDC.
struct R42AE50Row18 {
    int field_0;                  // +0x00 heap block
    int field_4;                  // +0x04
    int field_8;                  // +0x08
    int field_c;                  // +0x0C
    int field_10;                 // +0x10
    char pad_14[0x18 - 0x14];
};

class C_global_66451C {
public:
    char pad_00[0x4];
    GPTR(char) field_4;           // +0x04 host options block (0x42FAE0)
    char pad_08[0x1c - 0x8];
    int field_1c;                 // +0x1C (0x42D5B0)
    char pad_20[0x10c8 - 0x20];
    unsigned int field_10c8;      // +0x10C8 turn (0x42F5F0)
    char pad_10cc[0x10e0 - 0x10cc];
    int field_10e0;               // +0x10E0 notify id (0x4316A0)
    int field_10e4;               // +0x10E4 (0x42F5F0)
    char pad_10e8[0x12c8 - 0x10e8];
    GPTR(char) field_12c8;        // +0x12C8 player-name table, 0x80-byte rows (0x42F130)
    GPTR(char) field_12cc;        // +0x12CC second name table, 0x80-byte rows (0x42F130)
    char pad_12d0[0x12d8 - 0x12d0];
    unsigned short count_12d8;    // +0x12D8 player/slot count
    char pad_12da[0x12dc - 0x12da];
    unsigned char guid_12dc[0x10]; // +0x12DC GUID (0x42D0D0)
    char pad_12ec[0x12fc - 0x12ec];
    unsigned char guid_12fc[0x10]; // +0x12FC GUID (0x42D0D0)
    int field_130c;               // +0x130C window handle (0x428470)
    char pad_1310[0x1318 - 0x1310];
    unsigned char guid_1318[0x10]; // +0x1318 GUID compared with +0x12FC/+0x12DC (0x42D0D0)
    char pad_1328[0x1348 - 0x1328];
    int arr_1348[20];             // +0x1348..+0x1398
    int arr_1398[19];             // +0x1398..+0x13E4
    int a_13e4[10];               // +0x13E4, cleared per slot by 0x42AE00
    int a_140c[10];               // +0x140C
    int a_1434[10];               // +0x1434
    char pad_145c[0x14b0 - 0x145c];
    int a_14b0[10];               // +0x14B0
    char pad_14d8[0x15e8 - 0x14d8];
    GPTR(C_cluster_437740) field_15e8; // +0x15E8 0x7D0 object (0x437100)
    char pad_15ec[0x15f0 - 0x15ec];
    GPTR(S434530) field_15f0; // +0x15F0 game-settings source (0x434530 fills a 0x158 block)
    char pad_15f4[0x15f8 - 0x15f4];
    GPTR(S438120) field_15f8;     // +0x15F8 0x1168 object (0x438120)
    GPTR(Sc439CB0) field_15fc;    // +0x15FC 0x7F4 object (0x439CB0)
    char pad_1600[0x160c - 0x1600];
    int field_160c;               // +0x160C log handle (0x4378C0)
    GPTR(C_cluster_423AC0) field_1610; // +0x1610 player settings (0x423AC0) [mD]
    unsigned int field_1614;      // +0x1614 world time of the last settings check (0x426420)
    char pad_1618[0x17e4 - 0x1618];
    int field_17e4;               // +0x17E4 file handle (-1 = closed)
    char pad_17e8[0x17f8 - 0x17e8];
    int field_17f8;               // +0x17F8
    char pad_17fc[0x1a50 - 0x17fc];
    int field_1a50;               // +0x1A50
    char pad_1a54[0x1a64 - 0x1a54];
    int array_1a64[10];           // +0x1A64
    char pad_1a8c[0x1adc - 0x1a8c];
    int array_1adc[10];           // +0x1ADC
    int array_1b04[10];           // +0x1B04
    char pad_1b2c[0x1b7c - 0x1b2c];
    int field_1b7c;               // +0x1B7C
    int array_1b80[10];           // +0x1B80
    char pad_1ba8[0x1bac - 0x1ba8];
    int field_1bac;               // +0x1BAC
    char pad_1bb0[0x1bb4 - 0x1bb0];
    int field_1bb4;               // +0x1BB4
    int field_1bb8;               // +0x1BB8
    char pad_1bbc[0x1c68 - 0x1bbc];
    int field_1c68;               // +0x1C68
    char pad_1c6c[0x1dd8 - 0x1c6c];
    GPTR(S42AF60Row) rows_1DD8;   // +0x1DD8, 0x38-byte rows
    GPTR(R42AE50Row18) rows_1DDC; // +0x1DDC, 0x18-byte rows
    int a_1de0[10];               // +0x1DE0
    char pad_1e08[0x1e30 - 0x1e08];
    unsigned char field_1e30;     // +0x1E30
    unsigned char field_1e31;     // +0x1E31
    char pad_1e32[0x1e38 - 0x1e32];
    int field_1e38;               // +0x1E38 (3 = state checked by 0x42D5B0)
    char pad_1e3c[0x1e44 - 0x1e3c];
    int array_1e44[10];           // +0x1E44
    char pad_1e6c[0x1e74 - 0x1e6c];
    int array_1e74[10];           // +0x1E74 (0x42F130)
    char pad_1e9c[0x1fb4 - 0x1e9c];
    int array_1fb4[10];           // +0x1FB4 player-data state 0..6 (0x42F130)
    char pad_1fdc[0x2008 - 0x1fdc];
    int field_2008;               // +0x2008
    char pad_200C[0x2010 - 0x200C];
    int field_2010;               // +0x2010 host options size (0x42FAE0)
    char pad_2014[0x267C - 0x2014];
    int array_267C[10];           // +0x267C (0x432B30)
    int field_26a4;               // +0x26A4
    char pad_26a8[0x2c44 - 0x26a8];
    int field_2c44;               // +0x2C44
    char pad_2c48[0x352c - 0x2c48];
    int field_352c;               // +0x352C name marker
    char text_3530[0x100];        // +0x3530 copied name buffer
    char pad_3630[0x4700 - 0x3630]; // 0x4308C0 clears bytes at +0x3860 + i*0x20C
    int field_4700;               // +0x4700 game screen (app +0x149C) after a settings check (0x426420)
    char pad_4704[0x47c4 - 0x4704];
    // sizeof == 0x47C4 (operator new size of the 0x425750 object)

    void M_425650(int a1);        // 0x425650
    void M_425680(int a1);        // 0x425680
    void M_4256A0(int a1);        // 0x4256A0
    int M_4263E0(int a1, int a2, int a3, int a4, int a5, int a6, int a7); // 0x4263E0 -> +0x15E8 0x437520
    int M_426420();               // 0x426420 settings check
    void M_4266B0(int a1);        // 0x4266B0
    int M_426740(unsigned int t); // 0x426740
    void M_427120();              // lifted callee at 0x427120
    void M_427550(int a1, char* a2, int a3, int a4, int a5, int a6);
    void M_428460(int a1);        // 0x428460
    void M_428470(int a1, int a2);// 0x428470
    void M_428C20(int a1, int a2);// 0x428C20
    void M_42AE00();              // 0x42AE00
    void M_42AE50();              // 0x42AE50
    int Count_42AF40();           // 0x42AF40
    void M_42AF60(int arg);       // 0x42AF60
    void M_42D1D0();              // 0x42D1D0
    int M_42D470();               // 0x42D470 (also C_cluster_42A9F0::Get_42D470) [mD]
    int M_42D490();               // 0x42D490 [mD]
    int M_42D0D0();               // 0x42D0D0 session status code 1..15
    int M_42D210();               // 0x42D210 field_1e38 == 4 (S42D210 in free_game.cpp)
    int M_42D580(unsigned int player); // 0x42D580 player state (2 = human, 4 = ...)
    void M_42F540(int player, int* a2, int* civ, unsigned int* slot, int* ready,
                  int* color, int* team, int* a8, int* a9); // 0x42F540
    int M_42F5C0(int player);     // 0x42F5C0
    int M_42F5F0();               // 0x42F5F0
    int M_42F640();               // 0x42F640
    int M_42FAE0(char* buf, unsigned int len); // 0x42FAE0 host options block
    void M_42FB90();              // 0x42FB90
    int M_431CD0(int player);     // 0x431CD0 load percentage (-1 = none)
    int M_42DB70(int player);     // 0x42DB70
    int M_42DBB0();               // 0x42DBB0
    void M_42E3D0(int v);         // 0x42E3D0
    void M_4266D0();              // 0x4266D0
    int M_42F680();               // 0x42F680 [mD]
    void M_433350();              // 0x433350 [mD]
    void M_42D5B0(unsigned int a1, int a2); // 0x42D5B0
    int M_42D610(unsigned int i); // 0x42D610
    void M_42DEC0(unsigned int a1, int a2, int a3, int a4); // 0x42DEC0
    void M_42F130(int a1, int a2);// 0x42F130
    void M_42F3E0(int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8, int a9, int a10); // 0x42F3E0
    int Get_42FBC0();
    void Init_42FD20();
    void Init_42FD60();
    void Hook_4308C0();           // 0x4308C0
    void M_431680();              // 0x431680
    void Hook_4316A0();           // 0x4316A0
    void Other_431710();          // 0x431710
    int M_431740();               // 0x431740 field_17e4 != -1
    int M_431750();               // 0x431750 field_1a50 != -1
    int Get2C44_432060();
    int Get1E31_432100();
    void Set1C68_4329B0(int v);
    void Set_432B30(int index, int v);
    int Get26A4_432B50();
    void Set26A4_432B60(int v);
    void M_432C50(int a1, char* a2);
    int Get352C_432CB0();
    void M_432CC0(char* name);    // 0x432CC0
    void M_432D30();              // 0x432D30
    void M_4332E0(void* msg, int to); // 0x4332E0 send a game message (to -1 = all)
};

// The global 0x664520 holds this object (0x41DF9A: g_664520 = app+0x1B0).
// 0x66451C itself holds the registry object (app+0x1D4, 0x41BB96).
extern C_global_66451C* g_664520;
