// C_vt62B214 — vtable class 0x62B214 (skeleton: Source/skeleton/sim/
// C_vt62B214_62B214.h). A task list: slots 0 and 3 are inherited from the
// RGE task list 0x62AA3C (sub_58A350 / sub_58A5E0); slot 1 (0x5C2370) overrides
// the base target-task lookup sub_58A3C0 and falls back to it; slot 2 is 0x5C3070.
// The C_diam_map minimap code at 0x5C3200+ is a separate class.
#pragma once

#include "Function.hpp"

struct TlTask62B214 {
    char pad_00[6];
    short action_type;   // +0x06
    short f08;           // +0x08
    short f0a;           // +0x0A
    char pad_0c[8];
    short f14;           // +0x14
};

class TlPlayer62B214 {
public:
    virtual void v00();
    virtual void v04();
    virtual void v08();
    virtual void v0c();
    virtual void v10();
    virtual void v14();
    virtual int v18(int id);
    virtual int v1c(int id);
    char pad_04[0x98];
    int id;              // +0x9C
    char pad_a0[8];
    float* attributes;   // +0xA8
};

struct TlMaster62B214 {
    char pad_00[4];
    unsigned char type;  // +0x04
    char pad_05[0xb];
    short id;            // +0x10
    char pad_12[4];
    short object_group;  // +0x16
    char pad_18[0x12];
    short hp;            // +0x2A
    char pad_2c[4];
    unsigned char f30;   // +0x30
    char pad_31[0x1cf];
    unsigned char f200;  // +0x200
};

class TlUnit62B214 {
public:
    char pad_04[4];
    TlMaster62B214* master;  // +0x08
    TlPlayer62B214* owner;   // +0x0C
    char pad_10[0x20];
    float hp;                // +0x30
    char pad_34[0x10];
    float f44;               // +0x44
    unsigned char state;     // +0x48
    char pad_49[3];
    short f4c;               // +0x4C
    char pad_4e;
    unsigned char f4f;       // +0x4F
    char pad_50[0x174];
    TlUnit62B214* f1c4;      // +0x1C4

    virtual void vpad000(); virtual void vpad001(); virtual void vpad002(); virtual void vpad003(); virtual void vpad004(); virtual void vpad005();
    virtual void vpad006(); virtual void vpad007(); virtual void vpad008(); virtual void vpad009(); virtual void vpad00a(); virtual void vpad00b();
    virtual void vpad00c(); virtual void vpad00d(); virtual void vpad00e(); virtual void vpad00f(); virtual void vpad010(); virtual void vpad011();
    virtual void vpad012(); virtual void vpad013(); virtual void vpad014(); virtual void vpad015(); virtual void vpad016(); virtual void vpad017();
    virtual void vpad018(); virtual void vpad019(); virtual void vpad01a(); virtual void vpad01b(); virtual void vpad01c(); virtual void vpad01d();
    virtual void vpad01e(); virtual void vpad01f(); virtual void vpad020(); virtual void vpad021(); virtual void vpad022(); virtual void vpad023();
    virtual void vpad024(); virtual void vpad025(); virtual void vpad026(); virtual void vpad027(); virtual void vpad028(); virtual void vpad029();
    virtual void vpad02a(); virtual void vpad02b(); virtual void vpad02c(); virtual void vpad02d(); virtual void vpad02e(); virtual void vpad02f();
    virtual void vpad030(); virtual void vpad031(); virtual void vpad032(); virtual void vpad033(); virtual void vpad034(); virtual void vpad035();
    virtual TlUnit62B214* vd8();
    virtual void vpad037(); virtual void vpad038(); virtual void vpad039(); virtual void vpad03a(); virtual void vpad03b(); virtual void vpad03c();
    virtual void vpad03d(); virtual void vpad03e(); virtual void vpad03f(); virtual void vpad040(); virtual void vpad041(); virtual void vpad042();
    virtual void vpad043(); virtual void vpad044(); virtual void vpad045(); virtual void vpad046(); virtual void vpad047(); virtual void vpad048();
    virtual void vpad049(); virtual void vpad04a(); virtual void vpad04b(); virtual void vpad04c(); virtual void vpad04d(); virtual void vpad04e();
    virtual void vpad04f(); virtual void vpad050(); virtual void vpad051(); virtual void vpad052(); virtual void vpad053(); virtual void vpad054();
    virtual void vpad055(); virtual void vpad056(); virtual void vpad057(); virtual void vpad058(); virtual void vpad059(); virtual void vpad05a();
    virtual void vpad05b(); virtual void vpad05c(); virtual void vpad05d(); virtual void vpad05e(); virtual void vpad05f(); virtual void vpad060();
    virtual void vpad061(); virtual void vpad062(); virtual void vpad063(); virtual void vpad064(); virtual void vpad065(); virtual void vpad066();
    virtual void vpad067(); virtual void vpad068(); virtual void vpad069(); virtual void vpad06a(); virtual void vpad06b(); virtual void vpad06c();
    virtual void vpad06d(); virtual void vpad06e(); virtual void vpad06f(); virtual void vpad070(); virtual void vpad071(); virtual void vpad072();
    virtual void vpad073(); virtual void vpad074(); virtual void vpad075(); virtual void vpad076(); virtual void vpad077(); virtual void vpad078();
    virtual void vpad079(); virtual void vpad07a(); virtual void vpad07b(); virtual void vpad07c(); virtual void vpad07d(); virtual void vpad07e();
    virtual void vpad07f(); virtual void vpad080(); virtual void vpad081(); virtual void vpad082(); virtual void vpad083(); virtual void vpad084();
    virtual void vpad085(); virtual void vpad086(); virtual void vpad087(); virtual void vpad088(); virtual void vpad089(); virtual void vpad08a();
    virtual void vpad08b(); virtual void vpad08c(); virtual void vpad08d(); virtual void vpad08e(); virtual void vpad08f(); virtual void vpad090();
    virtual void vpad091(); virtual void vpad092(); virtual void vpad093(); virtual void vpad094(); virtual void vpad095(); virtual void vpad096();
    virtual void vpad097(); virtual void vpad098(); virtual void vpad099(); virtual void vpad09a(); virtual void vpad09b(); virtual void vpad09c();
    virtual void vpad09d(); virtual void vpad09e(); virtual void vpad09f(); virtual void vpad0a0(); virtual void vpad0a1(); virtual void vpad0a2();
    virtual void vpad0a3(); virtual void vpad0a4(); virtual void vpad0a5(); virtual void vpad0a6(); virtual void vpad0a7(); virtual void vpad0a8();
    virtual void vpad0a9(); virtual void vpad0aa(); virtual void vpad0ab(); virtual void vpad0ac(); virtual void vpad0ad(); virtual void vpad0ae();
    virtual void vpad0af(); virtual void vpad0b0(); virtual void vpad0b1(); virtual void vpad0b2(); virtual void vpad0b3(); virtual void vpad0b4();
    virtual void vpad0b5(); virtual void vpad0b6(); virtual void vpad0b7(); virtual void vpad0b8(); virtual void vpad0b9(); virtual void vpad0ba();
    virtual void vpad0bb(); virtual void vpad0bc(); virtual void vpad0bd(); virtual void vpad0be(); virtual void vpad0bf(); virtual void vpad0c0();
    virtual void vpad0c1(); virtual void vpad0c2(); virtual void vpad0c3(); virtual void vpad0c4(); virtual void vpad0c5(); virtual void vpad0c6();
    virtual void vpad0c7(); virtual void vpad0c8(); virtual void vpad0c9(); virtual void vpad0ca(); virtual void vpad0cb(); virtual void vpad0cc();
    virtual void vpad0cd(); virtual void vpad0ce(); virtual void vpad0cf(); virtual void vpad0d0(); virtual void vpad0d1(); virtual void vpad0d2();
    virtual void vpad0d3(); virtual void vpad0d4(); virtual void vpad0d5(); virtual void vpad0d6(); virtual void vpad0d7(); virtual void vpad0d8();
    virtual void vpad0d9(); virtual void vpad0da();
    virtual void v36c(void* a, void* b, void* c, int d, int e);
};

class C_vt62B214 {
public:
    char pad_00[4];
    TlTask62B214** list;   // +0x04
    short count;           // +0x08

    TlTask62B214* Find_58A3C0(TlUnit62B214* actor, TlMaster62B214* master, TlUnit62B214* target,
                              int a4, int a5, int a6, short action, int a8);
    TlTask62B214* GetTask_5C2370(TlUnit62B214* actor, TlMaster62B214* master, TlUnit62B214* target,
                                 int a4, int a5, int a6, short action, int a8);
    int Check_5C3070(TlTask62B214* t);  // +0x08 slot 2: 1 for type 0x68, else base 58A5C0
};
