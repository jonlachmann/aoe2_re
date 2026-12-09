// C_cluster_4BDE90 — registry-key wrapper (app object +0x1D4): handles at +0x00/+0x04/+0x08. One per-function view class per entry point (callers reference these mangled names).
#pragma once

class S4BDE90 {
public:
    int field_00;                   // +0x00
    int field_04;                   // +0x04
    int field_08;                   // +0x08
    int field_0c;                   // +0x0C
    S4BDE90* M_4BDE90(int a1);
};

class S4BDF10 {
public:
    int field_00;                   // +0x00 HKLM key
    int field_04;                   // +0x04 HKCU key
    int field_08;                   // +0x08 HKLM read-only key
    void Close_4BDF10();
};

class S4BDF50 {
public:
    void* field_00;               // +0x00 buffer for the zero mode
    void* field_04;               // +0x04 buffer for the non-zero mode
    int M_4BDF50(int a1, int a2, int a3);
};

class S4BE010 {
public:
    char pad_00[4];
    void* field_04;                 // +0x04 object
    void* field_08;                 // +0x08 object
    void* field_10;                 // +0x10 object
    void* M_4BE010(int a1, int a2);
    int M_4BDFB0(int a1, int a2, int a3, int a4);    // 0x4BDFB0 write a string value (called from game/C_global_66451C.cpp)
};

class S4BE080 {
public:
    char pad_00[4];
    void* field_04;                 // +0x04 object
    void* field_08;                 // +0x08 object
    int M_4BE080(int a1, int a2);
};
