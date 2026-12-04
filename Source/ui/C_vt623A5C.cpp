#include "C_vt623A5C.hpp"

class S47E630 { public: void M_47E630(int a1, int a2, int a3, int a4, int a5); };

class T4BF1C0 {
public:
    void Init_4BF1C0(int a1, int a2, int a3);
};

// 0x4C9980 — vtable-0x623A5C copy constructor: base init 4BF1C0(a1,a2,1),
// literal vtable store, +0x24 = 2.1f, copy the 0x8AD6-dword block from src
// into +0x38 (memcpy intrinsic -> rep movsd), return this. Caller 0x4C585A
// allocates 0x22B90 and passes (owner+0xC, owner, owner+0x10DC).
#pragma intrinsic(memcpy)
MATCH_FUNC(0x4C9980)
C_vt623A5C* C_vt623A5C::Ctor_4C9980(int a1, int a2, void* src)
{
    ((T4BF1C0*)this)->Init_4BF1C0(a1, a2, 1);
    *(int*)((char*)this) = 0x623A5C;
    *(float*)((char*)this + 0x24) = 2.1f;
    memcpy((char*)this + 0x38, src, 0x8ad6 * 4);
    return this;
}
#pragma function(memcpy)

// 0x4C99D0 - slot 1: clear the node links, link every pair of members in
// each group (0x4C9C30), refresh the whole map (0x47E630), mark the shore.
MATCH_FUNC(0x4C99D0)
char C_vt623A5C::Build_4C99D0()
{
#ifndef MATCHED_NATIVE
    ClearLinks_4BF840();
    for (int g = 0; g < group_count; g++)
        for (int i = 0; i < groups[g].count; i++)
            for (int j = i + 1; j < groups[g].count; j++)
                Link_4C9C30(g, i, j);
    ((S47E630*)map)->M_47E630(0, 0, width, height, 1);
    MarkShore_4C9AA0();
#endif
    return 1;
}

// 0x4C9A70 - water terrains 1, 4, 0x16, 0x17.
MATCH_FUNC(0x4C9A70)
bool C_vt623A5C::IsWater_4C9A70(unsigned char terrain)
{
    if (terrain == 1)
        return true;
    if (terrain == 4)
        return true;
    if (terrain == 0x16)
        return true;
    if (terrain == 0x17)
        return true;
    return false;
}

// 0x4C9AA0 - every land tile with water among its 8 neighbours becomes
// terrain 2 (beach); a beach tile without water nearby becomes 6.
MATCH_FUNC(0x4C9AA0)
void C_vt623A5C::MarkShore_4C9AA0()
{
    int hm1 = height - 1;
    int wm1 = width - 1;
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            if (IsWater_4C9A70(tiles[y][x].terrain))
                continue;
            char near_water = 0;
            if ((y > 0 && IsWater_4C9A70(tiles[y - 1][x].terrain))
                || (y < hm1 && IsWater_4C9A70(tiles[y + 1][x].terrain)))
                near_water = 1;
            if (x > 0) {
                if (IsWater_4C9A70(tiles[y][x - 1].terrain)
                    || (y > 0 && IsWater_4C9A70(tiles[y - 1][x - 1].terrain))
                    || (y < hm1 && IsWater_4C9A70(tiles[y + 1][x - 1].terrain)))
                    near_water = 1;
            }
            if (x < wm1) {
                if (IsWater_4C9A70(tiles[y][x + 1].terrain)
                    || (y > 0 && IsWater_4C9A70(tiles[y - 1][x + 1].terrain))
                    || (y < hm1 && IsWater_4C9A70(tiles[y + 1][x + 1].terrain)))
                    near_water = 1;
            }
            if (near_water == 1)
                tiles[y][x].terrain = 2;
            else if (tiles[y][x].terrain == 2)
                tiles[y][x].terrain = 6;
        }
    }
}
