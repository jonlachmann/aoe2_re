#include "C_cluster_522D20.hpp"

extern void* __cdecl sub_5F8F80(int size);
extern void* __cdecl sub_5F8FF0(unsigned int a1, int a2);
extern void __cdecl Free_5F90B0(void* p);

// 0x522D20 — grow capacity when full, then record size, allocation and totals.
MATCH_FUNC(0x522D20)
void C_cluster_522D20::M_522D20(int a1)
{
    if (field_8 == field_c)
        this->Hook_5DC590(field_8 + 4);
    int idx = field_8;
    int* sizes = field_4;
    field_8 = idx + 1;
    int size = field_28 * a1;
    sizes[idx] = a1;
    field_0[idx] = (int)sub_5F8F80(size);
    field_34++;
    field_1c += a1;
    field_20 += a1;
    if (field_14 == -1) {
        field_14 = idx;
        field_18 = 0;
    }
}

extern char g_772214;
extern char g_772215;
extern int g_772218;

struct TDrawRow5DC {
    char pad_00[0x10];
    int w10;                      // +0x10
    int h14;                      // +0x14
    int hx18;                     // +0x18
    int hy1c;                     // +0x1c
};

struct TDrawNode5DC {
    TDrawNode5DC* next;           // +0x00
    int f4;                       // +0x04
    int f8;                       // +0x08
    TDrawRow5DC* row;             // +0x0c
    int f10;                      // +0x10
    int x;                        // +0x14
    int y;                        // +0x18
    int flags;                    // +0x1c
    void* data;                   // +0x20
    int color;                    // +0x24
    int f28;                      // +0x28
    char b2c;                     // +0x2c
    char b2d;                     // +0x2d
    short w2e;                    // +0x2e
    union {
        struct {
            short r30, r32, r34, r36; // +0x30 bounds
            short x38, y3a;           // +0x38
            short w3c, w3e;           // +0x3c
        };
        short w30[8];             // +0x30 as x/y pairs (0x5DCA40)
    };
    union {
        struct {
            void* shape;          // +0x40
            int frame;            // +0x44
            int f48;              // +0x48
            int f4c;
        };
        short w40[8];             // +0x40 polygon points (kinds 6..8)
    };
};

class TDrawList5DC : public C_cluster_522D20 {
public:
    // +0x38 is the base's field_38
    int clip_l;                   // +0x3c
    int clip_r;                   // +0x40
    int clip_t;                   // +0x44
    int clip_b;                   // +0x48
    int nlayers;                  // +0x4c layer count (<= 0x28)
    int lay_min;                  // +0x50
    int lay_max;                  // +0x54
    TDrawNode5DC** buckets;       // +0x58
    int* arr_5c;                  // +0x5c per-layer array (nlayers + 1)
    int* arr_60;                  // +0x60 per-layer array (nlayers + 1)
    int base;                     // +0x64
    int nbuckets;                 // +0x68
    TDrawNode5DC** list;          // +0x6c
    int cap;                      // +0x70
    int count;                    // +0x74
    short* rect;                  // +0x78

    TDrawList5DC* Init_5DC3F0(int a1, int a2, int a3, int a4, int a5, int a6);
    void Free_5DC4C0();
    void Prep_5DC550(int a, int b);
    TDrawNode5DC* Alloc_5DC620();
    void SetClip_5DC6A0(int l, int t, int r, int b);
    TDrawNode5DC* Find_5DC9D0(int id, int lo, int hi, int b);
    TDrawNode5DC* AddPrim_5DC8F0(unsigned char kind, int a2, short a3, short a4, short a5,
                                 short a6, short a7, short a8, short a9, short a10, int layer,
                                 int flags, int id);
    void Scroll_5DCA40(int dx, int dy);
    void Clear_5DCBB0();
    void Add_5DC6D0(void* data, TDrawRow5DC* row, int a3, int x, int y, int flags, int color,
                    int a8, int a9, int a10, void* shape, int frame);
};

// 0x5DC3F0 — initialise the draw list: the base block (stride a3, grow
// increment a2), bucket range [a4,a5] (+0x64 bias, +0x68 count), up to 0x28
// layers, the bucket/per-layer arrays and the 100-entry +0x6C list, then the
// first a1-record pool.
MATCH_FUNC(0x5DC3F0)
TDrawList5DC* TDrawList5DC::Init_5DC3F0(int a1, int a2, int a3, int a4, int a5, int a6)
{
    field_14 = -1;
    field_18 = -1;
    field_0 = 0;
    field_4 = 0;
    field_c = 8;
    field_8 = 0;
    field_10 = 0;
    field_1c = 0;
    field_20 = 0;
    field_24 = a2;
    field_28 = a3;
    base = -a4;
    nbuckets = a5 - a4 + 1;
    if (a6 > 0x28)
        a6 = 0x28;
    nlayers = a6;
    Prep_5DC550(0, a6);
    buckets = (TDrawNode5DC**)sub_5F8FF0(nbuckets, 4);
    arr_5c = (int*)sub_5F8FF0(nlayers + 1, 4);
    arr_60 = (int*)sub_5F8FF0(nlayers + 1, 4);
    cap = 100;
    count = 0;
    list = (TDrawNode5DC**)sub_5F8FF0(100, 4);
    M_5DCC30();
    Hook_5DC590(8);
    M_522D20(a1);
    rect = 0;
    return this;
}

// 0x5DC4C0 — free the record pool, its two arrays, the buckets, the
// per-layer arrays and the +0x6C list.
MATCH_FUNC(0x5DC4C0)
void TDrawList5DC::Free_5DC4C0()
{
    for (int i = 0; i < field_8; i++)
        if (field_0[i] != 0)
            Free_5F90B0((void*)field_0[i]);
    if (field_0 != 0)
        Free_5F90B0(field_0);
    if (field_4 != 0)
        Free_5F90B0(field_4);
    if (buckets != 0)
        Free_5F90B0(buckets);
    if (arr_5c != 0)
        Free_5F90B0(arr_5c);
    if (arr_60 != 0)
        Free_5F90B0(arr_60);
    if (list != 0)
        Free_5F90B0(list);
}

// 0x5DC550 — set the visible layer range: order the pair, clamp to
// [0, nlayers].
MATCH_FUNC(0x5DC550)
void TDrawList5DC::Prep_5DC550(int a, int b)
{
    if (a > b)
    {
        int t = a;
        a = b;
        b = t;
    }
    if (a < 0)
        a = 0;
    int m = nlayers;
    lay_min = a;
    if (b > m)
        lay_max = m;
    else
        lay_max = b;
}

// 0x5DC590 — grow the +0x00/+0x04 arrays to the requested capacity: when the
// capacity is not already large, allocate two new int arrays through
// 0x5F8FF0(cap, 4), copy the +0x08 live entries, free the old arrays and
// install the new ones with the +0x0C capacity.
MATCH_FUNC(0x5DC590)
void C_cluster_522D20::Hook_5DC590(int a1)
{
    if (a1 < field_c)
        return;
    int* a = (int*)sub_5F8FF0((unsigned int)a1, 4);
    int* b = (int*)sub_5F8FF0((unsigned int)a1, 4);
    if (field_0 != 0)
    {
        for (int i = 0; i < field_8; i++)
        {
            a[i] = field_0[i];
            b[i] = field_4[i];
        }
        Free_5F90B0(field_0);
        Free_5F90B0(field_4);
    }
    field_4 = b;
    field_0 = a;
    field_c = a1;
}

// 0x5DC620 — take one 0x50-byte node: like 0x522D90 (free list first, then
// the bucket cursor) without the overrun assert.
MATCH_FUNC(0x5DC620)
TDrawNode5DC* TDrawList5DC::Alloc_5DC620()
{
    if (field_20 == 0)
        M_522D20(field_24);

    if (field_10 != 0)
    {
        TDrawNode5DC* node = (TDrawNode5DC*)field_10;
        field_10 = *(int*)node;
        --field_20;
        return node;
    }

    int idx = field_14;
    int n = field_18;
    TDrawNode5DC* entry = (TDrawNode5DC*)(field_0[idx] + n * 0x50);
    --field_20;
    ++field_18;
    if (field_18 == field_4[idx])
    {
        field_14 = idx + 1;
        field_18 = 0;
        if (field_14 == field_8)
            field_14 = -1;
    }
    return entry;
}

// 0x5DC6A0 — set the clip box when both pairs are ordered.
MATCH_FUNC(0x5DC6A0)
void TDrawList5DC::SetClip_5DC6A0(int l, int t, int r, int b)
{
    if (l > r || t > b)
        return;
    clip_l = l;
    clip_r = r;
    clip_t = t;
    clip_b = b;
}

// 0x5DC6D0 — queue one shape frame on the 0x7407B0 draw list (the hardware
// path of 0x51EFF0). Reject frames outside the +0x50..+0x54 layer range or the
// +0x3C..+0x48 clip box, take a 0x50-byte node from the embedded pool
// (0x5DC620), append it to bucket `base + a3`, fill it (bounds from the
// one-shot +0x78 rect when set, else the frame box), and, when 0x772214 is
// set, also push it onto the growable +0x6C list (grown by 100).
MATCH_FUNC(0x5DC6D0)
void TDrawList5DC::Add_5DC6D0(void* data, TDrawRow5DC* row, int a3, int x, int y, int flags,
                              int color, int a8, int a9, int a10, void* shape, int frame)
{
    int idx = base + a3;
    if (a9 > lay_max || a9 < lay_min)
        return;
    int x2 = row->hx18 + x;
    int y2 = row->hy1c + y;
    if (x > clip_r || x + row->w10 - 1 < clip_l || y > clip_b || row->h14 + y - 1 < clip_t)
        return;
    if (idx < 0 || idx >= nbuckets)
        return;
    TDrawNode5DC* n = Alloc_5DC620();
    TDrawNode5DC** p = &buckets[idx];
    TDrawNode5DC* q = *p;
    if (q == 0)
        *p = n;
    else
    {
        while (q->next)
            q = q->next;
        q->next = n;
    }
    n->next = 0;
    n->f4 = 0;
    n->f8 = a10;
    n->row = row;
    n->x = x;
    n->y = y;
    n->flags = flags;
    n->data = data;
    n->color = color;
    n->f28 = a8;
    n->f10 = a9;
    n->b2c = 0;
    n->b2d = 0;
    n->w2e = 0;
    if (rect)
    {
        n->r30 = (short)x2 + rect[0];
        n->r32 = rect[1] + (short)y2;
        n->r34 = rect[2] + (short)x2;
        n->r36 = rect[3] + (short)y2;
        rect = 0;
    }
    else
    {
        n->r30 = (short)x;
        n->r32 = (short)y;
        n->r34 = (short)x + (short)row->w10 - 1;
        n->r36 = (short)row->h14 + (short)y - 1;
    }
    n->x38 = (short)x2;
    n->y3a = (short)y2;
    n->w3c = 0;
    n->w3e = 0;
    if (g_772215)
    {
        n->shape = shape;
        n->frame = frame;
    }
    else
    {
        n->shape = 0;
        n->frame = 0;
    }
    if (g_772214)
    {
        if (count >= cap)
        {
            cap += 100;
            TDrawNode5DC** nl = (TDrawNode5DC**)sub_5F8FF0(cap, 4);
            memcpy(nl, list, count * 4);
            Free_5F90B0(list);
            list = nl;
        }
        n->f48 = g_772218;
        list[count] = n;
        count++;
    }
}

// 0x5DC8F0 — queue a primitive node of `kind` (bounds/points a3..a10) in
// bucket base + a2 when the layer is in range; 0 otherwise.
MATCH_FUNC(0x5DC8F0)
TDrawNode5DC* TDrawList5DC::AddPrim_5DC8F0(unsigned char kind, int a2, short a3, short a4,
                                           short a5, short a6, short a7, short a8, short a9,
                                           short a10, int layer, int flags, int id)
{
    int idx = base + a2;
    if (layer > lay_max || layer < lay_min || idx < 0 || idx >= nbuckets)
        return 0;
    TDrawNode5DC* n = Alloc_5DC620();
    n->next = buckets[idx];
    buckets[idx] = n;
    n->f8 = id;
    n->flags = flags;
    n->b2c = kind;
    n->r30 = a3;
    n->r32 = a4;
    n->r34 = a5;
    n->r36 = a6;
    n->x38 = a7;
    n->y3a = a8;
    n->w3c = a9;
    n->w3e = a10;
    n->f10 = layer;
    n->f4 = 0;
    n->row = 0;
    n->x = 0;
    n->y = 0;
    n->data = 0;
    n->color = 0;
    n->f28 = 0;
    n->b2d = 0;
    n->w2e = 0;
    return n;
}

// 0x5DC9D0 — find the node with +0x08 == id and +0x2C byte == b in the
// per-layer lists of layers [lo, hi] (ordered, clamped to [0, nlayers]).
MATCH_FUNC(0x5DC9D0)
TDrawNode5DC* TDrawList5DC::Find_5DC9D0(int id, int lo, int hi, int b)
{
    if (lo > hi) {
        int t = lo;
        lo = hi;
        hi = t;
    }
    if (lo < 0)
        lo = 0;
    if (hi > nlayers)
        hi = nlayers;
    if (lo > nlayers || hi < 0)
        return 0;
    for (int i = lo; i <= hi; i++)
        for (TDrawNode5DC* n = (TDrawNode5DC*)arr_5c[i]; n != 0; n = (TDrawNode5DC*)n->f4)
            if (n->f8 == id && (unsigned char)n->b2c == b)
                return n;
    return 0;
}

// 0x5DCA40 — scroll the draw list: shift the buckets by dy rows (clearing
// the vacated ones) and move every node's coordinates by (dx, dy) per kind.
MATCH_FUNC(0x5DCA40)
void TDrawList5DC::Scroll_5DCA40(int dx, int dy)
{
    int i;
    if (dy > 0) {
        for (i = 0; i < nbuckets - dy; i++)
            buckets[i] = buckets[i + dy];
        for (i = nbuckets - dy; i < nbuckets; i++)
            buckets[i] = 0;
    }
    if (dy < 0) {
        i = nbuckets - 1;
        int j = nbuckets + dy - 1;
        for (; i >= -dy; i--, j--)
            buckets[i] = buckets[j];
        for (i = 0; i < -dy; i++)
            buckets[i] = 0;
    }
    for (int b = 0; b < nbuckets; b++) {
        for (TDrawNode5DC* n = buckets[b]; n; n = n->next) {
            switch ((unsigned char)n->b2c) {
            case 0:
                n->x -= dx;
                n->y -= dy;
                break;
            case 7:
            case 8:
                for (i = 0; i < 8; i++) {
                    n->w30[i] -= dx;
                    n->w40[i] -= dy;
                }
                break;
            case 6:
                n->w40[0] -= dx;
                n->w40[1] -= dy;
                n->w40[2] -= dx;
                n->w40[3] -= dy;
                n->w40[4] -= dx;
                n->w40[5] -= dy;
                n->w40[6] -= dx;
                n->w40[7] -= dy;
            case 1:
                n->y3a -= dy;
                n->w3e -= dy;
            case 2:
                n->x38 -= dx;
                n->w3c -= dx;
            case 3:
            case 4:
            case 5:
                n->r30 -= dx;
                n->r32 -= dy;
                n->r34 -= dx;
                n->r36 -= dy;
                break;
            }
        }
    }
}

// 0x5DCBB0 — clear the buckets and per-layer arrays, rewind the record
// pool (like 0x522E90) and empty the +0x6C list.
#pragma intrinsic(memset)
MATCH_FUNC(0x5DCBB0)
void TDrawList5DC::Clear_5DCBB0()
{
    memset(buckets, 0, nbuckets * 4);
    memset(arr_5c, 0, (nlayers + 1) * 4);
    memset(arr_60, 0, (nlayers + 1) * 4);
    field_10 = 0;
    field_14 = 0;
    field_18 = 0;
    field_20 = field_1c;
    count = 0;
    field_38++;
}
#pragma function(memset)

// 0x522D90 — pop the next record pointer. Empty queue first appends one via
// 0x522D20(field_24); a +0x10 head node is unlinked and returned; otherwise
// the +0x14/+0x18 bucket entry is taken (stride 0x10), the queue count drops,
// and the bucket rolls over when the size array marks its end.
// The overrun check is a bare 0xCC (int3) with fall-through, which VC6 only
// emits for `__asm int 3`; every C stand-in shifts the bucket path's registers.
MATCH_FUNC(0x522D90)
void* C_cluster_522D20::M_522D90()
{
    if (field_20 == 0)
        M_522D20(field_24);

    if (field_10 != 0)
    {
        int* node = (int*)(size_t)field_10;
        field_10 = *node;
        --field_20;
        return node;
    }

    int idx = field_14;
    int n = field_18;
    int* entry = (int*)(field_0[idx] + n * 0x10);
    --field_20;
    ++field_18;
    if (field_18 == field_4[idx])
    {
        field_14 = ++idx;
        field_18 = 0;
        if (idx == field_8)
        {
            field_14 = -1;
            if (field_20 > 0)
            {
#ifdef MATCHED_NATIVE
                __builtin_trap();
#else
                __asm int 3       // bare 0xCC assert with fall-through
#endif
            }
        }
    }
    return entry;
}
