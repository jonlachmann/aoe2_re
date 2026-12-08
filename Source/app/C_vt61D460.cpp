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
