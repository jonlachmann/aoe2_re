// S5BFCC0 — scenario trigger system (methods 0x5BFCC0..0x5C0850), moved out
// of free_sim.cpp. Layout and notes: sim/S5BFCC0.hpp.
#include "ptrint.h"
#include "Function.hpp"
#include "matched_mem.h"
#include "sim/C_vt62C1E0.hpp"   // game object g_game_6645c4
#include "sim/S5BFCC0.hpp"
#include "ui/S5C07A0.hpp"

MATCH_FUNC(0x5BFCC0)
S5BFCC0* S5BFCC0::Init_5BFCC0(T5BFCC0Owner* owner)
{
    items_10 = 0;
    owner_00 = owner;
    order_14 = 0;
    count_18 = 0;
    cap_1c = 0;
    names_08 = 0;
    names_0c = 0;
    accum_20 = 0;
    flag_04 = 0;
    Init_5C0000();
    g_scenario_version_65dcf8 = 1.6;
    return this;
}

// 0x5BFD10 — load ctor: version (+0x04 flag from 1.5), the triggers (new
// 0x40 each, load ctor 0x5BEF80) and their display order (from 1.4, else
// identity).
extern void __cdecl sub_4BE980(int fd, void* p, int n);    // read
// Trig_5BEF80 (load ctor 0x5BEF80) is declared in sim/T5BF470.hpp.
// WIP: 352 vs 342: VC6 registers the constant 0 in ebx for the whole body
// (the original zeroes with eax and keeps &flag_04 in ebx); the rest follows.
// W4-14 tried (all 62 lines): a `char* pf = &flag_04` local (copy-propagated),
// block-scope counters per loop, the init + Init_5C0000 in a static inline.
// W5-14 (all 62): an EH ctor view class (??0.._5BFD10), chained/int-local zero
// stores, pf + pc (&count_18) pointer locals. ralog: #0 (prio 25) beats the
// &flag_04 temp (prio 10) for ebx.
// W8-7: the original stores owner, cap, items, order, count, names, accum,
// flag in that order (same 49 lines in that order); ralog: #0 prio 25 vs the
// &flag_04 temp 24. `unsigned char* pf` / `int z` locals: 49.
// WIP 2026-12-17 (Scripts/guided_search.py) blk 29 -> 6: `cap_1c = count_18` written in both arms of the count > 0 test.
// 2026-12-21 (wave 2): blk 6 -> 2: `cap_1c = 0` first in the init stores (the original stores +0x1C
// first) and `cap_1c = count_18` first in the count > 0 arm. Left: VC6 head-merges the two arms' cap
// stores above the jle; the original stores cap once in the join block after the test (a single
// store after the if gives that join but #0 then takes ebx: 29).
// 2026-12-21 (wave 3): the single `cap_1c = count_18` after the if (as the binary
// stores it, in the first loop's guard block) with `count_18 >= 1` gives every
// register and store of the original (blk 2): the only diff left is `cmp eax,1; jl`
// for the original's `test eax,eax; jle`. With `> 0` (any spelling: `0 <`, `!(<= 0)`,
// `> 0L`, init-store orders) the compare's 0 joins the init stores' #0 web, which then
// lives across Init_5C0000/sub_4BE980 and must take ebx from the &flag_04 temp (29).
// 2026-12-22 wave 9: MATCH: the two arrays as `new T[n]` (one `$T` range per new-expression in the
// allocation block) let the natural `count_18 > 0` test keep its 0 out of the init stores' #0 web.
MATCH_FUNC(0x5BFD10)
S5BFCC0* S5BFCC0::Load_5BFD10(int fd, T5BFCC0Owner* owner)
{
    cap_1c = 0;
    items_10 = 0;
    owner_00 = owner;
    order_14 = 0;
    count_18 = 0;
    names_08 = 0;
    names_0c = 0;
    accum_20 = 0;
    flag_04 = 0;
    Init_5C0000();
    sub_4BE980(fd, &g_scenario_version_65dcf8, 8);
    if (g_scenario_version_65dcf8 >= 1.5)
        sub_4BE980(fd, &flag_04, 1);
    sub_4BE980(fd, &count_18, 4);
    if (count_18 > 0) {
        items_10 = new T5BF470*[count_18];
        order_14 = new int[count_18];
    }
    cap_1c = count_18;
    int i;
    for (i = 0; i < count_18; i++)
        items_10[i] = new Trig_5BEF80(fd, this);
    if (g_scenario_version_65dcf8 >= 1.4) {
        for (i = 0; i < count_18; i++)
            sub_4BE980(fd, &order_14[i], 4);
    } else {
        for (i = 0; i < count_18; i++)
            order_14[i] = i;
    }
    return this;
}

// 0x5BFE70 — free the two flag tables, remove every trigger, free the arrays.
MATCH_FUNC(0x5BFE70)
void S5BFCC0::Free_5BFE70()
{
    int i;
    for (i = 0; i < 20; i++)
        operator delete(names_08[i]);
    operator delete(names_08);
    for (i = 0; i < 24; i++)
        operator delete(names_0c[i]);
    operator delete(names_0c);
    while (count_18 > 0)
        Remove_5C06D0(0);
    if (cap_1c > 0) {
        operator delete(items_10);
        operator delete(order_14);
    }
}

// 0x5BFF00 — save: version 1.6, the +0x04 flag, the triggers and the order.
extern void __cdecl sub_4BEBD0(int fd, void* p, int n);    // write
MATCH_FUNC(0x5BFF00)
void S5BFCC0::Save_5BFF00(int fd)
{
    g_scenario_version_65dcf8 = 1.6;
    sub_4BEBD0(fd, &g_scenario_version_65dcf8, 8);
    sub_4BEBD0(fd, &flag_04, 1);
    sub_4BEBD0(fd, &count_18, 4);
    int i;
    for (i = 0; i < count_18; i++)
        items_10[i]->Save_5BF300(fd);
    for (i = 0; i < count_18; i++)
        sub_4BEBD0(fd, &order_14[i], 4);
}

MATCH_FUNC(0x5BFF90)
void S5BFCC0::Tick_5BFF90()
{
    FPREG t = owner_00->rate_a8 + accum_20;
    accum_20 = t;
    if (t > 1.0f) {
        int n = (int)t;
        accum_20 = t - n;
        for (int i = 0; i < count_18; i++)
            items_10[i]->Tick_5BF470(n);
    }
}

// 0x5C0000 — allocate the two flag tables (+0x08: 20 rows of 16 bytes,
// +0x0C: 24 rows of 23 bytes), clear them and set the fixed entries
// (1, or 2 for the second kind of relation).
MATCH_FUNC(0x5C0000)
void S5BFCC0::Init_5C0000()
{
    names_08 = (unsigned char**)operator new(20 * sizeof(unsigned char*));
    names_0c = (unsigned char**)operator new(24 * sizeof(unsigned char*));
    int i;
    int j;
    for (i = 0; i < 20; i++) {
        names_08[i] = (unsigned char*)operator new(0x10);
        for (j = 0; j < 16; j++)
            names_08[i][j] = 0;
    }
    for (i = 0; i < 24; i++) {
        names_0c[i] = (unsigned char*)operator new(0x17);
        for (j = 0; j < 23; j++)
            names_0c[i][j] = 0;
    }
    names_08[1][2] = 1;
    names_08[1][9] = 1;
    names_08[1][10] = 1;
    names_08[1][11] = 1;
    names_08[1][12] = 1;
    names_08[2][2] = 1;
    names_08[2][3] = 1;
    names_08[3][4] = 2;
    names_08[3][13] = 2;
    names_08[3][14] = 2;
    names_08[3][0] = 1;
    names_08[3][5] = 1;
    names_08[4][4] = 2;
    names_08[4][13] = 2;
    names_08[4][14] = 2;
    names_08[4][0] = 1;
    names_08[4][5] = 1;
    names_08[5][5] = 1;
    names_08[5][4] = 2;
    names_08[5][13] = 2;
    names_08[5][14] = 2;
    names_08[5][0] = 1;
    names_08[5][9] = 1;
    names_08[5][10] = 1;
    names_08[5][11] = 1;
    names_08[5][12] = 1;
    names_08[6][2] = 1;
    names_08[7][2] = 1;
    names_08[7][5] = 1;
    names_08[8][1] = 1;
    names_08[8][0] = 1;
    names_08[8][5] = 1;
    names_08[9][6] = 1;
    names_08[9][5] = 1;
    names_08[10][7] = 1;
    names_08[11][2] = 1;
    names_08[12][15] = 1;
    names_08[13][5] = 1;
    names_08[14][2] = 1;
    names_08[14][3] = 2;
    names_08[14][4] = 2;
    names_08[14][13] = 2;
    names_08[14][14] = 2;
    names_08[15][2] = 1;
    names_08[16][2] = 1;
    names_08[17][6] = 1;
    names_08[17][5] = 1;
    names_08[18][2] = 1;
    names_08[18][0] = 1;
    names_08[19][0] = 1;
    names_0c[1][7] = 1;
    names_0c[1][8] = 1;
    names_0c[1][3] = 1;
    names_0c[2][7] = 1;
    names_0c[2][9] = 1;
    names_0c[3][7] = 1;
    names_0c[3][10] = 2;
    names_0c[3][11] = 2;
    names_0c[20][10] = 2;
    names_0c[20][11] = 2;
    names_0c[20][12] = 1;
    names_0c[20][22] = 2;
    names_0c[21][22] = 2;
    names_0c[4][7] = 1;
    names_0c[4][11] = 1;
    names_0c[5][7] = 1;
    names_0c[5][8] = 1;
    names_0c[5][2] = 1;
    names_0c[5][1] = 1;
    names_0c[6][4] = 1;
    names_0c[7][4] = 1;
    names_0c[8][13] = 1;
    names_0c[9][13] = 1;
    names_0c[10][7] = 1;
    names_0c[10][0] = 1;
    names_0c[11][7] = 1;
    names_0c[11][6] = 1;
    names_0c[11][14] = 1;
    names_0c[11][15] = 1;
    names_0c[12][4] = 2;
    names_0c[12][7] = 2;
    names_0c[12][16] = 2;
    names_0c[12][17] = 2;
    names_0c[12][18] = 2;
    names_0c[12][19] = 2;
    names_0c[12][6] = 2;
    names_0c[12][20] = 2;
    names_0c[12][21] = 2;
    names_0c[12][5] = 2;
    names_0c[12][14] = 2;
    names_0c[12][15] = 2;
    names_0c[13][7] = 1;
    names_0c[14][4] = 2;
    names_0c[14][7] = 2;
    names_0c[14][16] = 2;
    names_0c[14][17] = 2;
    names_0c[14][18] = 2;
    names_0c[14][19] = 2;
    names_0c[14][6] = 2;
    names_0c[14][20] = 2;
    names_0c[14][21] = 2;
    names_0c[15][4] = 2;
    names_0c[15][7] = 2;
    names_0c[15][16] = 2;
    names_0c[15][17] = 2;
    names_0c[15][18] = 2;
    names_0c[15][19] = 2;
    names_0c[15][6] = 2;
    names_0c[15][20] = 2;
    names_0c[15][21] = 2;
    names_0c[16][14] = 1;
    names_0c[16][15] = 1;
    names_0c[16][7] = 1;
    names_0c[17][4] = 2;
    names_0c[17][14] = 1;
    names_0c[17][15] = 1;
    names_0c[17][7] = 2;
    names_0c[17][16] = 2;
    names_0c[17][17] = 2;
    names_0c[17][18] = 2;
    names_0c[17][19] = 2;
    names_0c[17][6] = 2;
    names_0c[17][20] = 2;
    names_0c[17][21] = 2;
    names_0c[18][4] = 2;
    names_0c[18][8] = 1;
    names_0c[18][7] = 2;
    names_0c[18][16] = 2;
    names_0c[18][17] = 2;
    names_0c[18][18] = 2;
    names_0c[18][19] = 2;
    names_0c[18][6] = 2;
    names_0c[18][20] = 2;
    names_0c[18][21] = 2;
    names_0c[19][4] = 2;
    names_0c[19][14] = 2;
    names_0c[19][15] = 2;
    names_0c[22][4] = 2;
    names_0c[22][7] = 2;
    names_0c[22][16] = 2;
    names_0c[22][17] = 2;
    names_0c[22][18] = 2;
    names_0c[22][19] = 2;
    names_0c[22][6] = 2;
    names_0c[22][20] = 2;
    names_0c[22][21] = 2;
}

MATCH_FUNC(0x5C05A0)
int S5C05A0::Get_5C05A0()
{
    return *(int*)((char*)this + PAD(0x18, 36));   // natively the panel height
}

// 0x5C05B0 — append a new 0x40-byte item (0x5BEF30), growing both arrays by 10.
MATCH_FUNC(0x5C05B0)
T5BF470* S5BFCC0::Add_5C05B0()
{
    T5BF470* p = (T5BF470*)operator new(sizeof(T5BF470));
    T5BF470* item = p ? p->Init_5BEF30(this) : 0;
    if (item) {
        while (count_18 >= cap_1c) {
            T5BF470** ni = (T5BF470**)operator new((cap_1c + 10) * sizeof(void*));
            int* no = (int*)operator new((cap_1c + 10) * 4);
            if (cap_1c > 0) {
                memcpy(ni, items_10, cap_1c * sizeof(T5BF470*));
                memcpy(no, order_14, cap_1c * sizeof(*no));
                operator delete(items_10);
                operator delete(order_14);
            }
            order_14 = no;
            items_10 = ni;
            cap_1c += 10;
        }
        items_10[count_18] = item;
        order_14[count_18] = count_18;
        count_18++;
    }
    return item;
}

MATCH_FUNC(0x5C06B0)
PTRINT S5C06B0::Get_5C06B0(int index)
{
    if (index >= count_18 || index < 0)
        return 0;
    return array_10[index];
}

// 0x5C06D0 — delete item index, compact items/order and renumber.
MATCH_FUNC(0x5C06D0)
void S5BFCC0::Remove_5C06D0(int index)
{
    if (index >= count_18 || index < 0)
        return;
    T5BF470* it = items_10[index];
    if (it) {
        it->Free_5BF270();
        operator delete(it);
    }
    int i;
    for (i = index; i < count_18; i++)
        items_10[i] = items_10[i + 1];
    int pos = count_18;
    for (i = 0; i < count_18; i++) {
        if (order_14[i] == index) {
            pos = i;
            break;
        }
    }
    for (i = pos; i < count_18; i++)
        order_14[i] = order_14[i + 1];
    count_18--;
    for (i = 0; i < count_18; i++) {
        if (order_14[i] >= index)
            order_14[i]--;
    }
    for (i = 0; i < count_18; i++)
        items_10[i]->FixIndex_5BFC10(index);
}

MATCH_FUNC(0x5C07A0)
PTRINT S5C07A0::Get_5C07A0()
{
    return *(int*)((char*)this + PAD(0x14, 32));   // natively the panel width
}

// 0x5C07B0 — move an order entry from one slot to another.
MATCH_FUNC(0x5C07B0)
int S5BFCC0::Move_5C07B0(int from, int to)
{
    if (from < 0 || from >= count_18 || to < 0 || to >= count_18)
        return 0;
    int i;
    if (to < from) {
        int v = order_14[from];
        for (i = from; i > to; i--)
            order_14[i] = order_14[i - 1];
        order_14[to] = v;
        return 1;
    }
    if (to > from) {
        int v = order_14[from];
        for (i = from; i < to; i++)
            order_14[i] = order_14[i + 1];
        order_14[to] = v;
        return 1;
    }
    return 0;
}

MATCH_FUNC(0x5C0840)
void S5BFCC0::Restart_5C0840()
{
    int* f = (int*)this;
    f[0x2c / 4] = 999999;
    f[0x24 / 4] = 0;
    f[0x28 / 4] = 0;
}

// 0x5C0850 — next active kind-1/2 item in time order: returns its string
// (0x6645C4 slot +0x20 by id, else the inline text), *is2 = kind 2.
MATCH_FUNC(0x5C0850)
char* S5BFCC0::Next_5C0850(char* is2)
{
    for (;;) {
        for (; pos_28 < count_18; pos_28++) {
            T5BF470* it = Get_5C06B0(pos_28);
            if (it->Get_5BFBC0()) {
                if (it->Get_5BFBF0() == 1 || it->Get_5BFBF0() == 2) {
                    if (it->Get_47D9F0() == cur_24) {
                        *is2 = it->Get_5BFBF0() == 2;
                        char* text;
                        int id;
                        it->M_5BFBD0(&text, &id);
                        char* s = g_game_6645c4->GetStringStatic_020(id);
                        pos_28++;
                        if (s && *s)
                            return s;
                        return text;
                    }
                    if (it->Get_47D9F0() > cur_24 && it->Get_47D9F0() < next_2c)
                        next_2c = it->Get_47D9F0();
                }
            }
        }
        if (next_2c == 999999)
            return 0;
        cur_24 = next_2c;
        next_2c = 999999;
        pos_28 = 0;
    }
}
