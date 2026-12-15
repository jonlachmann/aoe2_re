// C_cluster_494560 — bodies moved out of free_ui.cpp by owner evidence
// (class map or same-class address neighbours); declarations are local views.
#include "Function.hpp"
#include "matched_mem.h"
#include "app/C_vt61CE24.hpp"   // Vector3
#include "ui/C_cluster_494560.hpp"


// 0x494560 — call the -1 setup helper.
extern void __stdcall sub_4A6E60(int a1);
MATCH_FUNC(0x494560)
void __cdecl sub_494560()
{
    sub_4A6E60(-1);
}

// 0x4A6E60.. — a growable array of 12-byte (x, y, z) float points that is
// also the head of a ring (+0/+4 point at itself when empty). The static
// instance is built by 0x494560. Ctor named by class suffix for match.py.
extern unsigned int g_6221bc;
extern unsigned int g_6221c0;
extern unsigned int g_6221c4;
extern float g_61d998;

extern void* __cdecl sub_5F8F60(int n);
extern void __cdecl sub_5F90B0(void* p);

// 0x4A6E60 — constructor: empty array (grow step 4), flags from the three
// globals, ring links to itself. The TFlags20 member ctor keeps the first
// +0x20 store the body overwrites.
MATCH_FUNC(0x4A6E60)
TPtList_4A6E60::TPtList_4A6E60(int a1)
    : field_08(a1), count_0c(0), cap_10(0), data_14(0), field_18(0), field_1c(0),
      grow_24(4), field_28(0), field_2c(0), field_30(0)
{
    flags_20.v = 0;
    flags_20.Clr(g_6221bc);
    flags_20.Set(g_6221c0);
    flags_20.Set(g_6221c4);
    next_00 = this;
    prev_04 = this;
}

// 0x4A6ED0 — tail-jump thunk to the list clear (callers at 0x4A7BA9/0x4A7C07
// pass a stack TPtList in ecx, the same object they run 0x4A70C0 on).
MATCH_FUNC(0x4A6ED0)
void TPtList_4A6E60::M_4A6ED0()
{
    Clear_4A7690();
}

// 0x4A6EE0 — element i by value; a zero point when out of range. The
// float members keep the zero temporary on the stack as in the original.
MATCH_FUNC(0x4A6EE0)
TPt12 TPtList_4A6E60::GetAt_4A6EE0(int i)
{
    if (i >= 0 && i < count_0c)
        return data_14[i];
    TPt12 t;
    return t;
}

// 0x4A6F50 — insert p at index 0, growing (first to grow_24, then doubling)
// when full. 0 when an allocation fails.
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x4A6F50)
int TPtList_4A6E60::PushFront_4A6F50(const TPt12& p)
{
    if (count_0c >= cap_10) {
        if (cap_10 == 0 && !Reserve_4A7580(grow_24))
            return 0;
        if (!Reserve_4A7580(cap_10 * 2))
            return 0;
    }
    for (int i = count_0c; i >= 1; i--)
        data_14[i] = data_14[i - 1];
    data_14[0] = p;
    count_0c++;
    return 1;
}

// 0x4A6FF0 — append p at count_0c, growing the same way as PushFront; 0 when
// an allocation fails.
MATCH_FUNC(0x4A6FF0)
int TPtList_4A6E60::Append_4A6FF0(const TPt12& p)
{
    if (count_0c >= cap_10) {
        if (cap_10 == 0 && !Reserve_4A7580(grow_24))
            return 0;
        if (!Reserve_4A7580(cap_10 * 2))
            return 0;
    }
    data_14[count_0c] = p;
    count_0c++;
    return 1;
}
#endif

// 0x4A7060 — remove the point at index a1, shifting the rest left; 0 when the
// index is out of range.
MATCH_FUNC(0x4A7060)
int TPtList_4A6E60::M_4A7060(int a1)
{
    if (a1 < 0 || a1 >= count_0c)
        return 0;
    count_0c--;
    if (a1 < count_0c) {
        for (int i = a1; i < count_0c; i++)
            data_14[i] = data_14[i + 1];
    }
    return 1;
}

// 0x4A70C0 — recompute the +0x18 length as the sum of the distances between
// consecutive points (count-1 segments).
// WIP: 125 vs 123 after the double form below. Semantics and call/loop shape
// match; original `fld y; fld z; fld st(0); fmul st(1); fld st(2); fmul st(3);
// faddp; fld x; fmul x; faddp; fsqrt; fstp st(2); fstp st(0); fadd` is the
// double-local square idiom. Writing the y/z squares in `double` reproduces the
// duplicate-fld group and the dead pops; remaining: the scheduler loads y/z one
// slot out of order (z stored/fld before y), fsqrt lands after the pops rather
// than before, and the `(float)sqrt` cast adds one `fadd st(0),st(0)` (frame +2).
// Single-expression `double sq` forms, `sqrt` inline, and all-float spellings
// fold back to the memory-square form (same open shape as the 5EAF70 WIP).
WIP_FUNC(0x4A70C0)
void TPtList_4A6E60::M_4A70C0()
{
    field_18 = 0.0f;
    for (int i = 0; i < count_0c - 1; i++) {
        Vector3 d;
        d = ((Vector3*)data_14)[i + 1] - ((Vector3*)data_14)[i];
        double sq = (double)d.y * d.y + (double)d.z * d.z;
        sq += d.x * d.x;
        float r = (float)sqrt(sq);
        field_18 += r;
        field_18 += (float)sqrt(sq);
    }
}

// 0x4A7140 — advance an index a1 one step depending on the +0x20 flag group:
// the g_6221bc verdict, then the c0/c4 categories steer the clamp and the flag
// clear/set when a2 is 1; returns the new index (-1 when no bc bit).
// WIP: 128 vs 132. Control flow and guarded returns match; the only diff is the
// scratch register: original reuses esi for both count_0c and a2 and never pushes
// it twice (only `push esi`), ours caches count/a2 in edi (`push esi; push edi`,
// `lea eax,[edi-2]`), shifting arg slots by 4. n-locals and direct expressions
// both keep the edi cache. Register-allocation plateau.
WIP_FUNC(0x4A7140)
int TPtList_4A6E60::M_4A7140(int a1, int a2)
{
    if (!(flags_20.v & g_6221bc))
        return -1;
    if (g_6221c0 & flags_20.v) {
        if (g_6221c4 & flags_20.v) {
            if (a1 + 1 < count_0c)
                return a1 + 1;
            if (a2 == 1)
                flags_20.v &= ~g_6221c4;
            return count_0c - 2;
        }
        if (a1 - 1 >= 0)
            return a1 - 1;
        if (a2 == 1)
            flags_20.v |= g_6221c4;
        return 1;
    }
    if (a1 + 1 < count_0c)
        return a1 + 1;
    return 0;
}

// 0x4A71D0 — smallest distance from p to any segment of the polyline
// (FLT_MAX when there are fewer than two points).
MATCH_FUNC(0x4A71D0)
float TPtList_4A6E60::Dist_4A71D0(Vector3 p)
{
    float best = 3.4028235e38f;
    for (int i = 0; i < count_0c - 1; i++) {
        int inside;
        float d = p.SegDist_5CFDF0(((Vector3*)data_14)[i], ((Vector3*)data_14)[i + 1], &inside);
        if (d < best)
            best = d;
    }
    return best;
}

// 0x4A7240 — linear search for a1 in the +0x30 index buffer of +0x2c dwords.
MATCH_FUNC(0x4A7240)
int TPtList_4A6E60::M_4A7240(int a1)
{
    for (int i = 0; i < field_2c; i++)
        if (a1 == field_30[i])
            return 1;
    return 0;
}

// 0x4A7270 — replace the +0x30 index buffer: free the old one, allocate
// count*4 bytes, copy from src, and store the count at +0x2c.
MATCH_FUNC(0x4A7270)
int TPtList_4A6E60::M_4A7270(int* src, int count)
{
    if (src == 0 || count <= 0)
        return 0;
    if (field_30) {
        sub_5F90B0(field_30);
        field_30 = 0;
    }
    int n = count * 4;
    field_2c = 0;
    field_30 = (int*)sub_5F8F60(n);
    if (!field_30)
        return 0;
    memcpy(field_30, (void*)src, n);
    field_2c = count;
    return 1;
}

// 0x4A72F0 — append every point of this list to other, then copy the length
// (recomputing it on other when this length is not above g_61d998), the +0x1c
// field and flags, and the secondary index buffer.
MATCH_FUNC(0x4A72F0)
void TPtList_4A6E60::M_4A72F0(TPtList_4A6E60* other)
{
    if (!other)
        return;
    for (int i = 0; i < count_0c; i++)
        other->Append_4A6FF0(data_14[i]);
    if (field_18 > g_61d998)
        other->field_18 = field_18;
    else
        other->M_4A70C0();
    other->field_1c = field_1c;
    other->flags_20 = flags_20;
    if (field_2c > 0 && field_30)
        other->M_4A7270(field_30, field_2c);
}

// 0x4A7370 — save: +0x08, the points (12 bytes each), +0x18/+0x1C, the
// flags, +0x28 and the secondary index buffer.
extern void __cdecl sub_4BEBD0(int fd, void* buf, int n);
extern void __cdecl sub_4BE980(int fd, void* buf, int n);
extern float g_6611fc;
MATCH_FUNC(0x4A7370)
void TPtList_4A6E60::Save_4A7370(int fd)
{
    sub_4BEBD0(fd, &field_08, 4);
    sub_4BEBD0(fd, &count_0c, 4);
    for (int i = 0; i < count_0c; i++)
        sub_4BEBD0(fd, &data_14[i], 12);
    sub_4BEBD0(fd, &field_18, 4);
    sub_4BEBD0(fd, &field_1c, 4);
    TFlags20 f = flags_20;
    sub_4BEBD0(fd, &f, 4);
    sub_4BEBD0(fd, &field_28, 4);
    sub_4BEBD0(fd, &field_2c, 4);
    if (field_2c > 0)
        sub_4BEBD0(fd, field_30, field_2c * 4);
}

// 0x4A7440 — load counterpart of 0x4A7370: the points are appended one by
// one; +0x28 from data version 10.1 (else 1), the index buffer from 10.15.
MATCH_FUNC(0x4A7440)
void TPtList_4A6E60::Load_4A7440(int fd)
{
    int n;
    sub_4BE980(fd, &field_08, 4);
    sub_4BE980(fd, &n, 4);
    for (int i = 0; i < n; i++) {
        TPt12 p;
        sub_4BE980(fd, &p, 12);
        Append_4A6FF0(p);
    }
    sub_4BE980(fd, &field_18, 4);
    sub_4BE980(fd, &field_1c, 4);
    unsigned int f;
    sub_4BE980(fd, &f, 4);
    flags_20.v = f;
    if (g_6611fc >= 10.1f)
        sub_4BE980(fd, &field_28, 4);
    else
        field_28 = 1;
    if (g_6611fc >= 10.15f) {
        int m;
        sub_4BE980(fd, &m, 4);
        if (m > 0) {
            field_30 = (int*)sub_5F8F60(m * 4);
            if (field_30) {
                sub_4BE980(fd, field_30, m * 4);
                field_2c = m;
            }
        }
    }
}

// 0x4A7580 — grow the point buffer to exactly a1 elements. Only grows when a1
// exceeds the current cap or the cap is zero (a positive cap >= a1 returns 0);
// copies the old points, frees the old buffer, zero-fills the rest.
// WIP: 336 vs 264. Guard/alloc/old-copy/free/tail all present, but the original
// zero-all loop is a countdown (`ecx=a1-1; cmp 0; inc; stores; dec; jne`) with a
// shared zero in esi, and it keeps a1 in ebp from entry; ours uses ebx for a1 and
// materialises TPt12() temps (0x53..0x99 loop), adding ~70 bytes. Tried natural
// loops and TPt12() assignment; the register roles and loop idiom stay divergent.
WIP_FUNC(0x4A7580)
int TPtList_4A6E60::Reserve_4A7580(int a1)
{
    if (a1 <= 0)
        return 0;
    if (cap_10 >= a1 && cap_10 > 0)
        return 0;
    TPt12* p = (TPt12*)sub_5F8F60(a1 * 12);
    if (!p)
        return 0;
    for (int i = 0; i < a1; i++)
        p[i] = TPt12();
    if (data_14) {
        if (count_0c > 0)
            for (int i = 0; i < count_0c; i++)
                p[i] = data_14[i];
        sub_5F90B0(data_14);
    }
    for (int j = count_0c; j < a1; j++)
        p[j] = TPt12();
    cap_10 = a1;
    data_14 = p;
    return 1;
}

// 0x4A7690 — clear the list: free the point buffer and the secondary index,
// then zero count/cap/index count/state.
MATCH_FUNC(0x4A7690)
void TPtList_4A6E60::Clear_4A7690()
{
    if (data_14) {
        sub_5F90B0(data_14);
        data_14 = 0;
    }
    count_0c = 0;
    cap_10 = 0;
    if (field_30) {
        sub_5F90B0(field_30);
        field_30 = 0;
    }
    field_2c = 0;
    field_28 = 0;
}
