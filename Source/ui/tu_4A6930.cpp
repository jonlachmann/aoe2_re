// tu_4A6930.cpp: TU123 of the original link order (0x4A6930-0x4A8240), low confidence; name: placeholder.
// Classes: nv:0x4A6990 nv:0x4A76D0
// Assembled by Scripts/tu_move.py from Source/ui/C_cluster_494560.cpp, Source/ui/C_cluster_4A6990.cpp, Source/ui/C_cluster_4A76D0.cpp, Source/ui/C_vt6222D4.cpp; functions in address order (docs/source_layout.md).
// Left in their files (boundary not settled by the evidence): 0x4A76D0, 0x4A76E0, 0x4A7700, 0x4A7710, 0x4A7720, 0x4A7900, 0x4A7CC0, 0x4A8010.

// ---- from Source/ui/C_cluster_4A6990.cpp
// C_cluster_4A6990 — bodies moved out of free_ui.cpp by owner evidence
// (class map or same-class address neighbours); declarations are local views.
#include "ptrint.h"
#include "Function.hpp"
#include "crt/crt_callees.hpp"
#include "C_cluster_4A6990.hpp"
#include "matched_mem.h"
#include "sim/C_vt62C1E0.hpp"   // game object g_game_6645c4 (world list at +0x41C)
#include "engine-late/C_vt62D238.hpp"   // game world (path list)

#include "globals.hpp"

// 0x4A6930 — constructor of the C_cluster_4A6990 path object below (same +0x14/+0x24
// = -1, +0x2C = 10 defaults as the 0x4A6990 reset), stamping a running id.
extern int g_ptlist_next_id_66f63c;
// Both +0x30 stores survive in the original and the counter bump is
// load/inc/store rather than `inc [mem]`: a volatile field_30 reproduces both
// (dead-store elimination and the read-modify-write fold both stop at it).
#include "ui/S4A6930.hpp"

// Object at game+0x41C: a ref-counted list that owns entries with +0x28 count.
class T4A6World {
public:
    void RemovePath_5EAD90(void* entry);
};

// List entry owned by the +0x10 field: +0x08 id, +0x28 reference count.
class S4A6Child {
public:
    char pad_00[8];
    int field_08;                 // +0x08
    int field_0c;                 // +0x0C point count (0x4A6A50)
    char pad_10[0x28 - 0x10];
    int field_28;                 // +0x28
};

// 0x4A6990 — reset this list holder: release the +4 node, clear state,
// mark +0x14/+0x24 as -1 and +0x2C as 10.
class T4A6990 {
public:
    int Reset_4A6990();
};

// Family at 0x4A69F0/0x4A6A10: a linked list with its head at +4. Both walk the
// list; one reports the last node's +0x14 dword (default -1), the other the last
// node's +0x10 dword (default this+0x10).
#include "ui/C_cluster_4A6990.hpp"

// sub_4A6A30 (VA 0x4A6A30) - member: last node of the +4 list (0 when empty).
// The object is itself the list's head node, so the walk starts at `this`.
// 0x4A6B70 — call the reset helper and set the state field to 6.

// sub_4A6A90 (VA 0x4A6A90) - member: walks the +4 list to its tail, then when
// the arg is 1 decrements field_2c.

// 0x4A6BF0 — save: +0x00, +0x08..+0x0C, +0x14..+0x2C (dwords) and a copy of
// the +0x30 category mask.
extern void __cdecl sub_4BEBD0(int fd, void* buf, int n);
extern void __cdecl sub_4BE980(int fd, void* buf, int n);
extern float g_save_version_6611fc;

// 0x4A6E30/0x4A6E40 — static initializer of the zero float triple at
// 0x66F630 (next to the 0x66F63C id counter used by 0x4A6930).
extern int g_zero_vec_66f630;
extern int g_zero_vec_y_66f634;
extern int g_zero_vec_z_66f638;
void sub_4A6E40();

// ---- from Source/ui/C_cluster_494560.cpp
// C_cluster_494560 — bodies moved out of free_ui.cpp by owner evidence
// (class map or same-class address neighbours); declarations are local views.
#include "Function.hpp"
#include "matched_mem.h"
#include "app/C_vt61CE24.hpp"   // Vector3
#include "ui/C_cluster_494560.hpp"

// 0x494560 — call the -1 setup helper.
extern void __stdcall sub_4A6E60(int a1);

// 0x4A6E60.. — a growable array of 12-byte (x, y, z) float points that is
// also the head of a ring (+0/+4 point at itself when empty). The static
// instance is built by 0x494560. Ctor named by class suffix for match.py.
#include "globals.hpp"
extern unsigned int g_ptlist_flag_bit1_6221c0;
extern unsigned int g_ptlist_flag_bit2_6221c4;
extern float g_flt_1em7_61d998;

// 0x4A6F50 — insert p at index 0, growing (first to grow_24, then doubling)
// when full. 0 when an allocation fails.

MATCH_FUNC(0x4A6930)
S4A6930* S4A6930::Init_4A6930()
{
    id_0 = g_ptlist_next_id_66f63c;
    field_4[0] = 0;
    field_4[1] = 0;
    field_4[2] = 0;
    field_4[3] = 0;
    field_4[4] = -1;
    field_4[5] = 0;
    field_4[6] = 0;
    field_4[7] = 0;
    field_4[8] = -1;
    field_4[9] = 0;
    field_4[10] = 10;
    field_30 = 0;
    field_30 = 0;
    g_ptlist_next_id_66f63c++;
    return this;
}

// 0x4A6980 — tail-call forwarder to 0x4A6990 (moved from free_ui.cpp; the
// target is C_cluster_4A6990::Reset_4A6990 in this TU).
MATCH_FUNC(0x4A6980)
void C_cluster_4A6990::Dtor_4A6980()
{
    Reset_4A6990();
}

MATCH_FUNC(0x4A6990)
void C_cluster_4A6990::Reset_4A6990()
{
    ReleaseEntry_4A6DD0();
    C_cluster_4A6990* node = field_04;
    if (node) {
        node->Reset_4A6990();
        free_5F90B0(node);
        field_04 = 0;
    }
    field_08 = 0;
    field_0c = 0;
    entry_10 = 0;
    step_18 = 0;
    state_1c = 0;
    field_20 = 0;
    field_28 = 0;
    categoryMask_30 = 0;
    entryId_14 = -1;
    field_24 = -1;
    field_2c = 10;
}

MATCH_FUNC(0x4A69F0)
int S4A69F0::M_4A69F0()
{
    int r = -1;
    char* p = list_4;
    while (p != 0) {
        r = *(int*)(p + OFF(C_cluster_4A6990, 0x14, 32));
        p = *(char**)(p + PAD(4, 8));
    }
    return r;
}

MATCH_FUNC(0x4A6A10)
PTRINT S4A69F0::M_4A6A10()
{
    char* p = list_4;
    PTRINT r = entry_10;
    while (p != 0) {
        r = *(PTRINT*)(p + OFF(C_cluster_4A6990, 0x10, 24));
        p = *(char**)(p + PAD(4, 8));
    }
    return r;
}

MATCH_FUNC(0x4A6A30)
C_cluster_4A6990* C_cluster_4A6990::LastNode_4A6A30()
{
    C_cluster_4A6990* p = this;
    if (!p->field_04)
        return 0;
    while (p->field_04)
        p = p->field_04;
    return p;
}

// 0x4A6A50 — at the tail of the +4 chain: 1 while the step index +0x18 is
// before the last point of the entry (+0x10, else looked up by the +0x14 id).
// e/id are read from each node on the way (the tail's win). Matched with a
// `while (1) { loads; if (!next) break; p = next; }` loop: VC6 keeps it
// top-tested (for/while(cond)/do/goto/tail-recursion all rotate it).
MATCH_FUNC(0x4A6A50)
int C_cluster_4A6990::HasMoreSteps_4A6A50()
{
    C_cluster_4A6990* p = this;
    S4A6Child* e;
    int id;
    while (1) {
        e = p->entry_10;
        id = p->entryId_14;
        if (!p->field_04)
            break;
        p = p->field_04;
    }
    if (e == 0) {
        e = (S4A6Child*)g_game_6645c4->world_41C->FindPath_5EACB0(id);
        if (e == 0)
            return 0;
    }
    return p->step_18 < e->field_0c - 1;
}

MATCH_FUNC(0x4A6A90)
int C_cluster_4A6990::M_4A6A90(int v)
{
    char* p = list_4;
    while (p != 0)
        p = *(char**)(p + PAD(4, 8));
    int result = field_2c;
    if (v == 1)
        field_2c = result - 1;
    return result;
}

MATCH_FUNC(0x4A6AC0)
void C_cluster_4A6990::M_4A6AC0(S4A6Child* obj, float a2, int a3)
{
    if (obj) {
        ReleaseEntry_4A6DD0();
        obj->field_28++;
        entry_10 = obj;
        entryId_14 = obj->field_08;
        step_18 = 1;
        state_1c = 2;
        range_20 = a2;
        field_24 = a3;
        field_2c = 10;
    }
}

MATCH_FUNC(0x4A6B10)
void C_cluster_4A6990::M_4A6B10(S4A6Child* obj)
{
    if (obj) {
        ReleaseEntry_4A6DD0();
        obj->field_28++;
        entry_10 = obj;
        entryId_14 = obj->field_08;
        step_18 = 1;
        state_1c = 3;
    }
}

MATCH_FUNC(0x4A6B50)
void C_cluster_4A6990::M_4A6B50(PTRINT a, int b)
{
    field_04 = (C_cluster_4A6990*)a;
    field_08 = b;
}

MATCH_FUNC(0x4A6B70)
int C_cluster_4A6990::M_4A6B70()
{
    int result = ((T4A6990*)this)->Reset_4A6990();
    state_1c = 6;
    return result;
}

// 0x4A6B90 — set (b==1) or clear the +0x30 mask bit for category a through the
// 0x6221BC table when 0<=a<0x20; then walk the +4 node chain and keep setting
// the bit when a==2.
MATCH_FUNC(0x4A6B90)
void C_cluster_4A6990::SetCategory_4A6B90(int a, int b)
{
    int mode = b;
    int cat = a;
    C_cluster_4A6990* p = this;
    for (;;)
    {
        if (mode == 1)
        {
            if (cat >= 0 && cat < 0x20)
                p->categoryMask_30 |= g_category_bit_masks_6221bc[cat];
        }
        else
        {
            if (cat >= 0 && cat < 0x20)
                p->categoryMask_30 &= ~g_category_bit_masks_6221bc[cat];
        }
        p = p->field_04;
        if (!p || cat != 2)
            break;
        mode = 1;
    }
}

MATCH_FUNC(0x4A6BF0)
void C_cluster_4A6990::Save_4A6BF0(PTRINT fd)
{
    sub_4BEBD0(fd, this, 4);
    sub_4BEBD0(fd, &field_08, 4);
    sub_4BEBD0(fd, &field_0c, 4);
    sub_4BEBD0(fd, &entryId_14, 4);
    sub_4BEBD0(fd, &step_18, 4);
    sub_4BEBD0(fd, &state_1c, 4);
    sub_4BEBD0(fd, &field_20, 4);
    sub_4BEBD0(fd, &field_24, 4);
    sub_4BEBD0(fd, &field_28, 4);
    sub_4BEBD0(fd, &field_2c, 4);
    int v = categoryMask_30;
    sub_4BEBD0(fd, &v, 4);
}

// 0x4A6C90 — load counterpart of 0x4A6BF0, gated on the data version: +0x00
// from 9.44 (else -1); up to 10.24 the old category words go through 0x4A6B90;
// the +0x30 mask itself from 10.25.
MATCH_FUNC(0x4A6C90)
void C_cluster_4A6990::Load_4A6C90(int fd)
{
    int v;
    if (g_save_version_6611fc >= 9.44f)
        sub_4BE980(fd, this, 4);
    else
        *(int*)this = -1;
    sub_4BE980(fd, &field_08, 4);
    sub_4BE980(fd, &field_0c, 4);
    sub_4BE980(fd, &entryId_14, 4);
    sub_4BE980(fd, &step_18, 4);
    if (g_save_version_6611fc <= 10.24f) {
        sub_4BE980(fd, &v, 4);
        SetCategory_4A6B90(0, v);
        if (g_save_version_6611fc >= 10.2f) {
            sub_4BE980(fd, &v, 4);
            SetCategory_4A6B90(1, v);
        }
        SetCategory_4A6B90(1, 0);
    }
    sub_4BE980(fd, &state_1c, 4);
    sub_4BE980(fd, &field_20, 4);
    sub_4BE980(fd, &field_24, 4);
    sub_4BE980(fd, &field_28, 4);
    sub_4BE980(fd, &field_2c, 4);
    if (g_save_version_6611fc >= 10.25f) {
        sub_4BE980(fd, &v, 4);
        categoryMask_30 = v;
    }
}

// 0x4A6DD0 — release the current entry at +0x10: skip when +0x14 is -1 or the
// entry is null, skip while the world list is locked (+0x29), decrement the
// entry's +0x28 refcount and hand it back to the world when it reaches 0.
MATCH_FUNC(0x4A6DD0)
void C_cluster_4A6990::ReleaseEntry_4A6DD0()
{
    if (entryId_14 == -1)
        return;
    if (!entry_10)
        return;
    if (*((char*)((T4A6World *)g_game_6645c4->world_41C) + OFF(RGE_Game_World, 0x29, 49)))
        return;
    entry_10->field_28--;
    if (entry_10->field_28 > 0)
        return;
    (((T4A6World *)g_game_6645c4->world_41C))->RemovePath_5EAD90(entry_10);
    entry_10 = 0;
    entryId_14 = -1;
}

// 0x4A6E30 — tail-call forwarder to the three-global init.
MATCH_FUNC(0x4A6E30)
void sub_4A6E30()
{
    sub_4A6E40();
}

MATCH_FUNC(0x4A6E40)
void Init_4A6E40()
{
    *(volatile float*)&g_zero_vec_66f630 = 0.0f;
    *(volatile float*)&g_zero_vec_y_66f634 = 0.0f;
    *(volatile float*)&g_zero_vec_z_66f638 = 0.0f;
}

// 0x4A6E60 — constructor: empty array (grow step 4), flags from the three
// globals, ring links to itself. The TFlags20 member ctor keeps the first
// +0x20 store the body overwrites.
MATCH_FUNC(0x4A6E60)
TPtList_4A6E60::TPtList_4A6E60(int a1)
    : field_08(a1), count_0c(0), cap_10(0), data_14(0), length_18(0), field_1c(0),
      grow_24(4), field_28(0), indexCount_2c(0), index_30(0)
{
    flags_20.v = 0;
    flags_20.Clr(g_category_bit_masks_6221bc[0]);
    flags_20.Set(g_ptlist_flag_bit1_6221c0);
    flags_20.Set(g_ptlist_flag_bit2_6221c4);
    next_00 = this;
    prev_04 = this;
}

// 0x4A6ED0 — tail-jump thunk to the list clear (callers at 0x4A7BA9/0x4A7C07
// pass a stack TPtList in ecx, the same object they run 0x4A70C0 on).
MATCH_FUNC(0x4A6ED0)
void TPtList_4A6E60::ClearThunk_4A6ED0()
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

// 0x4A7060 — remove the point at index a1, shifting the rest left; 0 when the
// index is out of range.
MATCH_FUNC(0x4A7060)
int TPtList_4A6E60::RemoveAt_4A7060(int a1)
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
// consecutive points (count-1 segments). Matched with y/z as double locals
// (VC6 keeps them on the x87 stack: fld st(0)/fmul st(1), dead pops after
// fsqrt) and the y/z squares summed into a named double before adding x*x.
MATCH_FUNC(0x4A70C0)
void TPtList_4A6E60::ComputeLength_4A70C0()
{
    length_18 = 0.0f;
    for (int i = 0; i < count_0c - 1; i++) {
        Vector3 d;
        d = ((Vector3*)data_14)[i + 1] - ((Vector3*)data_14)[i];
        double y = d.y;
        double z = d.z;
        double sq = z * z + y * y;
        length_18 += (float)sqrt(sq + d.x * d.x);
    }
}

// 0x4A7140 — advance an index a1 one step depending on the +0x20 flag group:
// the g_category_bit_masks_6221bc verdict, then the c0/c4 categories steer the clamp and the flag
// clear/set when a2 is 1; returns the new index (-1 when no bc bit).
// Matched with the unsigned flag tests spelled `> 0` / `<= 0` (test; ja/jbe)
// and the TFlags20 Clr/Set helpers (the original reloads +0x20 and +0x0C).
MATCH_FUNC(0x4A7140)
int TPtList_4A6E60::M_4A7140(int a1, int a2)
{
    if ((flags_20.v & g_category_bit_masks_6221bc[0]) <= 0)
        return -1;
    if ((g_ptlist_flag_bit1_6221c0 & flags_20.v) > 0) {
        if ((g_ptlist_flag_bit2_6221c4 & flags_20.v) > 0) {
            if (a1 + 1 < count_0c)
                return a1 + 1;
            if (a2 == 1)
                flags_20.Clr(g_ptlist_flag_bit2_6221c4);
            return count_0c - 2;
        }
        if (a1 - 1 >= 0)
            return a1 - 1;
        if (a2 == 1)
            flags_20.Set(g_ptlist_flag_bit2_6221c4);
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
int TPtList_4A6E60::FindIndex_4A7240(int a1)
{
    for (int i = 0; i < indexCount_2c; i++)
        if (a1 == index_30[i])
            return 1;
    return 0;
}

// 0x4A7270 — replace the +0x30 index buffer: free the old one, allocate
// count*4 bytes, copy from src, and store the count at +0x2c.
MATCH_FUNC(0x4A7270)
int TPtList_4A6E60::SetIndex_4A7270(int* src, int count)
{
    if (src == 0 || count <= 0)
        return 0;
    if (index_30) {
        free_5F90B0(index_30);
        index_30 = 0;
    }
    int n = count * 4;
    indexCount_2c = 0;
    index_30 = (int*)new_5F8F60(n);
    if (!index_30)
        return 0;
    memcpy(index_30, src, n);
    indexCount_2c = count;
    return 1;
}

// 0x4A72F0 — append every point of this list to other, then copy the length
// (recomputing it on other when this length is not above g_flt_1em7_61d998), the +0x1c
// field and flags, and the secondary index buffer.
MATCH_FUNC(0x4A72F0)
void TPtList_4A6E60::AppendTo_4A72F0(TPtList_4A6E60* other)
{
    if (!other)
        return;
    for (int i = 0; i < count_0c; i++)
        other->Append_4A6FF0(data_14[i]);
    if (length_18 > g_flt_1em7_61d998)
        other->length_18 = length_18;
    else
        other->ComputeLength_4A70C0();
    other->field_1c = field_1c;
    other->flags_20 = flags_20;
    if (indexCount_2c > 0 && index_30)
        other->SetIndex_4A7270(index_30, indexCount_2c);
}

MATCH_FUNC(0x4A7370)
void TPtList_4A6E60::Save_4A7370(int fd)
{
    sub_4BEBD0(fd, &field_08, 4);
    sub_4BEBD0(fd, &count_0c, 4);
    for (int i = 0; i < count_0c; i++)
        sub_4BEBD0(fd, &data_14[i], 12);
    sub_4BEBD0(fd, &length_18, 4);
    sub_4BEBD0(fd, &field_1c, 4);
    TFlags20 f = flags_20;
    sub_4BEBD0(fd, &f, 4);
    sub_4BEBD0(fd, &field_28, 4);
    sub_4BEBD0(fd, &indexCount_2c, 4);
    if (indexCount_2c > 0)
        sub_4BEBD0(fd, index_30, indexCount_2c * 4);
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
    sub_4BE980(fd, &length_18, 4);
    sub_4BE980(fd, &field_1c, 4);
    unsigned int f;
    sub_4BE980(fd, &f, 4);
    flags_20.v = f;
    if (g_save_version_6611fc >= 10.1f)
        sub_4BE980(fd, &field_28, 4);
    else
        field_28 = 1;
    if (g_save_version_6611fc >= 10.15f) {
        int m;
        sub_4BE980(fd, &m, 4);
        if (m > 0) {
            index_30 = (int*)new_5F8F60(m * 4);
            if (index_30) {
                sub_4BE980(fd, index_30, m * 4);
                indexCount_2c = m;
            }
        }
    }
}

// 0x4A7580 — grow the point buffer to exactly a1 elements. Only grows when a1
// exceeds the current cap or the cap is zero (a positive cap >= a1 returns 0);
// copies the old points, frees the old buffer, zero-fills the rest.
// Matched with a function-scope index shared by the copy and tail loops (its
// 0 is the esi zero), a countdown pointer loop for the first clear and one
// guarded success block ending in `return 1` (a single `return 0` exit).
MATCH_FUNC(0x4A7580)
int TPtList_4A6E60::Reserve_4A7580(int a1)
{
    int i = 0;
    if (a1 > 0 && (cap_10 < a1 || cap_10 <= 0)) {
        TPt12* p = (TPt12*)new_5F8F60(a1 * sizeof(TPt12));
        if (p) {
            TPt12* q = p;
            for (int k = a1 - 1; k >= 0; k--) {
                q->x = 0.0f;
                q->y = 0.0f;
                q->z = 0.0f;
                q++;
            }
            if (data_14) {
                for (; i < count_0c; i++)
                    p[i] = data_14[i];
                free_5F90B0(data_14);
            }
            for (; i < a1; i++)
                p[i] = TPt12();
            cap_10 = a1;
            data_14 = p;
            return 1;
        }
    }
    return 0;
}

// 0x4A7690 — clear the list: free the point buffer and the secondary index,
// then zero count/cap/index count/state.
MATCH_FUNC(0x4A7690)
void TPtList_4A6E60::Clear_4A7690()
{
    if (data_14) {
        free_5F90B0(data_14);
        data_14 = 0;
    }
    count_0c = 0;
    cap_10 = 0;
    if (index_30) {
        free_5F90B0(index_30);
        index_30 = 0;
    }
    indexCount_2c = 0;
    field_28 = 0;
}
