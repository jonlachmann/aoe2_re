// C_vt6289FC — vtable class 0x6289FC (skeleton: Source/skeleton/sim/
// C_vt6289FC_6289FC.h). This TU carries the 5-byte tail-jump thunk into the
// thiscall constructor at 0x4057D0 (writes vtable 0x61CAB4). The target is a
// placeholder until its class TU carries the body.
#pragma once
#include "ptrint.h"

#include "Function.hpp"

class T4057D0 {
public:
    void Init_4057D0();
};

// 0x545850 factory: object kinds (short at key+6) and their constructors.
struct TKey545850 {
    char pad_0[6];
    short type_6;
};

class TObj545850 {
public:
    int vt_0;
};

class T53D900 : public TObj545850 {
public:
    T53D900(PTRINT, TKey545850 *, PTRINT);
    char pad_[PAD(0x44 - 4, 136)];
};

class T53D9A0 : public TObj545850 {
public:
    T53D9A0(PTRINT, TKey545850 *, float, float, float);
    char pad_[PAD(0x44 - 4, 100)];
};

class T53F470 : public TObj545850 {
public:
    T53F470(PTRINT, TKey545850 *, PTRINT);
    char pad_[PAD(0x60 - 4, 172)];
};

class T53F520 : public TObj545850 {
public:
    T53F520(PTRINT, TKey545850 *, float, float, float);
    char pad_[PAD(0x60 - 4, 132)];
};

class T542A80 : public TObj545850 {
public:
    T542A80(PTRINT, TKey545850 *, PTRINT);
    char pad_[PAD(0x40 - 4, 140)];
};

class T542B00 : public TObj545850 {
public:
    T542B00(PTRINT, TKey545850 *, float, float, float);
    char pad_[PAD(0x40 - 4, 100)];
};

class T544D80 : public TObj545850 {
public:
    T544D80(PTRINT, int);
    char pad_[PAD(0x44 - 4, 100)];
};

class T53CC90 : public TObj545850 {
public:
    T53CC90(PTRINT, TKey545850 *, PTRINT);
    char pad_[PAD(0x40 - 4, 100)];
};

class T53CD00 : public TObj545850 {
public:
    T53CD00(PTRINT, TKey545850 *, float, float, float);
    char pad_[PAD(0x40 - 4, 100)];
};

class T54CD30 : public TObj545850 {
public:
    T54CD30(PTRINT);
    char pad_[PAD(0x48 - 4, 108)];
};

class T540CA0 : public TObj545850 {
public:
    T540CA0(PTRINT, TKey545850 *, PTRINT);
    char pad_[PAD(0x44 - 4, 108)];
};

class T540D30 : public TObj545850 {
public:
    T540D30(PTRINT, TKey545850 *, float, float, float);
    char pad_[PAD(0x44 - 4, 108)];
};

class T541050 : public TObj545850 {
public:
    T541050(PTRINT, TKey545850 *);
    char pad_[PAD(0x40 - 4, 100)];
};

class T5412E0 : public TObj545850 {
public:
    T5412E0(PTRINT, TKey545850 *, PTRINT);
    char pad_[PAD(0x44 - 4, 100)];
};

class T549350 : public TObj545850 {
public:
    T549350(PTRINT, TKey545850 *, PTRINT);
    char pad_[PAD(0x40 - 4, 140)];
};

class T543310 : public TObj545850 {
public:
    T543310(PTRINT, TKey545850 *, PTRINT);
    char pad_[PAD(0x58 - 4, 164)];
};

class T5433C0 : public TObj545850 {
public:
    T5433C0(PTRINT, TKey545850 *, float, float, float);
    char pad_[PAD(0x58 - 4, 124)];
};

class T548640 : public TObj545850 {
public:
    T548640(PTRINT, TKey545850 *, PTRINT);
    char pad_[PAD(0x48 - 4, 148)];
};

class T5486D0 : public TObj545850 {
public:
    T5486D0(PTRINT, TKey545850 *, float, float, float);
    char pad_[PAD(0x48 - 4, 108)];
};

class T54B0F0 : public TObj545850 {
public:
    T54B0F0(PTRINT, TKey545850 *, PTRINT);
    char pad_[PAD(0x54 - 4, 152)];
};

class T54B1A0 : public TObj545850 {
public:
    T54B1A0(PTRINT, TKey545850 *, float, float, float);
    char pad_[PAD(0x54 - 4, 116)];
};

class T402E10 : public TObj545850 {
public:
    T402E10(PTRINT, TKey545850 *, PTRINT);
    char pad_[PAD(0x44 - 4, 124)];
};

class T408F00 : public TObj545850 {
public:
    T408F00(PTRINT, TKey545850 *, float, float, float);
    char pad_[PAD(0x40 - 4, 100)];
};

class T5478B0 : public TObj545850 {
public:
    T5478B0(PTRINT, TKey545850 *, float, float, float);
    char pad_[PAD(0x48 - 4, 108)];
};

class T547240 : public TObj545850 {
public:
    T547240(PTRINT, TKey545850 *, PTRINT);
    char pad_[PAD(0x40 - 4, 100)];
};

class T54C060 : public TObj545850 {
public:
    T54C060(PTRINT, PTRINT, float, float, int);
    ~T54C060();
    char pad_[PAD(0x4C - 4, 144)];
};

class T53E870 : public TObj545850 {
public:
    T53E870(PTRINT, PTRINT);
    char pad_[PAD(0x40 - 4, 100)];
};

class T5462A0 : public TObj545850 {
public:
    T5462A0(PTRINT, TKey545850 *, PTRINT);
    char pad_[PAD(0x40 - 4, 100)];
};


class T405B70 {
public:
    TObj545850 *Make_405B70(TKey545850 *a1, PTRINT a2, float a3, float a4, float a5);
};

// 0x546180 list: node {object, next}; the object's slot +0x28 returns its
// state (1/3 = dead), slot 0 is the scalar deleting destructor.
class TObj546180 {
public:
    virtual void Delete(int flags);
    virtual void v04(); virtual void v08(); virtual void v0c(); virtual void v10();
    virtual void v14(); virtual void v18(); virtual void v1c(); virtual void v20();
    virtual void v24();
    virtual char State();         // +0x28
};
struct TNode546180 {
    TObj546180* obj_0;
    TNode546180* next_4;
};

class C_vt6289FC {
public:
    PTRINT vt_0;     // +0x00
    PTRINT field_4;  // +0x04
    TNode546180* list_8;  // +0x08
    C_vt6289FC* Init_545050(PTRINT a1);   // 0x545050 ctor wrapper (0x405790 base)
    void M_545090();
    TObj545850* Load_5450A0(int file, short type);
    int Purge_546180();
    TObj545850 *Make_545850(TKey545850 *a1, PTRINT a2, float a3, float a4, float a5);
    C_vt6289FC* D_545070(int flags);   // 0x545070 scalar deleting dtor
};
