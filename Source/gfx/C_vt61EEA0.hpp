// TRIBE_Dialog_Config — vtable class 0x61EEA0. Owner header created by the S6 structure pass:
// methods are declared here as their bodies are folded out of TU-local views.
// The in-game "Config Dialog" (panel_ez screen, ctor 0x447E00, dtor 0x448960);
// 0x448B70 (slot +0xC4) acts on its buttons and sliders.
#pragma once

#include "Function.hpp"
#include "ui/C_vt622060.hpp"
#include "ui/C_pnl_btn.hpp"
#include "ui/C_pnl_scbr.hpp"

// vtable 0x61EEA0 (was C_vt61EEA0)
class TRIBE_Dialog_Config : public TEasy_Panel {
public:
    char pad_484[0x800 - 0x484];
    int from_main_menu_800;                // +0x800 opened from the main menu
    void* title_804;              // +0x804
    void* text_808[4];            // +0x808 game speed label + 3 captions
    TButtonPanel* speed_818[3];      // +0x818 game speed 1.0 / 1.5 / 2.0
    void* text_824[4];            // +0x824 mouse label + 3 captions
    TButtonPanel* mouse_834[3];      // +0x834 mouse buttons 3 / 2 / 1
    void* text_840[3];            // +0x840 sound label, low/high
    TScrollBarPanel* sound_84c;        // +0x84C
    void* text_850[3];            // +0x850 music label, low/high
    TScrollBarPanel* music_85c;        // +0x85C
    void* text_860[3];            // +0x860 scroll label, low/high
    TScrollBarPanel* scroll_86c;       // +0x86C
    void* text_870[5];            // +0x870 screen size label + 3 captions
    TButtonPanel* size_884[4];       // +0x884 800x600 / 1024x768 / 1280x1024
    void* text_894[3];            // +0x894 hotkey label + 2 captions
    TButtonPanel* hotkey_8a0[2];     // +0x8A0
    void* text_8a8;               // +0x8A8
    TButtonPanel* check_8ac;         // +0x8AC
    void* field_8b0[4];           // +0x8B0
    void* field_8c0[3];           // +0x8C0
    TButtonPanel* ok_8cc;            // +0x8CC
    TButtonPanel* cancel_8d0;        // +0x8D0
    TButtonPanel* help_8d4;          // +0x8D4
    int sound_8d8;                // +0x8D8 sound volume on open
    int music_8dc;                // +0x8DC music volume on open
    float speed_8e0;              // +0x8E0 game speed on open
    int scroll_8e4;               // +0x8E4 scroll speed on open
    int sound_8e8;                // +0x8E8 current sound volume
    int music_8ec;                // +0x8EC current music volume

    TRIBE_Dialog_Config* D_448940(int flags);
    int Notify_448B70(TPanel* who, int code, int a3, int a4);   // slot +0xC4
};
