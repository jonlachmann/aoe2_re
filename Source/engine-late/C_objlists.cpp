// C_objlists — per-player visible-object lists (n per-class entry lists of 32
// entries each): ctor 0x5DD260, scan 0x5DD520, add 0x5DD5F0, remove 0x5DD6E0
// (moved out of free_engine-late.cpp).
#include "Function.hpp"

extern int __cdecl sub_5F90B0(int a1);
extern void __cdecl sub_5F90B0(void* p);   // overload: pointer callers
extern void* __cdecl sub_5F8F80(int size);
extern void __cdecl sub_4BEBD0(int fd, void* buf, int n);   // write
extern void* __cdecl sub_5F8FF0(unsigned n, unsigned size);   // calloc

// 0x5DD520 / 0x5DD5F0 — per-player visible-object lists: walk the tiles of a
// point list and append every flagged object (id + its float position as two
// bytes) to the list of its +0xB3 class.
struct V5DD_Type {
    char pad_00[0xb1];
    char flag_b1;                 // +0xB1
    char pad_b2;
    unsigned char cls_b3;         // +0xB3
};
struct V5DD_Obj {
    int pad_00;
    int id_4;                     // +0x04
    V5DD_Type* type_8;            // +0x08
};
struct V5DD_Tile {                // 0x1C bytes
    char pad_00[0xd];
    unsigned char count_d;        // +0x0D
    char pad_e[0x14 - 0xe];
    V5DD_Obj** objs_14;           // +0x14
    char pad_18[4];
};
struct V5DD_Map {
    char pad_00[0x8e8c];
    V5DD_Tile** rows;             // +0x8E8C
};
struct V5DD_Game {
    char pad_00[0x34];
    V5DD_Map* map;                // +0x34
};
struct V5DD_Player {
    char pad_00[0x8c];
    V5DD_Game* game;              // +0x8C
};
struct V5DD_Pt {
    int x;
    int y;
};
struct V5DD_PtSrc {
    void Get_4AF0B0(V5DD_Pt** pts, int* n);
};
struct V5DD_Src {
    char pad_00[0x38];
    float x_38;                   // +0x38
    float y_3c;                   // +0x3C
};
struct V5DD_Ent {
    int id;
    char b4, b5, b6, b7;
};
extern V5DD_Src** g_772274;

class V5DD_ObjLists {
public:
    V5DD_Ent** lists_0;           // +0x00 per-class entry arrays
    int* cap_4;                   // +0x04 per-class capacity
    int* count_8;                 // +0x08 per-class count
    V5DD_Player* player_c;        // +0x0C
    int enabled_10;               // +0x10
    V5DD_ObjLists* Init_5DD260(V5DD_Player* player, int n);
    V5DD_ObjLists* Load_5DD310(int fd, V5DD_Player* player);
    void Free_5DD430();
    void Save_5DD490(int fd);
    void Scan_5DD520(V5DD_PtSrc* src);
    void Add_5DD5F0(int id, int cls);
    int Remove_5DD6E0(int id, int cls);
    V5DD_Ent* Nearest_5DD750(int x, int y, int cls, int dist, int* skip, int nskip);
};

// 0x5DD260 — n per-class entry lists of 32 entries each.
MATCH_FUNC(0x5DD260)
V5DD_ObjLists* V5DD_ObjLists::Init_5DD260(V5DD_Player* player, int n)
{
    enabled_10 = n;
    if (n > 0) {
        lists_0 = (V5DD_Ent**)sub_5F8FF0(n, 4);
        cap_4 = (int*)sub_5F8FF0(enabled_10, 4);
        count_8 = (int*)sub_5F8FF0(enabled_10, 4);
        for (int i = 0; i < enabled_10; i++) {
            lists_0[i] = (V5DD_Ent*)sub_5F8F80(0x100);
            cap_4[i] = 0x20;
            count_8[i] = 0;
        }
    } else {
        lists_0 = 0;
        cap_4 = 0;
        count_8 = 0;
    }
    player_c = player;
    return this;
}

// 0x5DD310 — load ctor: the class count (5 before save version 7.11), each
// class's capacity and count, then the live entries.
extern float g_6611fc;
extern void __cdecl sub_4BE980(int fd, void* buf, int n);   // read
MATCH_FUNC(0x5DD310)
V5DD_ObjLists* V5DD_ObjLists::Load_5DD310(int fd, V5DD_Player* player)
{
    if (g_6611fc >= 7.11f)
        sub_4BE980(fd, &enabled_10, 4);
    else
        enabled_10 = 5;
    if (enabled_10 > 0) {
        lists_0 = (V5DD_Ent**)sub_5F8FF0(enabled_10, 4);
        cap_4 = (int*)sub_5F8FF0(enabled_10, 4);
        count_8 = (int*)sub_5F8FF0(enabled_10, 4);
        int i;
        for (i = 0; i < enabled_10; i++) {
            sub_4BE980(fd, &cap_4[i], 4);
            sub_4BE980(fd, &count_8[i], 4);
            lists_0[i] = (V5DD_Ent*)sub_5F8F80(cap_4[i] * 8);
        }
        for (i = 0; i < enabled_10; i++)
            if (count_8[i] > 0)
                sub_4BE980(fd, lists_0[i], count_8[i] * 8);
    } else {
        lists_0 = 0;
        cap_4 = 0;
        count_8 = 0;
    }
    player_c = player;
    return this;
}

// 0x5DD430 — free the per-class lists and the three arrays.
MATCH_FUNC(0x5DD430)
void V5DD_ObjLists::Free_5DD430()
{
    for (int i = 0; i < enabled_10; i++)
        if (lists_0[i] != 0)
            sub_5F90B0(lists_0[i]);
    if (lists_0 != 0)
        sub_5F90B0(lists_0);
    if (cap_4 != 0)
        sub_5F90B0(cap_4);
    if (count_8 != 0)
        sub_5F90B0(count_8);
}

// 0x5DD490 — save: the class count, each class's capacity and count, then
// the live entries of every non-empty list.
MATCH_FUNC(0x5DD490)
void V5DD_ObjLists::Save_5DD490(int fd)
{
    int i;
    sub_4BEBD0(fd, &enabled_10, 4);
    for (i = 0; i < enabled_10; i++) {
        sub_4BEBD0(fd, &cap_4[i], 4);
        sub_4BEBD0(fd, &count_8[i], 4);
    }
    for (i = 0; i < enabled_10; i++)
        if (count_8[i] > 0)
            sub_4BEBD0(fd, lists_0[i], count_8[i] * 8);
}

MATCH_FUNC(0x5DD520)
void V5DD_ObjLists::Scan_5DD520(V5DD_PtSrc* src)
{
    V5DD_Pt* pts;
    int n;
    src->Get_4AF0B0(&pts, &n);
    if (n <= 0 || enabled_10 == 0)
        return;
    V5DD_Tile** rows = player_c->game->map->rows;
    for (int i = 0; i < n; i++, pts++)
    {
        V5DD_Tile* t = &rows[pts->y][pts->x];
        for (int j = 0; j < t->count_d; j++)
        {
            V5DD_Obj* o = t->objs_14[j];
            if (o && o->type_8->flag_b1)
                Add_5DD5F0(o->id_4, o->type_8->cls_b3);
        }
    }
}

MATCH_FUNC(0x5DD5F0)
void V5DD_ObjLists::Add_5DD5F0(int id, int cls)
{
    if (enabled_10 == 0)
        return;
    V5DD_Src* s = g_772274[id];
    if (s == 0)
        return;
    if (count_8[cls] == cap_4[cls])
    {
        int cap = cap_4[cls] * 2;
        V5DD_Ent* p = (V5DD_Ent*)sub_5F8F80(cap * 8);
        memcpy(p, lists_0[cls], cap_4[cls] * 8);
        sub_5F90B0(lists_0[cls]);
        lists_0[cls] = p;
        cap_4[cls] = cap;
    }
    V5DD_Ent* e = &lists_0[cls][count_8[cls]];
    int bx = (int)s->x_38;
    char by = (char)s->y_3c;
    e->id = id;
    e->b4 = 0;
    e->b5 = 0;
    e->b6 = (char)bx;
    e->b7 = by;
    count_8[cls]++;
}

// 0x5DD6E0 — drop id from class list cls (last entry moves into its slot);
// its old index, or -1.
MATCH_FUNC(0x5DD6E0)
int V5DD_ObjLists::Remove_5DD6E0(int id, int cls)
{
    if (enabled_10 == 0)
        return -1;
    int last = count_8[cls];
    if (last == 0)
        return 0;
    last--;
    V5DD_Ent* e = lists_0[cls];
    for (int i = 0; i <= last; i++) {
        if (e[i].id == id) {
            if (i < last)
                e[i] = e[last];
            count_8[cls]--;
            return i;
        }
    }
    return -1;
}

// 0x5DD750 — nearest entry of class cls to tile (x, y) (octile distance
// max + 0.4*min, approximated as (int)(min*1.4+0.61) - min + max), skipping
// ids in skip[nskip]; stores the distance (clamped to 255) in its +4 byte.
// Only diff: VC6 keeps `found` in the dead cls parameter home (orig: a 3rd
// frame slot, frame 0xC vs ours 8); everything else matches.
WIP_FUNC(0x5DD750)
V5DD_Ent* V5DD_ObjLists::Nearest_5DD750(int x, int y, int cls, int dist, int* skip, int nskip)
{
    if (cls < 0 || !enabled_10 || cls >= enabled_10)
        return 0;
    int n = count_8[cls];
    if (!n)
        return 0;
    dist = 9999;
    V5DD_Ent* found = 0;
    V5DD_Ent* e;
    e = lists_0[cls];
    for (; n > 0; n--, e++) {
        int dx;
        if ((unsigned char)e->b6 > x)
            dx = (unsigned char)e->b6 - x;
        else
            dx = x - (unsigned char)e->b6;
        int dy;
        if ((unsigned char)e->b7 > y)
            dy = (unsigned char)e->b7 - y;
        else
            dy = y - (unsigned char)e->b7;
        int d;
        if (dx > dy)
            d = (int)(dy * 1.4f + 0.61f) - dy + dx;
        else
            d = (int)(dx * 1.4f + 0.61f) - dx + dy;
        if (d < dist) {
            if (nskip && skip) {
                for (int j = 0; j < nskip; j++)
                    if (e->id == skip[j])
                        goto next;
            }
            found = e;
            dist = d;
        }
    next:;
    }
    if (dist > 0xff)
        dist = 0xff;
    if (found)
        found->b4 = (char)dist;
    return found;
}
