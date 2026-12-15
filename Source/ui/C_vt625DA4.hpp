// C_vt625DA4 — the multimedia screen (vtable 0x625DA4; skeleton:
// data/skeleton/ui/C_vt625DA4_625DA4.h). panel_ez-derived; ctor 0x501120
// (0xB90 bytes, one arg), dtor 0x501790, field reset 0x5018A0. Plays a
// "Multimedia"/"Custom" sequence; +0xAFC is the done flag.
#pragma once

#include "Function.hpp"
#include "ui/C_vt622060.hpp"

class T51E7F0Entry;
class TDrawArea;
class C_cluster_520720;

// +0xB2C list node: { data, next }; data +4 kind (4 = custom screen), +0x28 arg.
struct T501EB0Data {
    int field_00;
    int field_04;                 // +0x04 kind
    int field_08;                 // +0x08 (kind 2: 2 = sound)
    int x_0c;                     // +0x0C left
    int y_10;                     // +0x10 top
    int w_14;                     // +0x14 width
    int h_18;                     // +0x18 height
    char pad_1c[0x24 - 0x1c];
    int field_24;                 // +0x24 shape frame / font style
    int field_28;                 // +0x28 ctor argument / owned buffer (text)
    int field_2c;                 // +0x2C text colour
    int field_30;                 // +0x30 sound id (-1 = none)
    int field_34;                 // +0x34 fade level (0..100)
};
struct T501EB0Node {
    T501EB0Data* field_00;        // +0x00
    T501EB0Node* field_04;        // +0x04 next
    T501EB0Node* field_08;        // +0x08 previous
};

class C_vt625DA4 : public C_vt622060 {
public:
    char pad_484[0x7e8 - 0x484];
    char name_7e8[0xaf4 - 0x7e8]; // +0x7E8 sequence file name
    unsigned field_af4;           // +0xAF4 elapsed / start time
    unsigned field_af8;           // +0xAF8 elapsed time
    int field_AFC;                // +0xAFC done
    int field_b00;                // +0xB00 timer running
    int field_b04;                // +0xB04 end on sound end (default 1)
    unsigned field_b08;           // +0xB08 duration (default 5000)
    int field_b0c;                // +0xB0C first tick
    int field_b10;                // +0xB10 sequence resource id
    char pad_b14[0xb20 - 0xb14];
    int field_b20;                // +0xB20
    C_cluster_520720* field_b24;  // +0xB24 sound
    T51E7F0Entry* field_b28;      // +0xB28 shape
    T501EB0Node* field_b2c;       // +0xB2C sequence list
    int field_b30;                // +0xB30
    T51E7F0Entry* field_b34;      // +0xB34 shape
    int field_b38[10];            // +0xB38
    int field_b60[4];             // +0xB60 (-1)
    int field_b70;                // +0xB70 fade mode (1 = none)
    int field_b74;                // +0xB74 draw mode (1/2)
    TDrawArea* field_b78;         // +0xB78
    TDrawArea* field_b7c;         // +0xB7C
    TDrawArea* field_b80;         // +0xB80
    C_vt621F6C* field_b84;        // +0xB84 custom multimedia screen
    int field_b88;                // +0xB88 custom screen created
    int field_b8c;                // +0xB8C

    int Set_501980(int a2, int a3, int a4, int a5, int a6);
    int Set_503310(int a, int b, int c, int d, int e);
    int M_501960(int a1, int a2, int a3, int a4);  // 0x501960 forwards to 4A6360
    void Reset_5018A0();
    int Tick_5019A0();            // slot +0x4C
    void Draw_501AC0();           // slot +0x30
    void M_501AF0();
    void M_501B10();
    void M_501EB0();
    void M_501F70();
    void M_502BA0();
    int Load_502CB0();
    void M_502E00(char* data, int size);
    void Timer_5032B0();
    void Focus_503320(int on);    // slot +0xD0
    void Draw_4B9B90();           // base draw thunk (jmp 0x4A2F40)
    void M_4B9BB0(int on);        // base slot +0xD0 (0x4B9BB0)
    C_vt625DA4* D_501100(int flags);   // 0x501100 scalar deleting dtor
};
