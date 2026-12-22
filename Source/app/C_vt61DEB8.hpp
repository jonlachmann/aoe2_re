// RGE_Active_Animated_Sprite — vtable class 0x61DEB8 (skeleton: Source/skeleton/app/
// C_vt61DEB8_61DEB8.h holds all slots and lifted methods).
// This TU carries the 5 byte-verified methods; all offsets they touch are
// reconstructed below.
#pragma once

#include "Function.hpp"

// Graphic/animation descriptor reached through field_04 (Update_41B2C0).
struct C_vt61DEB8_Gfx {
    char pad_00[0x5e];
    short frames;                 // +0x5e
    char pad_60[4];
    float f64;                    // +0x64
    float frame_time;             // +0x68
    float f6c;                    // +0x6c
    unsigned char flags;          // +0x70 (1 animated, 8 stop at end)
};

// View/unit passed to Draw_41B4D0: +0x0c owner (+0x8c player, +0x9c id).
struct C_vt61DEB8_Plr { char pad_00[0x94]; short id_94; };
struct C_vt61DEB8_Own {
    char pad_00[0x8c];
    C_vt61DEB8_Plr* plr_8c;       // +0x8c
    char pad_90[0x9c - 0x90];
    int id_9c;                    // +0x9c
};
struct C_vt61DEB8_View { char pad_00[0xc]; C_vt61DEB8_Own* own_0c; };

// Sprite drawer behind field_04 (thiscall callees of Draw_41B4D0).
class C_vt61DEB8_Drawer {
public:
    void Draw_525D20(int facing, int frame, int x, int y, int a4, int a5,
                     int a6, int a7, int a8);
    void Shadow_525880(short prev, short cur, short facing,
                       C_vt61DEB8_View* view, int a5, int a6);
    void Frame_525A40(int a1, int a2, short* out);
    void Draw_525E50(int a1, int frame, int x, int y, int a4, int a5);
    void Draw_525F50(int a1, int frame, int a2, int a3, int a4, int a5, char a6);
    char Box_526160(int a1, int a2, int a3, int a4, int a5, int a6);
};

// vtable 0x61DEB8 (was C_vt61DEB8)
class RGE_Active_Animated_Sprite {
public:
    char pad_00[4];
    int sprite_04;                 // +0x04, base pointer stored as int
    unsigned char kind_08;       // +0x08 sprite kind (1 base, 2 animated)
    char pad_09[3];
    int x_0c;                     // +0x0c draw offset x (Draw_41B4D0)
    int y_10;                     // +0x10 draw offset y
    short frame_14;               // +0x14 current frame
    unsigned char owner_only_16;       // +0x16 owner-only draw flag
    char pad_17;
    float rate_18;                // +0x18 seconds per frame
    float accum_1c;               // +0x1c
    short prev_frame_20;               // +0x20 previous frame
    unsigned char frame_changed_22;       // +0x22 frame changed
    char wrapped_23;                // +0x23 wrapped
    unsigned char play_mode_24;       // +0x24 play mode
    char pad_25[3];
    float speed_28;               // +0x28

    RGE_Active_Animated_Sprite* Ctor_41B020(int gfx, int a2, int a3);
    void Init_41B240();
    void Save_41B250(int fd);
    void Update_41B2C0(float dt, float speed);
    void Draw_41B4D0(short facing, int x, int y, int a4, int a5, int a6,
                     int a7, C_vt61DEB8_View* view);
    void M_41B580(short a1, int x, int y, int a4, int a5, C_vt61DEB8_View* view);
    void M_41B600(short v);
    bool Check_41B610();
    int M_41B630(short p);
    char GetWrapped_41B660();
    short Get_41B670(short a1);
    char M_41B6A0(int a1, int a2, int a3, int a4, int a5);
    void Move_41B6E0();
    RGE_Active_Animated_Sprite* D_41B170(int flags);   // 0x41B170 scalar deleting dtor
};
