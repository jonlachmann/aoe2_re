// basegame_shared.hpp: TU-local records the files app/basegame.cpp, engine-late/tribe_world.cpp, sim/C_vt62C1E0.cpp, sim/tribe_game.cpp defined identically (structure pass 5:
// one definition, included where each file had its first copy).
#pragma once

#ifndef MATCHED_NATIVE
class T5B2D00Panel { public: void SetRowFlag_5A72E0(int k, int on); };
#endif

#ifndef MATCHED_NATIVE
class T5B5D00Map { public: void AddPing_5C3260(RGE_Static_Object* o, int notify); };
#endif

#ifndef MATCHED_NATIVE
class T5B88C0Player { public: char pad_00[0x88]; VisGrid* field_88; int Get_48F970(); };
#endif

#ifndef MATCHED_NATIVE
class T5B88C0World {                // [this+0x41C]
public:
    virtual void v00();
    char pad_04[0x48 - 0x04];
    short count_48;
    T5B88C0Player** players_4c;
    void UpdateAllies_5EA9D0();
};
#endif

#ifndef MATCHED_NATIVE
class T5B9430Game {
public:
    virtual ~T5B9430Game();
    T5B9430Game();
    char pad_04[0xd8];
    int construct_failed_dc;                 // +0xDC nonzero = construction failed
    char pad_e0[0x181c - 0xe0];
};
#endif

#ifndef MATCHED_NATIVE
struct T5BA220Nib { unsigned char lo : 4; unsigned char hi : 4; };
#endif

#ifndef MATCHED_NATIVE
struct T5BA220Pack {
    unsigned char b04 : 1;
    unsigned char b8a : 1;
    unsigned char b9b : 1;
    unsigned char ba5 : 1;
    unsigned char ba6 : 1;
    unsigned char bac : 1;
    unsigned char b5f : 1;
    unsigned char b60 : 1;
    unsigned char b61 : 1;
    unsigned char b6d : 1;
    unsigned char b6e : 1;
    unsigned char speed : 2;
    unsigned char f08 : 3;
    unsigned char f64 : 4;
    unsigned char f68 : 4;
    unsigned char b9a : 4;
    unsigned char f00 : 4;
    unsigned char f04;
    unsigned char f14;
    unsigned short f18;
    unsigned char b6f;
    unsigned char b91[8];
    unsigned char b1c[8];
    unsigned char b55[8];
    T5BA220Nib i28[4];
    T5BA220Nib b4c[4];
    unsigned char b9c[8];
    unsigned char name_len;          // +0x31
    unsigned char name_off;          // +0x32
};
#endif

#ifndef MATCHED_NATIVE
struct T5BB930Settings {
    unsigned char flags_00[15];   // +0x00
    unsigned char field_0f;
    unsigned char field_10;
    unsigned char field_11;
    char name_12[0x116 - 0x12];   // +0x12
    unsigned char flags_116[16];  // +0x116
    unsigned char field_126, field_127, field_128, field_129, field_12a, field_12b, field_12c;
    char pad_12d[3];
    int field_130;
    unsigned char field_134, field_135, field_136, field_137, field_138, field_139, field_13a;
    char pad_13b;
    int field_13c;
    unsigned char field_140, field_141, field_142, field_143, field_144, field_145, field_146, field_147;
    unsigned char field_148, field_149, field_14a, field_14b, field_14c, field_14d, field_14e, field_14f;
    unsigned char field_150, field_151, field_152, field_153, field_154, field_155, field_156, field_157;
};
#endif
