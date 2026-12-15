#include "Function.hpp"
#include "ui/S4ACC60.hpp"
#include "ui/S4AGetBulk.hpp"
#include "ui/S4ASetBulk.hpp"

// 0x4ACB80 — reset-slot one: only when the +0xA2 gate is clear.
MATCH_FUNC(0x4ACB80)
void S4ACC60::SetOne_4ACB80()
{
    if (field_a2 == 0)
        V1(1);
}

// 0x4ACBA0 — reset-slot two: only when the +0xA2 gate is clear.
MATCH_FUNC(0x4ACBA0)
void S4ACC60::SetTwo_4ACBA0()
{
    if (field_a2 == 0)
        V1(2);
}

// Local view of the +0x8C world for the 4ACBC0/4ACC80 scans.
class S4ACC60World {
public:
    char pad_00[0x48];
    short player_count;           // +0x48
    char pad_4a[0x4c - 0x4a];
    S4ACC60** players_4c;         // +0x4C
};

// 0x4ACBC0 — reset slot one on this player, then per other player: slot one
// when both sides are valid (+0x154) and neither holds the other in its +0xD4
// table, else slot two.
MATCH_FUNC(0x4ACBC0)
void S4ACC60::M_4ACBC0()
{
    SetOne_4ACB80();
    for (int i = 1; i < field_8C->player_count; i++) {
        if (i == player_id)
            continue;
        if (field_154 != 0 && M_4AD440(i) == 0 &&
            field_8C->players_4c[i]->M_4AD440(player_id) == 0 &&
            field_8C->players_4c[i]->field_154 != 0)
            field_8C->players_4c[i]->SetOne_4ACB80();
        else
            field_8C->players_4c[i]->SetTwo_4ACBA0();
    }
}

// 0x4ACC60 — clear gate -> the +0x84 score subobject's 0x5D17D0 state query;
// gate value 2 reports true without the query.
MATCH_FUNC(0x4ACC60)
bool S4ACC60::Check_4ACC60()
{
    if (field_a2 != 2)
        return field_84->M_5D17D0();
    return true;
}

// 0x4ACC80 — reset/scan gate: with +0xA2 == 2 or a <=1 player count it returns
// the true flag untouched; otherwise it zeroes `out` and scans players 1..count-1,
// failing when a player with a zero +0xD4 byte also reports zero through either
// 4AD440(player_id) or its +0x154 flag; `start` preserves the caller's `*out` so
// only an unchanged counter returns true.
// WIP: only stack/compare shape left. Ours reserves a frame slot for `ret`
// (extra `push ecx`, ret at [esp+0x10]) while the original reuses the dead
// argument slot ([esp+0x14]); the pre-loop count compare is 32-bit movsx in
// ours vs original 16-bit `cmp word [count],cx`; the tail return blocks are
// laid out in the opposite order (compiler shortcuts the second return).
// Permute --climb 6 plateau 62; tried o pointer local, inline/re-read array,
// i=ret, count<=i, goto vs direct returns.
// W4-04: `if (start >= 0 && *out != start) return 0; return ret;` reproduces
// the original tail (test ebx; jl; cmp [ebp],ebx; je; xor al,al) -- not yet
// applied here because the rest then drifts: ret still gets its own slot
// (push ecx) and `count <= 1` loads the short (`mov cx,[..]; cmp cx,1`)
// instead of the original's shared 1 in ecx (ret, compare, i = mov edi,ecx).
WIP_FUNC(0x4ACC80)
char S4ACC60::M_4ACC80(int* out)
{
    char ret = 1;
    int start = *out;
    int i = ret;
    if (field_a2 == 2)
        goto done;
    *out = 0;
    if (field_8C->player_count <= i)
        goto done;
    while (i < field_8C->player_count) {
        if (field_D4[i] == 0) {
            if (((S4ACC60*)field_8C->players_4c[i])->M_4AD440(player_id) != 0)
                goto fail;
            if (((S4ACC60*)field_8C->players_4c[i])->field_154 == 0)
                goto fail;
        }
        (*out)++;
        i++;
    }
    goto done;
fail:
    ret = 0;
done:
    if (start < 0)
        return ret;
    if (*out == start)
        return ret;
    return 0;
}

// 0x4AD420/0x4AD430 — set/get the +0x154 per-player valid flag byte.
MATCH_FUNC(0x4AD420)
void S4ASetBulk::SetByte_4AD420(unsigned char v)
{
    *(unsigned char*)((char*)this + 0x154) = v;
}

MATCH_FUNC(0x4AD430)
unsigned char S4AGetBulk::Get_4AD430()
{
    return *(unsigned char*)((char*)this + 0x154);
}

// 0x4AD440 — byte table at +0xD4 indexed by the index argument.
MATCH_FUNC(0x4AD440)
char S4ACC60::M_4AD440(int index)
{
    char* base = (char*)field_D4;
    return base[index];
}
