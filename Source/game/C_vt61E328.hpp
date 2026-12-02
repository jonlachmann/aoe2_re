// C_vt61E328 — vtable class 0x61E328 (skeleton: Source/skeleton/game/
// C_vt61E328_61E328.h holds all slots and lifted methods).
// This TU carries the 8 byte-verified methods. Only the virtual slot used by
// 0x436B20 (+0x40) is declared; fields start after the vptr.
#pragma once

#include "Function.hpp"

struct S436B20Sub {
public:
    char pad_00[0x18];
    int field_18;
};

class C_vt61E328 {
public:
    virtual void slot_000();
    virtual void slot_001();
    virtual void slot_002();
    virtual void slot_003();
    virtual void slot_004();
    virtual void slot_005();
    virtual void slot_006();
    virtual void slot_007();
    virtual void slot_008();
    virtual void slot_009();
    virtual void slot_010();
    virtual void slot_011();
    virtual void slot_012();
    virtual void slot_013();
    virtual void slot_014();
    virtual void slot_015();
    virtual void Vat_40(int v);
    virtual void slot_017();
    virtual void slot_018();
    virtual void SetOwner_4c(class T435AD0Player* p); // +0x4C
    virtual void slot_020();
    virtual void slot_021();
    virtual void slot_022();
    virtual void slot_023();
    virtual void slot_024();
    virtual void slot_025();
    virtual void slot_026();
    virtual void slot_027();
    virtual void slot_028();
    virtual void slot_029();
    virtual void slot_030();
    virtual void slot_031();
    virtual void slot_032();
    virtual void slot_033();
    virtual void slot_034();
    virtual void slot_035();
    virtual void slot_036();
    virtual void slot_037();
    virtual void slot_038();
    virtual void slot_039();
    virtual void slot_040();
    virtual void slot_041();
    virtual void slot_042();
    virtual void slot_043();
    virtual void slot_044();
    virtual void slot_045();
    virtual void slot_046();
    virtual void slot_047();
    virtual void slot_048();
    virtual void slot_049();
    virtual void slot_050();
    virtual void slot_051();
    virtual void slot_052();
    virtual void slot_053();
    virtual void slot_054();
    virtual void slot_055();
    virtual void slot_056();
    virtual void slot_057();
    virtual void slot_058();
    virtual void slot_059();
    virtual void slot_060();
    virtual void slot_061();
    virtual void slot_062();
    virtual void slot_063();
    virtual void slot_064();
    virtual void slot_065();
    virtual void slot_066();
    virtual void slot_067();
    virtual void slot_068();
    virtual void slot_069();
    virtual void slot_070();
    virtual void slot_071();
    virtual void slot_072();
    virtual void slot_073();
    virtual void slot_074();
    virtual void slot_075();
    virtual void slot_076();
    virtual void slot_077();
    virtual void slot_078();
    virtual void slot_079();
    virtual void slot_080();
    virtual void slot_081();
    virtual void slot_082();
    virtual void slot_083();
    virtual void slot_084();
    virtual void slot_085();
    virtual void slot_086();
    virtual void slot_087();
    virtual void slot_088();
    virtual void slot_089();
    virtual void slot_090();
    virtual void slot_091();
    virtual void slot_092();
    virtual void slot_093();
    virtual void slot_094();
    virtual void slot_095();
    virtual void Vat_180(int a, float f, int b);

    int field_04;                 // +0x04, object id
    void* field_08;               // +0x08, generic pointer to a subobject (T435AD0Type)
    struct T435AD0Owner* owner_0c; // +0x0C
    char pad_10[0x1c - 0x10];
    int field_1c;                 // +0x1C
    char pad_20[0x38 - 0x20];
    float x_38;                   // +0x38
    float y_3c;                   // +0x3C
    char pad_40[0x6c - 0x40];
    class T435AD0Obj6c* field_6c; // +0x6C
    char pad_70[0x138 - 0x70];
    char field_138[0x15c - 0x138]; // +0x138
    unsigned int vis_15c;         // +0x15C, visibility bit mask
    unsigned char radius_160;     // +0x160
    unsigned char field_161;      // +0x161
    char pad_162[0x168 - 0x162];
    float field_168;              // +0x168
    unsigned char field_16c;      // +0x16C
    char pad_16d[0x1c4 - 0x16d];
    C_vt61E328* field_1c4;        // +0x1C4

    void M_436220(int a, int b);
    float Get_434BE0(int unused);
    unsigned char M_435810();
    void M_4359B0(int* a, int* b);
    void M_4359E0(int* a, int* b);
    unsigned char M_4088C0();
    unsigned char M_435AD0();
    int M_436B20();
    float Get_436B40();
    float Get_436C50();
    float Get_436C60();
};
