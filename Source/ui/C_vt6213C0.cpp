#include "C_vt6213C0.hpp"


// 0x47F770 — report two fields of a member object when present.
class S47F770 {
public:
    char pad_00[9150*4];
    int* field_9150;              // self[9150]

    char Get_47F770(int* a2, int* a3);
};

// 0x49ADC0 — pass the dword at +0 to the CRT-backed helper.
extern void __cdecl sub_5F90B0(void* p);

class Td47bc70 {
public:
    void Other_47bc70();
};
class Sd47B820 {
public:
    Sd47B820* D_47B820(int flags);
};
MATCH_FUNC(0x47B820)
Sd47B820* Sd47B820::D_47B820(int flags)
{
    ((Td47bc70*)this)->Other_47bc70();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

MATCH_FUNC(0x47F770)
char S47F770::Get_47F770(int* a2, int* a3)
{
    int* v3 = this->field_9150;
    if (v3) {
        *a2 = *(int*)((char*)v3 + 4);
        *a3 = *(int*)(this->field_9150 + 2);
        return 1;
    }
    return 0;
}

MATCH_FUNC(0x47EED0)
bool C_vt6213C0::M_47EED0(int a, int b, int c, int d)
{
    (void)a; (void)b; (void)c; (void)d;
    return false;
}

extern int g_74079c;
extern int g_772210;
extern int g_77220c;

// 0x482080 — set/clear tile bit0 (+0xB) when a neighbour's terrain (after the
// +0x98 alias) is higher; lower neighbours get their own bit0 set.
MATCH_FUNC(0x482080)
void C_vt6213C0::Edge_482080(int x, int y)
{
    if (x < 0 || x >= width || y < 0 || y >= height) return;
    M6213Tile* t = &rows[y][x];
    int tt = t->terrain;
    if (terr[tt].alias != -1) tt = terr[tt].alias;
    char higher = 0;
    int h = terr[tt].height;
    if (t->f10) Touch_483470(t);
    for (int yy = y - 1; yy <= y + 1; yy++) {
        if (higher) break;
        for (int xx = x - 1; xx <= x + 1; xx++) {
            if (yy >= 0 && xx >= 0 && yy < height && xx < width) {
                M6213Tile* n = &rows[yy][xx];
                int nt = n->terrain;
                if (terr[nt].alias != -1) nt = terr[nt].alias;
                if (n->f10) Touch_483470(t);    // passes the centre tile (original)
                if (nt != tt) {
                    int nh = terr[nt].height;
                    if (h < nh) { higher = 1; break; }
                    if (h > nh) n->flags |= 1;
                }
            }
        }
    }
    if (higher) t->flags |= 1;
    else t->flags &= ~1;
}

// Object-list block pool (size classes at +0x8F24, class table at +0x8F00).
// The pool helpers ignore `this`; callers still pass the map in ecx.
extern "C" void* __cdecl sub_5F8F60(unsigned int n);   // operator new
#ifndef MATCHED_NATIVE

// 0x4824B0 — grow pool p's block/count arrays to n entries (no-op when they
// already hold more), carrying the old entries over.
#pragma intrinsic(memset)
MATCH_FUNC(0x4824B0)
void C_vt6213C0::Grow_4824B0(M6213Pool* p, int n)
{
    if (n < p->cap)
        return;
    int** nb = (int**)sub_5F8F60(n * 4);
    memset(nb, 0, n * 4);
    int* nc = (int*)sub_5F8F60(n * 4);
    memset(nc, 0, n * 4);
    if (p->blocks) {
        for (int i = 0; i < p->nblocks; i++) {
            nb[i] = p->blocks[i];
            nc[i] = p->counts[i];
        }
        sub_5F90B0(p->blocks);
        sub_5F90B0(p->counts);
    }
    p->counts = nc;
    p->blocks = nb;
    p->cap = n;
}
#pragma function(memset)

// 0x482570 — add a block of n cells to pool p.
MATCH_FUNC(0x482570)
void C_vt6213C0::AddBlock_482570(M6213Pool* p, int n)
{
    if (p->nblocks == p->cap)
        Grow_4824B0(p, p->nblocks + 4);
    int i = p->nblocks;
    p->nblocks = i + 1;
    int sz = p->size_30 * n;
    p->counts[i] = n;
    p->blocks[i] = (int*)sub_5F8F60(sz * 4);
    p->allocs_3c++;
    p->total += n;
    p->avail += n;
    if (p->cur == -1) {
        p->cur = i;
        p->idx = 0;
    }
}

// 0x482760 — remove u from a tile's object list; moves the list to the
// next smaller size class when its length crosses a class boundary.
// WIP: one byte short. The original loads the class-table bytes as
// [t+n] / [t+n+1] with a dead `lea eax,[t+n]`; ours forms t+n once (`add`)
// and loads [eax]/[eax+1]. Tried t[n]/t[n+1] via a local, &t[n] pointer,
// unsigned char n, int temporaries, m = n-1 with t[m]/t[n], if/else join.
#pragma intrinsic(memcpy)
WIP_FUNC(0x482760)
void C_vt6213C0::Remove_482760(M6213List* list, M6213Unit* u)
{
    int n = list->count;
    M6213Unit** items = list->items;
    int cls = cls_8f00[n];
    if (n > 0) {
        int i;
        for (i = 0; i < n; i++) {
            if (items[i] == u)
                goto found;
        }
        return;
found:
        n--;
        if (i < n)
            items[i] = items[n];
        if (n == 0) {
            Free_4829B0(&pools[cls], (void**)items);
            list->count = (unsigned char)n;
            return;
        }
        if (cls_8f00[n] != cls_8f00[n + 1]) {
            M6213Unit** nw = (M6213Unit**)Alloc_482920(cls - 1);
            memcpy(nw, items, n * 4);
            Free_4829B0(&pools[cls], (void**)items);
            list->items = nw;
        }
        list->count = (unsigned char)n;
    }
}

// 0x482860 — append u to a tile's object list (at most 250 entries),
// moving the list to the next size class when needed.
MATCH_FUNC(0x482860)
void C_vt6213C0::Add_482860(M6213List* list, M6213Unit* u)
{
    int n = list->count;
    if (n == 0) {
        M6213Unit** p = (M6213Unit**)Alloc_482920(0);
        list->items = p;
        p[0] = u;
        list->count = 1;
        return;
    }
    M6213Unit** items = list->items;
    int cls = cls_8f00[n];
    if (n < 250) {
        if (cls != cls_8f00[n + 1]) {
            M6213Unit** nw = (M6213Unit**)Alloc_482920(cls + 1);
            memcpy(nw, items, n * 4);
            Free_4829B0(&pools[cls], (void**)items);
            list->items = nw;
        }
        list->items[n] = u;
        list->count++;
    }
}
#pragma function(memcpy)

// 0x482920 — take one cell from size class cls: the free list first, else
// carve the current block (adding a block when none is available).
MATCH_FUNC(0x482920)
void** C_vt6213C0::Alloc_482920(int cls)
{
    M6213Pool* p = &pools[cls];
    if (p->avail == 0)
        AddBlock_482570(p, p->grow);
    void** c = p->free_18;
    if (c) {
        p->free_18 = (void**)*c;
        p->avail--;
        return c;
    }
    c = (void**)&p->blocks[p->cur][p->size_30 * p->idx];
    p->avail--;
    p->idx++;
    if (p->idx == p->counts[p->cur]) {
        p->cur++;
        p->idx = 0;
        if (p->cur == p->nblocks) {
            p->cur = -1;
            if (p->avail > 0)
                __asm int 3
        }
    }
    return c;
}
#endif

// 0x482BB0 — draw one tile's object list (this unused). mode 15 = plain,
// 0 = with highlight surface prep, 0x80 = also draw fogged objects.
MATCH_FUNC(0x482BB0)
void C_vt6213C0::DrawList_482BB0(M6213List* list, int a2, int a3, int a4, M6213Surf* surf, unsigned char mode)
{
    int saved = 0;
    for (int i = 0; i < list->count; i++) {
        M6213Unit* u = list->items[i];
        if (!u) continue;
        char lit = 0;
        char fog = 0;
        char shade = 0;
        if (mode != 15 && u->type->cls >= 0x32 && u->f160) {
            if (u->mask & g_772210) {
                lit = 1;
                shade = 1;
            } else if (g_77220c & u->mask) {
                fog = 1;
                shade = 1;
            }
        }
        if (u->type->id == 0x22) {
            lit = 1;
            shade = 1;
        }
        M6213Player* p = u->owner;
        int kind = u->type->kind;
        if (shade && mode == 0)
            surf->Prep_5DC550(0, 0x28);
        if ((mode == 15 || lit) && kind != 3) {
            if (mode != 15) {
                saved = g_74079c;
                g_74079c = 0;
            }
            u->Draw(a2, a3, a4, p->f158);
            if (mode != 15)
                g_74079c = saved;
        } else {
            if (mode == 0x80 || fog) {
                if (kind == 3) {
                    if (((int*)(p->info->arr[p->info->idx] + 0xfc))[p->f9c])
                        u->Draw(a2, a3, a4, u->fac);
                } else if (kind) {
                    u->Draw(a2, a3, a4, p->f158);
                } else if (u->f36) {
                    u->DrawShadow_527AE0(a2, a3, a4);
                }
            }
            if (shade && mode == 0)   // skipped on the lit path (original)
                surf->Prep_5DC550(0, 5);
        }
    }
}
