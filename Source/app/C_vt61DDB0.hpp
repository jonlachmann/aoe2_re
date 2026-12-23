// RGE_Active_Sprite_List — vtable class 0x61DDB0 (skeleton: Source/skeleton/app/
// C_vt61DDB0_61DDB0.h holds all slots and lifted methods).
// This TU carries the single byte-verified list dispatch (0x41AAC0). The node
// object dispatches through slot +0x28, so that slot is declared.
#pragma once
#include "ptrint.h"

#include "Function.hpp"

// List element: a RGE_Active_Sprite/C_vt61DEB8 sprite (slots as the list walkers use them).
class T41AAC0 {
public:
    virtual void Delete_0(int flags);          // +0x00 scalar deleting dtor
    virtual void Init_04(int a, int b);        // +0x04
    virtual void Save_08(PTRINT fd);              // +0x08
    virtual void Update_0C(float dt, float speed);  // +0x0C
    virtual void Draw_10(short facing, int x, int y, int a4, int a5, PTRINT a6,
                         PTRINT a7, PTRINT view);    // +0x10
    virtual void Vt_14(int a1, int x, int y, PTRINT a4, PTRINT a5, PTRINT view);  // +0x14
    virtual void Vt_18(int a1, int x, int y, PTRINT a4, PTRINT a5, char a6);  // +0x18
    virtual short Get_1C();                    // +0x1C
    virtual char Get_20();                     // +0x20
    virtual void Set_24(int v);                // +0x24
    virtual void Vat_28(int a, PTRINT b);         // +0x28
    virtual char M_2C(int v);                  // +0x2C
    virtual bool Done_30();                    // +0x30
    virtual short Get_34(int v);               // +0x34
    virtual char M_38(PTRINT a1, PTRINT a2, PTRINT a3, PTRINT a4, int a5);  // +0x38
    int M_41B010();                            // 0x41B010 (graphic +0x04 int value)
    unsigned char M_41B000();                  // 0x41B000 (graphic +0x04 byte value)

    PTRINT id_04;                    // +0x04 graphic pointer, used as the lookup key
    char pad_08[4];
    int x_0c;                     // +0x0C draw offset x
    int y_10;                     // +0x10 draw offset y
};

// 0x41A480: the list's own slot +0x30 loads one sprite record.
class V41A480 {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual char Load_30(int fd, char flag, PTRINT a2);   // +0x30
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
#include "sim/C_vt627094.hpp"   // folded: T52C130

// Graphic the list adds sprites for: 0x5267D0 tests whether it covers an
// area to refresh, 0x526710 makes the sprite object.
#include "sim/C_cluster_525610.hpp"   // folded: CC40Sprite, G41A760, S406830, T48F6A0Sub, T48F860Sub, T526430

class RGE_Static_Object;
// vtable 0x61DDB0 (was C_vt61DDB0)
class RGE_Active_Sprite_List {
public:
    char pad_00[sizeof(void*)];
    N41AAC0* list_4;              // +0x04
    RGE_Static_Object* object_8;                  // +0x08 owner (T52C130), handed to the draws

    RGE_Active_Sprite_List* Init_41A420(PTRINT v);   // 0x41A420 ctor
    void Dtor_41A460();
    void Load_41A480(int fd, PTRINT a2);
    char Load_41A4E0(int fd, unsigned char flag, PTRINT a2);   // slot +0x30
    void Save_41A630(PTRINT fd);
    void Clear_41A690();
    N41AAC0* Rebuild_41A6F0();
    void Add_41A760(RGE_Sprite* g, unsigned char group, int a3, int a4, int a5);
    void Remove_41A820(PTRINT id);
    void Update_41A890(float dt, float speed);
    void Draw_41A910(short facing, short x, short y, short a4, short a5, PTRINT a6,
                     PTRINT a7);
    short Get_41AA30(PTRINT id);
    char Get_41AA60(PTRINT id);
    void Set_41AA90(PTRINT id, int v);
    void M_41AAC0(int arg, int unused1, int unused2);
    void M_41A9A0(int a1, short x, short y, PTRINT a4, PTRINT a5);
    void M_41A9F0(int a1, short x, short y, PTRINT a4, PTRINT a5, char a6);
    char M_41AAF0(PTRINT id, int v);
    bool Done_41AB20(PTRINT id);
    short Get_41AB50(PTRINT id, int v);
    char M_41AB80(PTRINT a1, PTRINT a2, PTRINT a3, PTRINT a4, PTRINT id, int a6);
    unsigned char Min_41ABD0();
    N41AAC0* Set_41AC00(PTRINT id, unsigned char value);   // 0x41AC00 node flags_5
    char M_41AC30(PTRINT id);
    RGE_Active_Sprite_List* D_41A440(int flags);   // 0x41A440 scalar deleting dtor
    void M_41A740(PTRINT a1);
};
