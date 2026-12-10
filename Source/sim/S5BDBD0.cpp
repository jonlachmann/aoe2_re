// S5BDBD0 — scenario trigger condition (methods 0x5BD520..0x5BE880), moved
// out of free_sim.cpp. Layout and notes: sim/S5BDBD0.hpp.
#include "Function.hpp"
#include "sim/S5BDBD0.hpp"

extern double g_65dcf8;                                   // scenario file version
extern void __cdecl sub_4BE980(int fd, void* p, int n);    // read
extern void __cdecl sub_4BEBD0(int fd, void* p, int n);    // write

// 0x5BD520 — ctor: field table, +0x08, no type, all 16 fields -1.
MATCH_FUNC(0x5BD520)
S5BDBD0* S5BDBD0::Init_5BD520(int** table, int a2)
{
    table_00 = table;
    field_8 = a2;
    field_4 = 0;
    for (int i = 0; i < 0x10; ++i)
        field_0c[i] = -1;
    return this;
}

#ifndef MATCHED_NATIVE   // guest file I/O
// 0x5BD550 — load ctor: the type, then 13 fields (version <= 1.0) or a
// counted field block; missing fields stay -1.
MATCH_FUNC(0x5BD550)
S5BDBD0* S5BDBD0::Load_5BD550(int fd, int** table, int a3)
{
    table_00 = table;
    field_8 = a3;
    field_4 = 0;
    for (int i = 0; i < 0x10; ++i)
        field_0c[i] = -1;
    sub_4BE980(fd, &field_4, 4);
    if (g_65dcf8 <= 1.0) {
        sub_4BE980(fd, field_0c, 0x34);
        return this;
    }
    int n;
    sub_4BE980(fd, &n, 4);
    sub_4BE980(fd, field_0c, n * 4);
    for (; n < 0x10; n++)
        field_0c[n] = -1;
    return this;
}

// 0x5BD600 — save: the type, the field count (16) and the fields.
MATCH_FUNC(0x5BD600)
void S5BDBD0::Save_5BD600(int fd)
{
    sub_4BEBD0(fd, &field_4, 4);
    int n = 0x10;
    sub_4BEBD0(fd, &n, 4);
    sub_4BEBD0(fd, field_0c, 0x40);
}

#endif

// 0x5BDBD0 — clear the type and set all 16 fields to -1.
MATCH_FUNC(0x5BDBD0)
void S5BDBD0::Init_5BDBD0()
{
    field_4 = 0;
    for (int i = 0; i < 0x10; ++i)
        ((int*)this)[3 + i] = -1;
}

// 0x5BDBF0 — store field a2 when the current type uses it.
MATCH_FUNC(0x5BDBF0)
char S5BDBD0::Set_5BDBF0(int a2, int a3)
{
    int* row = this->table_00[this->field_4];
    if (!*(unsigned char*)((char*)row + a2))
        return 0;
    this->field_0c[a2] = a3;
    return 1;
}

// 0x5BDC20 — validate the condition: a type is set, unused fields are reset
// to -1, every required field (row byte 1) is set and optional ones (2) count;
// with a world, fields 2/3 must name live objects (except type 6), field 5 a
// player and fields 9..12 lie inside the map. Hands back the resolved objects
// and player.
#ifndef MATCHED_NATIVE
#include "engine-late/C_vt62D238.hpp"
#include "engine-late/T5E5CF0Map.hpp"
MATCH_FUNC(0x5BDC20)
char S5BDBD0::Valid_5BDC20(C_vt62D238* world, C_vt61CE24** obj1, C_vt61CE24** obj2,
                           T5E5CF0Player** player)
{
    C_vt61CE24* a = 0;
    C_vt61CE24* b = 0;
    T5E5CF0Player* p = 0;
    char optional = 0;
    int set = 0;
    if (field_4 == 0)
        return 0;
    int i = 0;
    for (;;) {
        char used = ((char*)table_00[field_4])[i];
        if (used) {
            int v = field_0c[i];
            if (v != -1) {
                if (used == 2) {
                    optional = 1;
                    set++;
                }
                if (world) {
                    switch (i) {
                    case 2:
                        a = world->GetObject_5EA420(v);
                        if (field_4 == 6)
                            break;
                        if (a == 0)
                            return 0;
                        break;
                    case 3:
                        b = world->GetObject_5EA420(v);
                        if (field_4 == 6)
                            break;
                        if (b == 0)
                            return 0;
                        break;
                    case 5:
                        if (world->player_count_48 <= v)
                            return 0;
                        p = world->players_4c[v];
                        break;
                    case 9:
                    case 11:
                        if (v >= world->map_34->width_8)
                            return 0;
                        break;
                    case 10:
                    case 12:
                        if (v >= world->map_34->height_c)
                            return 0;
                        break;
                    }
                }
            } else if (used != 2)
                return 0;
        } else
            field_0c[i] = -1;
        if (++i >= 0x10)
            break;
    }
    if (optional && set == 0)
        return 0;
    if (obj1)
        *obj1 = a;
    if (obj2)
        *obj2 = b;
    if (player)
        *player = p;
    return 1;
}
#endif
