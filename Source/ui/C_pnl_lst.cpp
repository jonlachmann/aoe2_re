#include "C_pnl_lst.hpp"
#include "C_cluster_4BAE20.hpp"
#include "C_cluster_4AF360.hpp"

extern "C" int __stdcall sub_4BCF50(int v);
extern int (__stdcall *g_61C3C8)();

// C_vt622744 — the 0x622744 panel object whose rows are rewritten by the
// 0x4F4Dxx loader. It shares the row geometry offsets with C_pnl_lst but keeps
// a different +0x100/+0x168 layout (pointer and dword).
class S4BBA00 {
public:
    void M_4BBA40(int v);
    void M_4BBA80(int a1, int a2);
};
class S4B8C30 {
public:
    void Set_4B8C30(int a, int b, int c, int d, int e);
};
class S4BD5A0 {
public:
    int M_4BD5A0();
};
class S4BD490 {
public:
    int M_4BD490();
};
class S4BD5E0 {
public:
    void M_4BD5E0();
};

class C_vt622744 {
public:
    virtual void slot_000();
    virtual void slot_001();
    virtual void slot_002();
    virtual void slot_003();
    virtual void slot_004();
    virtual void slot_005();
    virtual void slot_006();
    virtual void slot_007();
    virtual void slot_008(int a1);

    char pad_04[0xf8 - 4];
    void* field_f8;               // +0xF8 child list
    void* field_fc;               // +0xFC table owner
    void* field_100;              // +0x100 row-owner pointer
    void* field_104;              // +0x104 shape owner
    int field_108;                // +0x108
    char pad_10c[0x13c - 0x10c];
    unsigned char field_13c;      // +0x13C
    char pad_13d[0x140 - 0x13d];
    int field_140;                // +0x140
    int field_144;                // +0x144
    void* field_148;              // +0x148
    char pad_14c[0x158 - 0x14c];
    int field_158;                // +0x158
    int field_15c;                // +0x15C
    char pad_160[0x168 - 0x160];
    int field_168;                // +0x168

    void M_4B1AE0(int v);
    void M_4B1AB0(int a1, int a2);
    void M_4B1B10(int v);
    void M_4B1E00(int a1, int a2, int a3, int a4, int a5, int a6);
    void M_4B1B40(int v);
    void M_4B1E60(int v);
    int M_4B2910(int a1, int a2);
    int M_4B2940(int a1, int a2);
    void M_4B2810(int v);
    void M_4B2AD0();
    int M_4B2A90();
    int M_4B2A50();
};

MATCH_FUNC(0x4B1AE0)
void C_vt622744::M_4B1AE0(int v)
{
    field_168 = v;
    if (field_f8 != 0)
    {
        if (field_148 == 0)
            ((S4BBA00*)field_f8)->M_4BBA40(v);
    }
}

MATCH_FUNC(0x4B1AB0)
void C_vt622744::M_4B1AB0(int a1, int a2)
{
    field_158 = a1;
    field_15c = a2;
    if (field_f8 != 0)
        ((S4BBA00*)field_f8)->M_4BBA80(a1, a2);
}

MATCH_FUNC(0x4B1E00)
void C_vt622744::M_4B1E00(int a1, int a2, int a3, int a4, int a5, int a6)
{
    if (field_fc != 0)
    {
        if (a1 != 0)
            ((C_cluster_4AF360*)field_fc)->M_4AF4D0(0, a1, a2);
        else
            ((C_cluster_4AF360*)field_fc)->M_4AF4D0(0, 0, -1);
    }
    if (field_104 != 0)
        ((S4B8C30*)field_104)->Set_4B8C30(a1, a3, a4, a5, a6);
}

MATCH_FUNC(0x4B1B10)
void C_vt622744::M_4B1B10(int v)
{
    field_140 = v;
    if (field_f8 != 0)
    {
        int saved = field_108;
        field_108 = 0;
        M_4B1E60(saved);
    }
}

MATCH_FUNC(0x4B1B40)
void C_vt622744::M_4B1B40(int v)
{
    field_144 = v;
    if (field_f8 != 0)
    {
        ((C_pnl_lst*)field_f8)->M_4BBBD0(v, field_13c);
        slot_008(1);
    }
}

MATCH_FUNC(0x4B2910)
int C_vt622744::M_4B2910(int a1, int a2)
{
    if (field_100 != 0)
        ((C_cluster_4BAE20*)field_100)->M_4BCF90(a1, a2, 0);
    else
        return 0;
}

// 0x4B2940 — forward the pair to the +0x100 owner's 0x4BCFE0 row-capture path,
// or 0 when no owner is attached.
MATCH_FUNC(0x4B2940)
int C_vt622744::M_4B2940(int a1, int a2)
{
    if (field_100 != 0)
        return ((C_cluster_4BAE20*)field_100)->M_4BCFE0(a1, a2);
    return 0;
}

// 0x4B2810 — store the row base word at +0x10C, then when the +0x100 owner is
// present reset its +0x104 word via 0x4BCEB0 and, if the +0xF8 node chain
// exists, dispatch owner slot +0x11C with the row: its returned pointer goes to
// the chain object's +0xFC slot together with 0.
MATCH_FUNC(0x4B2810)
void C_vt622744::M_4B2810(int v)
{
    *(short*)((char*)this + 0x10c) = (short)v;
    if (field_100 != 0)
    {
        ((C_pnl_lst*)field_100)->M_4BCEB0((short)v);
        if (field_f8 != 0)
            ((C_pnl_lst*)field_f8)->slot_063(
                (int)((C_pnl_lst*)field_100)->slot_071(v), 0);
    }
}

// 0x4B2AD0 — clear through the +0x100 owner's slot +0x120, then re-seat the row
// base with 0x4B2810(0).
MATCH_FUNC(0x4B2AD0)
void C_vt622744::M_4B2AD0()
{
    if (field_100 != 0)
        ((S4BD5E0*)field_100)->M_4BD5E0();
    M_4B2810(0);
}

MATCH_FUNC(0x4B2A90)
int C_vt622744::M_4B2A90()
{
    return field_100 ? ((S4BD5A0*)field_100)->M_4BD5A0() : 0;
}

MATCH_FUNC(0x4B2A50)
int C_vt622744::M_4B2A50()
{
    return field_100 ? ((S4BD490*)field_100)->M_4BD490() : 0;
}

MATCH_FUNC(0x4B6840)
int C_pnl_lst::M_4B6840(int v)
{
    return sub_4BCF50(v) >= 0;
}

// 0x4BCE60 — sign-extended read of the +0x104 row word.
MATCH_FUNC(0x4BCE60)
int C_pnl_lst::M_4BCE60()
{
    return field_104;
}

MATCH_FUNC(0x4BCEB0)
void C_pnl_lst::M_4BCEB0(short v)
{
    field_104 = v;
    Other_4BBD30(1);
}

// 0x4BAE20 — panel-list slot +0xF4: drive slot +0x120, then either re-add the
// +0x662BE0 registration when +0x150 is clear or re-add each element of an
// incoming array for the short count.
MATCH_FUNC(0x4BAE20)
void C_pnl_lst::M_4BAE20(int* a1, short a2)
{
    slot_072();
    if (a2 == 0)
    {
        if (field_150 != 0)
            Other_4BCF90(0x662be0, 0, 0);
        return;
    }
    if (a2 <= 0)
        return;
    while (a2 > 0)
    {
        Other_4BCF90(*a1, 0, 0);
        a1++;
        a2--;
    }
}

// 0x4B5A10 — set the +0x19C display mode from the seven-case argument, forward
// all seven arguments to 0x4BBC20, then activate +0x198 once with 0x4BBD30.
MATCH_FUNC(0x4B5A10)
void C_pnl_lst::M_4B5A10(int a1, int a2, int a3, int a4, int a5, int a6, int a7)
{
    switch (a1)
    {
    case 1:
    case 2:
    case 5:
        field_19c = 1;
        break;
    case 3:
    case 6:
        field_19c = 2;
        break;
    case 4:
    case 7:
        field_19c = 3;
        break;
    default:
        field_19c = 1;
        break;
    }
    M_4BBC20(a1, a2, a3, a4, a5, a6, a7);
    if (field_198 == 0)
    {
        field_198 = 1;
        Other_4BBD30(1);
    }
}

// 0x4B3760 — seven-argument display configuration: store +0x154 and the six
// +0x158..+0x15D bytes, map the first argument to +0x160 (1/2/5 -> 1,
// 3/6 -> 2, 4/7 -> 3, otherwise 0 — the 0x4B3808 table groups a1-1 values
// 0/1/4 -> 1, 2/5 -> 2 and 3/6 -> 3), propagate the four +0x0C..+0x18 values
// through slot +0x0C, then notify through slot +0x20 with 1.
MATCH_FUNC(0x4B3760)
void C_pnl_lst::M_4B3760(int a1, unsigned char a2, unsigned char a3, unsigned char a4,
                         unsigned char a5, unsigned char a6, unsigned char a7)
{
    field_154 = a1;
    field_158 = a2;
    field_159 = a3;
    field_15a = a4;
    field_15b = a5;
    field_15c = a6;
    field_15d = a7;
    switch (a1 - 1)
    {
    case 0:
    case 1:
    case 4:
        field_160 = 1;
        break;
    case 2:
    case 5:
        field_160 = 2;
        break;
    case 3:
    case 6:
        field_160 = 3;
        break;
    default:
        field_160 = 0;
        break;
    }
    slot_003(field_c, field_10, field_14, field_18);
    slot_008(1);
}

// 0x4B5AB0 — tick gate: run the 0x4A1160 update, return 0 when both +0x1B4/
// +0x1B8 are clear or the unsigned elapsed time since +0x1AC is still below
// the +0x1B0 interval; on expiry record the current tick, then when +0x1B4 is
// set re-sync +0x104 from the +0x100 word and dispatch the 3-arg slot 3 call,
// otherwise re-sync from the +0x102 word and dispatch slot 2.
MATCH_FUNC(0x4B5AB0)
int C_pnl_lst::M_4B5AB0()
{
    Hook_4A1160();
    if (field_1b4 == 0 && field_1b8 == 0)
        return 0;
    unsigned int now = (unsigned int)g_61C3C8();
    if ((now - (unsigned int)field_1ac) < (unsigned int)field_1b0)
        return 0;
    field_1ac = (int)now;
    if (field_1b4 != 0)
    {
        short v = field_100;
        if (field_104 != v)
            Hook_4B60B0(1, v, 1);
        Hook_4B60B0(3, 0, 1);
    }
    else
    {
        short v = field_102;
        if (field_104 != v)
            Hook_4B60B0(1, v, 1);
        Hook_4B60B0(2, 0, 1);
    }
    return 0;
}

// 0x4B5690 — flush the +0x1C0 subobject through 0x4BA5C0, clamp both captured
// +0x100/+0x104 shorts against +0xFC-1, store the clamped +0x104, dispatch the
// short-argument 0x4BBF20 setter with the original +0x100 word, then notify
// slot +0x20 with 1.
MATCH_FUNC(0x4B5690)
void C_pnl_lst::M_4B5690()
{
    short old100 = field_100;
    short old104 = field_104;
    Hook_4BA5C0(field_1c0, 0);
    short lim = field_fc;
    if (old104 >= lim)
        old104 = lim - 1;
    field_104 = old104;
    if (old100 >= lim)
        field_100 = lim - 1;
    M_4BBF20(1, old100, 1);
    slot_008(1);
}

// 0x4BA390 — fill a four-int temporary with the seventh argument (a loop:
// the unrolled stores schedule differently), then forward to the thiscall
// 0x4BA250 with the temporary in place of a7 and a8..a17 unchanged.
MATCH_FUNC(0x4BA390)
void C_pnl_lst::M_4BA390(int a1, int a2, int a3, int a4, int a5, int a6, int a7,
                         int a8, int a9, int a10, int a11, int a12, int a13,
                         int a14, int a15, int a16, int a17)
{
    int tmp[4];
    for (int i = 0; i < 4; i++)
        tmp[i] = a7;
    Hook_4BA250(a1, a2, a3, a4, a5, a6, tmp, a8, a9, a10, a11, a12, a13,
                a14, a15, a16, a17);
}

// 0x4BBF20 — switch on the low byte of the first argument to adjust the
// +0x100 word (adding/assigning the second short for 0/1, stepping it for 2/3,
// applying the +0xFE-derived deltas for 4/5, zeroing for 6 and clamping to
// +0xFC-1 for 7), then re-sync through 0x4BBD30(a3) and notify slot +0x20.
// The body is followed by the VC6 `lea ecx,[ecx]` (8D 49 00) jump-table
// alignment pad and the 8-entry table at 0x4BBFBC, as in the original.
MATCH_FUNC(0x4BBF20)
void C_pnl_lst::M_4BBF20(int a1, short a2, int a3)
{
    switch (a1 & 0xff)
    {
    case 0:
        field_100 += a2;
        break;
    case 1:
        field_100 = a2;
        break;
    case 2:
        field_100++;
        break;
    case 3:
        field_100--;
        break;
    case 4:
        field_100 += field_fe - 1;
        break;
    case 5:
        field_100 += 1 - field_fe;
        break;
    case 6:
        field_100 = 0;
        break;
    case 7:
        field_100 = field_fc - 1;
        break;
    }
    Other_4BBD30(a3);
    slot_008(1);
}

// 0x4BBBD0 — store the +0x16C value, derive the +0x188 bevel flag, store the
// +0x170 byte and ask the +0x20 slot to redraw.
MATCH_FUNC(0x4BBBD0)
void C_pnl_lst::M_4BBBD0(int a1, unsigned char a2)
{
    field_16c = a1;
    if (a1)
        field_188 = 1;
    else
        field_188 = 0;
    field_170 = a2;
    slot_008(1);
}

// 0x4BA190 — the sixteen-argument sibling of 0x4BA250: same 0x4A0460 seed and
// field stores, then the +0xFC slot with (a16,0) instead of the +0xF4 slot,
// zero arguments for 0x4BB9E0, and 0x4BBAE0(a10,-1).
MATCH_FUNC(0x4BA190)
int C_pnl_lst::M_4BA190(int a1, int a2, int a3, int a4, int a5, int a6, int* a7,
                        int a8, int a9, int a10, int a11, int a12, int a13,
                        int a14, int a15, int a16)
{
    M_4A0460(a1, a2, a3, a4, a5, a6, 0);
    field_164 = a11;
    field_168 = (unsigned char)a12;
    field_16c = a13;
    field_170 = (unsigned char)a14;
    field_150 = (short)a15;
    if (a13 != 0)
        field_188 = 1;
    slot_063(a16, 0);
    M_4BB990(a7, a8, a9);
    M_4BB9E0(0, 0);
    M_4BBAE0(a10, -1);
    return 1;
}

// 0x4BA250 — seventeen-argument sibling: the +0x4A0460 seed/store block, the
// +0xF4 slot with (a16,a17), 0x4BB990(a7,a8,a9), 0x4BB9E0(3,1) and
// 0x4BBAE0(a10,-1); returns 1 (the caller 0x4BA390 ignores it).
MATCH_FUNC(0x4BA250)
int C_pnl_lst::Hook_4BA250(int a1, int a2, int a3, int a4, int a5, int a6,
                          int* a7, int a8, int a9, int a10, int a11, int a12,
                          int a13, int a14, int a15, int a16, int a17)
{
    M_4A0460(a1, a2, a3, a4, a5, a6, 0);
    field_164 = a11;
    field_168 = (unsigned char)a12;
    field_16c = a13;
    field_170 = (unsigned char)a14;
    field_150 = (short)a15;
    if (a13 != 0)
        field_188 = 1;
    slot_061(a16, a17);
    M_4BB990(a7, a8, a9);
    M_4BB9E0(3, 1);
    M_4BBAE0(a10, -1);
    return 1;
}

// 0x51E7F0's 0x1C entry object: the ctor (0x51E7F0) takes (char*, int), the
// accessor (matched 0x51EB90) fills four outputs from the +0x10 entry array at
// index 0, and the destructor (matched 0x51EAE0) releases the +0x0C/+0x08
// buffers.
class T51E7F0Entry {
public:
    int field_0;                  // +0x00 release mode
    int field_4;                  // +0x04 transfer argument
    void* field_8;                // +0x08 owned buffer
    void* field_c;                // +0x0C conditional buffer
    void* field_10;               // +0x10 entry array
    unsigned char field_14;       // +0x14 valid flag
    char pad_15[0x18 - 0x15];
    int field_18;                 // +0x18 count
    T51E7F0Entry(char* a1, int a2);
    bool M_51EB90(int* a1, int* a2, int* a3, int* a4, int index);
    void M_51EAE0();
};

extern void __cdecl sub_5F90B0(int a1);

class C_cluster_4B8B20 {
public:
    void M_4B8C10(int a1, int a2);
};
class C_TRIBE_Screen_Options {
public:
    void M_4A0630(int a1, int a2, int a3, int a4);
};
class T4BBDSlot {
public:
    virtual void Vt_00();
    virtual void Vt_01();
    virtual void Vt_02();
    virtual void Vt_03();
    virtual void Vt_04();
    virtual int Vt_05(int a1);   // slot +0x14
};
extern void* __cdecl sub_5F8F60(unsigned int a1);

// 0x4BBAE0 — rebuild the +0x15C entry object. Release the current pointer
// (0x51EAE0 then 0x5F90B0) and zero +0x15C/+0x160/+0x162 when present. Then,
// when a2 is not -1 or a1 is a non-empty string, allocate a 0x1C entry via
// 0x5F8F60, construct it (0x51E7F0(a1,a2)), store it at +0x15C, and fill the
// entry's index-0 rectangle through the matched 0x51EB90 accessor into a
// rect local; +0x160 becomes (l - t + 1) and +0x162 (r - b + 1), the
// accessor writing (t, b, l, r). The four outputs are one 16-byte local
// (struct/array): four separate ints shrink the frame to 0xC and park one of
// them in the dead a2 arg slot, where the original keeps the new'd temp.
// (A batched run once "matched" with separate ints in order c,d,b,a: VC6's cl
// carries state across TUs in one invocation, so re-check single TUs.)
struct R4BBAE0 { int l, t, r, b; };
// NOTE: +0x15C is written here as a pointer while 0x4B3760 writes a byte at the
// same offset; the two proofs conflict and +0x15C is accessed by raw offset.
MATCH_FUNC(0x4BBAE0)
void C_pnl_lst::M_4BBAE0(int a1, int a2)
{
    T51E7F0Entry* old = *(T51E7F0Entry**)((char*)this + 0x15c);
    if (old != 0)
    {
        old->M_51EAE0();
        sub_5F90B0((int)old);
        *(void**)((char*)this + 0x15c) = 0;
        *(short*)((char*)this + 0x160) = 0;
        *(short*)((char*)this + 0x162) = 0;
    }
    if (a2 != -1 || (a1 != 0 && *(char*)a1 != 0))
    {
        R4BBAE0 rc;
        T51E7F0Entry* entry = new T51E7F0Entry((char*)a1, a2);
        *(void**)((char*)this + 0x15c) = entry;
        entry->M_51EB90(&rc.t, &rc.b, &rc.l, &rc.r, 0);
        *(short*)((char*)this + 0x160) = (short)(rc.l - rc.t + 1);
        *(short*)((char*)this + 0x162) = (short)(rc.r - rc.b + 1);
    }
}

// 0x4BBD30 — recompute the +0xFE row height and the +0x100/+0x102/+0x104
// visible window from +0x11C, then update the list child at +0x148. The divisor
// is (+0x11C + 2), enlarged by 2*(+0x19C) - 1 when the +0x19C mode is set; when
// +0x11C is zero the height is forced to 1. The height divides
// (+0x18 - 2*+0x198). Clamp height to >=1; clamp +0x100 to <= +0xFC-1, then to
// <= +0xFC - height, then >=0. Set +0x102 = +0x100 + height - 1, clamp to
// [0, +0xFC-1]; clamp +0x104 to [0, +0xFC-1]. With a +0x148 child and v nonzero,
// run 0x4B8C10(child, v6-v7+1, v10). When +0x14C is set: if +0xFC <= +0xFE and
// +0x184 is already set, run 0x4A0630(this,+0xC,+0x10,+0x17C,+0x18) and clear
// +0x184, then when +0x6C is set dispatch child slot +0x14 with 0. If +0xFC >
// +0xFE and +0x184 is clear, run 0x4A0630(this,+0xC,+0x10,+0x17C-+0x180,+0x18),
// set +0x184, and when +0x6C is set dispatch child slot +0x14 with 1. Every exit
// stores +0x14 into +0x154 and returns it. Matching needs: the +0x19C split as
// two full divisions (if/else, not a pre-adjusted divisor), the +0xFC > +0xFE
// branch first, and +0x148 re-read at every use (no cached child local).
MATCH_FUNC(0x4BBD30)
int C_pnl_lst::Other_4BBD30(int v)
{
#define S16(o) (*(short*)((char*)this + o))
#define I32(o) (*(int*)((char*)this + o))
    int v3 = I32(0x11c);
    int v4 = v3 + 2;
    I32(0x158) = v4;
    if (v3 == 0)
        S16(0xfe) = 1;
    else
    {
        int v5 = I32(0x19c);
        if (v5 == 0)
            S16(0xfe) = (short)((I32(0x18) - 2 * I32(0x198)) / v4);
        else
            S16(0xfe) = (short)((I32(0x18) - 2 * I32(0x198)) / (v4 + 2 * v5 - 1));
    }
    if (S16(0xfe) < 1)
        S16(0xfe) = 1;
    short v6 = S16(0xfc);
    if (S16(0x100) >= v6)
        S16(0x100) = v6 - 1;
    short v7 = S16(0xfe);
    if (v6 - S16(0x100) < v7)
        S16(0x100) = v6 - v7;
    if (S16(0x100) < 0)
        S16(0x100) = 0;
    short v10 = S16(0x100);
    S16(0x102) = v10 + v7 - 1;
    if (S16(0x102) < 0)
        S16(0x102) = 0;
    if (S16(0x102) >= v6)
        S16(0x102) = v6 - 1;
    if (S16(0x104) < 0)
        S16(0x104) = 0;
    if (S16(0x104) >= v6)
        S16(0x104) = v6 - 1;
    if (I32(0x148))
    {
        if (v != 0)
            ((C_cluster_4B8B20*)I32(0x148))->M_4B8C10(v6 - v7 + 1, v10);
        if (I32(0x14c))
        {
            if (S16(0xfc) > S16(0xfe))
            {
                if (!I32(0x184))
                {
                    ((C_TRIBE_Screen_Options*)this)->M_4A0630(I32(0xc), I32(0x10), I32(0x17c) - I32(0x180), I32(0x18));
                    I32(0x184) = 1;
                    if (I32(0x6c))
                        ((T4BBDSlot*)I32(0x148))->Vt_05(1);
                }
            }
            else if (I32(0x184))
            {
                ((C_TRIBE_Screen_Options*)this)->M_4A0630(I32(0xc), I32(0x10), I32(0x17c), I32(0x18));
                I32(0x184) = 0;
                if (I32(0x6c))
                    ((T4BBDSlot*)I32(0x148))->Vt_05(0);
            }
        }
    }
    I32(0x154) = I32(0x14);
    return I32(0x154);
}
#undef S16
#undef I32

// 0x4B5BA0 — key/grid hit forwarding. When the +0x1A8 gate is zero return 0.
// Otherwise dispatch slot +0xCC (slot_051) with the first two stack arguments
// and return its zero unchanged on failure. On success compute the row through
// 0x4B5DD0(a2,a3) and, when the result is within the +0x100..+0x102 visible
// window, forward the same arguments to 0x4B5E30(a2,a3). Always return 1 on
// that path. The signature keeps its original four stack arguments so the tail
// is `ret 0x10`; the final two are unused.
MATCH_FUNC(0x4B5BA0)
int C_pnl_lst::M_4B5BA0(int a2, int a3, int a4, int a5)
{
    if (field_1a8 == 0)
        return 0;
    int result = slot_051(a2, a3);
    if (result == 0)
        return result;
    __int16 v7 = M_4B5DD0(a2, a3);
    if (v7 >= field_100 && v7 <= field_102)
        M_4B5E30(a2, a3);
    return 1;
}

// 0x4B5C10 — clear the object's transient state through the method at 0x4A1C70,
// then forward the first two of its four stack arguments to the row helper
// 0x4B5E30(a2,a3) and return 1. The two trailing arguments are unused but kept
// so the tail remains `ret 0x10`.
MATCH_FUNC(0x4B5C10)
int C_pnl_lst::M_4B5C10(int a2, int a3, int a4, int a5)
{
    M_4A1C70();
    M_4B5E30(a2, a3);
    return 1;
}

// 0x4B5B60 — classify the high word of the second stack argument: a negative
// halfword forwards mode 2 to 0x4BBF20(2,0,1), a positive halfword forwards
// mode 3, and a zero halfword returns 0. Both nonzero paths return 1. The method
// keeps its three stack arguments (ret 0xC) and leaves ecx as this for the
// nested thiscall.
MATCH_FUNC(0x4B5B60)
int C_pnl_lst::M_4B5B60(int a1, int a2, int a3)
{
    __int16 hi = (__int16)((unsigned)a2 >> 16);
    if (hi < 0)
    {
        M_4BBF20(2, 0, 1);
        return 1;
    }
    if (hi > 0)
    {
        M_4BBF20(3, 0, 1);
        return 1;
    }
    return 0;
}

// 0x4B5DD0 — compute the visible row from the third stack argument. The stride
// at +0x158 is enlarged by 2*(+0x19C)-1 when the +0x19C mode is set; the
// quotient of (a3 - +0x198 - +0x10 - +0x19C) by that stride is added to the
// +0x100 short row base. The +0x11C slot (slot_071) is then dispatched with the
// row and its returned pointer's first byte tested: nonzero returns the row,
// otherwise -1. Eight stack bytes are released (`ret 8`).
MATCH_FUNC(0x4B5DD0)
__int16 C_pnl_lst::M_4B5DD0(int a2, int a3)
{
    int v3 = *(int*)((char*)this + 0x19c);
    int v4;
    if (v3 == 0)
        v4 = *(int*)((char*)this + 0x158);
    else
        v4 = *(int*)((char*)this + 0x158) + 2 * v3 - 1;
    int v5 = *(short*)((char*)this + 0x100)
        + (a3 - *(int*)((char*)this + 0x198) - *(int*)((char*)this + 0x10) - v3) / v4;
    if (*(unsigned char*)slot_071(v5) == 0)
        return -1;
    return (__int16)v5;
}

// 0x4B5E30 — re-run the row helper 0x4B5DD0(a2,a3) and, when the result is not
// -1, forward 0x4B60B0(1, result, 1) and return its value; on the -1 path return
// the row result unchanged. Releases eight stack bytes (`ret 8`).
MATCH_FUNC(0x4B5E30)
__int16 C_pnl_lst::M_4B5E30(int a2, int a3)
{
    __int16 result = M_4B5DD0(a2, a3);
    if (result != -1)
        result = Hook_4B60B0(1, result, 1);
    return result;
}

// The +0x40 owner/notify target of a list: slot +0xC4 takes (list, 1, row, 0).
class T4B60B0Owner {
public:
    virtual void Vt_00(); virtual void Vt_01(); virtual void Vt_02(); virtual void Vt_03();
    virtual void Vt_04(); virtual void Vt_05(); virtual void Vt_06(); virtual void Vt_07();
    virtual void Vt_08(); virtual void Vt_09(); virtual void Vt_10(); virtual void Vt_11();
    virtual void Vt_12(); virtual void Vt_13(); virtual void Vt_14(); virtual void Vt_15();
    virtual void Vt_16(); virtual void Vt_17(); virtual void Vt_18(); virtual void Vt_19();
    virtual void Vt_20(); virtual void Vt_21(); virtual void Vt_22(); virtual void Vt_23();
    virtual void Vt_24(); virtual void Vt_25(); virtual void Vt_26(); virtual void Vt_27();
    virtual void Vt_28(); virtual void Vt_29(); virtual void Vt_30(); virtual void Vt_31();
    virtual void Vt_32(); virtual void Vt_33(); virtual void Vt_34(); virtual void Vt_35();
    virtual void Vt_36(); virtual void Vt_37(); virtual void Vt_38(); virtual void Vt_39();
    virtual void Vt_40(); virtual void Vt_41(); virtual void Vt_42(); virtual void Vt_43();
    virtual void Vt_44(); virtual void Vt_45(); virtual void Vt_46(); virtual void Vt_47();
    virtual void Vt_48();
    virtual __int16 Vt_49(C_pnl_lst* from, int a2, int row, int a4);  // +0xC4
};

// 0x4B60B0 — move the selected row (+0x104) by the low byte of a1: 1 = set to
// a2 (clamped to 0..+0xFC-1, scrolling the +0x100/+0x102 window into view),
// 2/3 = next/previous row, 4/5 = page down/up, 6/7 = home/end. The scroll
// itself goes through 0x4BBF20 with the same codes; then slot +0x20(1) and,
// when the row changed and is valid, the +0x40 owner's slot +0xC4, whose eax is
// returned on that path; otherwise the new row (`ret 0xc`). Matched with the
// 4/5 store duplicated in both arms and +0x40 read in the condition, not hoisted.
#define Owner40() (*(T4B60B0Owner**)((char*)this + 0x40))
MATCH_FUNC(0x4B60B0)
__int16 C_pnl_lst::Hook_4B60B0(int a1, short a2, int a3)
{
    short old = field_104;
    switch (a1 & 0xff)
    {
    case 1:
        field_104 = a2;
        if (a2 < 0)
            field_104 = 0;
        else if (a2 > field_fc - 1)
            field_104 = field_fc - 1;
        if (field_104 < field_100)
            M_4BBF20(1, field_104, a3);
        else if (field_104 > field_102)
            M_4BBF20(0, field_104 - field_102, a3);
        break;
    case 2:
        if (field_104 < field_100 || field_104 > field_102)
            field_104 = field_102;
        if (field_104 < field_102)
            field_104++;
        else if (field_104 < field_fc - 1) {
            field_104++;
            M_4BBF20(2, 0, a3);
        }
        break;
    case 3:
        if (field_104 < field_100 || field_104 > field_102)
            field_104 = field_100;
        if (field_104 > field_100)
            field_104--;
        else if (field_104 > 0) {
            field_104--;
            M_4BBF20(3, 0, a3);
        }
        break;
    case 4:
        if (field_104 < field_100 || field_104 > field_102)
            field_104 = field_102;
        if (field_104 == field_102) {
            M_4BBF20(4, 0, a3);
            field_104 = field_102;
        } else
            field_104 = field_102;
        break;
    case 5:
        if (field_104 < field_100 || field_104 > field_102)
            field_104 = field_100;
        if (field_104 == field_100) {
            M_4BBF20(5, 0, a3);
            field_104 = field_100;
        } else
            field_104 = field_100;
        break;
    case 6:
        M_4BBF20(6, 0, a3);
        field_104 = field_100;
        break;
    case 7:
        M_4BBF20(7, 0, a3);
        field_104 = field_102;
        break;
    }
    slot_008(1);
    short cur = field_104;
    if (cur != old && Owner40() && cur > -1 && cur < field_fc)
        return Owner40()->Vt_49(this, 1, cur, 0);
    return cur;
}
#undef Owner40

// 0x4A1D50 — inclusive rectangle containment test. The third stack argument is
// the rect/box pointer holding left/right at +0/+8 and top/bottom at +4/+0xC.
// Returns 1 when x is between the first pair and y between the second; each
// comparison short-circuits to 0 on failure. Three stack arguments keep the
// tail `ret 0xC`.
MATCH_FUNC(0x4A1D50)
int __stdcall sub_4A1D50(int a1, int a2, int* a3)
{
    return a1 >= a3[0] && a1 <= a3[2] && a2 >= a3[1] && a2 <= a3[3];
}

// 0x4D6A50 — text setter: run 0x4BA5C0 with the incoming string and a zero
// index, then clear the +0x1B0 interval, +0x1AC stamp and +0x1A8 gate in that
// descending order and return 0x4BA5C0's result. One stack argument (`ret 4`).
MATCH_FUNC(0x4D6A50)
int C_pnl_lst::M_4D6A50(int a1)
{
    int result = Hook_4BA5C0(a1, 0);
    field_1b0 = 0;
    field_1ac = 0;
    field_1a8 = 0;
    return result;
}

// 0x4BCF50 — find the +0xF8 node whose dword key at +8 equals a2. Each miss
// advances through the +0x24 next link and increments the running index; a null
// link returns -1. A hit stores the index into the +0x104 word via 0x4BCEB0 and
// returns the index. One stack argument (`ret 4`). The natural node walk
// (`for (n = head; n; n = n->next, i++) if (hit) ...`) matches; the earlier
// guard-loop + post-test shape hoisted a2 into edi.
MATCH_FUNC(0x4BCF50)
int C_pnl_lst::M_4BCF50(int a2)
{
    int i = 0;
    for (int n = field_f8; n; n = *(int*)(n + 0x24), i++)
    {
        if (*(int*)(n + 8) == a2)
        {
            M_4BCEB0((short)i);
            return i;
        }
    }
    return -1;
}
