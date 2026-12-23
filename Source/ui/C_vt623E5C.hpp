// RGE_Scenario — vtable class 0x623E5C. Owner header created by the S6 structure pass:
// methods are declared here as their bodies are folded out of TU-local views;
// the field layout and base class are not modelled yet.
#pragma once
#include "ptrint.h"

#include "Function.hpp"

class T623E5CSub {                 // +0x04 helper (0x595DF0 ctor), slot 0 = deleting dtor
public:
    virtual void Delete(int flags);
    void Save_595E70(int fd);     // 0x595E70
};
class T623E5C19F0 {                // +0x19F0 owned object (dtor 0x4A9CA0)
public:
    T623E5C19F0(char* name, int a2, int a3, PTRINT a4, int a5);  // 0x4A9AE0
    ~T623E5C19F0();               // 0x4A9CA0 (same body as Dtor_4A9CA0)
    void Dtor_4A9CA0();
    void Save_4A9D00(int fd);     // 0x4A9D00
    int loaded_0;                  // +0x00 loaded
    char pad_04[PAD(0x24 - 4, 52)];        // 0x24 bytes
};

// vtable 0x623E5C (was C_vt623E5C)
class RGE_Scenario {
public:
    void* vtbl_00;
    T623E5CSub* sub_04;           // +0x04
    PTRINT owner_08;                 // +0x08
    char flag_0c;                 // +0x0C
    char rows_0d[16][0x100];      // +0x0D player names
    char pad_100d[3];
    int ids_1010[16];             // +0x1010 player name string ids
    char* str_1050;               // +0x1050 always allocated
    char* str_1054;               // +0x1054
    char* str_1058;               // +0x1058
    char* str_105c;               // +0x105C
    char* str_1060;               // +0x1060
    char* str_1064;               // +0x1064
    int slots_1068[5];            // +0x1068..+0x1078 string ids
    char pad_107c[0x131c - 0x107c];
    char* str_131c[16];           // +0x131C
    char* str_135c[16];           // +0x135C
    char* str_139c[16];           // +0x139C
    unsigned char b_13dc[16];     // +0x13DC
    char* str_13ec[16];           // +0x13EC
    char* str_142c[16];           // +0x142C
    char* str_146c[16];           // +0x146C
    int len_14ac[16];             // +0x14AC (+0x13EC sizes)
    int len_14ec[16];             // +0x14EC (+0x142C sizes)
    int len_152c[16];             // +0x152C (+0x146C sizes)
    char str_156c[0xe0];          // +0x156C
    char str_164c[0xe0];          // +0x164C
    char str_172c[0xe0];          // +0x172C
    char str_180c[0xe0];          // +0x180C
    float ver_18ec;               // +0x18EC
    int a_18f0[16];               // +0x18F0
    int a_1930[16];               // +0x1930
    int a_1970[16];               // +0x1970
    int a_19b0[16];               // +0x19B0
    T623E5C19F0* obj_19f0;        // +0x19F0

    RGE_Scenario* D_4CD5A0(int flags);   // 0x4CD5A0 scalar deleting dtor (slot 0)
    void Dtor_4CE010();                // 0x4CE010 dtor body
    void Reset_4CE130();               // 0x4CE130 reset the sixteen player slots
    float Version_4CEAD0();            // 0x4CEAD0 current version (1.21f)
    void Save_4CEDF0(int fd);          // 0x4CEDF0 slot 3
};
