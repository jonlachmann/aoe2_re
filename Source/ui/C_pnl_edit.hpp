// C_pnl_edit — recovered panel-edit class (skeleton: Source/skeleton/ui/
// C_pnl_edit_622934.h). This TU carries the single byte-verified empty body
// (0x4378C0); the original is a plain entry point, so it stays static.
#pragma once

#include "Function.hpp"

struct T4B3950Owner;           // 0x4B3950: owner window record (+0x04 HWND)
class T4B3950Parent;           // 0x4B3950: parent panel at +0x40

class C_pnl_edit {
public:
    virtual void slot_000();
    virtual void slot_001();
    virtual void slot02_4A0750(int a1, int a2, int a3, int a4);
    virtual void slot_003();
    virtual void slot_004();
    virtual void slot_005();
    virtual void slot_006();
    virtual void slot_007();
    virtual void slot08_4B3690(int a1);
    virtual void slot_009();
    virtual void slot_010();
    virtual void slot_011();
    virtual void slot_012();
    virtual void slot_013();
    virtual void slot_014();
    virtual void slot_015();
    virtual void slot_016();
    virtual void slot_017();
    virtual void slot_018();
    virtual void slot_019();
    virtual void slot_020();
    virtual void slot_021();
    virtual void Vat_58(int key, int lparam, int alt, int ctrl, int shift);   // slot +0x58
    virtual void slot_023();
    virtual void slot_024();
    virtual void slot_025();
    virtual void slot_026();
    virtual void slot_027();
    virtual void slot28_4B4520(int a1, int a2, int a3, int a4, int a5);   // slot +0x70

    char pad_04[0xc - 4];
    int field_0c;                 // +0x0C panel x
    int field_10;                 // +0x10 panel y
    int field_14;                 // +0x14
    int field_18;                 // +0x18
    char pad_1c[0x20 - 0x1c];
    T4B3950Owner* field_20;       // +0x20 owner (+0x04 HWND)
    char pad_24[0x40 - 0x24];
    T4B3950Parent* field_40;      // +0x40 parent panel
    char pad_44[0x6c - 0x44];
    int field_6c;                 // +0x6C
    int field_70;                 // +0x70
    char pad_74[0x80 - 0x74];
    int field_80;                 // +0x80
    char pad_84[0x90 - 0x84];
    int field_90;                 // +0x90
    int field_94;                 // +0x94
    int field_98;                 // +0x98
    int field_9c;                 // +0x9C
    char pad_a0[0xf2 - 0xa0];
    unsigned char field_f2;       // +0xF2
    char pad_f3[0xf8 - 0xf3];
    void* field_f8;               // +0xF8
    short field_fc;               // +0xFC
    char pad_fe[0x100 - 0xfe];
    int field_100;                // +0x100
    int field_104;                // +0x104 text length
    int field_108;                // +0x108
    int field_10C;                // +0x10C
    char pad_110[0x114 - 0x110];
    int field_114[6];             // +0x114..+0x12C
    int field_12c;                // +0x12C edit style (7 = multi-line)
    int field_130;                // +0x130 font (HFONT)
    char pad_134[0x138 - 0x134];
    int field_138;                // +0x138
    int field_13c;                // +0x13C
    int field_140;                // +0x140
    int field_144;                // +0x144
    int field_148;                // +0x148 text format flags
    int field_14c;                // +0x14C
    int field_150;                // +0x150
    int field_154;                // +0x154
    unsigned char array_158[6];   // +0x158..+0x15E
    char pad_15e[0x160 - 0x15e];
    int field_160;                // +0x160
    int field_164;                // +0x164
    int field_168;                // +0x168
    int field_16C;                // +0x16C
    int field_170;                // +0x170

    void Hook_4A0270();           // unresolved shared base init at 0x4A0270
    int Hook_4A0CD0(int a1, int a2, int a3, int a4);
    void Hook_4A07A0(int a1);     // unresolved shared slot body at 0x4A07A0
    void Hook_4A08C0(int a1);     // unresolved shared slot body at 0x4A08C0
    static void M_4378C0();
    void M_5ED9F4();
    void M_5ED9FA();
    void M_4B32F0(int a1);
    int M_4B3860(int a1, int a2, unsigned int a3, int a4);
    int M_4B3950(void* hwnd, unsigned int msg, int wparam, unsigned int lparam);   // edit subclass proc
    int M_4A1C10(int wparam, unsigned int lparam, int* pt, int* a4, int* a5);
    void M_4B3220();
    int M_4B3DB0(int ch);
    C_pnl_edit* M_4B2D50();
    int Hook_4A0460(void* area, void* parent, int x, int y, int w, int h, int color);  // panel setup 0x4A0460
    void M_4B3160(char* text);    // set text 0x4B3160
    int M_4B2F60(void* area, void* parent, int x, int y, int w, int h, int font,
                 short maxlen, char* text, int style, int a11);
    int M_4B3580(int a2, int a3, int a4, int a5);   // static-text window geometry
};
