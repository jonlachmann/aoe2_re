// C_vt621E20 — vtable class 0x621E20 (skeleton: Source/skeleton/ui/
// C_vt621E20_621E20.h). Base of C_vt62B450; slot +0x08 (0x498060) is the
// object factory that C_vt62B450::Make_59B8A0 falls back to.
#pragma once

#include "Function.hpp"

// Objects built by Make_498060 (ctor args a1, a3, a4, 1).
class TObj498060 { public: char pad_[4]; };
class T477DF0 : public TObj498060 { public: T477DF0(int, int, int, int); char p_[0xc4 - 4]; };
class T474840 : public TObj498060 { public: T474840(int, int, int, int); char p_[0xc8 - 4]; };
class T4772F0 : public TObj498060 { public: T4772F0(int, int, int, int); char p_[0xf8 - 4]; };
class T476BB0 : public TObj498060 { public: T476BB0(int, int, int, int); char p_[0x178 - 4]; };
class T473CD0 : public TObj498060 { public: T473CD0(int, int, int, int); char p_[0x11c - 4]; };
class T474D90 : public TObj498060 { public: T474D90(int, int, int, int); char p_[0x16c - 4]; };
class T476770 : public TObj498060 { public: T476770(int, int, int, int); char p_[0xc8 - 4]; };

class C_vt621E20 {
public:
    char pad_00[4];               // vtable pointer
    char field_4[0x18 - 0x04];    // +0x04..+0x18
    short count_18;               // +0x18 object count
    char pad_1a[0x1c - 0x1a];
    TObj498060** objs_1c;         // +0x1C
    short field_20;               // +0x20 array count
    char pad_22[0x24 - 0x22];
    int* field_24;                // +0x24 pointer array
    char field_28;                // +0x28
    char field_29;                // +0x29
    short field_2a;               // +0x2A
    short field_2c;               // +0x2C
    C_vt621E20* Read_497DA0(void* f);
    C_vt621E20* M_497E90(int fd);
    void Clear_497F40();
    void Load_497FC0(int fd, int a2, int a3);
    void SetCount_498320(short n);
    void Load_498630(int fd);
    void Make2_498350(int a1, unsigned char type, int a3, int a4, int idx);
    void Make_498060(int a1, unsigned char type, int a3, int a4, short idx);
    C_vt621E20* D_497E70(int flags);   // 0x497E70 scalar deleting dtor
};
