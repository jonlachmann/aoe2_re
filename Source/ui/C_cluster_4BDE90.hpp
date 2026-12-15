// C_cluster_4BDE90 — registry-key wrapper (app object +0x1D4): handles at +0x00/+0x04/+0x08. One per-function view class per entry point (callers reference these mangled names).
#pragma once

class S4BDE90 {
public:
    int hklm_00;                   // +0x00
    int hkcu_04;                   // +0x04
    int hklmRead_08;                   // +0x08
    int disposition_0c;                   // +0x0C
    S4BDE90* Open_4BDE90(int a1);
};

class S4BDF10 {
public:
    int hklm_00;                   // +0x00 HKLM key
    int hkcu_04;                   // +0x04 HKCU key
    int hklmRead_08;                   // +0x08 HKLM read-only key
    void Close_4BDF10();
};

class S4BDF50 {
public:
    void* hklm_00;               // +0x00 buffer for the zero mode
    void* hkcu_04;               // +0x04 buffer for the non-zero mode
    int WriteInt_4BDF50(int a1, int a2, int a3);
};

class S4BE010 {
public:
    char pad_00[4];
    void* hkcu_04;                 // +0x04 object
    void* hklmRead_08;                 // +0x08 object
    char pad_0c[4];                  // +0x0C
    void* buffer_10;                 // +0x10 object
    void* ReadString_4BE010(int a1, int a2);
    int WriteString_4BDFB0(int a1, int a2, int a3, int a4);    // 0x4BDFB0 write a string value (called from game/C_global_66451C.cpp)
};

class S4BE080 {
public:
    char pad_00[4];
    void* hkcu_04;                 // +0x04 object
    void* hklmRead_08;                 // +0x08 object
    int ReadInt_4BE080(int a1, int a2);
};
