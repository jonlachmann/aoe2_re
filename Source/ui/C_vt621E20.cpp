#include "C_vt621E20.hpp"


// 0x49ADC0 — pass the dword at +0 to the CRT-backed helper.
extern void __cdecl sub_5F90B0(void* p);

class Td497f40 {
public:
    void Other_497f40();
};
class Sd497E70 {
public:
    Sd497E70* D_497E70(int flags);
};
MATCH_FUNC(0x497E70)
Sd497E70* Sd497E70::D_497E70(int flags)
{
    ((Td497f40*)this)->Other_497f40();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

// 0x498060 — base object factory (vtable slot +0x08): builds the object for
// `type` and stores it at objs_1c[idx]; unknown types store nothing.
// Source case order sets the EH state numbers (0x0A..0x19 = states 0..6).
extern void __cdecl sub_4BE980(int fd, char* buf, int n);
extern void __cdecl sub_4BEBD0(int fd, char* buf, int n);
extern void* __cdecl sub_5F8FF0(int n, int size);

// Object view for the +0x18 load slot.
class S498630Obj {
public:
    virtual void s00();
    virtual void s01();
    virtual void s02();
    virtual void s03();
    virtual void s04();
    virtual void s05();
    virtual void Load_18(int fd);
};

// Vtable view for the +0x08 factory dispatch.
class S621E20VT {
public:
    virtual void s00();
    virtual void s01();
    virtual void Make_08(int fd, unsigned char type, int a3, int a4, short idx);
};

// 0x497FC0 — vtable +0x04: load the object count, the nonzero-id array, and
// the per-object type bytes from the file, then build each object through
// the +0x08 factory with the file handle as the constructor's first argument.
MATCH_FUNC(0x497FC0)
void C_vt621E20::Load_497FC0(int fd, int a2, int a3)
{
    sub_4BE980(fd, (char*)&count_18, 2);
    if (count_18 > 0) {
        objs_1c = (TObj498060**)sub_5F8FF0(count_18, 4);
        sub_4BE980(fd, (char*)objs_1c, (short)count_18 << 2);
        for (short i = 0; i < count_18; i++) {
            if (objs_1c[i] != 0) {
                unsigned char type;
                sub_4BE980(fd, (char*)&type, 1);
                ((S621E20VT*)this)->Make_08(fd, type, a2, a3, i);
            }
        }
        return;
    }
    objs_1c = 0;
}

// 0x498320 — vtable +0x0C: store the new object count and, when positive,
// allocate its pointer array.
MATCH_FUNC(0x498320)
void C_vt621E20::SetCount_498320(short n)
{
    count_18 = n;
    if (n > 0)
        objs_1c = (TObj498060**)sub_5F8FF0(n, 4);
}

// 0x498630 — vtable +0x14: read the fixed state, the +0x20 array with its
// +0x24 buffer, then the object count and pointers, and load each object
// through its own +0x18 slot.
MATCH_FUNC(0x498630)
void C_vt621E20::Load_498630(int fd)
{
    sub_4BEBD0(fd, (char*)&field_29, 1);
    sub_4BEBD0(fd, field_4, 0x14);
    sub_4BEBD0(fd, (char*)&field_20, 2);
    sub_4BEBD0(fd, (char*)&field_2a, 2);
    sub_4BEBD0(fd, (char*)&field_2c, 2);
    if (field_20 > 0)
        sub_4BEBD0(fd, (char*)field_24, (short)field_20 << 2);
    sub_4BEBD0(fd, (char*)&field_28, 1);
    sub_4BEBD0(fd, (char*)&count_18, 2);
    if (count_18 > 0) {
        sub_4BEBD0(fd, (char*)objs_1c, (short)count_18 << 2);
        for (short i = 0; i < count_18; i++) {
            TObj498060* o = objs_1c[i];
            if (o != 0)
                ((S498630Obj*)o)->Load_18(fd);
        }
    }
}

MATCH_FUNC(0x498060)
void C_vt621E20::Make_498060(int a1, unsigned char type, int a3, int a4, short idx)
{
#ifndef MATCHED_NATIVE
    switch (type) {
    case 0x0a:
        objs_1c[idx] = new T477DF0(a1, a3, a4, 1);
        break;
    case 0x14:
        objs_1c[idx] = new T474840(a1, a3, a4, 1);
        break;
    case 0x1e:
        objs_1c[idx] = new T4772F0(a1, a3, a4, 1);
        break;
    case 0x3c:
        objs_1c[idx] = new T476BB0(a1, a3, a4, 1);
        break;
    case 0x28:
        objs_1c[idx] = new T473CD0(a1, a3, a4, 1);
        break;
    case 0x32:
        objs_1c[idx] = new T474D90(a1, a3, a4, 1);
        break;
    case 0x19:
        objs_1c[idx] = new T476770(a1, a3, a4, 1);
        break;
    }
#endif
}
