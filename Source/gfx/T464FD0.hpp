// T464FD0 — indexed item list kept at app +0x1C (current index at +0x00, item
// pointer array at +0x08). 0x464FD0 returns the current item's name (0x43FAB0),
// 0x464FF0 its number (0x464290); both bail out when the index is negative.
#pragma once

#include "Function.hpp"

class T464FD0 {
public:
    int index_0;              // +0x00 current item (-1 = none)
    int count_4;              // +0x04 item count
    char** items_8;           // +0x08 item pointers (0x140-byte records, 0x463320)
    int count_c;              // +0x0C campaign file count
    char** tables_10;         // +0x10 campaign files (0x20c-byte, ctor 0x422460)
    char name_14[0x104];      // +0x14 list file name
    int field_118;            // +0x118 next record id

    void Free_464980();
    void Save_464A30(char* name);
    void Scan_464AF0();
    char Add_464CA0(char* name);
    char M_464DB0(int a1);
    char M_464DE0(int a1, int a2);
    int Names_464E10(char*** out, int* sel);
    int Tables_464E80(char*** out, int* sel);
    int M_464F00(int a1, int* sel);
    int M_464F50();
    int M_464F70();
    int M_464F90();
    void M_464FB0(int v);
    char* Other_464FD0();
    int M_464FF0();
    void M_465010();
    char M_465040(int a1);
    int M_465070();
    void Remove_465090(int idx);
    void Apply_465140();
};
