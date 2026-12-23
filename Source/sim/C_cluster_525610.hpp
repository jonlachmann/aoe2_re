// RGE_Sprite — cluster anchored at 0x525610 (sim region).
// This TU carries the single byte-verified dword clear/byte set (method 0x525870).
#pragma once
#include "ptrint.h"

#include "Function.hpp"
#include "../ui/C_mouseptr.hpp"  // TShape (.shp shape), TDrawArea

class RGE_Sound;          // the 0x10 sound record (ui/C_cluster_51FB60.hpp)
class RGE_Color_Table;                // the 0x38 colour table (game/C_vt61E15C.hpp; +0x0C goes to 0x619860)

// One 0x14-byte entry of the +0x44 table (three sounds + three shorts).
struct T525Ent {
    RGE_Sound* sound[3];   // +0x00
    short val[3];                 // +0x0C
};

class RGE_Sprite;
// One 16-byte record of the +0x38 delta list (child sprite + offset).
struct T525Delta {
    short id_00;                  // +0x00 sprite index (-1: self)
    short field_02;               // +0x02
    RGE_Sprite* sprite_04;  // +0x04
    short x_08;                   // +0x08
    short y_0a;                   // +0x0A
    short frame_0c;               // +0x0C (<0: every frame)
    short field_0e;               // +0x0E
};

// The 0x78-byte sprite record: loaded from the data file by 0x525080 (called
// after new(0x78) from 0x5E418F), drawn by 0x525B00 (lazily loads <name>.shp).
// was C_cluster_525610
class RGE_Sprite {
public:
    char name_00[0x10];           // +0x00 13-byte name
    int slp_10;                 // +0x10 resource id
    unsigned char is_loaded_14;       // +0x14 loadable
    char pad_15[3];
    RGE_Color_Table** table_18;        // +0x18 colour tables (the world's +0x7C; field_2a indexes it)
    TShape* entry_1c;       // +0x1C shape (lazy)
    int field_20;                 // +0x20
    int field_24;                 // +0x24
    unsigned char old_color_flag_28;       // +0x28
    unsigned char layer_29;       // +0x29
    short player_color_2a;               // +0x2A table index (<0: caller palette)
    unsigned char transparent_selection_2c;       // +0x2C
    char pad_2d;
    short box_x0_2e;               // +0x2E
    short box_y0_30, box_x1_32, box_y1_34;  // +0x30..+0x34
    short count_36;               // +0x36 16-byte records at +0x38
    T525Delta* data_38;           // +0x38 deltas (16 bytes each)
    RGE_Sound* sound_3c;   // +0x3C
    unsigned char attack_sound_used_40;       // +0x40 has +0x44 table
    char pad_41[3];
    T525Ent* ents_44;             // +0x44 count_60 entries
    char name_48[0x16];           // +0x48 21-byte name
    short count_5e;               // +0x5E
    short count_60;               // +0x60
    char pad_62[2];
    float speed_mult_64, frame_duration_68, replay_delay_6c;  // +0x64..+0x6C (read with %f by 0x525300)
    unsigned char sequence_type_70;       // +0x70
    char pad_71;
    short id_72;               // +0x72
    unsigned char mirroring_mode_74;       // +0x74
    unsigned char editor_flag_75;       // +0x75 (data version >= 10.72)

    RGE_Sprite* Init_525010(short id);
    RGE_Sprite* Init_525080(int fd, RGE_Sound** sounds, RGE_Color_Table** table);
    RGE_Sprite* Init_525300(void* f, short id, RGE_Sound** sounds);
    void Save_525670(int fd);
    void Link_525610(RGE_Sprite** sprites);
    void Set_525870(PTRINT unused);
    void Sound_525880(short from, short to, short facing, class RGE_Static_Object* u, int pan, int vol);
    bool Frame_525A40(int a1, int a2, int* frame);
    void Draw_525B00(int a1, int a2, int x, int y, RGE_Color_Table* pal, TDrawArea* area, unsigned char a7);
    char Draw_525D20(int frame, int a2, int x1, int y1, int x0, int y0, RGE_Color_Table* pal, TDrawArea* area, unsigned char a9);
    char Draw_525E50(int frame, int a2, int x, int y, RGE_Color_Table* pal, TDrawArea* area);
    char Draw_525F50(int frame, int a2, int x, int y, RGE_Color_Table* pal, TDrawArea* area, unsigned char skip);
    int Box_526060(int* x0, int* y0, int* x1, int* y1, int frame);
    int Box_526160(short* minx, short* miny, short* maxx, short* maxy, int a1, int a2);
    int Bounds_526350(short* minx, short* miny, short* maxx, short* maxy, int a1, int a2, short ox, short oy);
    unsigned char MinType_526430();
    char Hit_526470(short x, short y, int frame, int a4);
    char Hit_526550(short x, short y, int frame, int a4);
    void* MakeSprite_526710(PTRINT a1, int a2);
    int Small_5267D0();
    void Age_526810(int now);
};
