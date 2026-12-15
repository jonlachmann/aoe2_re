#include "C_vt61D328.hpp"


// Scalar deleting destructor wrappers.
extern void __cdecl sub_5F90B0(void* p);

class Td40aaa0 {
public:
    void Other_40aaa0();
};
#ifndef MATCHED_NATIVE
// 0x40A480 — "Build AI" module constructor (vtable 0x61D328, id 0x3E9): AI
// module base 0x411450, an empty build list (sentinel node at +0xF0, ctor
// 0x40A190) and four names ("" and three "None").
#include <string.h>
#include "matched_mem.h"
class B40A480 {
public:
    B40A480(char* name, int id, int player, int a4);   // 0x411450
    ~B40A480();
    void* vtbl_00;                // +0x00
    char pad_04[0xf0 - 4];
};
class N40A480 {
public:
    N40A480();                    // 0x40A190
    ~N40A480();
    char pad_00[0x6c];
    N40A480* next_6c;             // +0x6C
    N40A480* prev_70;             // +0x70
    char pad_74[0xb0 - 0x74];
};
class T_40A480 : public B40A480 {
public:
    N40A480 list_f0;              // +0xF0
    int pad_1a0;                  // +0x1A0
    int field_1a4;                // +0x1A4
    char name_1a8[0x101];         // +0x1A8
    char name_2a9[0x101];         // +0x2A9
    char name_3aa[0x101];         // +0x3AA
    char name_4ab[0x101];         // +0x4AB
    int field_5ac;                // +0x5AC
    int field_5b0;                // +0x5B0
    int field_5b4;                // +0x5B4
    int field_5b8;                // +0x5B8
    int field_5bc;                // +0x5BC

    T_40A480(int a1, int a2);
};
MATCH_FUNC(0x40A480)
T_40A480::T_40A480(int a1, int a2)
    : B40A480((char*)0x64d108, 0x3e9, a2, a1)
{
    field_1a4 = 0;
    field_5ac = 0;
    field_5b0 = 0;
    field_5b4 = 0;
    field_5b8 = 0;
    field_5bc = 0;
    vtbl_00 = (void*)0x61d328;
    list_f0.next_6c = &list_f0;
    list_f0.prev_70 = &list_f0;
    strcpy(name_1a8, (char*)ADDR(0x662be0));
    strcpy(name_2a9, (char*)ADDR(0x64d100));
    strcpy(name_3aa, (char*)ADDR(0x64d100));
    strcpy(name_4ab, (char*)ADDR(0x64d100));
}
#endif

MATCH_FUNC(0x40A5C0)
C_vt61D328* C_vt61D328::D_40A5C0(int flags)
{
    ((Td40aaa0*)this)->Other_40aaa0();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

// 0x40A5E0 — "Build AI" module load ctor (a1, fd): AI module base 0x411450,
// empty build list, then read the next id, the four names, +0x5AC, the
// entry count (from 11.02; else the next id) and each entry: name and 22
// fields, a byte, and +0xB0 (from 10.87). Only entries whose Get_40A330 value
// is 0 are rebuilt (new 0x40A220 node + setters) and linked at the tail.
#ifndef MATCHED_NATIVE
extern float g_6611fc;
extern void __cdecl sub_4BE980(int fd, void* buf, int n);   // read
class N40A5E0 {
public:
    N40A5E0(int kind, int type, int id, int a4, int a5, int a6, char* name, float w, float h,
            float z, int a11, int a12, int a13, int a14);   // 0x40A220
    void SetInt_40A3B0(int v);
    void SetInt_40A3A0(int v);
    void SetInt_40A3C0(int v);
    void SetInt_40A180(int v);
    void SetInt_5BFB20(int v);
    void SetX_40A150(float v);
    void SetY_40A160(float v);
    void SetZ_40A170(float v);
    void SetInt_40A420(int v);
    void SetInt_40A440(int v);
    void SetInt_40A450(int v);
    void SetByte_40A470(unsigned char v);
    char pad_00[0x6c];
    N40A5E0* next_6c;             // +0x6C
    N40A5E0* prev_70;             // +0x70
    char pad_74[0xb0 - 0x74];
    int field_b0;                 // +0xB0
};
struct A40A5E0 {
    void* p_00;
    int a_04;
    int b_08;
    int c_0c;
    A40A5E0() : p_00(0), a_04(0), b_08(0), c_0c(0) {}
    ~A40A5E0()
    {
        if (p_00) {
            sub_5F90B0(p_00);
            p_00 = 0;
        }
        a_04 = 0;
        b_08 = 0;
        c_0c = 0;
    }
};
class T_40A5E0 : public B40A480 {
public:
    N40A480 list_f0;              // +0xF0
    int pad_1a0;                  // +0x1A0
    int field_1a4;                // +0x1A4
    char name_1a8[0x101];         // +0x1A8
    char name_2a9[0x101];         // +0x2A9
    char name_3aa[0x101];         // +0x3AA
    char name_4ab[0x101];         // +0x4AB
    int field_5ac;                // +0x5AC
    A40A5E0 block_5b0;            // +0x5B0

    T_40A5E0(int a1, int fd);
};
MATCH_FUNC(0x40A5E0)
T_40A5E0::T_40A5E0(int a1, int fd)
    : B40A480((char*)0x64d108, 0x3e9, a1, 0), field_1a4(0), field_5ac(0)
{
    int len;
    int count;
    int i;
    char name[0x104];
    int kind, type, id, f9f0;
    float x, y, z, w, h, d;
    int f140, f320, f330, f340, f350, f360, f370a, f370b, f390, f400, f430, fada0;
    unsigned char cb;
    int fb0;

    vtbl_00 = (void*)0x61d328;
    list_f0.next_6c = &list_f0;
    list_f0.prev_70 = &list_f0;
    sub_4BE980(fd, &field_1a4, 4);
    sub_4BE980(fd, &len, 4);
    sub_4BE980(fd, name_1a8, len);
    name_1a8[len] = 0;
    sub_4BE980(fd, &len, 4);
    sub_4BE980(fd, name_2a9, len);
    name_2a9[len] = 0;
    sub_4BE980(fd, &len, 4);
    sub_4BE980(fd, name_3aa, len);
    name_3aa[len] = 0;
    sub_4BE980(fd, &len, 4);
    sub_4BE980(fd, name_4ab, len);
    name_4ab[len] = 0;
    sub_4BE980(fd, &field_5ac, 4);
    if (g_6611fc > 11.02)
        sub_4BE980(fd, &count, 4);
    else
        count = field_1a4;
    for (i = 0; i < count; i++) {
        sub_4BE980(fd, &len, 4);
        sub_4BE980(fd, name, len);
        name[len] = 0;
        sub_4BE980(fd, &type, 4);
        sub_4BE980(fd, &f9f0, 4);
        sub_4BE980(fd, &id, 4);
        sub_4BE980(fd, &x, 4);
        sub_4BE980(fd, &y, 4);
        sub_4BE980(fd, &z, 4);
        sub_4BE980(fd, &w, 4);
        sub_4BE980(fd, &h, 4);
        sub_4BE980(fd, &d, 4);
        sub_4BE980(fd, &f140, 4);
        sub_4BE980(fd, &kind, 4);
        sub_4BE980(fd, &f320, 4);
        sub_4BE980(fd, &f330, 4);
        sub_4BE980(fd, &f340, 4);
        sub_4BE980(fd, &f350, 4);
        sub_4BE980(fd, &f360, 4);
        sub_4BE980(fd, &f370a, 4);
        sub_4BE980(fd, &f370b, 4);
        sub_4BE980(fd, &f390, 4);
        sub_4BE980(fd, &f400, 4);
        f430 = -1;
        sub_4BE980(fd, &f430, 4);
        sub_4BE980(fd, &fada0, 4);
        sub_4BE980(fd, &cb, 1);
        if (g_6611fc > 10.87)
            sub_4BE980(fd, &fb0, 4);
        else
            fb0 = 0;
        if (f330 == 0) {
            N40A5E0* n = new N40A5E0(kind, type, id, 1, 0, f350, name, w, h, d,
                                     f360, f370a, f370b, f390);
            n->SetInt_40A3B0(f330);
            n->SetInt_40A3A0(f320);
            n->SetInt_40A3C0(f340);
            n->SetInt_40A180(f140);
            n->SetInt_5BFB20(f9f0);
            n->SetX_40A150(x);
            n->SetY_40A160(y);
            n->SetZ_40A170(z);
            n->SetInt_40A420(f400);
            n->SetInt_40A440(f430);
            n->SetInt_40A450(fada0);
            n->SetByte_40A470(cb);
            n->field_b0 = fb0;
            n->next_6c = (N40A5E0*)&list_f0;
            n->prev_70 = (N40A5E0*)list_f0.prev_70;
            n->prev_70->next_6c = n;
            list_f0.prev_70 = (N40A480*)n;
        }
    }
}
#endif

// 0x40AAA0 — "Build AI" module destructor: vtable 0x61D328, delete the build
// list nodes (0x40B440), then the members: the +0x5B0 block (inline free),
// the +0xF0 sentinel (0x40A2F0) and the AI module base (0x4114F0).
#ifndef MATCHED_NATIVE
class B40AAA0 {
public:
    virtual void v0();
    ~B40AAA0();                   // 0x4114F0
    char pad_04[0xf0 - 4];
};
class N40AAA0 {
public:
    ~N40AAA0();                   // 0x40A2F0
    char pad_00[0xb0];
};
struct A40AAA0 {
    void* p_00;
    int a_04;
    int b_08;
    int c_0c;
    ~A40AAA0()
    {
        if (p_00) {
            sub_5F90B0(p_00);
            p_00 = 0;
        }
        a_04 = 0;
        b_08 = 0;
        c_0c = 0;
    }
};
class T_40AAA0 : public B40AAA0 {
public:
    virtual void v0();
    N40AAA0 list_f0;              // +0xF0
    char pad_1a0[0x5b0 - 0x1a0];
    A40AAA0 block_5b0;            // +0x5B0
    ~T_40AAA0();
    void Clear_40B440();
};
MATCH_FUNC(0x40AAA0)
T_40AAA0::~T_40AAA0()
{
    Clear_40B440();
}
#endif

// 0x40AB40 — save: next id, the four names, +0x5AC, then the build list
// (count, and per entry its name and every field through its getters).
#ifndef MATCHED_NATIVE
#include "C_vt61D324.hpp"
extern void __cdecl sub_4BEBD0(int fd, void* buf, int n);   // write
class N40AB40 : public C_vt61D324 {
public:
    int field_b0;                 // +0xB0
    int Get_48F970();
    int Get_47D9F0();
    int Get_47DA00();
    int Get_47ADA0();
    int Get_40A390();
};
class T40AB40 {
public:
    char pad_00[0xf0];
    N40AB40 list_f0;              // +0xF0 (links at +0x15C/+0x160)
    int field_1a4;                // +0x1A4
    char name_1a8[0x101];         // +0x1A8
    char name_2a9[0x101];         // +0x2A9
    char name_3aa[0x101];         // +0x3AA
    char name_4ab[0x101];         // +0x4AB
    int field_5ac;                // +0x5AC
    int Save_40AB40(int fd);
};
MATCH_FUNC(0x40AB40)
int T40AB40::Save_40AB40(int fd)
{
    char buf[0x104];
    int iv;
    int jv;
    int n;
    N40AB40* p;
    sub_4BEBD0(fd, &field_1a4, 4);
    strcpy(buf, name_1a8);
    iv = strlen(buf);
    sub_4BEBD0(fd, &iv, 4);
    sub_4BEBD0(fd, buf, strlen(buf));
    strcpy(buf, name_2a9);
    iv = strlen(buf);
    sub_4BEBD0(fd, &iv, 4);
    sub_4BEBD0(fd, buf, strlen(buf));
    strcpy(buf, name_3aa);
    iv = strlen(buf);
    sub_4BEBD0(fd, &iv, 4);
    sub_4BEBD0(fd, buf, strlen(buf));
    strcpy(buf, name_4ab);
    iv = strlen(buf);
    sub_4BEBD0(fd, &iv, 4);
    sub_4BEBD0(fd, buf, strlen(buf));
    sub_4BEBD0(fd, &field_5ac, 4);
    n = 0;
    for (p = (N40AB40*)list_f0.field_6c; p != &list_f0; p = (N40AB40*)p->field_6c)
        n++;
    sub_4BEBD0(fd, &n, 4);
    for (p = (N40AB40*)list_f0.field_6c; p != &list_f0 && p; p = (N40AB40*)p->field_6c) {
        float fv;
        unsigned char cv;
        strcpy(buf, p->Name_40A0D0());
        iv = strlen(buf);
        sub_4BEBD0(fd, &iv, 4);
        sub_4BEBD0(fd, buf, strlen(buf));
        iv = p->Get_48F970();
        sub_4BEBD0(fd, &iv, 4);
        iv = p->Get_47D9F0();
        sub_4BEBD0(fd, &iv, 4);
        iv = p->Get_47DA00();
        sub_4BEBD0(fd, &iv, 4);
        fv = p->Get_40A0E0();
        sub_4BEBD0(fd, &fv, 4);
        fv = p->Get_40A0F0();
        sub_4BEBD0(fd, &fv, 4);
        fv = p->Get_40A100();
        sub_4BEBD0(fd, &fv, 4);
        fv = p->Get_40A110();
        sub_4BEBD0(fd, &fv, 4);
        fv = p->Get_40A120();
        sub_4BEBD0(fd, &fv, 4);
        fv = p->Get_40A130();
        sub_4BEBD0(fd, &fv, 4);
        jv = p->Get_40A140();
        sub_4BEBD0(fd, &jv, 4);
        iv = p->Get_40A310();
        sub_4BEBD0(fd, &iv, 4);
        jv = p->Get_40A320();
        sub_4BEBD0(fd, &jv, 4);
        jv = p->Get_40A330();
        sub_4BEBD0(fd, &jv, 4);
        iv = p->Get_40A340();
        sub_4BEBD0(fd, &iv, 4);
        iv = p->Get_40A350();
        sub_4BEBD0(fd, &iv, 4);
        iv = p->Get_40A360();
        sub_4BEBD0(fd, &iv, 4);
        iv = p->Get_40A370(1);
        sub_4BEBD0(fd, &iv, 4);
        iv = p->Get_40A370(2);
        sub_4BEBD0(fd, &iv, 4);
        jv = p->Get_40A390();
        sub_4BEBD0(fd, &jv, 4);
        iv = p->Get_40A400();
        sub_4BEBD0(fd, &iv, 4);
        iv = p->Get_40A430();
        sub_4BEBD0(fd, &iv, 4);
        iv = p->Get_47ADA0();
        sub_4BEBD0(fd, &iv, 4);
        cv = p->Get_40A460();
        sub_4BEBD0(fd, &cv, 1);
        jv = p->field_b0;
        sub_4BEBD0(fd, &jv, 4);
    }
    return 1;
}
#endif

// 0x40B060 — log the plan name and every build-list entry (two formats by
// its +0x84 flag).
#ifndef MATCHED_NATIVE
#include "C_vt61D324.hpp"
class N40B060 : public C_vt61D324 {
public:
    int Get_48F970();
    int Get_47D9F0();
    int Get_47DA00();
    int Get_47ADA0();
};
class T40B060 {
public:
    char pad_00[0xf0];
    N40B060 list_f0;              // +0xF0 (links at +0x15C/+0x160)
    char pad_19d[0x1a8 - 0xf0 - sizeof(N40B060)];
    char name_1a8[0x101];         // +0x1A8
    void Dump_40B060();
};
extern "C" void __cdecl Log_40B060(T40B060* m, char* fmt, ...);   // 0x411630
typedef void (__cdecl* FnLog3_40B060)(T40B060* m, char* fmt, char* a);
typedef void (__cdecl* FnLog15_40B060)(T40B060* m, char* fmt, int a1, char* a2, int a3,
                                       int a4, int a5, int a6, int a7, int a8, int a9,
                                       int a10, int a11, int a12, int a13);
MATCH_FUNC(0x40B060)
void T40B060::Dump_40B060()
{
    ((FnLog3_40B060)Log_40B060)(this, (char*)0x64d214, name_1a8);
    for (N40B060* n = (N40B060*)list_f0.field_6c; n != &list_f0 && n; n = (N40B060*)n->field_6c) {
        if (n->Get_40A330() == 1)
            ((FnLog15_40B060)Log_40B060)(this, (char*)0x64d194, n->Get_48F970(), n->Name_40A0D0(),
                n->Get_47D9F0(), n->Get_40A310(), n->Get_47DA00(), n->Get_40A320(),
                n->Get_40A340(), n->Get_40A140(), n->Get_40A400(), n->Get_40A430(),
                n->Get_40A350(), n->Get_40A460(), n->Get_47ADA0());
        else
            ((FnLog15_40B060)Log_40B060)(this, (char*)0x64d114, n->Get_48F970(), n->Name_40A0D0(),
                n->Get_47D9F0(), n->Get_40A310(), n->Get_47DA00(), n->Get_40A320(),
                n->Get_40A340(), n->Get_40A140(), n->Get_40A400(), n->Get_40A430(),
                n->Get_40A350(), n->Get_40A460(), n->Get_47ADA0());
    }
}
#endif

// 0x40B1A0 — append a build-list entry (new 0x40A220 node, id = +0x1A4++):
// kind 6 gets the fixed name and a 3x3 footprint, otherwise the object
// type's name and twice its radii; reset its counters and link it at the
// tail of the +0xF0 list.
#ifndef MATCHED_NATIVE
class T40B1A0Type {
public:
    char pad_00[8];
    char* name_08;                // +0x08
    char pad_0c[0x34 - 0xc];
    float radius_x_34;            // +0x34
    float radius_y_38;            // +0x38
};
class T40B1A0Owner {
public:
    char pad_00[0x74];
    T40B1A0Type** types_74;       // +0x74
};
class N40B1A0 {
public:
    N40B1A0(int kind, int type, int id, int a4, int a5, int a6, char* name, float w, float h,
            float z, int a11, int a12, int a13, int a14);   // 0x40A220
    void SetInt_40A3B0(int v);
    void SetInt_40A3A0(int v);
    void SetInt_40A3C0(int v);
    void SetInt_40A180(int v);
    void SetInt_5BFB20(int v);
    void SetX_40A150(float v);
    void SetY_40A160(float v);
    void SetZ_40A170(float v);
    void SetInt_40A420(int v);
    void SetInt_40A440(int v);
    void SetInt_40A450(int v);
    void SetByte_40A470(unsigned char v);
    char pad_00[0x6c];
    N40B1A0* next_6c;             // +0x6C
    N40B1A0* prev_70;             // +0x70
    char pad_74[0xb0 - 0x74];
    int field_b0;                 // +0xB0
};
extern "C" char* __cdecl sub_5FCB40(char* dst, const char* src, int n);   // strncpy
MATCH_FUNC(0x40B1A0)
int C_vt61D328::Add_40B1A0(T40B1A0Owner* owner, int type, int kind, int a4, int a5, int a6)
{
    char name[64];
    float w, h;
    if (kind != 6) {
        if (owner->types_74[type]) {
            sub_5FCB40(name, owner->types_74[type]->name_08, 0x3f);
            w = owner->types_74[type]->radius_x_34 + owner->types_74[type]->radius_x_34;
            h = owner->types_74[type]->radius_y_38 + owner->types_74[type]->radius_y_38;
        } else {
            sub_5FCB40(name, (char*)0x64d23c, 0x3f);
            w = 3.0f;
            h = 3.0f;
        }
    } else {
        sub_5FCB40(name, (char*)0x64d228, 0x3f);
        w = 3.0f;
        h = 3.0f;
    }
    N40B1A0* n = new N40B1A0(kind, type, count_1a4, 1, 0, a4, name, w, h, 1.0f, -1, -1, -1, 0);
    if (!n)
        return 0;
    n->SetInt_40A3B0(0);
    n->SetInt_40A3A0(0);
    n->SetInt_40A3C0(0);
    n->SetInt_40A180(0);
    n->SetInt_5BFB20(-1);
    n->SetX_40A150(-1.0f);
    n->SetY_40A160(-1.0f);
    n->SetZ_40A170(-1.0f);
    n->SetInt_40A420(0);
    n->SetInt_40A440(a5);
    n->SetInt_40A450(0);
    n->SetByte_40A470(0);
    n->field_b0 = a6;
    N40B1A0* t = tail_160;
    n->prev_70 = t;
    n->next_6c = t->next_6c;
    n->next_6c->prev_70 = n;
    t->next_6c = n;
    count_1a4++;
    return 1;
}
#endif

// Build list (+0xF0 sentinel node; next +0x15C, prev +0x160) helpers.
#ifndef MATCHED_NATIVE
class N40B3B0 {
public:
    virtual void Delete(int flags);             // +0x00
    char pad_04[0x6c - 4];
    N40B3B0* next_6c;             // +0x6C
    N40B3B0* prev_70;             // +0x70
    char pad_74[0xb0 - 0x74];
    int Id_47DA00();
    int Get_48F970();
    int Get_40A310();
    int Get_40A320();
    int Get_40A330();
};
class T40B3B0 {
public:
    char pad_00[0xf0];
    N40B3B0 list_f0;              // +0xF0 sentinel
    void Remove_40B3B0(N40B3B0* n);
    void Clear_40B440();
    N40B3B0* Find_40B480(int id);
    int Count_40B3E0(int a, int b);
};

// 0x40B3B0 — unlink node n and delete it (virtual deleting dtor).
MATCH_FUNC(0x40B3B0)
void T40B3B0::Remove_40B3B0(N40B3B0* n)
{
    if (n) {
        n->prev_70->next_6c = n->next_6c;
        n->next_6c->prev_70 = n->prev_70;
        n->Delete(1);
    }
}

// 0x40B3E0 — nodes with 0x48F970 == a and 0x40A310 == b whose 0x40A330 or
// 0x40A320 flag is 1.
MATCH_FUNC(0x40B3E0)
int T40B3B0::Count_40B3E0(int a, int b)
{
    int n = 0;
    for (N40B3B0* p = list_f0.next_6c; p != &list_f0 && p; p = p->next_6c)
        if (p->Get_48F970() == a && p->Get_40A310() == b
            && (p->Get_40A330() == 1 || p->Get_40A320() == 1))
            n++;
    return n;
}

// 0x40B440 — delete every node and reset the sentinel links.
MATCH_FUNC(0x40B440)
void T40B3B0::Clear_40B440()
{
    N40B3B0* n = list_f0.next_6c;
    while (n != &list_f0 && n) {
        N40B3B0* next = n->next_6c;
        n->Delete(1);
        n = next;
    }
    list_f0.next_6c = &list_f0;
    list_f0.prev_70 = &list_f0;
}

// 0x40B480 — the node whose 0x47DA00 id equals `id`, else 0.
MATCH_FUNC(0x40B480)
N40B3B0* T40B3B0::Find_40B480(int id)
{
    for (N40B3B0* n = list_f0.next_6c; n != &list_f0 && n; n = n->next_6c)
        if (n->Id_47DA00() == id)
            return n;
    return 0;
}

// local view kept: not the C_vt61D328 object (separate record; owner class unknown)
struct A40B4C0 {
    void* p_00;                   // +0x00
    int a_04;                     // +0x04
    int b_08;                     // +0x08
    int c_0c;                     // +0x0C
    void Free_40B4C0();
};
// 0x40B4C0 — free the +0x00 block and clear the four fields.
MATCH_FUNC(0x40B4C0)
void A40B4C0::Free_40B4C0()
{
    if (p_00) {
        sub_5F90B0(p_00);
        p_00 = 0;
    }
    a_04 = 0;
    b_08 = 0;
    c_0c = 0;
}
#endif

MATCH_FUNC(0x411590)
int C_vt61D328::Get_411590()
{
    return *(int*)((char*)this + 0x98);
}

MATCH_FUNC(0x40A390)
int C_vt61D328::Get_40A390()
{
    return *(int*)((char*)this + 0x9c);
}
