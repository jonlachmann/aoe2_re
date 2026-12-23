// C_scr_game_scr_sed_shared.hpp: TU-local records the files ui/C_scr_game.cpp, ui/scr_sed.cpp defined identically (structure pass 5:
// one definition, included where each file had its first copy).
#pragma once

struct SGSel_4E2CD0 { void* vptr; int f4; RGE_Master_Static_Object* master_8; SGPly_4E2CD0* owner_c; };

class SGPly_4E2CD0 {
public:
    virtual void s00(); virtual void s01(); virtual void s02(); virtual void s03();
    virtual void s04(); virtual void s05(); virtual void s06();
    virtual int Ally_1C(int id);
    char pad_04[PAD(0x9c - 4, 192)];
    int id_9c;                    // +0x9C
    char pad_a0[2];
    char type_a2;                 // +0xA2
    char pad_a3[PAD(0x1a8 - 0xa3, 289)];
    SGSel_4E2CD0* sel_1a8[40];    // +0x1A8
    char pad_248[4];
    int count_24c;                // +0x24C
};
