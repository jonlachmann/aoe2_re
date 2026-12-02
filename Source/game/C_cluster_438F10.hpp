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

class C_cluster_438F10 {
public:
    char pad_00[0xE54];
    R438F10* field_E54;           // +0xE54 0x20-stride record array
    int field_E58;                // +0xE58 record count

    void M_438F10();
    void Copy_438FA0(R438F10Data* dst, R438F10Data* src);
    void Scan_439030();
    char* Dir_439610();
};
