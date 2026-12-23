// TRIBE_Screen_Multimedia — the multimedia screen (vtable 0x625DA4; skeleton:
// data/skeleton/ui/C_vt625DA4_625DA4.h). panel_ez-derived; ctor 0x501120
// (0xB90 bytes, one arg), dtor 0x501790, field reset 0x5018A0. Plays a
// "Multimedia"/"Custom" sequence; +0xAFC is the done flag.
#pragma once
#include "ptrint.h"

#include "Function.hpp"
#include "ui/C_vt622060.hpp"

class TShape;
class TDrawArea;
class C_cluster_520720;

// +0xB2C list node: { data, next }; data +4 kind (4 = custom screen), +0x28 arg.
struct T501EB0Data {
    int field_00;
    int kind_04;                 // +0x04 kind
    int field_08;                 // +0x08 (kind 2: 2 = sound)
    int x_0c;                     // +0x0C left
    int y_10;                     // +0x10 top
    int w_14;                     // +0x14 width
    int h_18;                     // +0x18 height
    char pad_1c[0x24 - 0x1c];
    int frame_24;                 // +0x24 shape frame / font style
    PTRINT text_28;                 // +0x28 ctor argument / owned buffer (text)
    int color_2c;                 // +0x2C text colour
    int sound_30;                 // +0x30 sound id (-1 = none)
    int fade_34;                 // +0x34 fade level (0..100)
};
struct T501EB0Node {
    T501EB0Data* data_00;        // +0x00
    T501EB0Node* next_04;        // +0x04 next
    T501EB0Node* prev_08;        // +0x08 previous
};

// vtable 0x625DA4 (was C_vt625DA4)
class TRIBE_Screen_Multimedia : public TEasy_Panel {
public:
    char pad_7e4[0x7e8 - 0x7e4];
    char name_7e8[0xaf4 - 0x7e8]; // +0x7E8 sequence file name
    unsigned start_time_af4;           // +0xAF4 elapsed / start time
    unsigned elapsed_af8;           // +0xAF8 elapsed time
    int done_afc;                // +0xAFC done
    int timer_running_b00;                // +0xB00 timer running
    int end_on_sound_b04;                // +0xB04 end on sound end (default 1)
    unsigned duration_b08;           // +0xB08 duration (default 5000)
    int first_tick_b0c;                // +0xB0C first tick
    int seq_res_id_b10;                // +0xB10 sequence resource id
    char pad_b14[0xb20 - 0xb14];
    int field_b20;                // +0xB20
    C_cluster_520720* sound_b24;  // +0xB24 sound
    TShape* shape_b28;      // +0xB28 shape
    T501EB0Node* seq_list_b2c;       // +0xB2C sequence list
    int field_b30;                // +0xB30
    TShape* shape_b34;      // +0xB34 shape
    int field_b38[10];            // +0xB38
    int field_b60[4];             // +0xB60 (-1)
    int fade_mode_b70;                // +0xB70 fade mode (1 = none)
    int draw_mode_b74;                // +0xB74 draw mode (1/2)
    TDrawArea* back_area_b78;         // +0xB78
    TDrawArea* pic_area_b7c;         // +0xB7C
    TDrawArea* blend_area_b80;         // +0xB80
    TPanel* custom_screen_b84;        // +0xB84 custom multimedia screen
    int custom_created_b88;                // +0xB88 custom screen created
    int field_b8c;                // +0xB8C

    int Set_501980(int a2, int a3, int a4, int a5, int a6);
    int Set_503310(int a, int b, int c, int d, int e);
    int Action_501960(PTRINT a1, int a2, int a3, int a4);  // 0x501960 forwards to 4A6360
    void Reset_5018A0();
    int Tick_5019A0();            // slot +0x4C
    void Draw_501AC0();           // slot +0x30
    void M_501AF0();
    void Step_501B10();
    void BuildCustom_501EB0();
    void DrawSequence_501F70();
    void FreeList_502BA0();
    int Load_502CB0();
    int Parse_502E00(char* data, int size);
    void Timer_5032B0();
    void Focus_503320(int on);    // slot +0xD0
    void Draw_4B9B90();           // base draw thunk (jmp 0x4A2F40)
    void Focus_4B9BB0(int on);        // base slot +0xD0 (0x4B9BB0)
    TRIBE_Screen_Multimedia* D_501100(int flags);   // 0x501100 scalar deleting dtor
};
