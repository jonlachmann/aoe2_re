// C_zonemap — terrain connectivity zones (0x5EB500..0x5EC754). The layout and
// declarations live in the authoritative header.
#include "Function.hpp"
#include "crt/crt_callees.hpp"
#include "C_zonemap.hpp"

// The ctor (0x5EB500) and dtor (0x5EB690) are defined through one-function
// alias classes so match.py finds each by its own address suffix.
class TZoneMap_5EB500 : public TZoneMapData {
public:
    TZoneMap_5EB500(TZoneWorldMap* map, float* costs, int n);
};
class TZoneMap_5EB3A0 : public TZoneMapData {
public:
    TZoneMap_5EB3A0(int fd, TZoneWorldMap* map);
};
class TZoneMap_5EB690 : public TZoneMapData {
public:
    ~TZoneMap_5EB690();
};

// 0x5EB310 — pop the queue head; free the node back to the +0x528 pool and
// clear the tail when the queue empties.
MATCH_FUNC(0x5EB310)
bool TZoneMapData::Pop_5EB310(TZoneNode** head, TZoneNode** tail, int* a, int* b)
{
    TZoneNode* n = *head;
    if (!n)
        return false;
    *a = n->a;
    *b = n->b;
    *head = n->next;
    pool_528->Free_487860(n);
    if (!*head)
        *tail = 0;
    return true;
}

// 0x5EB360 — append an {a, b} node from the +0x528 pool to the queue.
MATCH_FUNC(0x5EB360)
void TZoneMapData::Push_5EB360(TZoneNode** head, TZoneNode** tail, int a, int b)
{
    TZoneNode* n = (TZoneNode*)pool_528->Alloc_487760();
    if (*tail)
        (*tail)->next = n;
    n->a = a;
    n->b = b;
    *tail = n;
    if (!*head)
        *head = n;
}

extern void __cdecl rge_read_4BE980(int fd, void* buf, int size);
extern void __cdecl sub_4BEBD0(int fd, void* buf, int size);
extern float g_save_version_6611fc;                        // data file version

// 0x5EB3A0 — load a zone map from a saved game: the zone table, counts, grid
// and cost table; from data version 11.0 also the zone count, else it is
// counted (0x5EC1F0). Then rebuild the link tables (0x5EB8F0).
MATCH_FUNC(0x5EB3A0)
TZoneMap_5EB3A0::TZoneMap_5EB3A0(int fd, TZoneWorldMap* map)
{
    map_518 = map;
    grid_404 = (unsigned char*)calloc_5F8FF0(map->height_c * map->width_8, 1);
    rows_408 = (unsigned char**)calloc_5F8FF0(map_518->height_c, 4);
    for (int i = 0; i < map_518->height_c; i++)
        rows_408[i] = grid_404 + map_518->width_8 * i;
    rge_read_4BE980(fd, zone_40c, 0xff);
    rge_read_4BE980(fd, counts_0, 0x3fc);
    rge_read_4BE980(fd, grid_404, map_518->height_c * map_518->width_8);
    rge_read_4BE980(fd, &cost_count_514, 4);
    if (cost_count_514 > 0) {
        costs_510 = (float*)calloc_5F8FF0(cost_count_514, 4);
        rge_read_4BE980(fd, costs_510, cost_count_514 * 4);
    } else
        costs_510 = 0;
    if (g_save_version_6611fc > 11.0f) {
        rge_read_4BE980(fd, &zone_count_51c, 4);
        Compute_5EB8F0();
    } else {
        zone_count_51c = 0;
        for (int z = 0; z < 255; z++)
            if (Count_5EC1F0(z) > 0)
                zone_count_51c++;
        Compute_5EB8F0();
    }
}

#pragma intrinsic(memset)
// 0x5EB500 — build the zone grid for one cost table (+0x528 pool lives only
// for the 0x5EB8F0 pass).
MATCH_FUNC(0x5EB500)
TZoneMap_5EB500::TZoneMap_5EB500(TZoneWorldMap* map, float* costs, int n)
{
    map_518 = map;
    grid_404 = (unsigned char*)calloc_5F8FF0(map->height_c * map->width_8, 1);
    memset(grid_404, 0xff, map_518->height_c * map_518->width_8);
    rows_408 = (unsigned char**)calloc_5F8FF0(map_518->height_c, 4);
    for (int i = 0; i < map_518->height_c; i++)
        rows_408[i] = grid_404 + map_518->width_8 * i;
    for (int k = 0; k < 255; k++) {
        zone_40c[k] = 0xff;
        counts_0[k] = 0;
    }
    cost_count_514 = n;
    costs_510 = (float*)calloc_5F8FF0(n, 4);
    memcpy(costs_510, costs, cost_count_514 * 4);
    pool_528 = new TZonePool;
    pool_528->Set_487740(0xc, 0x100, 1);
    Refresh_5EB770();
    Compute_5EB8F0();
    delete pool_528;
    pool_528 = 0;
}

MATCH_FUNC(0x5EB690)
TZoneMap_5EB690::~TZoneMap_5EB690()
{
    operator delete(grid_404);
    operator delete(rows_408);
    operator delete(costs_510);
    operator delete(links_520);
    operator delete(via_524);
}

// 0x5EB6E0 — save the zone table, counts, grid, cost table and zone count.
MATCH_FUNC(0x5EB6E0)
void TZoneMapData::Save_5EB6E0(int fd)
{
    sub_4BEBD0(fd, zone_40c, 0xff);
    sub_4BEBD0(fd, counts_0, 0x3fc);
    sub_4BEBD0(fd, grid_404, map_518->height_c * map_518->width_8);
    sub_4BEBD0(fd, &cost_count_514, 4);
    int n = cost_count_514;
    if (n > 0)
        sub_4BEBD0(fd, costs_510, n * 4);
    sub_4BEBD0(fd, &zone_count_51c, 4);
}

// 0x5EB770 — relabel: every unlabelled tile seeds a flood fill (0x5EBD80)
// with the next zone number (wrapping at 0xFF).
// The memset comes before `zone = 0` (definition order sets which counter
// holds the zero register; Scripts/permute.py).
MATCH_FUNC(0x5EB770)
bool TZoneMapData::Refresh_5EB770()
{
    int w = map_518->width_8;
    int h = map_518->height_c;
    memset(zone_40c, 0xff, 255);
    int zone = 0;
    int i;
    int j;
    for (i = 0; i < w; i++)
        for (j = 0; j < h; j++)
            rows_408[i][j] = 0xff;
    for (i = 0; i < w; i++) {
        for (j = 0; j < h; j++) {
            if (rows_408[i][j] == 0xff) {
                if (zone >= 0xff)
                    zone = 0;
                char passable = 1;
                if (costs_510[map_518->rows_8e8c[i][j].terrain_5] <= 0.0)
                    passable = 0;
                rows_408[i][j] = zone;
                Fill_5EBD80(j, i, passable, zone);
                zone++;
            }
        }
    }
    zone_count_51c = zone;
    return true;
}

#pragma function(memset)
// 0x5EB8B0 — +0x520[a][b] (n x n bytes, n = +0x51C zone count), 0 when a or
// b is past the count.
MATCH_FUNC(0x5EB8B0)
char TZoneMapData::Get_5EB8B0(unsigned char a, unsigned char b)
{
    if (a > zone_count_51c || b > zone_count_51c)
        return 0;
    return links_520[zone_count_51c * a + b];
}

#pragma intrinsic(memset)
// 0x5EB8F0 — build the n x n zone tables: +0x520[a][b] = 1 when a tile of
// zone a touches (8-neighbour, self included) a tile of zone b; +0x524 starts
// at 0xFF and gets the via zone (0x5EBD00) for every unlinked pair. Both
// bounds checks of a neighbour use the map width.
// WIP: control flow/check order right, register allocation not: the original
// keeps 0 in edx through the memsets (cmp-with-edx null/height tests), y and
// y*4 as stack IVs (+0x10/+0x1C), x+1 at +0x14 and z in bl/+0x18. The x+1
// loop form (orig `lea ecx,[edx-1]; cmp ecx,w`) is written out; check 2's row
// is emitted as (y+1)-2 in the original. Needs a source shape that yields
// those IVs (try permute.py / helper inline).
// logic-check 2026-12-16: imms -2/+4/+0x10 = codegen: add edx,-2 (ours lea [edx-2]), `add edi,4` is the y*4 row IV, 0x10 the frame size (ours 8); 9 link stores both sides
// 2026-12-21 (wave 5, 301 -> 279): the x loop's width read through a slot pointer to map_518
// (slotcombo.py: subsets of the map_518 reads; the bound is then reloaded through the pointer per
// row like the original's `mov eax,[esi+0x518]; mov eax,[eax+8]`).
// 2026-12-22 wave 7 (279): nested dy/dx loops (`for (dy = -1; dy <= 1; dy++) for (dx ..)`) are not unrolled
// by VC6 (259-261 only because the body is smaller): the original's nine checks are written out.
WIP_FUNC(0x5EB8F0)
void TZoneMapData::Compute_5EB8F0()
{
    TZoneWorldMap** pp_map_518 = &map_518;
    int n2 = zone_count_51c * zone_count_51c;
    links_520 = (unsigned char*)operator new(n2);
    via_524 = (unsigned char*)operator new(n2);
    if (!links_520 || !via_524)
        return;
    memset(links_520, 0, n2);
    memset(via_524, 0xff, n2);
    int y;
    int x;
    for (y = 0; y < map_518->height_c; y++) {
        for (x = 1; x - 1 < (*pp_map_518)->width_8; x++) {
            unsigned char z = rows_408[y][x - 1];
#define ZLINK(c, r) \
            if ((c) < map_518->width_8 && (c) >= 0 && (r) < map_518->width_8 && (r) >= 0 && \
                (int)z <= zone_count_51c) \
                links_520[z * zone_count_51c + rows_408[r][c]] = 1;
            ZLINK(x - 2, y - 1)
            ZLINK(x - 1, y - 1)
            ZLINK(x, y - 1)
            ZLINK(x - 2, y)
            ZLINK(x - 1, y)
            ZLINK(x, y)
            ZLINK(x - 2, y + 1)
            ZLINK(x - 1, y + 1)
            ZLINK(x, y + 1)
#undef ZLINK
        }
    }
    int a;
    int b;
    for (a = 0; a < zone_count_51c; a++)
        for (b = 0; b < zone_count_51c; b++)
            if (!Get_5EB8B0(a, b))
                SetVia_5EBD00(a, b);
}

#pragma function(memset)
// 0x5EBD00 — store in +0x524[a][b] the first i linked to both a and b
// (0x5EB8B0); nothing when there is none or a/b is out of range.
MATCH_FUNC(0x5EBD00)
void TZoneMapData::SetVia_5EBD00(unsigned char a, unsigned char b)
{
    if (a > zone_count_51c || b > zone_count_51c)
        return;
    int i;
    for (i = 0; i < zone_count_51c; i++) {
        if (Get_5EB8B0(a, i) && Get_5EB8B0(b, i)) {
            via_524[a * zone_count_51c + b] = i;
            return;
        }
    }
}

// 0x5EBD80 — 4-neighbour flood fill from (x, y): unlabelled tiles with the
// same passability get `zone` and are queued (0x5EB360 / 0x5EB310).
MATCH_FUNC(0x5EBD80)
void TZoneMapData::Fill_5EBD80(int x, int y, unsigned char passable, int zone)
{
    TZoneNode* head = 0;
    TZoneNode* tail = 0;
    int max_x = map_518->width_8 - 1;
    int max_y = map_518->height_c - 1;
    do {
        if (x > 0) {
            if (rows_408[y][x - 1] == 0xff
                && (costs_510[map_518->rows_8e8c[y][x - 1].terrain_5] > 0.0) == passable) {
                rows_408[y][x - 1] = zone;
                Push_5EB360(&head, &tail, x - 1, y);
            }
        }
        if (y > 0) {
            if (rows_408[y - 1][x] == 0xff
                && (costs_510[map_518->rows_8e8c[y - 1][x].terrain_5] > 0.0) == passable) {
                rows_408[y - 1][x] = zone;
                Push_5EB360(&head, &tail, x, y - 1);
            }
        }
        if (x < max_x) {
            if (rows_408[y][x + 1] == 0xff
                && (costs_510[map_518->rows_8e8c[y][x + 1].terrain_5] > 0.0) == passable) {
                rows_408[y][x + 1] = zone;
                Push_5EB360(&head, &tail, x + 1, y);
            }
        }
        if (y < max_y) {
            if (rows_408[y + 1][x] == 0xff
                && (costs_510[map_518->rows_8e8c[y + 1][x].terrain_5] > 0.0) == passable) {
                rows_408[y + 1][x] = zone;
                Push_5EB360(&head, &tail, x, y + 1);
            }
        }
    } while (Pop_5EB310(&head, &tail, &x, &y));
}

// 0x5EC030 — this when its cost table has the same passability pattern.
MATCH_FUNC(0x5EC030)
TZoneMap* TZoneMapData::Match_5EC030(float* costs, int n)
{
    if (n == cost_count_514) {
        for (int i = 0; i < cost_count_514; i++) {
            if (costs[i] <= 0.0) {
                if (costs_510[i] > 0.0)
                    return 0;
            } else {
                if (costs_510[i] <= 0.0)
                    return 0;
            }
        }
        return (TZoneMap*)this;
    }
    return 0;
}

// 0x5EC090 — row byte get: +0x408 row pointers, [row_index][byte_index].
MATCH_FUNC(0x5EC090)
unsigned char TZoneMapData::Get_5EC090(int byte_index, int row_index)
{
    unsigned char* row = rows_408[row_index];
    return row[byte_index];
}

#include <math.h>

// 0x5EC0B0 — Find_5EC0F0 for the zone of tile (x, y).
// The zone byte lives in x's home ([esp+4]): written through the low byte of
// x (a plain local lands in y's home).
MATCH_FUNC(0x5EC0B0)
int TZoneMapData::FindAt_5EC0B0(int x, int y, int cx, int cy, float r, int* out)
{
    *(unsigned char*)&x = rows_408[y][x];
    return Find_5EC0F0(*(unsigned char*)&x, cx, cy, r, out);
}

// 0x5EC0F0 — first tile of `zone` within distance r of (x, y), scanning
// columns then rows of the clamped bounding square; 1 and *out = {x, y}.
// WIP: code identical, stack slots differ: the original has a 0x14 frame
// (dx +0x10, fild temp +0x14, this +0x18, x1 +0x1C, y1 +0x20); ours a 0x10
// frame with x1 in x's param home. Tried bound order, nested ifs,
// permute.py --climb (no gain).
// W7-9: SymPad scan (0..63 enumerators above it): no change; x1/y1 first, dx at
// function scope, an x copy: no change.
WIP_FUNC(0x5EC0F0)
int TZoneMapData::Find_5EC0F0(unsigned char zone, int x, int y, float r, int* out)
{
    int ri = (int)r;
    int x0 = x - ri;
    int y0 = y - ri;
    if (x0 < 0)
        x0 = 0;
    if (y0 < 0)
        y0 = 0;
    int x1 = ri + x;
    int y1 = ri + y;
    if (x1 > map_518->width_8 - 1)
        x1 = map_518->width_8 - 1;
    if (y1 > map_518->height_c - 1)
        y1 = map_518->height_c - 1;
    for (int i = x0; i <= x1; i++) {
        int dx = x - i;
        for (int j = y0; j <= y1; j++) {
            int dy = y - j;
            if ((float)sqrt((double)(dx * dx + dy * dy)) <= r) {
                if (rows_408[j][i] == zone) {
                    if (out) {
                        out[0] = i;
                        out[1] = j;
                    }
                    return 1;
                }
            }
        }
    }
    return 0;
}

// 0x5EC1F0 — tiles in this zone (cached in +0x000 once counted).
// The operand flip (`rows_408[j][i] == zone`) gives the `cmp [mem], bl`.
// SIB order (docs/matching.md "SIB base/index order"): the add is (i, [rowIV]),
// i a named symbol (hash id*32), the row load hash 7 (temp id 0 mod 4). The
// original puts the row first, so i's hash must be < 7: 1945 dead locals put
// i at symbol id 0x800, whose 16-bit hash wraps to 0 (wave 10).
#define ZM_PAD10(p) int p##0 = 0, p##1 = 0, p##2 = 0, p##3 = 0, p##4 = 0, \
    p##5 = 0, p##6 = 0, p##7 = 0, p##8 = 0, p##9 = 0;
#define ZM_PAD100(p) ZM_PAD10(p##0) ZM_PAD10(p##1) ZM_PAD10(p##2) ZM_PAD10(p##3) \
    ZM_PAD10(p##4) ZM_PAD10(p##5) ZM_PAD10(p##6) ZM_PAD10(p##7) ZM_PAD10(p##8) ZM_PAD10(p##9)
#define ZM_PAD1000(p) ZM_PAD100(p##0) ZM_PAD100(p##1) ZM_PAD100(p##2) ZM_PAD100(p##3) \
    ZM_PAD100(p##4) ZM_PAD100(p##5) ZM_PAD100(p##6) ZM_PAD100(p##7) ZM_PAD100(p##8) ZM_PAD100(p##9)
MATCH_FUNC(0x5EC1F0)
int TZoneMapData::Count_5EC1F0(unsigned char zone)
{
    ZM_PAD1000(pa)  // 1945 dead locals: symbol-id padding (see above)
    ZM_PAD100(pb0) ZM_PAD100(pb1) ZM_PAD100(pb2) ZM_PAD100(pb3) ZM_PAD100(pb4)
    ZM_PAD100(pb5) ZM_PAD100(pb6) ZM_PAD100(pb7) ZM_PAD100(pb8)
    ZM_PAD10(pc0) ZM_PAD10(pc1) ZM_PAD10(pc2) ZM_PAD10(pc3)
    int pd0 = 0, pd1 = 0, pd2 = 0, pd3 = 0, pd4 = 0;
    int* c = &counts_0[zone];
    int n = *c;
    if (n <= 0) {
        int w = map_518->width_8;
        int h = map_518->height_c;
        n = 0;
        for (int i = 0; i < w; i++)
            for (int j = 0; j < h; j++)
                if (rows_408[j][i] == zone)
                    n++;
        *c = n;
    }
    return n;
}

// 0x5EC270 — nearest tile (squared distance) within r of (x, y) whose
// terrain (0x481740) is zone_a or zone_b; 1 and *out = {x, y} when found.
// WIP: code identical, stack slots differ: the original has a 0x14 frame (this
// +0x10, x1 +0x14, y1 +0x18, y0 +0x20) and keeps x - i in r's home; ours a 0xC
// frame with y0/y1 in the r/x param homes (tried explicit dx/dy, decl orders,
// function-scope i/j, cached map, permute.py).
// W7-9: SymPad scan (0..63): no change.
// W10: dx via the dead param (`r = x - i`, `r--` walk) or a dx local: no change
// (the x - i strength-reduced temp keeps its own slot). Park candidate.
WIP_FUNC(0x5EC270)
int TZoneMapData::Nearest_5EC270(int x, int y, int* out, int zone_a, int zone_b, int r)
{
    int x0 = x - r;
    int y0 = y - r;
    if (x0 < 0)
        x0 = 0;
    if (y0 < 0)
        y0 = 0;
    int x1 = x + r;
    int y1 = y + r;
    if (x1 > map_518->width_8 - 1)
        x1 = map_518->width_8 - 1;
    if (y1 > map_518->height_c - 1)
        y1 = map_518->height_c - 1;
    int best = -1;
    for (int i = x0; i <= x1; i++) {
        for (int j = y0; j <= y1; j++) {
            int t = map_518->Terrain_481740(i, j);
            if (t == zone_a || t == zone_b) {
                int d = (x - i) * (x - i) + (y - j) * (y - j);
                if (best == -1 || best > d) {
                    best = d;
                    out[0] = i;
                    out[1] = j;
                }
            }
        }
    }
    if (best != -1)
        return 1;
    return 0;
}

class TZoneMapList_5EC380 : public TZoneMapList {
public:
    TZoneMapList_5EC380(int fd, TZoneWorldMap* map);
};

// 0x5EC380 — load a map list: the count, then each zone map (0x5EB3A0).
MATCH_FUNC(0x5EC380)
TZoneMapList_5EC380::TZoneMapList_5EC380(int fd, TZoneWorldMap* map)
{
    maps_0 = 0;
    map_8 = map;
    rge_read_4BE980(fd, &count_4, 4);
    if (count_4 > 0) {
        maps_0 = (TZoneMap**)calloc_5F8FF0(count_4, 4);
        for (int i = 0; i < count_4; i++)
            maps_0[i] = new TZoneMap(fd, map_8);
    } else
        maps_0 = 0;
}

// 0x5EC440 — initialise a map list: map_8 = v, maps_0/count_4 clear.
MATCH_FUNC(0x5EC440)
TZoneMapList* TZoneMapList::Init_5EC440(TZoneWorldMap* v)
{
    map_8 = v;
    maps_0 = 0;
    count_4 = 0;
    return this;
}

// 0x5EC460 — tail-jump forwarder to the list clear 0x5EC700.
MATCH_FUNC(0x5EC460)
void TZoneMapList::Clear_5EC460()
{
    Clear_5EC700();
}

// 0x5EC470 — save the count, then each zone map (0x5EB6E0).
MATCH_FUNC(0x5EC470)
void TZoneMapList::Save_5EC470(int fd)
{
    sub_4BEBD0(fd, &count_4, 4);
    if (count_4 > 0) {
        for (int i = 0; i < count_4; i++)
            maps_0[i]->Save_5EB6E0(fd);
    }
}

// 0x5EC4B0 — index of the zone map for this cost pattern (refreshed), or a
// new one appended. -1 when the refresh fails.
MATCH_FUNC(0x5EC4B0)
int TZoneMapList::Add_5EC4B0(float* costs, int n)
{
    int i;
    for (i = 0; i < count_4; i++) {
        if (maps_0[i]->Match_5EC030(costs, n)) {
            if (maps_0[i]->Refresh_5EB770())
                return i;
            return -1;
        }
    }
    TZoneMap** list = (TZoneMap**)calloc_5F8FF0(count_4 + 1, 4);
    if (maps_0) {
        memcpy(list, maps_0, count_4 * 4);
        operator delete(maps_0);
    }
    list[count_4] = new TZoneMap(map_8, costs, n);
    maps_0 = list;
    count_4++;
    return count_4 - 1;
}

// 0x5EC5D0 — the zone map for this cost pattern (created when missing);
// *index gets its slot.
MATCH_FUNC(0x5EC5D0)
TZoneMap* TZoneMapList::Get_5EC5D0(float* costs, int n, int* index)
{
    int i;
    for (i = 0; i < count_4; i++) {
        if (maps_0[i]->Match_5EC030(costs, n)) {
            *index = i;
            return maps_0[i];
        }
    }
    TZoneMap** list = (TZoneMap**)calloc_5F8FF0(count_4 + 1, 4);
    if (maps_0) {
        memcpy(list, maps_0, count_4 * 4);
        operator delete(maps_0);
    }
    list[count_4] = new TZoneMap(map_8, costs, n);
    maps_0 = list;
    count_4++;
    *index = count_4 - 1;
    return list[count_4 - 1];
}

// 0x5EC6E0 — bounds-checked dword table lookup: zero outside [0, count).
MATCH_FUNC(0x5EC6E0)
int TZoneMapList::Get_5EC6E0(int index)
{
    if (index < count_4 && index >= 0)
        return (int)maps_0[index];
    return 0;
}

MATCH_FUNC(0x5EC700)
void TZoneMapList::Clear_5EC700()
{
    if (maps_0 != 0 && count_4 > 0) {
        for (int i = 0; i < count_4; i++)
            delete maps_0[i];
        operator delete(maps_0);
        maps_0 = 0;
        count_4 = 0;
    }
}
