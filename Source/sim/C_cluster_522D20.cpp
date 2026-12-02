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
    short r30, r32, r34, r36;     // +0x30 bounds
    short x38, y3a;               // +0x38
    short w3c, w3e;               // +0x3c
    void* shape;                  // +0x40
    int frame;                    // +0x44
    int f48;                      // +0x48
    int f4c;
};

class TDrawList5DC : public C_cluster_522D20 {
public:
    // +0x38 is the base's field_38
    int clip_l;                   // +0x3c
    int clip_r;                   // +0x40
    int clip_t;                   // +0x44
    int clip_b;                   // +0x48
    int pad_4c;
    int lay_min;                  // +0x50
    int lay_max;                  // +0x54
    TDrawNode5DC** buckets;       // +0x58
    int pad_5c[2];
    int base;                     // +0x64
    int nbuckets;                 // +0x68
    TDrawNode5DC** list;          // +0x6c
    int cap;                      // +0x70
    int count;                    // +0x74
    short* rect;                  // +0x78

    TDrawNode5DC* Alloc_5DC620();
    void Add_5DC6D0(void* data, TDrawRow5DC* row, int a3, int x, int y, int flags, int color,
                    int a8, int a9, int a10, void* shape, int frame);
};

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
