// C_cluster_494560 — bodies moved out of free_ui.cpp by owner evidence
// (class map or same-class address neighbours); declarations are local views.
#include "Function.hpp"
#include "matched_mem.h"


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
struct TPt12 {
    float x, y, z;
    TPt12() : x(0.0f), y(0.0f), z(0.0f) {}
};
struct TFlags20 {
    unsigned int v;
    TFlags20() : v(0) {}
    void Clr(unsigned int m) { v &= ~m; }
    void Set(unsigned int m) { v |= m; }
};
class TPtList_4A6E60 {
public:
    TPtList_4A6E60* next_00;      // +0x00
    TPtList_4A6E60* prev_04;      // +0x04
    int field_08;                 // +0x08
    int count_0c;                 // +0x0C
    int cap_10;                   // +0x10
    TPt12* data_14;               // +0x14
    int field_18;                 // +0x18
    int field_1c;                 // +0x1C
    TFlags20 flags_20;            // +0x20
    int grow_24;                  // +0x24 initial capacity
    int field_28;                 // +0x28
    int field_2c;                 // +0x2C secondary index count
    int* field_30;                // +0x30 secondary index buffer

    TPtList_4A6E60(int a1);
    TPt12 GetAt_4A6EE0(int i);
    int PushFront_4A6F50(const TPt12& p);
    int Append_4A6FF0(const TPt12& p);
    int M_4A7240(int a1);
    int M_4A7270(int* src, int count);
    void M_4A70C0();
    void M_4A72F0(TPtList_4A6E60* other);
    int Reserve_4A7580(int n);
};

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
    if (*(float*)&field_18 > g_61d998)
        other->field_18 = field_18;
    else
        other->M_4A70C0();
    other->field_1c = field_1c;
    other->flags_20 = flags_20;
    if (field_2c > 0 && field_30)
        other->M_4A7270(field_30, field_2c);
}
