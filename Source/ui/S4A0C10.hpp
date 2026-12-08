// S4A0C10 — 0x4A0C10 (release the +0x20 subtree's buffer, append the +0x24
// node, replay with +0xF3; body ui/C_TribePopUpHelp.cpp). T4A0C10 is the name
// ui/C_vt621F6C.cpp calls it under (native forwarder in host/matched_pe_aliases.cpp).
#pragma once

class S4A0C10 {
public:
    char pad_00[0x20];
    void* field_20;               // +0x20 subtree
    char node_24[0x8c - 0x24];    // +0x24..+0x8C
    int field_8c;                 // +0x8C size
    char pad_90[0xf3 - 0x90];
    unsigned char field_f3;       // +0xF3
    void M_4A0C10(int a1);
};
class T4A0C10 {
public:
    void Other_4A0C10(int a1);
};
