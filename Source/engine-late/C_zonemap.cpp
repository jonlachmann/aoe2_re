// C_zonemap — terrain connectivity zones (0x5EB500..0x5EC754). A TZoneMap
// (0x52C bytes) labels every map tile with a zone byte for one terrain-cost
// table (+0x510, +0x514 entries; a tile is passable when its cost > 0); the
// TZoneMapList keeps one TZoneMap per distinct passability pattern.
// Siblings still in free_engine-late.cpp: 0x5EB310/0x5EB360 (queue pop/push on
// the +0x528 pool), 0x5EC090 (row byte get), 0x5EC440 (list init),
// 0x5EC460 (list dtor), 0x5EC6E0 (list get).
#include "Function.hpp"

extern void* __cdecl calloc_5F8FF0(int n, int size);

struct TZoneTile {                            // 0x1C bytes
    char pad_00[5];
    unsigned char terrain_5;                  // +0x05
    char pad_06[0x16];
};

struct TZoneWorldMap {
    char pad_0000[8];
    int width_8;                              // +0x08
    int height_c;                             // +0x0C
    char pad_0010[0x8e8c - 0x10];
    TZoneTile** rows_8e8c;                    // +0x8E8C
};

// C_pool_487760 view with its inline destructor (block chain freed via the
// out-of-line deleting dtor 0x487880).
class TZoneBlock {
public:
    char* data;                               // +0x00
    TZoneBlock* next;                         // +0x04
    ~TZoneBlock()
    {
        operator delete(data);
        if (next)
            delete next;
    }
};

class TZonePool {
public:
    TZoneBlock* blocks;                       // +0x00
    int elem_size;                            // +0x04
    unsigned int per_block;                   // +0x08
    int free_count;                           // +0x0C
    unsigned int free_cap;                    // +0x10
    char** free_list;                         // +0x14
    unsigned char zero_fill;                  // +0x18
    void* Alloc_487760();                    // 0x487760 element pop
    void Free_487860(void* p);               // 0x487860 free-stack push
    TZonePool()
    {
        blocks = 0;
        elem_size = 0;
        per_block = 0;
        free_count = 0;
        free_cap = 0;
        free_list = 0;
        zero_fill = 0;
    }
    ~TZonePool()
    {
        operator delete(free_list);
        if (blocks)
            delete blocks;
    }
    bool Set_487740(int size, int count, unsigned char zero);
};

struct TZoneNode {                            // queue node from the +0x528 pool
    int a;                                    // +0x00
    int b;                                    // +0x04
    TZoneNode* next;                          // +0x08
};

class TZoneMap;
class TZoneMapData {
public:
    bool Pop_5EB310(TZoneNode** head, TZoneNode** tail, int* a, int* b);
    void Push_5EB360(TZoneNode** head, TZoneNode** tail, int a, int b);
    bool Refresh_5EB770();
    char Get_5EB8B0(unsigned char a, unsigned char b);
    void SetVia_5EBD00(unsigned char a, unsigned char b);
    void Compute_5EB8F0();
    void Fill_5EBD80(int x, int y, unsigned char passable, int zone);
    unsigned char Get_5EC090(int byte_index, int row_index);
    TZoneMap* Match_5EC030(float* costs, int n);

    int counts_0[255];                        // +0x000
    char pad_3fc[8];
    unsigned char* grid_404;                  // +0x404 width*height zone bytes
    unsigned char** rows_408;                 // +0x408 row pointers into grid_404
    unsigned char zone_40c[255];              // +0x40C
    char pad_50b[5];
    float* costs_510;                         // +0x510
    int cost_count_514;                       // +0x514
    TZoneWorldMap* map_518;                   // +0x518
    int zone_count_51c;                       // +0x51C
    unsigned char* field_520;                 // +0x520 n*n link table
    unsigned char* field_524;                 // +0x524 n*n via table
    TZonePool* pool_528;                      // +0x528
};

// The ctor (0x5EB500) and dtor (0x5EB690) are defined through one-function
// alias classes so match.py finds each by its own address suffix.
class TZoneMap : public TZoneMapData {
public:
    TZoneMap(TZoneWorldMap* map, float* costs, int n);  // 0x5EB500
    ~TZoneMap();                                       // 0x5EB690
};
class TZoneMap_5EB500 : public TZoneMapData {
public:
    TZoneMap_5EB500(TZoneWorldMap* map, float* costs, int n);
};
class TZoneMap_5EB690 : public TZoneMapData {
public:
    ~TZoneMap_5EB690();
};

class TZoneMapList {
public:
    TZoneMap** maps_0;                        // +0x00
    int count_4;                              // +0x04
    TZoneWorldMap* map_8;                     // +0x08
    TZoneMapList* Init_5EC440(TZoneWorldMap* v);
    void Clear_5EC460();
    int Add_5EC4B0(float* costs, int n);
    TZoneMap* Get_5EC5D0(float* costs, int n, int* index);
    int Get_5EC6E0(int index);
    void Clear_5EC700();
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
    operator delete(field_520);
    operator delete(field_524);
}

// 0x5EB770 — relabel: every unlabelled tile seeds a flood fill (0x5EBD80)
// with the next zone number (wrapping at 0xFF).
// WIP: only two loop guards differ: the original tests the second outer loop
// with `cmp eax, ebp` (ebp = zeroed counter) and its inner loop with
// `test edx, edx`; ours swaps them (test / cmp edx, edi). Tried for-scoped vs
// function-scoped counters, while loops, reversed compares (16 combos),
// passable as int/uchar/bool, zone declared late, continue form.
WIP_FUNC(0x5EB770)
bool TZoneMapData::Refresh_5EB770()
{
    int w = map_518->width_8;
    int h = map_518->height_c;
    int zone = 0;
    memset(zone_40c, 0xff, 255);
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
    return field_520[zone_count_51c * a + b];
}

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
            field_524[a * zone_count_51c + b] = i;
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
