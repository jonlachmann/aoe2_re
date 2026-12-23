// RGE_Doppelganger_Object — vtable class 0x6205D0; layout promoted from the TU-local view RGE_Doppelganger_Object
// (gfx/C_vt6205D0.cpp) by the S6 structure pass.
#pragma once
#include "ptrint.h"

#include "Function.hpp"

class T6205D0Sprite;   // gfx/C_vt6205D0.cpp
struct T6205D0Civ;   // gfx/C_vt6205D0.cpp
struct T6205D0Player;   // gfx/C_vt6205D0.cpp
struct T6205D0Target;   // gfx/C_vt6205D0.cpp
class TRIBE_Master_Building_Object;   // gfx/C_vt6205D0.cpp

// vtable 0x6205D0 (was C_vt6205D0)
class RGE_Doppelganger_Object {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void Remove_70();     // +0x70

    int id_04;                    // +0x04
    char pad_08[PAD(4, 12)];
    T6205D0Player* owner_0c;      // +0x0C
    PTRINT sprite_10;                // +0x10
    char pad_14[4];
    T6205D0Sprite* sprite_18;     // +0x18
    char pad_1c[PAD(0x35 - 0x1c, 37)];
    unsigned char color_35;       // +0x35
    char pad_36[0x38 - 0x36];
    float x_38;                   // +0x38
    float y_3c;                   // +0x3C
    char pad_40[0x48 - 0x40];
    unsigned char state_48;       // +0x48
    char pad_49[0x4e - 0x49];
    unsigned char kind_4e;        // +0x4E
    char pad_4f[PAD(0xa8 - 0x4f, 117)];
    T6205D0Target* target_a8;     // +0xA8
    T6205D0Civ* civ_ac;           // +0xAC
    TRIBE_Master_Building_Object* type_b0;         // +0xB0 target's type
    int owner_b4;                 // +0xB4 target's owner id
    unsigned int* vis_b8;              // +0xB8 own cell in g_vis_rows_77227c
    int seen_bc;                  // +0xBC last visibility seen
    int mask_c0;                  // +0xC0 players that know of it
    unsigned char minimap_mode_c4;           // +0xC4
    unsigned char color_c5;       // +0xC5
    unsigned char radius_c6;      // +0xC6
    unsigned char hidden_c7;      // +0xC7
    int group_c8;                 // +0xC8

    int Init_41A210(PTRINT a1, PTRINT a2, float x, float y, int a5);
    char Update_41A2C0();
    void Init_41A1D0(PTRINT a1, PTRINT a2, float x, float y, float a5);   // 0x41A1D0 base init
    void Reinit_45D280(PTRINT a1, PTRINT a2, float x, float y, float a5, T6205D0Target* t);   // 0x45D280
    int Init_45D4B0(PTRINT a1, PTRINT a2, float x, float y, int a5);
    int Load_45D520(int a1, PTRINT a2);
    void Relink_45D580();
    char Update_45D630();
    int Load_41A280(int a1, PTRINT a2);
    void Relink_529AF0();
    T6205D0Target* Find_529B40(PTRINT id);
    void Meet_45D880();
    void SetColor_52ADE0(short v);
    void Kill_52A990();
    void Save_41A3B0(PTRINT fd);
    void Save_45D7A0(int fd);
};
