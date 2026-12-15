// C_vt6256F8 — vtable class 0x6256F8 (skeleton: Source/skeleton/ui/
// C_vt6256F8_6256F8.h holds all slots and lifted methods).
// Byte-verified: 0x4F6850 (idle tick: player latency labels + countdown),
// 0x4FA920 (constant getter). Only the virtual slots 0x4F6850 calls are named.
#pragma once

#include "Function.hpp"
#include "game/C_cluster_438F10.hpp"
#include "ui/C_vt6258F8.hpp"

class C_pnl_btn;
class T6256Label;

class C_vt6256F8 {
public:
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3(); virtual void s4();
    virtual void s5(); virtual void s6(); virtual void s7(); virtual void s8(); virtual void s9();
    virtual void s10(); virtual void s11(); virtual void s12(); virtual void s13(); virtual void s14();
    virtual void s15(); virtual void s16(); virtual void s17(); virtual void s18(); virtual void s19();
    virtual void s20(); virtual void s21(); virtual void s22(); virtual void s23(); virtual void s24();
    virtual void s25(); virtual void s26(); virtual void s27(); virtual void s28(); virtual void s29();
    virtual void s30(); virtual void s31(); virtual void s32(); virtual void s33(); virtual void s34();
    virtual void s35(); virtual void s36(); virtual void s37(); virtual void s38(); virtual void s39();
    virtual void s40(); virtual void s41(); virtual void s42(); virtual void s43(); virtual void s44();
    virtual void s45(); virtual void s46(); virtual void s47(); virtual void s48();
    virtual void V_c4(int a, int b, int c, int d);        // +0xC4
    virtual void s50(); virtual void s51(); virtual void s52(); virtual void s53(); virtual void s54();
    virtual void s55(); virtual void s56(); virtual void s57(); virtual void s58(); virtual void s59();
    virtual void s60(); virtual void s61(); virtual void s62(); virtual void s63(); virtual void s64();
    virtual void s65(); virtual void s66(); virtual void s67(); virtual void s68(); virtual void s69();
    virtual void s70(); virtual void s71(); virtual void s72(); virtual void s73(); virtual void s74();
    virtual void s75(); virtual void s76(); virtual void s77(); virtual void s78(); virtual void s79();
    virtual void s80(); virtual void s81(); virtual void s82(); virtual void s83(); virtual void s84();
    virtual void s85(); virtual void s86(); virtual void s87(); virtual void s88(); virtual void s89();
    virtual int V_168(int a);                              // +0x168
    virtual int s91();                                     // +0x16C

    char pad_04[0x7e4 - 4];
    int field_7e4;
    int field_7e8;
    int field_7ec;
    int field_7f0;
    int field_7f4;
    int field_7f8;                      // +0x7F8 (fields to +0xDB0: reset by 0x4F5AB0)
    int field_7fc;
    int field_800;
    int field_804;
    int field_808;
    int field_80c;
    int field_810;
    int field_814;
    int field_818;
    char pad_81c[0x840 - 0x81c];
    int array_840[8];                   // +0x840
    class T4F6850Text* latency_860[8];  // +0x860
    class T4F6850Text* array_880[8];    // +0x880
    int array_8a0[8];                   // +0x8A0
    int array_8c0[8];                   // +0x8C0
    int array_8e0[8];                   // +0x8E0
    class T4F6850Text* array_900[8];    // +0x900
    class T4F6850Text* array_920[8];    // +0x920
    int array_940[8];                   // +0x940
    class C_pnl_btn* array_960[8];      // +0x960
    class C_pnl_btn* array_980[8];      // +0x980
    int array_9a0[8];                   // +0x9A0
    class T6256Label* array_9c0[8];     // +0x9C0
    int array_9e0[8];                   // +0x9E0
    int field_a00;                      // +0xA00
    int field_a04;
    int field_a08;
    int field_a0c;
    int field_a10;
    int field_a14;
    int field_a18;
    int array_a1c[20];                  // +0xA1C
    int array_a6c[20];                  // +0xA6C
    int field_abc;                      // +0xABC
    int field_ac0;
    int field_ac4;
    class T4F6850Btn* field_ac8;        // +0xAC8
    int field_acc;
    int field_ad0;
    int field_ad4;
    int field_ad8;
    int field_adc;
    int field_ae0;
    int field_ae4;
    int field_ae8;
    int field_aec;
    int field_af0;
    int field_af4;
    int field_af8;
    int field_afc;
    int field_b00;                      // +0xB00
    int field_b04;
    int field_b08;
    int field_b0c;
    int field_b10;
    int field_b14;
    int field_b18;
    int field_b1c;
    int field_b20;
    int field_b24;
    int field_b28;
    int field_b2c;
    int field_b30;
    int field_b34;
    int array_b38[5];                   // +0xB38
    int array_b4c[5];                   // +0xB4C
    int field_b60;                      // +0xB60
    int field_b64;
    char pad_b68[0xb70 - 0xb68];
    int field_b70;                      // +0xB70
    int field_b74;
    int field_b78;
    int field_b7c;
    char pad_b80[0xb84 - 0xb80];
    int field_b84;                      // +0xB84
    char pad_b88[0xb90 - 0xb88];
    int field_b90;                      // +0xB90
    int field_b94;
    int field_b98;
    int field_b9c;                      // +0xB9C
    int field_ba0;
    int field_ba4;
    int field_ba8;
    int field_bac;                      // +0xBAC
    int field_bb0;
    int field_bb4;                      // +0xBB4
    int field_bb8;                      // +0xBB8
    int field_bbc;
    unsigned char field_bc0;            // +0xBC0
    char pad_bc1[0xcc0 - 0xbc1];
    int field_cc0;                      // +0xCC0
    int field_cc4;
    int array_cc8[20];                  // +0xCC8
    int field_d18;                      // +0xD18
    int field_d1c;
    int field_d20;
    int field_d24;
    int field_d28;
    int field_d2c;
    int field_d30;
    int field_d34;
    unsigned char array_d38[8];         // +0xD38
    int array_d40[8];                   // +0xD40
    unsigned long field_d60;            // +0xD60
    unsigned long field_d64;
    unsigned long latency_time_d68[8];  // +0xD68
    int field_d88;                      // +0xD88
    char pad_d8c[0xda4 - 0xd8c];
    int field_da4;                      // +0xDA4 saved game loaded
    int field_da8;                      // +0xDA8
    unsigned long field_dac;            // +0xDAC
    unsigned int field_db0;
    int field_db4;                      // +0xDB4
    int field_db8;                      // +0xDB8
    void* pics_dbc[8];                  // +0xDBC hourglass pictures (0x4F3460)
    R439840Hdr hdr_ddc;                 // +0xDDC saved game header (0x4F3560)

    int M_4A1160();
    void M_4F5AB0();
    void M_4F6B70(int a);
    void M_4F6BE0(int a);
    void M_4F9520(int a);
    int M_4F6850();
    int M_4FA920(int a, int b);
    void M_4FA930(int index, int flag);
    void M_4FA9E0(int index, int flag);
    void M_4FAA80(int index, int flag);
    C_vt6256F8* D_4F3440(int flags);   // 0x4F3440 scalar deleting dtor
    void Load_4F3560(char* game);
    void M_4F4300(int a1);              // slot +0x170 override
    int M_4F4420(unsigned msg, int arg); // slot +0x64 override
    int M_4F4500(int a1);
    int M_4F47C0();                     // slot +0x16C override (launch)
    void M_4F3830();
    void M_4F3B70();                    // slot +0x15C override (fillPlayers)
    int M_4F6610();                     // play the selected civ's music
    // This class derives from the 0x6258F8 setup screen; its typed controls.
    C_vt6258F8* Base() { return (C_vt6258F8*)this; }
    void M_4A5CE0(int text, int a2, int a3, int a4, int a5);   // panel_ez message box by string id
    void M_4FE3B0(int a1);              // base slot +0x170 (0x6258F8)
    int M_4F9AE0(unsigned msg, int arg); // base slot +0x64 (0x6258F8)
};
