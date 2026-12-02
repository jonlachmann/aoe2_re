// C_cluster_520CE0 — cluster anchored at 0x520CE0 (sim region).
// This TU carries the 2 byte-verified WIP searches. Their head fields sit at
// different offsets (+0x80 and +0x7C), so no shared member field is declared.
#pragma once

#include "Function.hpp"

class C_cluster_5207B0 {
public:
    void Hook_520A80(char a1);     // unresolved callee at 0x520A80
};

// Sound record built by 0x5210D0 (0x2E4 bytes, zero-filled): id, flags, name,
// path, then the DirectSound buffer description/handle and the mp3 decoder
// state used by 0x522920.
struct T5210D0Rec {
    int id_0;                     // +0x000 id from 0x520F60
    int field_4;                  // +0x004 caller flags (a2)
    char name_8[0x104];           // +0x008 sound name
    char path_10c[0x104];         // +0x10C full file path
    unsigned char field_210;      // +0x210 playing
    char pad_211[0x214 - 0x211];
    int fh_214;                   // +0x214 open file handle
    char pad_218[0x244 - 0x218];
    int desc_244;                 // +0x244 DSBUFFERDESC (dwSize)
    int flags_248;                // +0x248 DSBUFFERDESC.dwFlags
    char pad_24c[0x258 - 0x24c];
    void* dsbuf_258;              // +0x258 IDirectSoundBuffer*
    char pad_25c[0x298 - 0x25c];
    unsigned char mp3_298;        // +0x298 name contains ".mp3"
    char pad_299[0x29c - 0x299];
    int dec_29c;                  // +0x29C mp3 decoder handle
    char info_2a0[0x2cc - 0x2a0]; // +0x2A0 decoder info block
    void* buf_2cc;                // +0x2CC 0x1000-byte buffer
    void* buf_2d0;                // +0x2D0 0x1200-byte buffer
    char pad_2d4[0x2e4 - 0x2d4];
};

// Doubly linked list node of the +0x7C sound list: {prev, next, record}.
struct T5210D0Node {
    T5210D0Node* prev_0;          // +0x00
    T5210D0Node* next_4;          // +0x04
    T5210D0Rec* rec_8;            // +0x08
};

class C_cluster_520CE0 {
public:
    int field_0;                  // +0x00 key
    char pad_04[0x08 - 0x04];     // +0x04..+0x08
    int field_8;                  // +0x08
    char pad_0c[0x10 - 0x0c];     // +0x0C..+0x10
    int field_10[0x18];           // +0x10..+0x70 (0x60 bytes)
    int field_70;                 // +0x70
    int field_74;                 // +0x74
    int field_78;                 // +0x78
    T5210D0Node* field_7c;        // +0x7C sound list head (search gate)
    void* field_80;               // +0x80 node chain head
    int field_84[0x41];           // +0x84..+0x188 (0x104 bytes)
    int field_188[0x41];          // +0x188..+0x28C (0x104 bytes)
    int field_28c[0x41];          // +0x28C..+0x390 (0x104 bytes)
    int field_390[0x41];          // +0x390..+0x494 (0x104 bytes)
    int field_494[0x41];          // +0x494..+0x598 (0x104 bytes)
    int field_598;                // +0x598 entry count
    int field_59c;                // +0x59C
    int field_5a0;                // +0x5A0
    int field_5a4;                // +0x5A4
    int field_5a8;                // +0x5A8
    int field_5ac;                // +0x5AC
    int field_5b0;                // +0x5B0 entry cursor
    int field_5b4;                // +0x5B4
    int field_5b8;                // +0x5B8
    int field_5bc;                // +0x5BC
    void Hook_521580();           // unresolved callee at 0x521580
    void Hook_521500();
    int Find_5219B0(int a2);
    int Find_5219E0(int a2);
    int M_5217F0(int a1);
    int M_521780(int a1, int a2);
    int M_5215F0(int a1);
    int M_521DC0(int a1);
    void M_521BE0(int a1);
    int M_521470(int a1);
    int M_521AC0(int a1);
    int M_521A10(int a1);
    void M_5214E0();
    void M_522C30();
    void M_522C50();
    void M_5204C0();
    void M_520D20();
    int M_5210D0(char* name, int a2, int a3);
    int M_5223E0(T5210D0Rec* rec);
    int M_522640(T5210D0Rec* rec);
    int M_522920(T5210D0Rec* rec);
};
