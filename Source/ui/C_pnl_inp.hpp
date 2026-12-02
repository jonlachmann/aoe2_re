// C_pnl_inp — pnl_inp, 74-slot vtable 0x622A28. Its ctor 0x4B4570 calls the
// pnl_txt ctor 0x4B9F70, so the real base is C_pnl_txt; this header is still a
// mixed view (pnl_txt 0x4BA..0x4BD methods, pnl_edit 0x4B3160/0x4B36D0, pnl_btn
// 0x4B0BA0) whose +0x100 text buffer disagrees with C_pnl_txt's shorts, so it
// derives straight from the panel base C_vt621F6C and declares slots 61..72.
#pragma once

#include "Function.hpp"
#include "ui/C_vt621F6C.hpp"

class C_pnl_inp;

// Indexed node chain reached from C_pnl_inp::field_f8 (0x4BD4B0). Each node
// holds the result at +0x00 and the successor at +0x24.
class T4BD5F0Chain {
public:
    char pad_00[8];
    T4BD5F0Chain* next_8;         // +0x08
};

class T4BD4B0Node {
public:
    void* field_0;                // +0x00 output A
    void* field_4;                // +0x04 output A2
    char pad_08[0xc - 8];
    void* field_c;                // +0x0C output B
    unsigned char field_10;       // +0x10 optional geometry flag
    char pad_11[0x14 - 0x11];
    int field_14;                 // +0x14
    int field_18;                 // +0x18
    int field_1c;                 // +0x1C
    int field_20;                 // +0x20
    T4BD4B0Node* next_24;         // +0x24
};

// Subobject at [C_pnl_inp+0x148] used by 0x4BBCE0; it dispatches +0x14 (slot 5).
class T4BBCE0Sub {
public:
    virtual void Vt_00();
    virtual void Vt_01();
    virtual void Vt_02();
    virtual void Vt_03();
    virtual void Vt_04();
    virtual void Vat_14(int v);        // slot +0x14 (index 5)
    virtual void Vt_05();              // slot +0x18 (index 6)
    virtual void Vat_1c(int a1, int a2, int a3, int a4);  // slot +0x1C (index 7)
};

class C_pnl_inp : public C_vt621F6C {
public:
    virtual void Vat_f4(int a, int b);
    virtual void Vat_f8();
    virtual void Vat_fc(char* a1, int a2);
    virtual void slot_064();
    virtual void slot_065();
    virtual void Vat_108(char* a1, int a2, int a3);   // slot +0x108 (0x4BAE80)
    virtual void slot_067();
    virtual void slot_068();
    virtual void slot_069();
    virtual void slot_070();
    virtual char* Vat_11c(int row);   // slot +0x11C (index 71): row text (0x4BCBC0)
    virtual void Vat_120();       // slot +0x120 (index 72)

    T4BD4B0Node* field_f8;        // +0xF8 head of the indexed node chain
    short field_fc;               // +0xFC capacity
    char pad_fe[0x100 - 0xfe];    // +0xFE..+0x100
    char* field_100;              // +0x100 text buffer
    int field_104;                // +0x104 text length
    char pad_108[0x148 - 0x108];  // +0x108..+0x148
    T4BBCE0Sub* field_148;        // +0x148 subobject dispatched by 0x4BBCE0
    int field_14c;                // +0x14C gate
    int field_150;                // +0x150 text flag
    char pad_154[0x158 - 0x154];  // +0x154..+0x158
    int array_158[9];             // +0x158..+0x17B, int table
    short array_17c[4];           // +0x17C..+0x183, short table
    int field_184;                // +0x184
    int field_188;                // +0x188
    unsigned char field_18c;      // +0x18C
    unsigned char field_18d;      // +0x18D
    unsigned char field_18e;      // +0x18E
    unsigned char field_18f;      // +0x18F
    unsigned char field_190;      // +0x190
    unsigned char field_191;      // +0x191
    char pad_192[0x194 - 0x192];  // +0x192..+0x194
    int field_194;                // +0x194
    int field_198;                // +0x198
    int field_19c;                // +0x19C
    char pad_1a0[0x202 - 0x1a0];  // +0x1A0..+0x202
    short field_202;              // +0x202 row index

    void Other_4A2140(int a1, char* a2, int a3);
    void M_408050(int a, int b);
    void M_4BBCE0(int a1);
    void M_4BA410(int a1, int a2, int a3, int a4);
    void M_4BA5C0(char* a1, char* a2);
    int Hook_4BA810(void* a1, void* a2, int a3);   // pnl_txt::word_wrap_append
    int M_4BA580(char* p);        // DBCS class of *p (body: free_ui sub_4BA580; original loads ecx)
    int M_4BA6E0(char* text, char* s, int n, int a2, int offset);
    void M_4BC750(int dc, int a2, short row, unsigned char flag);   // slot +0x114 draw row
    char* M_4BD560(int index);    // body: free_ui S4BD560::M_4BD560
    void M_4BCBC0(int dc, int a2, short row, void* rect, int a5, int a6);
    void M_4BADD0(int a1);
    char* M_4BD4B0(int index);
    void M_4BD4E0(int index, void* a2, void* a3, int* a4, int* a5, unsigned char flag);
    void SetInt_4B4600(int v);
    void Hook_4BBD30(int a1);
    void M_4B3160(char* a2);
    void M_4BBC20(int a1, char a2, char a3, char a4, char a5, char a6, char a7);
    void M_4BD5F0();
    void M_4BAF60(int a, int b, int c, int d);
    void M_4BAE80(char* text, int id, int mode);
    void M_4BAF10(int a1, int a2, int a3);
    int M_4BAFB0(char* src, char* dst, int id, int mode);
    int M_4BCE20(int a, int b, int c, int d);
    int M_4B0BA0(int x, int y);
    int M_4B36D0(int a2);
    int M_4BD030(int index, char* text, char* text2, int a4, int a5);   // slot +0x118: insert row
};
