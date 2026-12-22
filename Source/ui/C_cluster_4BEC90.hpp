// C_cluster_4BEC90 — small file-reader object (ui): a 0x104-byte path, an open
// flag, the CRT fd and the file length (0x110 bytes). Owned by the 0x5D2900
// loader code (ctor 0x4BEC90, open 0x4BED50/0x4BED20, close 0x4BEE10).
#pragma once

#include "Function.hpp"

// was C_cluster_4BEC90
class TFileReader {
public:
    char path_0[0x104];           // +0x000 file path
    char term_104;                // +0x104 path terminator
    char open_105;                // +0x105 file is open
    char pad_106[2];
    int fd_108;                   // +0x108 CRT fd (-1 closed)
    int size_10c;                 // +0x10C file length (-1 unknown)

    TFileReader(char* path);
    void Reset_4BECC0();
    void SetPath_4BECF0(char* path);
    char Reopen_4BED20(char* path);
    char Open_4BED50();
    char Close_4BEE10();
    bool Seek_4BEE60(int off);
    char Read_4BEEB0(void* buf, int n);
    void CloseIfOpen_4BECB0();
};
