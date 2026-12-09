#include "C_vt629294.hpp"
#ifndef MATCHED_NATIVE
#include "../app/C_vt61CE24.hpp"
#include "sim/C_vt62C1E0.hpp"
#include "engine-late/C_vt62D238.hpp"
#endif


// Scalar deleting destructor wrappers.
extern void __cdecl sub_5F90B0(void* p);

class Td54c110 {
public:
    void Other_54c110();
};
class Sd54C040 {
public:
    Sd54C040* D_54C040(int flags);
};
MATCH_FUNC(0x54C040)
Sd54C040* Sd54C040::D_54C040(int flags)
{
    ((Td54c110*)this)->Other_54c110();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

// 0x54BF70 / 0x54C060 — ctors (saved game / unit, target, x, y, a5):
// base action 0x4095A0 / 0x409600, vptr 0x629294, code 0x7D.
// Kept after the 0x54C040 dtor: as the first function in the TU, 0x54BF70
// gets its own EH epilogue in the >= 10.27 read branch (any emitted function
// before it gives the original's shared exit).
#ifndef MATCHED_NATIVE
int __cdecl sub_4BE980(int file, void* buf, int len);
extern float g_6611fc;                // data file version
class T54C060Master { public: char pad_000[0x1fa]; short id_1fa; };
class T54C060Type { public: char pad_000[0x134]; int f134; };
class T54C060Player { public: char pad_00[0x74]; T54C060Type** types_74; };
class T54C060Unit {
public:
    char pad_00[8];
    T54C060Master* master_08;     // +0x08
    T54C060Player* owner_0c;      // +0x0C
};
class T54BF70Action {
public:
    T54BF70Action(T54C060Unit* unit, int a2);
    T54BF70Action(int file, int unit, int a3);
    ~T54BF70Action();
    virtual void V0();
    void SetTarget_409AD0(void* obj);
    short code_04;                // +0x04
    short pad_06;
    T54C060Unit* unit_08;         // +0x08
    char pad_0c[0x20 - 0x0c];
    int x_20;                     // +0x20
    int y_24;                     // +0x24
    char pad_28[4];
    int f2c;                      // +0x2C
    char pad_30[0x40 - 0x30];
};
class C_vt629294_54BF70 : public T54BF70Action {
public:
    C_vt629294_54BF70(int file, int unit);
    int f40;                      // +0x40
    unsigned char b44;            // +0x44
    char pad_45[3];
    int f48;                      // +0x48
};
class C_vt629294_54C060 : public T54BF70Action {
public:
    C_vt629294_54C060(T54C060Unit* unit, void* obj, int x, int y, int a5);
    int f40;                      // +0x40
    unsigned char b44;            // +0x44
    char pad_45[3];
    int f48;                      // +0x48
};
MATCH_FUNC(0x54BF70)
C_vt629294_54BF70::C_vt629294_54BF70(int file, int unit)
    : T54BF70Action(file, unit, 1)
{
    code_04 = 0x7d;
    sub_4BE980(file, &f40, 4);
    sub_4BE980(file, &b44, 1);
    if (g_6611fc >= 9.4f)
        sub_4BE980(file, &f48, 4);
    else
        f48 = 0;
    if (g_6611fc >= 10.27f)
        sub_4BE980(file, &f2c, 4);
    else
        f2c = 0;
}

MATCH_FUNC(0x54C060)
C_vt629294_54C060::C_vt629294_54C060(T54C060Unit* unit, void* obj, int x, int y, int a5)
    : T54BF70Action(unit, 1), f40(a5)
{
    code_04 = 0x7d;
    b44 = 0;
    SetTarget_409AD0(obj);
    x_20 = x;
    y_24 = y;
    f48 = 0;
    f2c = 0;
    if (obj) {
        short id = unit_08->master_08->id_1fa;
        if (id != -1) {
            T54C060Type* t = unit_08->owner_0c->types_74[id];
            if (t)
                f48 = t->f134;
        }
    }
}

// 0x54C110 — dtor: in a running game, hand a still-pending object type
// (unit master +0x1FA) back to the unit (slot +0x5C), then the base action
// dtor 0x409630.
class C_vt629294_54C110 : public T54BF70Action {
public:
    ~C_vt629294_54C110();
    int f40;                      // +0x40
    unsigned char b44;            // +0x44
};
MATCH_FUNC(0x54C110)
C_vt629294_54C110::~C_vt629294_54C110()
{
    C_vt62D238* w = g_6645c4->field_41c;
    if (!w->game_state_29 && b44 == 1) {
        T54C060Unit* u = unit_08;
        short id = u->master_08->id_1fa;
        if (id != -1) {
            T54C060Type* t = u->owner_0c->types_74[id];
            if (t) {
                b44 = 0;
                ((C_vt61CE24*)u)->M_408010((int)t);
            }
        }
    }
}
#endif

// 0x54C1A0 — vtable +0x14 save: base 0x4098D0, then +0x40 / +0x44 (1) /
// +0x48 / +0x2C.
#include "sim/TActionView.hpp"
#include "sim/Ta4098D0.hpp"
extern void __cdecl sub_4BEBD0(int file, void* buf, int len);
class C_vt629294_54C1A0 : public TActView {
public:
    int f40;                      // +0x40
    unsigned char f44;            // +0x44
    char pad_45[3];
    int f48;                      // +0x48
    void Save_54C1A0(int file);
};
MATCH_FUNC(0x54C1A0)
void C_vt629294_54C1A0::Save_54C1A0(int file)
{
    ((Ta4098D0*)this)->Other_4098D0(file);
    sub_4BEBD0(file, &f40, 4);
    sub_4BEBD0(file, &f44, 1);
    sub_4BEBD0(file, &f48, 4);
    sub_4BEBD0(file, (char*)this + 0x2c, 4);
}

MATCH_FUNC(0x54C1F0)
void C_vt629294::M_54C1F0(unsigned char v)
{
    if (v != 0)
        Vat_5C(0xb);
}
