#include "C_vt622368.hpp"
#include "C_cluster_4ACA10.hpp"
#include "ui/S4ACB60.hpp"      // player owner-link view (4ACB60)
#include "game/C_global_66451C.hpp"
#include "game/C_cluster_423AC0.hpp"
#include <string.h>

extern "C" void* sub_5F8FF0(unsigned int a1, int a2);   // calloc-style allocator
extern "C" void sub_5F90B0(void* p);                     // free

MATCH_FUNC(0x4ACA10)
void C_vt622368::Set_4ACA10(unsigned short a, unsigned short b)
{
    view_170 = a;
    view_172 = b;
}

// 0x4ACA30 — set the position, clamped to [0, size-1] of the map; ignored
// while the player settings say paused (+0x4 > 0, +0x528) unless forced or
// +0x29 of the owner is set. The 0.0f literal folds onto 0x61C584.
MATCH_FUNC(0x4ACA30)
void C_vt622368::SetPos_4ACA30(float x, float y, int force)
{
    C_cluster_423AC0* s = g_664520->field_1610;
    if (s->field_4 > 0 && s->field_528 != 0 && force == 0 && world_8c->b_29 == 0)
        return;
    field_168 = x;
    field_16c = y;
    if (x < 0.0f)
        field_168 = 0.0f;
    else if (x > (float)(world_8c->map_34->w_08 - 1))
        field_168 = (float)(world_8c->map_34->w_08 - 1);
    if (y < 0.0f)
        field_16c = 0.0f;
    else if (y > (float)(world_8c->map_34->h_0c - 1))
        field_16c = (float)(world_8c->map_34->h_0c - 1);
}

// 0x4ACB40 — +0x158 = owner table +0x7C entry i.
MATCH_FUNC(0x4ACB40)
void C_vt622368::SetTab_4ACB40(unsigned char i)
{
    field_158 = world_8c->tab_7c[i];
}

// 0x4ACB60 — owner link id: +0x158 entry's +0x04, or -1.
MATCH_FUNC(0x4ACB60)
int S4ACB60::Get_4ACB60()
{
    return field_158 != 0 ? field_158->field_4 : -1;
}

// 0x4AED50 — clear one of four dword slots by index (the player +0x50 float[4]).
class S4AED50 {
public:
    char pad_00[20*4];
    int slots[4];                 // self[20...]

    unsigned Clear_4AED50(unsigned a2);
};

MATCH_FUNC(0x4AED50)
unsigned S4AED50::Clear_4AED50(unsigned a2)
{
    unsigned result = a2;
    if (a2 == 0 || a2 == 1 || a2 == 2 || a2 == 3)
        this->slots[a2] = 0;
    return result;
}

// 0x4AEE80 — advance the eased move: past the end (or with no time left)
// snap to the end point and clear the duration; otherwise advance elapsed by
// rate*duration*(3*remaining/duration + 0.5) and place at start + t*delta.
// `k` must be split into two statements or VC6 evaluates rate*duration first.
MATCH_FUNC(0x4AEE80)
void C_vt622368::Step_4AEE80()
{
    if (field_18c > 0.0f) {
        float r;
        if (field_18c * 0.5f < field_190)
            r = field_18c - field_190;
        else
            r = field_190;
        if (r < 0.0f) {
            field_168 = field_17c;
            field_16c = field_180;
            Set_4ACA10((unsigned short)field_168, (unsigned short)field_16c);
            field_18c = 0.0f;
            return;
        }
        float k = r / field_18c;
        k = k * 3.0f + 0.5f;
        field_190 += k * (world_8c->rate_a8 * field_18c);
        float f = field_190 / field_18c;
        float x = f * field_174 + field_184;
        field_168 = x;
        field_16c = f * field_178 + field_188;
        Set_4ACA10((unsigned short)x, (unsigned short)field_16c);
    }
}

#ifdef MATCHED_NATIVE
#define INT3_4AF060() __builtin_trap()
#else
#define INT3_4AF060() __asm int 3
#endif

// 0x4AEF90 — append (a, b), doubling the calloc'd array when full; int3 on
// count > capacity or capacity > 65000.
#pragma intrinsic(memcpy)
MATCH_FUNC(0x4AEF90)
void S4AF060Vec::Add_4AEF90(int a, int b)
{
    if (count_04 >= cap_00) {
        if (count_04 > cap_00)
            INT3_4AF060();
        if (cap_00 > 65000)
            INT3_4AF060();
        S4AF060Pair* p = (S4AF060Pair*)sub_5F8FF0(cap_00 * 2, 8);
        memcpy(p, data_10, cap_00 * 8);
        sub_5F90B0(data_10);
        data_10 = p;
        cap_00 *= 2;
    }
    data_10[count_04].a = a;
    data_10[count_04].b = b;
    count_04++;
    total_08++;
}
#pragma function(memcpy)

// 0x4AF020 — clear; when flagged, also shrink back to 8 entries.
MATCH_FUNC(0x4AF020)
void S4AF060Vec::Reset_4AF020()
{
    count_04 = 0;
    total_08 = 0;
    if (dirty_0c) {
        sub_5F90B0(data_10);
        cap_00 = 8;
        data_10 = (S4AF060Pair*)sub_5F8FF0(8, 8);
        dirty_0c = 0;
    }
}

// 0x4AF060 — constructor body: n entries (int3 when n < 100).
MATCH_FUNC(0x4AF060)
S4AF060Vec* S4AF060Vec::Init_4AF060(int n)
{
    if (n < 100)
        INT3_4AF060();
    data_10 = (S4AF060Pair*)sub_5F8FF0(n, 8);
    cap_00 = n;
    count_04 = 0;
    total_08 = 0;
    dirty_0c = 0;
    return this;
}

// 0x4AF0A0 — return the dword at +0x10 through the helper, or zero.
// Slot accessors 0x4AF0A0/0x4AF0B0/0x4AF0D0 read the S4AF060Vec layout
// (+0x04 count, +0x08 total, +0x10 data); 0x4AF0A0 frees data_10.
extern int __cdecl sub_5F90B0(int a1);
class S4AF0A0 {
public:
    char pad_00[0x10];
    int field_10;

    int M_4AF0A0();
};
#pragma optimize("s", on)
MATCH_FUNC(0x4AF0A0)
int S4AF0A0::M_4AF0A0()
{
    int result = field_10;
    if (result)
        result = sub_5F90B0(result);
    return result;
}
#pragma optimize("", on)

// sub_4AF0B0 (VA 0x4AF0B0) - member: writes field_10 and field_4 into the
// two out pointers.
class S4AF0B0 {
public:
    char pad_00[4];
    int field_4;
    char pad_08[0x10 - 0x08];
    int field_10;
    void M_4AF0B0(int* a, int* b);
};

MATCH_FUNC(0x4AF0B0)
void S4AF0B0::M_4AF0B0(int* a, int* b)
{
    *a = field_10;
    *b = field_4;
}

class S4AF0D0 {
public:
    char pad_00[8];
    int field_8;
    int Take_4AF0D0();
};
MATCH_FUNC(0x4AF0D0)
int S4AF0D0::Take_4AF0D0()
{
    int v = *(int*)((char*)this + 8);
    *(int*)((char*)this + 8) = 0;
    return v;
}
