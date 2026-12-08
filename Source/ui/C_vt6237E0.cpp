// C_vt6237E0 — bodies moved out of free_ui.cpp by owner evidence
// (class map or same-class address neighbours); declarations are local views.
#include "Function.hpp"
#include "matched_mem.h"


// 0x49ADC0 — pass the dword at +0 to the CRT-backed helper.
extern void __cdecl sub_5F90B0(void* p);

class Td4c1160 {
public:
    void Other_4c1160();
};
class Sd4C0F70 {
public:
    Sd4C0F70* D_4C0F70(int flags);
};
MATCH_FUNC(0x4C0F70)
Sd4C0F70* Sd4C0F70::D_4C0F70(int flags)
{
    ((Td4c1160*)this)->Other_4c1160();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

#ifndef MATCHED_NATIVE
// 0x4C0F90 — vtable-0x6237E0 load constructor: base grid init 0x4BF1C0(0,0,0)
// (real base ctor/dtor view for the EH frame), +0x38 = 0, +0x3C = -1,
// +0x40 = 0, then read the {count, records} list at +0x5718 from fd: the
// 0x48-byte records, and for each its 0x2C-byte header (with a 0x2C-byte
// sub-array) and three {count, array} blocks at +0x30/+0x38/+0x40
// (0x18/0x2C/0x18-byte elements), allocating each through 0x5F8FF0.
// WIP (13 lines): semantics and block shape match (per-block pointer locals
// were needed; b3 assigned before b2 fixes the later rotation). Left: the
// record address add (original `mov edx,[this+0x571C]; mov eax,off;
// add eax,edx`, ours eax/edi) and the four block-pointer leas, where the
// original computes b3 last as `add eax,0x40` (in source order h,b1,b2,b3
// the leas match but every later scratch register rotates, 32 lines).
// Tried &p[i] / i + p / int arithmetic, a {n, p} struct for the outer list,
// direct member access without locals, all declaration/assignment orders,
// permute --climb 5.
extern void __cdecl sub_4BE980(int fd, char* buf, int n);
extern void* __cdecl sub_5F8FF0(unsigned int n, int size);

class B4C0F90 {
public:
    void* vtbl_00;
    char pad_04[0x38 - 4];
    B4C0F90(int a1, int a2, char a3);   // 0x4BF1C0
    ~B4C0F90();                          // 0x4BF2A0
};
struct S4C0F90Sub2c { char b[0x2c]; };
struct S4C0F90Sub18 { char b[0x18]; };
struct S4C0F90Hdr {               // 0x2C bytes read at once
    char pad_00[0x24];
    int n_24;
    S4C0F90Sub2c* p_28;
};
struct S4C0F90Blk18 { int n; S4C0F90Sub18* p; };
struct S4C0F90Blk2c { int n; S4C0F90Sub2c* p; };
struct S4C0F90Rec {
    int f_00;
    S4C0F90Hdr hdr_04;            // +0x04
    S4C0F90Blk18 b_30;            // +0x30
    S4C0F90Blk2c b_38;            // +0x38
    S4C0F90Blk18 b_40;            // +0x40
};
class C_vt6237E0_4C0F90 : public B4C0F90 {
public:
    int f_38;                     // +0x38
    int f_3c;                     // +0x3C
    int f_40;                     // +0x40
    char pad_44[0x5718 - 0x44];
    struct { int n; S4C0F90Rec* p; } list_5718;   // +0x5718
    C_vt6237E0_4C0F90(int fd);
};

WIP_FUNC(0x4C0F90)
C_vt6237E0_4C0F90::C_vt6237E0_4C0F90(int fd) : B4C0F90(0, 0, 0)
{
    vtbl_00 = (void*)0x6237e0;
    f_38 = 0;
    f_3c = -1;
    f_40 = 0;
    sub_4BE980(fd, (char*)&list_5718, 8);
    if (list_5718.n > 0)
    {
        list_5718.p = (S4C0F90Rec*)sub_5F8FF0(list_5718.n, 0x48);
        sub_4BE980(fd, (char*)list_5718.p, list_5718.n * 0x48);
        for (int i = 0; i < list_5718.n; i++)
        {
            S4C0F90Rec* r = i + list_5718.p;
            S4C0F90Hdr* h = &r->hdr_04;
            S4C0F90Blk18* b1 = &r->b_30;
            S4C0F90Blk18* b3 = &r->b_40;
            S4C0F90Blk2c* b2 = &r->b_38;
            sub_4BE980(fd, (char*)h, 0x2c);
            if (h->n_24 > 0)
            {
                h->p_28 = (S4C0F90Sub2c*)sub_5F8FF0(h->n_24, 0x2c);
                sub_4BE980(fd, (char*)h->p_28, h->n_24 * 0x2c);
            }
            sub_4BE980(fd, (char*)b1, 8);
            if (b1->n > 0)
            {
                b1->p = (S4C0F90Sub18*)sub_5F8FF0(b1->n, 0x18);
                sub_4BE980(fd, (char*)b1->p, b1->n * 0x18);
            }
            sub_4BE980(fd, (char*)b2, 8);
            if (b2->n > 0)
            {
                b2->p = (S4C0F90Sub2c*)sub_5F8FF0(b2->n, 0x2c);
                sub_4BE980(fd, (char*)b2->p, b2->n * 0x2c);
            }
            sub_4BE980(fd, (char*)b3, 8);
            if (b3->n > 0)
            {
                b3->p = (S4C0F90Sub18*)sub_5F8FF0(b3->n, 0x18);
                sub_4BE980(fd, (char*)b3->p, b3->n * 0x18);
            }
        }
    }
}
#endif
