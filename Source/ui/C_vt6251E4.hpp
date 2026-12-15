// C_vt6251E4 — the main-menu screen (vtable 0x6251E4, panel_ez family; the
// 0x66EA48 screen-manager calls below go back to the "Main Menu" panel).
// Its 0x4EDC70 tick lives in free_ui.cpp; this TU holds the 0x4EFD70 mode
// switch that swaps the menu's sub-panels by the +0xC24 mode byte.
#pragma once

#include "Function.hpp"

// Child controls of the menu (text/picture panels): slot 5 (+0x14) shows or
// hides, slot 7 (+0x1C) sets the rect, slot 63 (+0xFC) takes a picture id.
class T6251Ctl {
public:
    void M_4BD5E0();              // 0x4BD5E0 clear selection
    virtual void Vt_00();
    virtual void Vt_01();
    virtual void Vt_02();
    virtual void Vt_03();
    virtual void Vt_04();
    virtual void Vt_05(int a1);                          // +0x14
    virtual void Vt_06();
    virtual void Vt_07(int a1, int a2, int a3, int a4);  // +0x1C
    virtual void Vt_08();
    virtual void Vt_09();
    virtual void Vt_10();
    virtual void Vt_11();
    virtual void Vt_12();
    virtual void Vt_13();
    virtual void Vt_14();
    virtual void Vt_15();
    virtual void Vt_16();
    virtual void Vt_17();
    virtual void Vt_18();
    virtual void Vt_19();
    virtual void Vt_20();
    virtual void Vt_21();
    virtual void Vt_22();
    virtual void Vt_23();
    virtual void Vt_24();
    virtual void Vt_25();
    virtual void Vt_26();
    virtual void Vt_27();
    virtual void Vt_28();
    virtual void Vt_29();
    virtual void Vt_30();
    virtual void Vt_31();
    virtual void Vt_32();
    virtual void Vt_33();
    virtual void Vt_34();
    virtual void Vt_35();
    virtual void Vt_36();
    virtual void Vt_37();
    virtual void Vt_38();
    virtual void Vt_39();
    virtual void Vt_40();
    virtual void Vt_41();
    virtual void Vt_42();
    virtual void Vt_43();
    virtual void Vt_44();
    virtual void Vt_45();
    virtual void Vt_46();
    virtual void Vt_47();
    virtual void Vt_48();
    virtual void Vt_49();
    virtual void Vt_50();
    virtual void Vt_51();
    virtual void Vt_52();
    virtual void Vt_53();
    virtual void Vt_54();
    virtual void Vt_55();
    virtual void Vt_56();
    virtual void Vt_57();
    virtual void Vt_58();
    virtual void Vt_59();
    virtual void Vt_60();
    virtual void Vt_61();
    virtual void Vt_62(int id);                          // +0xF8 set text id
    virtual void Vt_63(int a1, int a2);                  // +0xFC

    void M_4A1E50(int a1, int a2);
    void M_4AF4B0(int a1, int a2, int a3);
    void M_4AF510(int a1, char* text2);
    void M_4AF720(int a1, int id);
    void M_4BBA80(int c0, int c1);   // 0x4BBA80 set the text colour pair (pnl_txt)

    char pad_04[0x6c - 0x04];
    int f_6c;                     // +0x6C active
    char pad_70[0x2c8 - 0x70];
    int f_2c8;                    // +0x2C8 (0x4F0F70: skip in the tab ring when set)
};

// Menu buttons (pnl_btn): 0x5A67D0 sets the pressed state.
class T6251Btn {
public:
    int Switch_5A67D0(int a1);
};

// Dialog constructed when the game has no player profile (0x828 bytes).
class T44CBD0_44CBD0 {
public:
    virtual void slot_000();
    char pad_04[0x828 - 0x04];
    T44CBD0_44CBD0(void* parent, char* text, int a3, int mode);
};

// Matchmaking-service dialog opened by 0x4F1010 (0x880 bytes, ctor 0x4477D0).
class T4477D0_4477D0 {
public:
    virtual void slot_000();
    char pad_04[0x880 - 0x04];
    T4477D0_4477D0(void* parent);
};

// "History Screen" (0x810 bytes).
class T4EA260_4EA260 {
public:
    virtual void slot_000();
    char pad_04[0x810 - 0x04];
    T4EA260_4EA260();
};

// "Game Mission Dialog" (0x978 bytes).
class T4E91A0_4E91A0 {
public:
    virtual void slot_000();
    char pad_04[0x978 - 0x04];
    T4E91A0_4E91A0(void* a1, int a2, int a3, int a4);
};

class C_vt6251E4 {
public:
    virtual void Vt_00();
    virtual void Vt_01();
    virtual void Vt_02();
    virtual void Vt_03();
    virtual void Vt_04();
    virtual void Vt_05();
    virtual void Vt_06();
    virtual void Vt_07();
    virtual void Vt_08(int a1);                          // +0x20 redraw
    virtual void Vt_09(); virtual void Vt_10(); virtual void Vt_11(); virtual void Vt_12();
    virtual void Vt_13(); virtual void Vt_14(); virtual void Vt_15(); virtual void Vt_16();
    virtual void Vt_17(); virtual void Vt_18(); virtual void Vt_19(); virtual void Vt_20();
    virtual void Vt_21(); virtual void Vt_22(); virtual void Vt_23(); virtual void Vt_24();
    virtual void Vt_25(); virtual void Vt_26(); virtual void Vt_27(); virtual void Vt_28();
    virtual void Vt_29(); virtual void Vt_30(); virtual void Vt_31(); virtual void Vt_32();
    virtual void Vt_33(); virtual void Vt_34(); virtual void Vt_35(); virtual void Vt_36();
    virtual void Vt_37(); virtual void Vt_38(); virtual void Vt_39(); virtual void Vt_40();
    virtual void Vt_41(); virtual void Vt_42(); virtual void Vt_43(); virtual void Vt_44();
    virtual void Vt_45(); virtual void Vt_46(); virtual void Vt_47(); virtual void Vt_48();
    virtual int Vt_49(T6251Ctl* who, int code, int id1, int id2);  // +0xC4 child notify (0x4EE340)
    virtual void Vt_50(); virtual void Vt_51(); virtual void Vt_52();
    virtual void Vt_53();
    virtual void Vt_54(T6251Ctl** list, int n);   // +0xD8 set tab order (panel base 0x4A1FF0)
    virtual void Vt_55(); virtual void Vt_56(); virtual void Vt_57(); virtual void Vt_58();
    virtual void Vt_59(); virtual void Vt_60(); virtual void Vt_61(); virtual void Vt_62();
    virtual void Vt_63(); virtual void Vt_64(); virtual void Vt_65(); virtual void Vt_66();
    virtual int Vt_67(void* parent, void* out, int x, int y, int w, int h, int a7,
                      int a8);                  // +0x10C create picture button (panel_ez 0x4A4010)
    virtual void Vt_68(); virtual void Vt_69(); virtual void Vt_70(); virtual void Vt_71();
    virtual int Vt_72(void* parent, void* out, int text, int x, int y, int w, int h,
                      int a8, int a9, int a10, int a11);   // +0x120 create text (0x4A4570)
    char pad_04[0x20 - 0x04];
    void* field_20;               // +0x20 render area
    char pad_24[0x78 - 0x24];
    int field_78;                 // +0x78 active
    char pad_7c[0x7fc - 0x7c];
    void* field_7fc;              // +0x7FC vtable object (slot +0x14 hidden by 0x4EDC70)
    char pad_800[0x80c - 0x800];
    T6251Btn* field_80c;          // +0x80C button, mode 0
    T6251Btn* field_810;          // +0x810 button, mode 1
    T6251Btn* field_814;          // +0x814 button, mode 2
    T6251Btn* field_818;          // +0x818 button, mode 3 (history)
    T6251Btn* field_81c;          // +0x81C button, mode 4
    T6251Btn* field_820;          // +0x820 button, mode 5 (campaign)
    T6251Btn* field_824;          // +0x824 button
    T6251Btn* field_828;          // +0x828 button, mode 7
    T6251Btn* field_82c;          // +0x82C button, mode 8
    char pad_830[0x854 - 0x830];
    T6251Ctl* field_854[19];      // +0x854 sub-panel controls
    char pad_8a0[0x8d0 - 0x8a0];
    T6251Ctl* field_8d0;          // +0x8D0
    char pad_8d4[0x8d8 - 0x8d4];
    T6251Ctl* field_8d8;          // +0x8D8
    T6251Ctl* field_8dc;          // +0x8DC
    char pad_8e0[0x8e8 - 0x8e0];
    T6251Ctl* field_8e8;          // +0x8E8
    char pad_8ec[0x8f4 - 0x8ec];
    T6251Ctl* field_8f4;          // +0x8F4
    void* field_8f8;              // +0x8F8 object with +0x6C
    T6251Ctl* field_8fc;          // +0x8FC
    class C_cluster_4B8B20* slider_900; // +0x900 music volume (0x4EEC90)
    class C_cluster_4B8B20* slider_904; // +0x904 sound volume
    class C_cluster_4B8B20* slider_908; // +0x908 scroll speed
    T6251Ctl* field_90c;          // +0x90C .. +0x92C labels (0x4ED360 recolours them)
    T6251Ctl* field_910;
    T6251Ctl* field_914;
    T6251Ctl* field_918;
    T6251Ctl* field_91c;
    T6251Ctl* field_920;
    T6251Ctl* field_924;
    T6251Ctl* field_928;
    T6251Ctl* field_92c;
    T6251Ctl* field_930;          // +0x930 caption of +0x934
    T6251Ctl* field_934;          // +0x934
    T6251Ctl* field_938[4];       // +0x938 optional, paired with +0x948
    T6251Ctl* field_948[4];       // +0x948
    T6251Ctl* field_958[6];       // +0x958 mode 7 option controls
    T6251Ctl* field_970;          // +0x970 caption of +0x974
    T6251Ctl* field_974;          // +0x974
    T6251Ctl* field_978;          // +0x978
    T6251Ctl* field_97c;          // +0x97C
    T6251Ctl* field_980;          // +0x980
    char pad_984[0x988 - 0x984];
    class C_pnl_lst* list_988;    // +0x988 (mode 7 list)
    T6251Ctl* field_98c;          // +0x98C
    T6251Ctl* field_990;          // +0x990
    T6251Ctl* field_994;          // +0x994
    T6251Ctl* field_998;          // +0x998
    T6251Ctl* field_99c;          // +0x99C
    T6251Ctl* field_9a0;          // +0x9A0
    T6251Ctl* field_9a4;          // +0x9A4
    char pad_9a8[0x9b8 - 0x9a8];
    T6251Ctl* field_9b8;          // +0x9B8
    char pad_9bc[0x9e8 - 0x9bc];
    T6251Ctl* field_9e8;          // +0x9E8
    char pad_9ec[0x9f4 - 0x9ec];
    class T6251Join9F4* field_9f4; // +0x9F4 join list (dtor 0x437BF0)
    void* field_9f8;              // +0x9F8 multiplayer service list (0x437950..)
    int field_9fc;                // +0x9FC
    int field_a00;                // +0xA00 session list active
    int field_a04;                // +0xA04 session list valid
    char pad_a08[0xb07 - 0xa08];
    char text_b07[0xc08 - 0xb07]; // +0xB07 path probed by 0x4EEFC0
    unsigned int field_c08;       // +0xC08 clock baseline
    int field_c0c;                // +0xC0C lobby-launched session pending
    unsigned int field_c10;       // +0xC10 join start time (0x4F1440)
    char pad_c14[0xc18 - 0xc14];
    int field_c18;                // +0xC18 TCP/IP service index
    char pad_c1c[0xc24 - 0xc1c];
    unsigned char field_c24;      // +0xC24 menu mode
    unsigned char field_c25;      // +0xC25
    char pad_c26[0xc28 - 0xc26];
    int field_c28;                // +0xC28
    char text_c2c[0x100];         // +0xC2C game name to join (0x4F1280)

    // panel_ez helpers (this-based)
    char* GetString_4A2180(int id);
    int GetString_4A2140(int id, char* buf, int len);
    void M_4A5CE0(int a1, int a2, int a3, int a4, int a5);
    void M_4A5D40(char* text, int a2, int a3, int a4, int a5); // message box by text
    void Set_4A64F0();
    void M_4A6520(T6251Btn* btn, int id, int a3);
    void M_4A1DD0(T6251Ctl* ctl);  // set current child
    void M_4A66F0(T6251Ctl* ctl);  // redraw

    // menu-local
    void M_4ECE90();
    void M_4ECF00();              // 0x4ECF00 +0x934/+0x930 pair
    void M_4ECF80();              // 0x4ECF80 +0x974/+0x970 pair
    void M_4ED310(int a1);
    void M_4ED360(int a1);
    void M_4ED630(int a1);
    int M_4EDC70();
    int M_4EDD40();               // 0x4EDD40 refresh the session list
    int Key_4EE0A0(int key, int a2, int alt, int ctrl, int shift); // slot +0xBC
    void M_4EE2D0();
    int M_4EEC90();               // 0x4EEC90 mode 7 (options) sub-panel
    int M_4EEFC0();
    void M_4EF0D0();              // 0x4EF0D0 (called when the PlayerName dialog closes)
    int Setup_4EF220();           // 0x4EF220 enable the mode-0 buttons, tab order
    int M_4EF780();               // 0x4EF780 multiplayer sub-panel
    void M_4F1010();              // 0x4F1010 host on the selected service
    int M_4EFB00();
    void M_4EFCA0();
    void M_4EFD70(int mode);
    void M_4F0F70(int a1);
    void M_4F1280(char* name);
    void M_4F1390(int a1);
    int M_4F1440();               // 0x4F1440 join the selected session
    int M_4F1C80(int a1);         // 0x4F1C80 host saved game a1 (char*)
    int Msg_4F1F50(unsigned msg, int wp);   // slot +0x64 (WM_USER)
    void M_4F22F0(T6251Ctl* ctl, int a2);
    void M_4F0D70();
    C_vt6251E4* D_4ECE70(int flags);   // 0x4ECE70 scalar deleting dtor
    void M_4EDC60(int a1);
    void M_4F2350();
    void M_4F2370();
};
