#include "C_vt621E20.hpp"


// 0x49ADC0 — pass the dword at +0 to the CRT-backed helper.
extern void __cdecl sub_5F90B0(void* p);
extern void __cdecl sub_4BE980(int fd, char* buf, int n);
extern void* __cdecl sub_5F8FF0(int n, int size);
extern float g_6611fc;

// 0x497DA0 — text construction: vtable, then from the open file: name
// block +0x04, +0x2A, +0x2C, the +0x20 count (calloc'd float array +0x24),
// the "%hd %f" index/value pairs, and the +0x28 byte.
extern int __cdecl sub_5FE1FC(void* f, char* fmt, ...);    // fscanf
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x497DA0)
C_vt621E20* C_vt621E20::Read_497DA0(void* f)
{
    *(int*)this = 0x621e20;
    player_type_29 = 0;
    sub_5FE1FC(f, "%s %hd %hd %hd", name_04, &tech_tree_2a, &team_bonus_2c, &attr_count_20);
    if (attr_count_20 > 0)
        attrs_24 = (float*)sub_5F8FF0(attr_count_20, 4);
    else
        attrs_24 = 0;
    short cnt;
    sub_5FE1FC(f, "%hd", &cnt);
    for (short i = 0; i < cnt; i++) {
        short idx;
        float v;
        sub_5FE1FC(f, "%hd %f", &idx, &v);
        attrs_24[idx] = v;
    }
    short b;
    sub_5FE1FC(f, "%hd", &b);
    icon_set_28 = (char)b;
    count_18 = 0;
    objs_1c = 0;
    return this;
}
#endif

// Object view for the slot-0 deleting destructor.
class S497F40Obj {
public:
    virtual void Delete_00(int flags);
};
MATCH_FUNC(0x497E70)
C_vt621E20* C_vt621E20::D_497E70(int flags)
{
    Clear_497F40();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

// 0x497E90 — stream-load construction: write the 0x621E20 vtable, read the
// +0x04 0x14-byte block and the +0x20/+0x2A counts, read the +0x2C count only
// when the data-version float is not below 10.38, allocate the +0x24 count*4
// int array from +0x20 when positive and read it, then read the +0x28 byte.
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x497E90)
C_vt621E20* C_vt621E20::LoadCtor_497E90(int fd)
{
    *(int*)this = 0x621e20;
    sub_4BE980(fd, name_04, 0x14);
    sub_4BE980(fd, (char*)&attr_count_20, 2);
    sub_4BE980(fd, (char*)&tech_tree_2a, 2);
    if (g_6611fc >= 10.38f)
        sub_4BE980(fd, (char*)&team_bonus_2c, 2);
    else
        team_bonus_2c = -1;
    if (attr_count_20 > 0)
    {
        attrs_24 = (float*)sub_5F8FF0(attr_count_20, 4);
        sub_4BE980(fd, (char*)attrs_24, attr_count_20 * 4);
    }
    else
        attrs_24 = 0;
    sub_4BE980(fd, &icon_set_28, 1);
    return this;
}
#endif

// 0x497F40 — reset body called by the deleting dtor: release both streams
// (+0x24 array / +0x1C object array). Each object is deleted via its slot-0
// deleting destructor with flag 1 before its pointer slot is cleared.
MATCH_FUNC(0x497F40)
void C_vt621E20::Clear_497F40()
{
#ifndef MATCHED_NATIVE
    *(int*)this = 0x621e20;
    if (attr_count_20 > 0 && attrs_24 != 0) {
        sub_5F90B0(attrs_24);
        attrs_24 = 0;
        attr_count_20 = 0;
    }
    if (count_18 > 0 && objs_1c != 0) {
        for (short i = 0; i < count_18; i++) {
            TObj498060* o = objs_1c[i];
            if (o != 0) {
                ((S497F40Obj*)o)->Delete_00(1);
                objs_1c[i] = 0;
            }
        }
        sub_5F90B0(objs_1c);
        objs_1c = 0;
        count_18 = 0;
    }
#endif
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

// Objects built by Make2_498350, each with the original 5-argument ctor.
class T498350A : public TObj498060 { public: T498350A(int, int, int, int, int); char p_[0xc4 - 4]; };
class T498350B : public TObj498060 { public: T498350B(int, int, int, int, int); char p_[0xc8 - 4]; };
class T498350C : public TObj498060 { public: T498350C(int, int, int, int, int); char p_[0xf8 - 4]; };
class T498350D : public TObj498060 { public: T498350D(int, int, int, int, int); char p_[0x11c - 4]; };
class T498350E : public TObj498060 { public: T498350E(int, int, int, int, int); char p_[0x16c - 4]; };
class T498350F : public TObj498060 { public: T498350F(int, int, int, int, int); char p_[0xc8 - 4]; };
class T498350G : public TObj498060 { public: T498350G(int, int, int, int, int); char p_[0x178 - 4]; };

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
    sub_4BEBD0(fd, (char*)&player_type_29, 1);
    sub_4BEBD0(fd, name_04, 0x14);
    sub_4BEBD0(fd, (char*)&attr_count_20, 2);
    sub_4BEBD0(fd, (char*)&tech_tree_2a, 2);
    sub_4BEBD0(fd, (char*)&team_bonus_2c, 2);
    if (attr_count_20 > 0)
        sub_4BEBD0(fd, (char*)attrs_24, (short)attr_count_20 << 2);
    sub_4BEBD0(fd, (char*)&icon_set_28, 1);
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

// 0x498350 — vtable +0x10: the second object factory; same shape as 498060
// but builds the five-argument-ctor object classes.
MATCH_FUNC(0x498350)
void C_vt621E20::Make2_498350(int a1, unsigned char type, int a3, int a4, int idx)
{
#ifndef MATCHED_NATIVE
    switch (type) {
    case 0x0a:
        objs_1c[(short)idx] = new T498350A(a1, a3, a4, idx, 1);
        break;
    case 0x14:
        objs_1c[(short)idx] = new T498350B(a1, a3, a4, idx, 1);
        break;
    case 0x1e:
        objs_1c[(short)idx] = new T498350C(a1, a3, a4, idx, 1);
        break;
    case 0x3c:
        objs_1c[(short)idx] = new T498350G(a1, a3, a4, idx, 1);
        break;
    case 0x28:
        objs_1c[(short)idx] = new T498350D(a1, a3, a4, idx, 1);
        break;
    case 0x32:
        objs_1c[(short)idx] = new T498350E(a1, a3, a4, idx, 1);
        break;
    case 0x19:
        objs_1c[(short)idx] = new T498350F(a1, a3, a4, idx, 1);
        break;
    }
#endif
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
