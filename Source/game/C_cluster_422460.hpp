// C_cluster_422460 — campaign file (.cpn): 0x108-byte header (version "1.00",
// title, scenario count) followed by `count` 0x208-byte directory entries and the
// concatenated scenario files. Ctors 0x422460 (load) / 0x422560 (build), writer
// 0x4226A0, entry opener 0x422860, name list 0x4228F0, entry name 0x422960.
#pragma once

#include "Function.hpp"

struct S422460Entry {
    int size_0;                   // +0x00 scenario byte size
    int offset_4;                 // +0x04 file offset in the campaign
    char name_8[0xff];            // +0x08 display name
    char file_107[0x101];         // +0x107 scenario file name
};

// was C_cluster_422460
class TCampaignFile {
public:
    char version_0[4];            // +0x00 "1.00"
    char name_4[0x100];           // +0x04 campaign title
    int count_104;                // +0x104 scenario count
    S422460Entry* entries_108;    // +0x108
    char path_10c[0x104];         // +0x10C campaign file path

    // The two constructors, written as initializers returning this (no EH).
    TCampaignFile* Init_422460(const char* fname);
    TCampaignFile* Init_422560(const char* fname, const char* title, int count,
                                  char** files, char** names);
    void Save_4226A0();
    int OpenEntry_422860(int index);
    char* Name_4228E0();
    int GetNames_4228F0(char*** out);
    char* EntryName_422960(int index);
    int Count_5AC760();           // folded +0x104 getter (sim S5AGetBulk::Get_5AC760)
};
