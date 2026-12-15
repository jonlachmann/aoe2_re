// C_cluster_462B50 — 0x462B50 name-record init (+0x00/+0x104 name pointers, +0x04 buffer, +0x108 embedded source name).
#pragma once

class S462B50 {
public:
    char* field_00;               // +0x00 name pointer
    char name_04[0x104 - 0x04];   // +0x04 inlined name buffer
    char* field_104;              // +0x104 same pointer
    char src_108[1];              // +0x108 embedded source name
    S462B50* Init_462B50();
};

class C_cluster_462B50 {
public:
    int Other_462BA0();
};
