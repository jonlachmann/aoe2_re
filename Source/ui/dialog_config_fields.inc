// The own fields of TRIBE_Dialog_Config, written once: the class and the views of its
// constructor and destructor include this.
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
    void* a_8b0[4];           // +0x8B0
    void* a_8c0[3];           // +0x8C0
    TButtonPanel* ok_8cc;            // +0x8CC
    TButtonPanel* cancel_8d0;        // +0x8D0
    TButtonPanel* help_8d4;          // +0x8D4
    int sound_8d8;                // +0x8D8 sound volume on open
    int music_8dc;                // +0x8DC music volume on open
    float speed_8e0;              // +0x8E0 game speed on open
    int scroll_8e4;               // +0x8E4 scroll speed on open
    int sound_8e8;                // +0x8E8 current sound volume
    int music_8ec;                // +0x8EC current music volume
