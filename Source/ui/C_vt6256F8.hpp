// C_vt6256F8 — vtable class 0x6256F8 (skeleton: Source/skeleton/ui/
// C_vt6256F8_6256F8.h holds all slots and lifted methods).
// Byte-verified: 0x4F6850 (idle tick: player latency labels + countdown),
// 0x4FA920 (constant getter). Only the virtual slots 0x4F6850 calls are named.
#pragma once

#include "Function.hpp"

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

    char pad_04[0x7e4 - 4];
    int field_7e4;
    int field_7e8;
    int field_7ec;
    int field_7f0;
    int field_7f4;
    char pad_7f8[0x860 - 0x7f8];
    class T4F6850Text* latency_860[8];  // +0x860
    class T4F6850Text* array_880[32];   // +0x880
    class T4F6850Text* array_900[8];    // +0x900
    class T4F6850Text* array_920[16];   // +0x920
    class C_pnl_btn* array_960[8];      // +0x960
    class C_pnl_btn* array_980[8];      // +0x980
    char pad_9a0[0x9c0 - 0x9a0];
    class T6256Label* array_9c0[8];     // +0x9c0
    char pad_9e0[0xac8 - 0x9e0];
    class T4F6850Btn* field_ac8;
    char pad_acc[0xb9c - 0xacc];
    int field_b9c;
    char pad_ba0[0xbac - 0xba0];
    int field_bac;                      // +0xBAC
    char pad_bb0[0xbb4 - 0xbb0];
    int field_bb4;                      // +0xBB4
    int field_bb8;                      // +0xBB8
    char pad_bba[0xd60 - 0xbbc];
    unsigned long field_d60;
    unsigned long field_d64;
    unsigned long latency_time_d68[8];
    char pad_d88[0xdac - 0xd88];
    unsigned long field_dac;
    unsigned int field_db0;

    int M_4A1160();
    void M_4F6B70(int a);
    void M_4F6BE0(int a);
    void M_4F9520(int a);
    int M_4F6850();
    int M_4FA920(int a, int b);
    void M_4FA930(int index, int flag);
    void M_4FA9E0(int index, int flag);
    void M_4FAA80(int index, int flag);
};
