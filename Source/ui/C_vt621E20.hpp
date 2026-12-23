// RGE_Master_Player — vtable class 0x621E20 (skeleton: Source/skeleton/ui/
// C_vt621E20_621E20.h). Base of TRIBE_Master_Player; slot +0x08 (0x498060) is the
// object factory that TRIBE_Master_Player::Make_59B8A0 falls back to.
#pragma once
#include "ptrint.h"

#include "Function.hpp"

// Objects built by Make_498060 (ctor args a1, a3, a4, 1).
class TObj498060 { public: char pad_[4]; };
class T477DF0 : public TObj498060 { public: T477DF0(int, PTRINT, PTRINT, int); char p_[PAD(0xc4 - 4, 252)]; };
class T474840 : public TObj498060 { public: T474840(int, PTRINT, PTRINT, int); char p_[PAD(0xc8 - 4, 260)]; };
class T4772F0 : public TObj498060 { public: T4772F0(int, PTRINT, PTRINT, int); char p_[PAD(0xf8 - 4, 316)]; };
class T476BB0 : public TObj498060 { public: T476BB0(int, PTRINT, PTRINT, int); char p_[PAD(0x178 - 4, 484)]; };
class T473CD0 : public TObj498060 { public: T473CD0(int, PTRINT, PTRINT, int); char p_[PAD(0x11c - 4, 372)]; };
class T474D90 : public TObj498060 { public: T474D90(int, PTRINT, PTRINT, int); char p_[PAD(0x16c - 4, 476)]; };
class T476770 : public TObj498060 { public: T476770(int, PTRINT, PTRINT, int); char p_[PAD(0xc8 - 4, 260)]; };

// engine: RGE_Master_Player (DAT civilization: load order 0x498630 = DAT civ struct)
// vtable 0x621E20 (was C_vt621E20)
class RGE_Master_Player {
public:
    char pad_00[sizeof(void*)];               // vtable pointer
    char name_04[0x18 - 0x04];    // +0x04..+0x18
    short count_18;               // +0x18 object count
    char pad_1a[0x1c - 0x1a];
    TObj498060** objs_1c;         // +0x1C
    short attr_count_20;               // +0x20 array count
    char pad_22[0x24 - 0x22];
    float* attrs_24;              // +0x24 starting resources (attr_count_20 floats)
    char icon_set_28;                // +0x28
    char player_type_29;                // +0x29
    short tech_tree_2a;               // +0x2A
    short team_bonus_2c;               // +0x2C
    RGE_Master_Player* Read_497DA0(void* f);
    RGE_Master_Player* LoadCtor_497E90(int fd);
    void Clear_497F40();
    void Load_497FC0(int fd, PTRINT a2, PTRINT a3);
    void SetCount_498320(short n);
    void Load_498630(int fd);
    void Make2_498350(PTRINT a1, unsigned char type, PTRINT a3, PTRINT a4, int idx);
    void Make_498060(int a1, unsigned char type, PTRINT a3, PTRINT a4, short idx);
    RGE_Master_Player* D_497E70(int flags);   // 0x497E70 scalar deleting dtor
};
