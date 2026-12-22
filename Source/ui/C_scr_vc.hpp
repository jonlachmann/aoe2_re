// TRIBE_Dialog_Mission — the scr_vc panel_ez screen (vtable 0x626B28, 87 slots; deleting
// dtor 0x51E500, dtor 0x51E520): the victory-conditions "Mission Dialog".
#pragma once
#include "ui/C_vt622060.hpp"

class T51E690Txt;                 // text panel at +0x7E8 (slot +0xFC set text)
class T51E5D0Pic;                 // picture panel at +0x804 (0x4A9F30 draw)

// vtable 0x626B28 (was C_scr_vc)
class TRIBE_Dialog_Mission : public TEasy_Panel {
public:
    char pad_484[0x7e4 - 0x484];
    TPanel* field_7e4;        // +0x7E4
    T51E690Txt* text_7e8;        // +0x7E8 text
    TPanel* field_7ec;        // +0x7EC
    TPanel* ok_btn_7f0;        // +0x7F0 OK button
    TPanel* page_btns_7f4[3];     // +0x7F4 text page buttons
    unsigned char in_game_800;      // +0x800 opened from a running game
    char pad_801[0x804 - 0x801];
    T51E5D0Pic* picture_804;        // +0x804 picture

    void Draw_4B9B90();           // base draw thunk (jmp 0x4A2F40)
    void Draw_51E5D0();                                          // slot +0x30
    int Notify_51E690(TPanel* who, int code, int a3, int a4); // slot +0xC4
    TRIBE_Dialog_Mission* D_51E500(int flags);   // 0x51E500 scalar deleting dtor
};
