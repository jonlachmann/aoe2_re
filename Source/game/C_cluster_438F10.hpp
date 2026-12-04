// C_cluster_438F10 — game-side cluster (anchor 0x438F10).
#pragma once

#include "Function.hpp"

// 16-byte header block read from each *.mgs file (copied by 0x438FA0).
struct R438F10Data {
    int d[4];
};

// One saved-game listing record (0x20 bytes), filled by 0x439030.
struct R438F10 {
    char* field_0;                // +0x00 heap-copied file name
    int field_4;                  // +0x04
    unsigned __int64 time_8;      // +0x08 FILETIME ftLastWriteTime (lo, hi)
    R438F10Data data_10;          // +0x10 first 16 bytes of the file
};

// 0x14-byte saved-game header record read by 0x438FD0's formatter.
struct R438FD0Data {
    int field_0;                  // +0x00
    unsigned short field_4;       // +0x04
    unsigned short field_6;       // +0x06
    unsigned char field_8;        // +0x08
    unsigned char field_9;        // +0x09
    unsigned char field_a;        // +0x0A
    unsigned char field_b;        // +0x0B
    unsigned char field_c;        // +0x0C
    unsigned char field_d;        // +0x0D
    unsigned char field_e;        // +0x0E
    unsigned char field_f;        // +0x0F
    unsigned char field_10;       // +0x10
};

class C_cluster_438F10 {
public:
    char pad_00[0xE54];
    R438F10* field_E54;           // +0xE54 0x20-stride record array
    int field_E58;                // +0xE58 record count

    void M_438F10();
    void Copy_438FA0(R438F10Data* dst, R438F10Data* src);
    void M_438FD0(char* dst, R438FD0Data* src);
    void Scan_439030();
    char* Dir_439610();
};
