#include "C_cluster_4EE210.hpp"
#include "matched_mem.h"

#include "sim/C_vt62C1E0.hpp"   // game object g_game_6645c4
extern int g_740690;

// 0x4EE210 — do nothing when the +0x90 subobject is null; otherwise fill the
// +0x08/+0x0C fields with 0x521090(0x654658/0x654648, 0, 0, 8) while they equal
// -1, and when the 0x740690 one-shot flag is clear, run one update pair through
// 0x521780/0x5215F0 if the +0x84 gate object's +0x254 value is above -0x2328,
// then set 0x740690 = 1.
MATCH_FUNC(0x4EE210)
void Free_4EE210()
{
    TSound_Driver* sub = (((T4EE210Global*)ADDR(g_game_6645c4)))->field_90;
    if (sub == 0)
        return;
    if ((((T4EE210Global*)ADDR(g_game_6645c4)))->field_8 == -1)
        (((T4EE210Global*)ADDR(g_game_6645c4)))->field_8 = sub->LoadEx_521090(0x654658, 0, 0, 8);
    if ((((T4EE210Global*)ADDR(g_game_6645c4)))->field_c == -1)
        (((T4EE210Global*)ADDR(g_game_6645c4)))->field_c = sub->LoadEx_521090(0x654648, 0, 0, 8);
    if (g_740690 != 0)
        return;
    if ((((T4EE210Global*)ADDR(g_game_6645c4)))->field_84 != 0)
    {
        int v = ((T4EE210Gate*)(((T4EE210Global*)ADDR(g_game_6645c4)))->field_84)->field_254;
        if (v > -0x2328)
        {
            (((T4EE210Global*)ADDR(g_game_6645c4)))->field_90->SetVolume_521780(
                (((T4EE210Global*)ADDR(g_game_6645c4)))->field_8, v);
            (((T4EE210Global*)ADDR(g_game_6645c4)))->field_90->Play_5215F0(
                (((T4EE210Global*)ADDR(g_game_6645c4)))->field_8);
        }
    }
    g_740690 = 1;
}

// 0x4EE2D0 — clear the +0x08/+0x0C keys of the global object when its +0x90
// child exists: for each key, if 0x5217F0 accepts it release through 0x521720,
// then always release through 0x521470. After releasing the first key set +0x08
// to -1; after the second set +0x0C to -1 (both reuse one -1 register).
MATCH_FUNC(0x4EE2D0)
void sub_4EE2D0()
{
    TRIBE_Game* g = g_game_6645c4;
    TSound_Driver* child = g->soundManager_90;
    int a = g->sound_08;
    int b = g->sound_0C;
    if (child != 0)
    {
        if (child->IsPlaying_5217F0(a) != 0)
            child->Stop_521720(a);
        if (child->IsPlaying_5217F0(b) != 0)
            child->Stop_521720(b);
        child->Release_521470(a);
        g_game_6645c4->sound_08 = -1;
        child->Release_521470(b);
        g_game_6645c4->sound_0C = -1;
    }
}
