// S538660 — AI resource-site tracker (0xCC bytes, no vtable): new'd by the
// AI player at 0x59BE33 and kept at player +0x1674 (callers load
// [player+0x1674] for 0x539870 / 0x539890 / 0x5398D0). +0x00 point array
// (+0x10 count / +0x14 capacity, 0x539720), +0x04 head of a singly linked
// list of 0x1C-byte site nodes (key byte +0x00, id +0x04, next +0x18;
// appended by 0x5397F0), +0x08 owner (resource totals at +0xA8).
// Methods 0x538660..0x539980.
#pragma once
#include "ptrint.h"

#include "Function.hpp"

struct Res538660 { float f[0x2b4 / 4]; };
struct Own538660 { char pad_00[PAD(0xa8, 216)]; Res538660* res_a8; };
struct Pt538660 { short x; short y; };
class S539870Node;
class S538660 {
public:
    Pt538660* pts_00;             // +0x00
    S539870Node* f04;                      // +0x04
    Own538660* owner_08;          // +0x08
    int f0c;                      // +0x0C
    int count_10;                 // +0x10
    int cap_14;                   // +0x14
    int f18;                      // +0x18
    int f1c, f20, f24, f28;       // +0x1C
    int f2c, f30, f34, f38;       // +0x2C
    int f3c, f40;                 // +0x3C
    char pad_44[8];
    int f4c, f50, f54, f58;       // +0x4C
    short w5c[8];                 // +0x5C
    int d6c[8];                   // +0x6C
    short w8c[8];                 // +0x8C
    int d9c[8];                   // +0x9C
    float fbc;                    // +0xBC rate sum
    int fc0, fc4;                 // +0xC0
    short wc8, wca;               // +0xC8
    S538660* Init_538660(Own538660* owner, int a2);
    void Load_538B50(int a2);
    void Update_538F90();              // 0x538F90 per-tick update
    void Free_5387B0();           // 0x5387B0 dtor body
    void Save_5387F0(int fd);     // 0x5387F0 save
    void Add_539720(char skip, float x, float y);
    int Get_5397A0(char raw, int i, float* x, float* y);
    void AddSite_5397F0(char mode, float a2, float a3, unsigned char a4);   // 0x5397F0 append site node
    PTRINT GetCount_49F620();     // +0x10 (one body with TPanel::GetY)
    char Count_539910(int id, int* first, char* count);
    char Trim_539980(class S539870Node* n);
};

// Site-list views of the same object (+0x04 head, nodes linked at +0x18).
class S539870Node {
public:
    unsigned char key_0;          // +0x00
    char pad_01[3];
    int id_04;                    // +0x04
    int time_08;                  // +0x08
    float f0c;                    // +0x0C
    float f10;                    // +0x10
    float f14;                    // +0x14
    S539870Node* field_18;        // +0x18
};

class S539870 {
public:
    PTRINT field_00;
    S539870Node* field_4;
    S539870Node* Find_539870(unsigned char key);
};

class S539890 {
public:
    PTRINT field_00;
    S539870Node* head;                  // self[1]

    char Find_539890(int a2, PTRINT* a3);
};

class S5398D0 {
public:
    PTRINT field_00;
    S539870Node* head;                  // self[1]

    char Find_5398D0(int a2, PTRINT* a3);
};
