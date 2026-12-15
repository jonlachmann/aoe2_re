// C_vt61D384 — "ConAI" module (vtable 0x61D384, id 0x3EA): AI module base
// 0x411450 plus two build lists whose sentinels are C_vt61D380 nodes
// (+0xF4 and +0x178).
#include "Function.hpp"
#include "C_vt61D384.hpp"
#include "C_vt61D380.hpp"
#include "matched_mem.h"
#include <string.h>

// Build-list node accessors as 0x40C530 calls them (out-of-line getters).
class N40C530 {
public:
    virtual void Delete(int flags);
    float GetX_40A0E0();
    float GetY_40A0F0();
    float GetZ_40A100();
    float GetW_40A110();
    float GetH_40A120();
    void SetX_40A150(float v);
    void SetY_40A160(float v);
    void SetZ_40A170(float v);
    char pad_04[0x6c - 4];
    N40C530* next_6c;             // +0x6C
    N40C530* prev_70;             // +0x70
};


// Folded 4-byte getter / setter of +0x0C as the build-list bodies call them.
class N40C770 { public: int Get_47DA00(); void Set_43A090(int v); };
// Folded getters the save/load bodies call on build-list nodes.
class N40BD60 { public: int Get_48F970(); int Get_47D9F0(); int Get_47DA00(); int Get_40A310(); };
extern void __cdecl sub_4BEBD0(int file, void* buf, int len);

// Unlink `n` and insert it right after the first list's head.
MATCH_FUNC(0x40B370)
void C_vt61D384::MoveToFront_40B370(C_vt61D380* n)
{
    if (n != 0)
    {
        n->prev_70->next_6c = n->next_6c;
        n->next_6c->prev_70 = n->prev_70;
        C_vt61D380* h = this->list_f4.next_6c;
        n->prev_70 = h;
        n->next_6c = h->next_6c;
        n->next_6c->prev_70 = n;
        h->next_6c = n;
    }
}

extern void __cdecl sub_5F90B0(void* p);
class Td40bce0 {
public:
    void Other_40bce0();
};
MATCH_FUNC(0x40B7B0)
C_vt61D384* C_vt61D384::D_40B7B0(int flags)
{
    ((Td40bce0*)this)->Other_40bce0();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

// New map size and origin shift: move every planned building by (dx, dy, dz)
// and drop the ones whose footprint leaves the map; bad sizes clear the list.
MATCH_FUNC(0x40C530)
void C_vt61D384::Shift_40C530(int w, int h, float dx, float dy, float dz)
{
    width_308 = w;
    height_30c = h;
    off_2fc = dx;
    off_300 = dy;
    off_304 = dz;
    if (dx > 0.0 && dy > 0.0 && w > dx && h > dy) {
        N40C530* n = (N40C530*)list_f4.next_6c;
        while (n != (N40C530*)&list_f4) {
            if (n == 0)
                break;
            n->SetX_40A150(n->GetX_40A0E0() + dx);
            n->SetY_40A160(n->GetY_40A0F0() + dy);
            n->SetZ_40A170(n->GetZ_40A100() + dz);
            if (n->GetX_40A0E0() - n->GetW_40A110() * 0.5f < 0.0f ||
                n->GetY_40A0F0() - n->GetH_40A120() * 0.5f < 0.0f ||
                n->GetW_40A110() * 0.5f + n->GetX_40A0E0() > width_308 - 1 ||
                n->GetH_40A120() * 0.5f + n->GetY_40A0F0() > height_30c - 1) {
                count_f0--;
                N40C530* next = n->next_6c;
                n->prev_70->next_6c = n->next_6c;
                n->next_6c->prev_70 = n->prev_70;
                n->Delete(1);
                n = next;
            } else
                n = n->next_6c;
        }
        return;
    }
    Clear_40C9D0();
}

#ifndef MATCHED_NATIVE
int SamePos_40B600(const C_vt61D380* a, const C_vt61D380* b);

// 0x40C720 — slot: set +0x78 of the first-list node at key's position.
MATCH_FUNC(0x40C720)
void C_vt61D384::SetAt_40C720(C_vt61D380* key, int v)
{
    for (C_vt61D380* n = list_f4.next_6c; n != &list_f4 && n; n = n->next_6c) {
        if (SamePos_40B600(n, key)) {
            n->SetInt_40B660(v);
            return;
        }
    }
}

// 0x40C770 / 0x40C7F0 — take the first-list node matching key (or at x,y):
// clear its +0x74/+0x78, return its +0x0C value after setting it to -1, and
// count +0x7C down when flag == 1; -1 when none matches.
MATCH_FUNC(0x40C770)
int C_vt61D384::Take_40C770(C_vt61D380* key, int flag)
{
    for (C_vt61D380* n = list_f4.next_6c; n != &list_f4 && n; n = n->next_6c) {
        if (SamePos_40B600(n, key)) {
            n->SetInt_40B650(0);
            n->SetInt_40B660(0);
            int r = ((N40C770*)n)->Get_47DA00();
            ((N40C770*)n)->Set_43A090(-1);
            if (flag == 1)
                n->M_40B680();
            return r;
        }
    }
    return -1;
}

MATCH_FUNC(0x40C7F0)
int C_vt61D384::TakeAt_40C7F0(float x, float y, int flag)
{
    for (C_vt61D380* n = list_f4.next_6c; n != &list_f4 && n; n = n->next_6c) {
        if (n->Get_40A0E0() == x && n->Get_40A0F0() == y) {
            n->SetInt_40B650(0);
            n->SetInt_40B660(0);
            int r = ((N40C770*)n)->Get_47DA00();
            ((N40C770*)n)->Set_43A090(-1);
            if (flag == 1)
                n->M_40B680();
            return r;
        }
    }
    return -1;
}

// 0x40C880 / 0x40C8B0 — slots: count the 0x40C8E0 node's +0x7C down / up n times.
MATCH_FUNC(0x40C880)
void C_vt61D384::Dec_40C880(int a1, int a2, int n)
{
    C_vt61D380* p = Find_40C8E0(a1, a2);
    if (p)
        for (int i = n; i > 0; i--)
            p->M_40B680();
}

MATCH_FUNC(0x40C8B0)
void C_vt61D384::Inc_40C8B0(int a1, int a2, int n)
{
    C_vt61D380* p = Find_40C8E0(a1, a2);
    if (p)
        for (int i = n; i > 0; i--)
            p->Inc_40B670();
}

// 0x40C8E0 — node at (x, y) (float bits passed as ints) in the first list,
// else in the second; 0 when none.
MATCH_FUNC(0x40C8E0)
C_vt61D380* C_vt61D384::Find_40C8E0(int a1, int a2)
{
    C_vt61D380* n;
    for (n = list_f4.next_6c; n != &list_f4 && n; n = n->next_6c)
        if (n->Get_40A0E0() == *(float*)&a1 && n->Get_40A0F0() == *(float*)&a2)
            return n;
    for (n = list_178.next_6c; n != &list_178 && n; n = n->next_6c)
        if (n->Get_40A0E0() == *(float*)&a1 && n->Get_40A0F0() == *(float*)&a2)
            return n;
    return 0;
}
#endif

// 0x40C980 — second-list node at (x, y), else 0.
MATCH_FUNC(0x40C980)
N40C530* C_vt61D384::FindAt_40C980(float x, float y)
{
    for (N40C530* n = (N40C530*)list_178.next_6c; n != (N40C530*)&list_178 && n; n = n->next_6c)
        if (n->GetX_40A0E0() == x && n->GetY_40A0F0() == y)
            return n;
    return 0;
}

// 0x40C9D0 / 0x40CA20 — drop every node of the first (sentinel at +0xF4) or
// second (+0x178) build list through its virtual slot-0 delete(1), then reset
// the sentinel links and the matching length. The second body only runs when
// its +0x174 count is nonzero.
MATCH_FUNC(0x40C9D0)
void C_vt61D384::Clear_40C9D0()
{
    N40C530* n = (N40C530*)list_f4.next_6c;
    while (n != (N40C530*)&list_f4) {
        if (n == 0)
            break;
        N40C530* next = n->next_6c;
        n->Delete(1);
        n = next;
    }
    list_f4.next_6c = &list_f4;
    list_f4.prev_70 = &list_f4;
    count_f0 = 0;
}

MATCH_FUNC(0x40CA20)
void C_vt61D384::Clear_40CA20()
{
    if (count_174 != 0) {
        N40C530* n = (N40C530*)list_178.next_6c;
        while (n != (N40C530*)&list_178) {
            if (n == 0)
                break;
            N40C530* next = n->next_6c;
            n->Delete(1);
            n = next;
        }
        list_178.next_6c = &list_178;
        list_178.prev_70 = &list_178;
        count_174 = 0;
    }
}

#ifndef MATCHED_NATIVE
class B40B6B0 {
public:
    B40B6B0(char* name, int id, int player, int a4);   // 0x411450
    ~B40B6B0();
    void* vtbl_00;                // +0x00
    char pad_04[0xf0 - 4];
};
class N40B6B0 {
public:
    N40B6B0();                    // 0x40B4F0
    ~N40B6B0();
    char pad_00[0x6c];
    N40B6B0* next_6c;             // +0x6C
    N40B6B0* prev_70;             // +0x70
    char pad_74[0x80 - 0x74];
};
class T_40B6B0 : public B40B6B0 {
public:
    int field_f0;                 // +0xF0
    N40B6B0 list_f4;              // +0xF4
    int field_174;                // +0x174
    N40B6B0 list_178;             // +0x178
    char name_1f8[0x104];         // +0x1F8
    float field_2fc;              // +0x2FC
    float field_300;              // +0x300
    float field_304;              // +0x304
    int field_308;                // +0x308
    int field_30c;                // +0x30C
    int field_310;                // +0x310

    T_40B6B0(int a1, int a2);
};
MATCH_FUNC(0x40B6B0)
T_40B6B0::T_40B6B0(int a1, int a2)
    : B40B6B0((char*)0x64d250, 0x3ea, a2, a1), field_f0(0), field_174(0)
{
    field_2fc = -1.0f;
    field_300 = -1.0f;
    field_304 = -1.0f;
    field_308 = -1;
    field_30c = -1;
    field_310 = 0;
    list_178.next_6c = &list_178;
    list_178.prev_70 = &list_178;
    vtbl_00 = (void*)0x61d384;
    list_f4.next_6c = &list_f4;
    list_f4.prev_70 = &list_f4;
    strcpy(name_1f8, (char*)ADDR(0x662be0));
}

// 0x40B7D0 — load ctor (a1, fd): AI module base 0x411450 and the two empty
// build lists, then read the first-list count, the name, origin/size, and
// each list's nodes (name + 13 fields; new 0x40B540 node + setters, linked
// at the tail); the second list's count comes after the first list.
// The per-loop locals are block-scoped: each loop gets its own slot layout.
extern void __cdecl sub_4BE980(int fd, void* buf, int n);   // read
class N40B7D0 {
public:
    N40B7D0(float x, float y, float z, float a4, float a5, float a6, int a7, char* name);   // 0x40B540
    void SetInt_40B650(int v);
    void SetInt_40B660(int v);
    void SetInt_40B6A0(int v);
    void SetInt_5BFB20(int v);
    void SetInt_43A090(int v);
    void SetInt_40A180(int v);
    char pad_00[0x6c];
    N40B7D0* next_6c;             // +0x6C
    N40B7D0* prev_70;             // +0x70
    char pad_74[0x80 - 0x74];
};
class T_40B7D0 : public B40B6B0 {
public:
    int field_f0;                 // +0xF0
    N40B6B0 list_f4;              // +0xF4
    int field_174;                // +0x174
    N40B6B0 list_178;             // +0x178
    char name_1f8[0x104];         // +0x1F8
    float field_2fc;              // +0x2FC
    float field_300;              // +0x300
    float field_304;              // +0x304
    int field_308;                // +0x308
    int field_30c;                // +0x30C
    int field_310;                // +0x310

    T_40B7D0(int a1, int fd);
};
MATCH_FUNC(0x40B7D0)
T_40B7D0::T_40B7D0(int a1, int fd)
    : B40B6B0((char*)0x64d250, 0x3ea, a1, 0), field_f0(0), field_174(0)
{
    int len;
    int i;
    char name[0x104];

    list_f4.next_6c = &list_f4;
    list_f4.prev_70 = &list_f4;
    field_2fc = -1.0f;
    field_300 = -1.0f;
    field_304 = -1.0f;
    field_308 = -1;
    field_30c = -1;
    field_310 = 0;
    vtbl_00 = (void*)0x61d384;
    list_178.next_6c = &list_178;
    list_178.prev_70 = &list_178;
    sub_4BE980(fd, &field_f0, 4);
    sub_4BE980(fd, &len, 4);
    sub_4BE980(fd, name_1f8, len);
    name_1f8[len] = 0;
    sub_4BE980(fd, &field_2fc, 4);
    sub_4BE980(fd, &field_300, 4);
    sub_4BE980(fd, &field_304, 4);
    sub_4BE980(fd, &field_308, 4);
    sub_4BE980(fd, &field_30c, 4);
    for (i = 0; i < field_f0; i++) {
        int type, f9f0, id;
        float x, y, z, w, h, d;
        int f140, f650, f660, f6a0;
        N40B7D0* n;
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
        sub_4BE980(fd, &f650, 4);
        sub_4BE980(fd, &f660, 4);
        sub_4BE980(fd, &f6a0, 4);
        n = new N40B7D0(x, y, z, w, h, d, type, name);
        n->SetInt_40B650(f650);
        n->SetInt_40B660(f660);
        n->SetInt_40B6A0(f6a0);
        n->SetInt_5BFB20(f9f0);
        n->SetInt_43A090(id);
        n->SetInt_40A180(f140);
        n->next_6c = (N40B7D0*)&list_f4;
        n->prev_70 = (N40B7D0*)list_f4.prev_70;
        n->prev_70->next_6c = n;
        list_f4.prev_70 = (N40B6B0*)n;
    }
    sub_4BE980(fd, &field_174, 4);
    for (i = 0; i < field_174; i++) {
        int type, f9f0, id;
        float x, y, z, w, h, d;
        int f140, f650, f660, f6a0;
        N40B7D0* n;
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
        sub_4BE980(fd, &f650, 4);
        sub_4BE980(fd, &f660, 4);
        sub_4BE980(fd, &f6a0, 4);
        n = new N40B7D0(x, y, z, w, h, d, type, name);
        n->SetInt_40B650(f650);
        n->SetInt_40B660(f660);
        n->SetInt_40B6A0(f6a0);
        n->SetInt_5BFB20(f9f0);
        n->SetInt_43A090(id);
        n->SetInt_40A180(f140);
        n->next_6c = (N40B7D0*)&list_178;
        n->prev_70 = (N40B7D0*)list_178.prev_70;
        n->prev_70->next_6c = n;
        list_178.prev_70 = (N40B6B0*)n;
    }
}

// 0x40BCE0 — dtor: drop both build lists, then the sentinels and the base.
class B40BCE0 {
public:
    virtual void V0();
    ~B40BCE0();                   // 0x4114F0
    char pad_04[0xf0 - 4];
};
class T_40BCE0 : public B40BCE0 {
public:
    int field_f0;                 // +0xF0
    N40B6B0 list_f4;              // +0xF4
    int field_174;                // +0x174
    N40B6B0 list_178;             // +0x178

    ~T_40BCE0();
    void Clear_40C9D0();
    void Clear_40CA20();
};
MATCH_FUNC(0x40BCE0)
T_40BCE0::~T_40BCE0()
{
    if (field_f0 > 0)
        Clear_40C9D0();
    Clear_40CA20();
}

// 0x40BD60 — save: count, name, origin/size, then both build lists node by node.
MATCH_FUNC(0x40BD60)
int C_vt61D384::Save_40BD60(int fd)
{
    char buf[0x104];
    int iv;
    int jv;
    C_vt61D380* n;
    sub_4BEBD0(fd, &count_f0, 4);
    strcpy(buf, name_1f8);
    iv = strlen(buf);
    sub_4BEBD0(fd, &iv, 4);
    sub_4BEBD0(fd, buf, strlen(buf));
    sub_4BEBD0(fd, &off_2fc, 4);
    sub_4BEBD0(fd, &off_300, 4);
    sub_4BEBD0(fd, &off_304, 4);
    sub_4BEBD0(fd, &width_308, 4);
    sub_4BEBD0(fd, &height_30c, 4);
    for (n = list_f4.next_6c; n != &list_f4 && n; n = n->next_6c) {
        float fv;
        strcpy(buf, n->Name_40A0D0());
        iv = strlen(buf);
        sub_4BEBD0(fd, &iv, 4);
        sub_4BEBD0(fd, buf, iv);
        iv = ((N40BD60*)n)->Get_48F970();
        sub_4BEBD0(fd, &iv, 4);
        iv = ((N40BD60*)n)->Get_47D9F0();
        sub_4BEBD0(fd, &iv, 4);
        iv = ((N40BD60*)n)->Get_47DA00();
        sub_4BEBD0(fd, &iv, 4);
        fv = n->Get_40A0E0();
        sub_4BEBD0(fd, &fv, 4);
        fv = n->Get_40A0F0();
        sub_4BEBD0(fd, &fv, 4);
        fv = n->Get_40A100();
        sub_4BEBD0(fd, &fv, 4);
        fv = n->Get_40A110();
        sub_4BEBD0(fd, &fv, 4);
        fv = n->Get_40A120();
        sub_4BEBD0(fd, &fv, 4);
        fv = n->Get_40A130();
        sub_4BEBD0(fd, &fv, 4);
        jv = n->Get_40A140();
        sub_4BEBD0(fd, &jv, 4);
        jv = ((N40BD60*)n)->Get_40A310();
        sub_4BEBD0(fd, &jv, 4);
        jv = n->Get_40B630();
        sub_4BEBD0(fd, &jv, 4);
        iv = n->Get_40B640();
        sub_4BEBD0(fd, &iv, 4);
    }
    sub_4BEBD0(fd, &count_174, 4);
    for (n = list_178.next_6c; n != &list_178 && n; n = n->next_6c) {
        float fv;
        strcpy(buf, n->Name_40A0D0());
        iv = strlen(buf);
        sub_4BEBD0(fd, &iv, 4);
        sub_4BEBD0(fd, buf, iv);
        iv = ((N40BD60*)n)->Get_48F970();
        sub_4BEBD0(fd, &iv, 4);
        iv = ((N40BD60*)n)->Get_47D9F0();
        sub_4BEBD0(fd, &iv, 4);
        iv = ((N40BD60*)n)->Get_47DA00();
        sub_4BEBD0(fd, &iv, 4);
        fv = n->Get_40A0E0();
        sub_4BEBD0(fd, &fv, 4);
        fv = n->Get_40A0F0();
        sub_4BEBD0(fd, &fv, 4);
        fv = n->Get_40A100();
        sub_4BEBD0(fd, &fv, 4);
        fv = n->Get_40A110();
        sub_4BEBD0(fd, &fv, 4);
        fv = n->Get_40A120();
        sub_4BEBD0(fd, &fv, 4);
        fv = n->Get_40A130();
        sub_4BEBD0(fd, &fv, 4);
        jv = n->Get_40A140();
        sub_4BEBD0(fd, &jv, 4);
        jv = ((N40BD60*)n)->Get_40A310();
        sub_4BEBD0(fd, &jv, 4);
        jv = n->Get_40B630();
        sub_4BEBD0(fd, &jv, 4);
        iv = n->Get_40B640();
        sub_4BEBD0(fd, &iv, 4);
    }
    return 1;
}

// 0x40C240 — load a construction plan text file: reset origin/size, drop both
// lists, then add one first-list node per "%f %f %f %f %f %f %d %s" line that
// isn't a "//" comment and isn't at a known position; .tmp plans get deleted.
class N40C240 {
public:
    N40C240(float x, float y, float z, float a4, float a5, float a6, int a7, char* name);   // 0x40B540
    char pad_00[0x80];
};
typedef void (__cdecl* FnLog_40C240)(C_vt61D384* m, char* fmt, char* a);
typedef void (__cdecl* FnLog2_40C240)(C_vt61D384* m, char* fmt);
extern "C" void __cdecl Log_40C240(C_vt61D384* m, char* fmt, ...);   // 0x411630
extern "C" void __cdecl sub_5FCB40(char* dst, char* src, int n);       // strncpy
extern "C" int __cdecl sub_5FCE14(char* buf, char* fmt, char* a);     // sprintf
extern "C" void* __cdecl sub_5FCE01(char* path, char* mode);          // fopen
extern "C" char* __cdecl sub_5FCD8A(char* buf, int n, void* f);       // fgets
extern "C" int __cdecl sub_5FCD56(char* s, char* fmt, ...);           // sscanf
typedef int (__cdecl* FnScan2_40C240)(char* s, char* fmt, char* a, char* b);
typedef int (__cdecl* FnScan8_40C240)(char* s, char* fmt, float* a, float* b, float* c,
                                      float* d, float* e, float* f, int* g, char* h);
extern "C" int __cdecl sub_5FCD00(void* f);                           // fclose
extern "C" char* __cdecl sub_5FCC80(char* s, char* sub);              // strstr
extern "C" int __cdecl sub_5FCC68(char* path);                        // remove
MATCH_FUNC(0x40C240)
int C_vt61D384::Load_40C240(char* name, int w, int h, float dx, float dy, float dz)
{
    Shift_40C530(w, h, dx, dy, dz);
    if (count_f0 > 0)
        Clear_40C9D0();
    Clear_40CA20();
    sub_5FCB40(name_1f8, name, 0x3f);
    if (strcmp(name_1f8, (char*)0x64d2e4) != 0 && name_1f8[0] != 0) {
        char c2, c1;
        float y, x, z;
        int d;
        float a4, a5, a6;
        char nm[64];
        char line[0x100];
        ((FnLog_40C240)Log_40C240)(this, (char*)0x64d2bc, name);
        sub_5FCE14(line, (char*)0x64d2b8, name_1f8);
        void* f = sub_5FCE01(line, (char*)0x64d2b4);
        if (f == 0)
            return 0;
        while (sub_5FCD8A(line, 0x100, f)) {
            ((FnScan2_40C240)sub_5FCD56)(line, (char*)0x64d2ac, &c1, &c2);
            if (c1 == '/' && c2 == '/')
                continue;
            ((FnScan8_40C240)sub_5FCD56)(line, (char*)0x64d290, &x, &y, &z, &a4, &a5, &a6, &d, nm);
            x += off_2fc;
            y += off_300;
            z += off_304;
            if (Find_40C8E0(*(int*)&x, *(int*)&y) == 0) {
                C_vt61D380* p = (C_vt61D380*)new N40C240(x, y, z, a4, a5, a6, d, nm);
                p->next_6c = &list_f4;
                p->prev_70 = list_f4.prev_70;
                p->prev_70->next_6c = p;
                list_f4.prev_70 = p;
                count_f0++;
            }
        }
        sub_5FCD00(f);
        if (sub_5FCC80(name_1f8, (char*)0x64d288))
            sub_5FCC68(name_1f8);
    } else {
        if (name_1f8[0] == 0)
            strcpy(name_1f8, (char*)0x64d280);
        ((FnLog2_40C240)Log_40C240)(this, (char*)0x64d258);
    }
    return 1;
}
#endif
