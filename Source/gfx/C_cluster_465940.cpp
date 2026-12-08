// C_cluster_465940 — bodies moved out of free_gfx.cpp by owner evidence
// (class map or same-class address neighbours); declarations are local views.
#include "Function.hpp"
#include "matched_mem.h"


#include "C_cluster_465B10.hpp"       // TFormTable

// 0x465900 — TFormTable ctor body: zero count, +4, table and +0x0C.
MATCH_FUNC(0x465900)
TFormTable* TFormTable::Init_465900()
{
    TFormTable* p = this;
    int z = 0;
    p->count = z;
    p->field_04 = z;
    *(int*)&p->table = z;
    *(int*)&p->min_0c = z;
    return p;
}

// 0x465910 — TFormTable dtor body: tail call to Reset (0x465AE0).
MATCH_FUNC(0x465910)
void TFormTable::Dtor_465910()
{
    Reset_465AE0();
}

// 0x465920 — bounded pointer-table lookup, -1 for invalid/missing.
MATCH_FUNC(0x465920)
int TFormTable::Get_465920(int a2)
{
    int v2;
    if (a2 >= 0 && a2 < this->count && (v2 = (int)this->table) != 0)
        return *(int*)(v2 + 4 * a2);
    else
        return -1;
}

// 0x465940 — (re)build the table: n slots of -1, +4 = a2.
extern void* __cdecl sub_5F8F60(int n);
MATCH_FUNC(0x465940)
int TFormTable::Init_465940(int n, int a2)
{
    if (n <= 0 || a2 < 0)
        return 0;
    Reset_465AE0();
    table = (int*)sub_5F8F60(n * 4);
    if (!table)
        return 0;
    for (int i = 0; i < n; i++)
        table[i] = -1;
    count = n;
    field_04 = a2;
    return 1;
}

// 0x4659A0 — bounded pointer-table store.
MATCH_FUNC(0x4659A0)
int TFormTable::Set_4659A0(int a2, int a3)
{
    if (a2 >= 0 && this->count > a2) {
        int v3 = (int)this->table;
        if (v3) {
            *(int*)(v3 + 4 * a2) = a3;
            return 1;
        }
    }
    return 0;
}

// 0x4659D0 — write the header dwords, the table and the two trailing dwords.
extern void __cdecl sub_4BEBD0(int fd, void* buf, int n);
MATCH_FUNC(0x4659D0)
void TFormTable::Save_4659D0(int fd)
{
    sub_4BEBD0(fd, this, 4);
    sub_4BEBD0(fd, &this->field_04, 4);
    sub_4BEBD0(fd, this->table, this->count << 2);
    sub_4BEBD0(fd, &this->min_0c, 4);
    sub_4BEBD0(fd, &this->field_10, 4);
}

// 0x465A20 — read count/+4, rebuild the table (0x465940, default 0x100
// slots), read it back and the version-gated trailing dwords.
extern int __cdecl sub_4BE980(int fd, void* buf, int size);
extern float g_6611fc;                     // data file version
MATCH_FUNC(0x465A20)
void TFormTable::Load_465A20(int fd)
{
    int n;
    int a;
    sub_4BE980(fd, &n, 4);
    sub_4BE980(fd, &a, 4);
    int k = n;
    if (k <= 0)
        k = 0x100;
    if (!Init_465940(k, a))
        return;
    sub_4BE980(fd, this->table, n * 4);
    if (g_6611fc >= 10.01f)
        sub_4BE980(fd, &this->min_0c, 4);
    else
        this->min_0c = 0;
    if (g_6611fc >= 10.75f)
        sub_4BE980(fd, &this->field_10, 4);
    else
        this->field_10 = 0;
}

// 0x465AE0 — free the table and clear count, +4 and +0x0C.
extern void __cdecl sub_5F90B0(void* p);
MATCH_FUNC(0x465AE0)
void TFormTable::Reset_465AE0()
{
    if (table) {
        sub_5F90B0(table);
        table = 0;
    }
    count = 0;
    field_04 = 0;
    min_0c = 0;
}
