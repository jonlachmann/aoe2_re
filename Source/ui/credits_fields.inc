// The own fields of TRIBE_Screen_Credits, written once: the class and the views of its
// constructor and destructor include this.
    TPanel* credits_7e4;        // +0x7E4 credits list (TRIBE_Panel_Credits)
    int field_7e8;                // +0x7E8
    int field_7ec;                // +0x7EC
    int time_7f0;                // +0x7F0
    int time_7f4;                // +0x7F4
    int field_7f8;                // +0x7F8
    int pal_7fc[256];             // +0x7FC palette snapshot for the fades
    unsigned char rgb_bfc[4];     // +0xBFC fade target colour (passed as a dword)
    TShape* pics_c00[7];   // +0xC00 background pictures ([0] = the screen's own)
    int field_c1c;                // +0xC1C
    int code_c20;                // +0xC20
    int music_c24;                // +0xC24 music stream (-1 = none)
