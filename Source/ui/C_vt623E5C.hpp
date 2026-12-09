// C_vt623E5C — vtable class 0x623E5C. Owner header created by the S6 structure pass:
// methods are declared here as their bodies are folded out of TU-local views;
// the field layout and base class are not modelled yet.
#pragma once

#include "Function.hpp"

class T623E5CSub {                 // +0x04 helper (0x595DF0 ctor), slot 0 = deleting dtor
public:
    virtual void Delete(int flags);
};
class T623E5C19F0 {                // +0x19F0 owned object (dtor 0x4A9CA0)
public:
    void Dtor_4A9CA0();
};

class C_vt623E5C {
public:
    void* vtbl_00;
    T623E5CSub* sub_04;           // +0x04
    char pad_08[0x1050 - 0x08];
    char* str_1050;               // +0x1050 always allocated
    char* str_1054;               // +0x1054
    char* str_1058;               // +0x1058
    char* str_105c;               // +0x105C
    char* str_1060;               // +0x1060
    char* str_1064;               // +0x1064
    char pad_1068[0x131c - 0x1068];
    char* str_131c[16];           // +0x131C
    char* str_135c[16];           // +0x135C
    char* str_139c[16];           // +0x139C
    unsigned char b_13dc[16];     // +0x13DC
    char* str_13ec[16];           // +0x13EC
    char* str_142c[16];           // +0x142C
    char* str_146c[16];           // +0x146C
    char pad_14ac[0x19f0 - 0x14ac];
    T623E5C19F0* obj_19f0;        // +0x19F0

    C_vt623E5C* D_4CD5A0(int flags);   // 0x4CD5A0 scalar deleting dtor (slot 0)
    void Dtor_4CE010();                // 0x4CE010 dtor body
};
