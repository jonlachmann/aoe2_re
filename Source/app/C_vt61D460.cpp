// C_vt61D460 — "Diplomacy AI" module (0x40CA70..0x40D320).
#include "C_vt61D460.hpp"

#define COUNT_61D460 (this->player_f0->world_f0->scen_8c->count_48)

MATCH_FUNC(0x40CA70)
C_vt61D460* C_vt61D460::Init_40CA70(int a1, int a2)
{
    this->Init_411450((char*)0x64d2ec, 0x3eb, a2, a1);
    this->vtbl_00 = (void*)0x61d460;
    this->player_f0 = 0;
    for (int i = 0; i <= 9; i++)
    {
        this->field_f4[i] = 0x31;
        this->field_11c[i] = 0x31;
        this->field_144[i] = 1;
    }
    return this;
}

extern void __cdecl sub_5F90B0(void* p);
MATCH_FUNC(0x40CAD0)
C_vt61D460* C_vt61D460::D_40CAD0(int flags)
{
    Dtor_40CBA0();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

#ifndef MATCHED_NATIVE
// 0x40CAF0 — load ctor: AI module base (name, 0x3EB, player), then the ten
// +0xF4 / +0x11C / +0x144 entries from the save file.
extern void __cdecl sub_4BE980(int fd, void* p, int n);
class B40CAF0 {
public:
    B40CAF0(char* name, int id, int player, int a4);   // 0x411450
    ~B40CAF0();                                        // 0x4114F0
    void* vtbl_00;                // +0x00
    char pad_04[0xf0 - 4];
};
class T_40CAF0 : public B40CAF0 {
public:
    void* player_f0;              // +0xF0
    int field_f4[10];             // +0xF4
    int field_11c[10];            // +0x11C
    unsigned char field_144[10];  // +0x144
    T_40CAF0(int player, int fd);
};
MATCH_FUNC(0x40CAF0)
T_40CAF0::T_40CAF0(int player, int fd) : B40CAF0((char*)0x64d2ec, 0x3eb, player, 0)
{
    this->player_f0 = 0;
    this->vtbl_00 = (void*)0x61d460;
    for (int i = 0; i < 10; i++) {
        sub_4BE980(fd, &this->field_f4[i], 4);
        sub_4BE980(fd, &this->field_11c[i], 4);
        sub_4BE980(fd, &this->field_144[i], 1);
    }
}
#endif

// 0x40CBA0 — destructor body: vtable 0x61D460, drop the player, then the AI
// module base destructor 0x4114F0.
MATCH_FUNC(0x40CBA0)
void C_vt61D460::Dtor_40CBA0()
{
    this->vtbl_00 = (void*)0x61d460;
    this->player_f0 = 0;
    Dtor_4114F0();
}

// 0x40CBD0 — for every other player: start (kind 0) or end (kind 2) the
// relation when the 0x40D2D0 / 0x40D320 tests disagree.
MATCH_FUNC(0x40CBD0)
int C_vt61D460::M_40CBD0(int a1)
{
    for (int i = 1; i < COUNT_61D460; i++) {
        if (i == this->player_f0->world_f0->field_9c)
            continue;
        if (M_40D2D0(i) && !M_40D320(i))
            Add_40CD50(i, 0, 1);
        if (!M_40D2D0(i) && M_40D320(i))
            Add_40CD50(i, 2, 1);
    }
    return 1;
}

// 0x40CC70 — slot +0x3C: write the ten +0xF4 / +0x11C / +0x144 entries.
extern void __cdecl sub_4BEBD0(int fd, void* p, int n);
MATCH_FUNC(0x40CC70)
int C_vt61D460::Save_40CC70(int fd)
{
    for (int i = 0; i < 10; i++) {
        sub_4BEBD0(fd, &this->field_f4[i], 4);
        sub_4BEBD0(fd, &this->field_11c[i], 4);
        sub_4BEBD0(fd, &this->field_144[i], 1);
    }
    return 1;
}

MATCH_FUNC(0x40CCC0)
int C_vt61D460::Get_40CCC0(int p, int kind)
{
    if (p > 0 && p < COUNT_61D460)
    {
        switch (kind)
        {
        case 2:
            return this->field_11c[p];
        case 1:
        {
            int d1 = 0x31 - this->field_f4[p];
            if (d1 < 0)
                d1 = -d1;
            int d2 = 0x31 - this->field_11c[p];
            if (d2 < 0)
                d2 = -d2;
            int r = 100 - d2 - d1;
            if (r < 0)
                r = 0;
            return r;
        }
        case 0:
            return this->field_f4[p];
        }
    }
    return -1;
}

// 0x40CD50 — 0x40CE70 with v added to the current entry.
MATCH_FUNC(0x40CD50)
void C_vt61D460::Add_40CD50(int p, int kind, int d)
{
    if (p > 0 && p < COUNT_61D460)
    {
        switch (kind)
        {
        case 2: {
            int v = this->field_11c[p] += d;
            if (this->field_144[p] != 0)
            {
                if (v < 0)
                    this->field_11c[p] = 0;
                else if (v > 100)
                    this->field_11c[p] = 100;
            }
            else
            {
                if (v < 0)
                    this->field_11c[p] = 0;
                else if (v > 0x30)
                    this->field_11c[p] = 0x30;
            }
            break;
        }
        case 0: {
            int v = this->field_f4[p] += d;
            if (this->field_144[p] != 0)
            {
                if (v < 0)
                    this->field_f4[p] = 0;
                else if (v > 100)
                    this->field_f4[p] = 100;
            }
            else
            {
                if (v < 0x32)
                    this->field_f4[p] = 0x32;
                else if (v > 100)
                    this->field_f4[p] = 100;
            }
            break;
        }
        }
    }
}

MATCH_FUNC(0x40CE70)
void C_vt61D460::Set_40CE70(int p, int kind, int v)
{
    if (p > 0 && p < COUNT_61D460)
    {
        switch (kind)
        {
        case 2:
            this->field_11c[p] = v;
            if (this->field_144[p] != 0)
            {
                if (v < 0)
                    this->field_11c[p] = 0;
                else if (v > 100)
                    this->field_11c[p] = 100;
            }
            else
            {
                if (v < 0)
                    this->field_11c[p] = 0;
                else if (v > 0x30)
                    this->field_11c[p] = 0x30;
            }
            break;
        case 0:
            this->field_f4[p] = v;
            if (this->field_144[p] != 0)
            {
                if (v < 0)
                    this->field_f4[p] = 0;
                else if (v > 100)
                    this->field_f4[p] = 100;
            }
            else
            {
                if (v < 0x32)
                    this->field_f4[p] = 0x32;
                else if (v > 100)
                    this->field_f4[p] = 100;
            }
            break;
        }
    }
}

MATCH_FUNC(0x40CF70)
int C_vt61D460::M_40CF70(int p)
{
    if (p > 0 && p < COUNT_61D460 && this->field_144[p] == 1)
        return 1;
    return 0;
}

// 0x40CFB0 — set the +0x144 per-player flag when the player index is in
// range (callers pass the module at AI +0x1348). Kept on its raw view.
class S40CFB0Indexed {
public:
    char pad_00[0xf0];
    int field_f0;                // 0xf0 pointer to the owning table
    char pad_f4[0x144 - 0xf4];
    unsigned char entries[0x100]; // 0x144 indexed byte table

    int Set_40CFB0(int index, unsigned char value);
};

MATCH_FUNC(0x40CFB0)
int S40CFB0Indexed::Set_40CFB0(int index, unsigned char value)
{
    int result = index;
    if (index > 0 &&
        index < *(short*)(*(int*)(*(int*)(this->field_f0 + 0xf0) + 0x8c) + 0x48))
        this->entries[index] = value;
    return result;
}

// 0x40CFE0 — 0x40D030 with the player's +0x48 values 0x7C, 0x80, 0xBC, 0xC3.
// Natural repeated `this->player_f0` reads: VC6 CSEs the pointer into esi, spills
// the dead copy into the pushed ecx slot and alternates the vptr loads edx/eax
// exactly like the original. A cached `p` local dropped the spill (80 vs 77).
MATCH_FUNC(0x40CFE0)
int C_vt61D460::M_40CFE0()
{
    return M_40D030(this->player_f0->V_48(0x7c), this->player_f0->V_48(0x80),
                    this->player_f0->V_48(0xbc), this->player_f0->V_48(0xc3));
}

MATCH_FUNC(0x40D030)
int C_vt61D460::M_40D030(int a1, int a2, int a3, int a4)
{
    int bestIdx = -1;
    int bestVal = -1;
    for (int i = 1; i < COUNT_61D460; i++)
    {
        if (i == this->player_f0->world_f0->field_9c)
            continue;
        if (this->player_f0->world_f0->scen_8c->players_4c[i]->field_a2 == 2)
            continue;
        if (a1 > 0 && a2 == i && M_40D2D0(i))
            continue;
        if (M_40D2D0(i) == 1)
            continue;
        if (M_40D280(i) == 1)
            continue;
        if (!this->player_f0->V_58(i))
            continue;
        int v = this->player_f0->world_f0->scen_8c->players_4c[i]->field_84->Get_4A2060();
        int s = this->field_f4[i];
        if (a4 > 1)
        {
            if (a3 == 1)
                s += v / a4;
            else
                s -= v / a4;
        }
        if (s > bestVal)
        {
            bestIdx = i;
            bestVal = s;
        }
    }
    return bestIdx;
}

MATCH_FUNC(0x40D160)
int C_vt61D460::M_40D160(int a1, int a2)
{
    int bestIdx = -1;
    int bestVal = -1;
    for (int i = 1; i < COUNT_61D460; i++)
    {
        if (i == this->player_f0->world_f0->field_9c)
            continue;
        if (this->player_f0->world_f0->scen_8c->players_4c[i]->field_a2 == 2)
            continue;
        if (a1 > 0 && a2 == i && M_40D230(i))
            continue;
        if (this->field_11c[i] > bestVal)
        {
            bestIdx = i;
            bestVal = this->field_11c[i];
        }
    }
    return bestIdx;
}

// 0x40D230 — player p (1..count, not this player) has stance 3 in +0xD4.
MATCH_FUNC(0x40D230)
int C_vt61D460::M_40D230(int p)
{
    if (p > 0)
    {
        W61D460* w = this->player_f0->world_f0;
        if (p <= w->scen_8c->count_48 && p != w->field_9c && w->field_d4[p] == 3)
            return 1;
    }
    return 0;
}

MATCH_FUNC(0x40D280)
int C_vt61D460::M_40D280(int p)
{
    if (p > 0)
    {
        W61D460* w = this->player_f0->world_f0;
        if (p <= w->scen_8c->count_48 && p != w->field_9c && w->field_d4[p] == 1)
            return 1;
    }
    return 0;
}

MATCH_FUNC(0x40D2D0)
int C_vt61D460::M_40D2D0(int p)
{
    W61D460* w = this->player_f0->world_f0;
    if (p == w->field_9c)
        return 1;
    if (p > 0 && p <= w->scen_8c->count_48 && w->field_d4[p] == 0)
        return 1;
    return 0;
}

// 0x40D320 — player record p (1..count-1) answers its slot +0x1C for this
// player's number.
class V40D320Rec {
public:
    virtual void r_0(); virtual void r_1(); virtual void r_2(); virtual void r_3();
    virtual void r_4(); virtual void r_5(); virtual void r_6();
    virtual int V_1C(int player);  // +0x1C
};
MATCH_FUNC(0x40D320)
int C_vt61D460::M_40D320(int p)
{
    if (p > 0)
    {
        W61D460* w = this->player_f0->world_f0;
        if (p < w->scen_8c->count_48)
        {
            V40D320Rec* r = (V40D320Rec*)w->scen_8c->players_4c[p];
            if (r && r->V_1C(w->field_9c))
                return 1;
        }
    }
    return 0;
}
