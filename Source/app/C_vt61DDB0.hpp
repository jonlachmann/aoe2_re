// C_vt61DDB0 — vtable class 0x61DDB0 (skeleton: Source/skeleton/app/
// C_vt61DDB0_61DDB0.h holds all slots and lifted methods).
// This TU carries the single byte-verified list dispatch (0x41AAC0). The node
// object dispatches through slot +0x28, so that slot is declared.
#pragma once

#include "Function.hpp"

// List element: a C_vt61DE70/C_vt61DEB8 sprite (slots as the list walkers use them).
class T41AAC0 {
public:
    virtual void Delete_0(int flags);          // +0x00 scalar deleting dtor
    virtual void Init_04(int a, int b);        // +0x04
    virtual void Vt_2();
    virtual void Update_0C(float dt, float speed);  // +0x0C
    virtual void Draw_10(short facing, int x, int y, int a4, int a5, int a6,
                         int a7, int view);    // +0x10
    virtual void Vt_5();
    virtual void Vt_6();
    virtual short Get_1C();                    // +0x1C
    virtual char Get_20();                     // +0x20
    virtual void Set_24(int v);                // +0x24
    virtual void Vat_28(int a, int b);         // +0x28
    virtual char M_2C(int v);                  // +0x2C
    virtual bool Done_30();                    // +0x30
    int M_41B010();                            // 0x41B010 (app/free_app.cpp)

    int id_04;                    // +0x04 graphic pointer, used as the lookup key
};

struct N41AAC0 {
    T41AAC0* obj_0;
    unsigned char group_4;        // +0x04 draw group
    unsigned char flags_5;        // +0x05 bit 0 remove when done, bit 1 draw one per group
    unsigned char count_6;        // +0x06 extra references
    char pad_7;
    N41AAC0* next_8;
};

// +0x08 owner: 0x52C130 refreshes the area a removed sprite covered.
class T52C130 {
public:
    void M_52C130();
};

// Graphic the list adds sprites for: 0x5267D0 tests whether it covers an
// area to refresh, 0x526710 makes the sprite object.
class G41A760 {
public:
    int M_5267D0();
    T41AAC0* Make_526710(int owner, int a2);
};

class C_vt61DDB0 {
public:
    char pad_00[4];
    N41AAC0* list_4;              // +0x04
    int field_8;                  // +0x08 owner (T52C130), handed to the draws

    C_vt61DDB0* Init_41A420(int v);   // 0x41A420 ctor
    void Dtor_41A460();
    void Clear_41A690();
    void Add_41A760(G41A760* g, unsigned char group, int a3, int a4, int a5);
    void Remove_41A820(int id);
    void Update_41A890(float dt, float speed);
    void Draw_41A910(short facing, short x, short y, short a4, short a5, int a6,
                     int a7);
    short Get_41AA30(int id);
    char Get_41AA60(int id);
    void Set_41AA90(int id, int v);
    void M_41AAC0(int arg, int unused1, int unused2);
    char M_41AAF0(int id, int v);
};
