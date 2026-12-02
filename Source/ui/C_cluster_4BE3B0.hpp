// C_cluster_4BE3B0 — linked list lookup anchored at 0x4BE3B0 (ui).
// The 0x73FACC global heads a node list; each node carries a key pair and a
// record whose +0x38 count and +0x40 inline entry table (stride 0x0C) are scanned to
// find an entry whose keys match the two int arguments.
#pragma once

#include "Function.hpp"

class T4BE3B0Node;

// Sub-entry reached through an entry's record-relative offset, 0x0C bytes.
struct T4BE3B0Sub {
    int field_0;                  // +0x00 key (a2)
    int field_4;                  // +0x04 output value
    int field_8;                  // +0x08 output value
};

// Entry in a node's record, inline at +0x40, 0x0C bytes each: key at +0x00, a
// relative offset into the record at +0x04 and a sub-entry count at +0x08.
struct T4BE3B0Entry {
    int field_0;                  // +0x00
    int field_4;                  // +0x04 offset from the record
    int field_8;                  // +0x08 sub-entry count
};

class T4BE3B0Record {
public:
    char pad_00[0x28];
    char version_28[4];           // +0x28 DRS version ("1.00")
    char ftype_2c[12];            // +0x2C DRS file type
    int field_38;                 // +0x38 entry count
    char pad_3c[4];
    T4BE3B0Entry field_40[1];     // +0x40 inline entry table (field_38 long)
};

class T4BE3B0Node {
public:
    int field_0;                  // +0x00 output key
    int field_4;                  // +0x04 output key
    T4BE3B0Record* field_8;       // +0x08 record
    T4BE3B0Node* next_c;          // +0x0C next node
    char name_10[0x104];          // +0x10 file name (node is 0x114 bytes)
};

int __cdecl sub_4BE3B0(int a1, int a2, int* a3, int* a4, int* a5, int* a6);
