#include "C_cluster_51FB60.hpp"
#include "sim/C_cluster_520720.hpp"

#ifndef MATCHED_NATIVE
void __cdecl sub_4BE980(int fd, char* buf, int n);   // read n bytes from fd
void* __cdecl sub_5F8FF0(int n, int size);            // calloc

// new(0x20) wave object; its constructor is 0x520720 (C_cluster_520720::M_520720).
class TWave51F {
public:
    char pad_00[0x20];
    TWave51F(int a1, int a2, int a3);
};
TWave51F::TWave51F(int a1, int a2, int a3)
{
    ((C_cluster_520720*)this)->M_520720(a1, a2, a3);
}
#endif

// 0x51FA70 — load from a text file (constructor body): "%hd" item count, then
// per item "<resource> <name> <prob> <civ> <player>"; names get ".wav".
extern "C" int __cdecl sub_5FE1FC(void* f, char* fmt, ...);   // fscanf
typedef int (__cdecl* TScan1_51FA70)(void* f, char* fmt, short* a);
typedef int (__cdecl* TScan5_51FA70)(void* f, char* fmt, int* res, char* name, short* p, short* c, short* pl);
#pragma intrinsic(strcat)
MATCH_FUNC(0x51FA70)
C_cluster_51FB60* C_cluster_51FB60::InitText_51FA70(void* f, short id)
{
#ifndef MATCHED_NATIVE
    id_0c = id;
    playDelay_00 = 0;
    ((TScan1_51FA70)sub_5FE1FC)(f, (char*)0x652e58, &count_02);
    if (count_02 > 0) {
        items_04 = (TSoundItem51F*)sub_5F8FF0(count_02, 0x28);
        for (int i = 0; i < count_02; i++) {
            ((TScan5_51FA70)sub_5FE1FC)(f, (char*)0x655af4, &items_04[i].resource_10, items_04[i].name_00,
                                         &items_04[i].prob_14, &items_04[i].civ_16, &items_04[i].player_18);
            strcat(items_04[i].name_00, (char*)0x655478);
            items_04[i].wave_1c = 0;
        }
    } else {
        items_04 = 0;
    }
    cache_08 = 300000;
#endif
    return this;
}
#pragma function(strcat)

// 0x51FB60 — load from the data file (constructor body).
MATCH_FUNC(0x51FB60)
C_cluster_51FB60* C_cluster_51FB60::Init_51FB60(int fd, int a2)
{
#ifndef MATCHED_NATIVE
    sub_4BE980(fd, (char*)&id_0c, 2);
    sub_4BE980(fd, (char*)&playDelay_00, 2);
    sub_4BE980(fd, (char*)&count_02, 2);
    sub_4BE980(fd, (char*)&cache_08, 4);
    if (count_02 > 0) {
        items_04 = (TSoundItem51F*)sub_5F8FF0(count_02, 0x28);
        for (int i = 0; i < count_02; i++) {
            sub_4BE980(fd, items_04[i].name_00, 0xd);
            sub_4BE980(fd, (char*)&items_04[i].resource_10, 4);
            sub_4BE980(fd, (char*)&items_04[i].prob_14, 2);
            sub_4BE980(fd, (char*)&items_04[i].civ_16, 2);
            sub_4BE980(fd, (char*)&items_04[i].player_18, 2);
            items_04[i].wave_1c = (C_cluster_520720*)new TWave51F(a2, (int)&items_04[i], items_04[i].resource_10);
            items_04[i].state_20 = 2;
        }
    } else {
        items_04 = 0;
    }
#endif
    return this;
}

// 0x51FCB0 — release every item's wave and the item table.
extern void __cdecl sub_5F90B0(void* p);
MATCH_FUNC(0x51FCB0)
void C_cluster_51FB60::Free_51FCB0()
{
    playDelay_00 = 0;
    if (items_04) {
        for (int i = 0; i < count_02; i++) {
            items_04[i].name_00[0] = 0;
            C_cluster_520720* w = items_04[i].wave_1c;
            if (w) {
                w->Dtor_520740();
                sub_5F90B0(w);
                items_04[i].wave_1c = 0;
            }
        }
        sub_5F90B0(items_04);
        items_04 = 0;
        count_02 = 0;
    }
}

// 0x51FD20 — write the record to fd (header, then each item's name, resource,
// probability and filters).
extern void __cdecl sub_4BEBD0(int fd, void* data, int size);
MATCH_FUNC(0x51FD20)
void C_cluster_51FB60::Save_51FD20(int fd)
{
    sub_4BEBD0(fd, &id_0c, 2);
    sub_4BEBD0(fd, &playDelay_00, 2);
    sub_4BEBD0(fd, &count_02, 2);
    sub_4BEBD0(fd, &cache_08, 4);
    if (count_02 > 0) {
        for (int i = 0; i < count_02; i++) {
            sub_4BEBD0(fd, items_04[i].name_00, 0xd);
            sub_4BEBD0(fd, &items_04[i].resource_10, 4);
            sub_4BEBD0(fd, &items_04[i].prob_14, 2);
            sub_4BEBD0(fd, &items_04[i].civ_16, 2);
            sub_4BEBD0(fd, &items_04[i].player_18, 2);
        }
    }
}

// 0x51FDD0 — recreate every item's wave for sound system a2 (none when 0).
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x51FDD0)
void C_cluster_51FB60::Reload_51FDD0(int a2)
{
    for (int i = 0; i < count_02; i++) {
        C_cluster_520720* w = items_04[i].wave_1c;
        if (w) {
            w->Dtor_520740();
            sub_5F90B0(w);
        }
        if (a2)
            items_04[i].wave_1c = (C_cluster_520720*)new TWave51F(a2, (int)&items_04[i],
                                                                  items_04[i].resource_10);
        else
            items_04[i].wave_1c = 0;
        items_04[i].state_20 = 2;
    }
}
#endif

MATCH_FUNC(0x51FEB0)
void C_cluster_51FB60::Release_51FEB0(unsigned long now)
{
    if (count_02 > 0 && cache_08 > 0) {
        for (int i = 0; i < count_02; i++) {
            TSoundItem51F* it = &items_04[i];
            if (it->state_20 == 1 && now - it->time_24 > cache_08) {
                it->wave_1c->Release_520A40();
                items_04[i].state_20 = 2;
            }
        }
    }
}

#ifndef MATCHED_NATIVE
extern "C" __declspec(dllimport) unsigned long __stdcall timeGetTime(void);
#include "sim/C_vt62C1E0.hpp"   // game object g_6645c4
#include "engine-late/C_vt62D238.hpp"
extern unsigned char g_7407cc;
// Second name for C_cluster_520720::Play_520A80: the original keeps the
// mode-0 call site separate from the identical one VC6 would merge it with.
class TWavePlay51F { public: int Play_520A80(char a1); };
#endif

// 0x51FF10 — pick an item by weighted random among those matching the civ /
// player filters, set its pan and volume and play it (mode 2: don't restart).
MATCH_FUNC(0x51FF10)
void C_cluster_51FB60::Play_51FF10(int mode, int pan, int volume, short civ, short player)
{
#ifndef MATCHED_NATIVE
    if (g_7407cc)
        return;
    short n = count_02;
    if (n <= 0)
        return;
    int r = g_6645c4->world_41C->random_seed_90 * 100 / 0x7fff;
    for (int i = n - 1; i >= 0; i--) {
        TSoundItem51F* it = &items_04[i];
        if ((it->civ_16 == -1 || it->civ_16 == civ) && (it->player_18 == -1 || it->player_18 == player)) {
            r -= it->prob_14;
            if (r <= 0) {
                if (!items_04[i].wave_1c)
                    return;
                items_04[i].wave_1c->SetPan_520C10(pan);
                items_04[i].wave_1c->SetVolume_520BE0(volume);
                if (mode) {
                    if (mode == 2)
                        items_04[i].wave_1c->Play_520C90(0);
                    else
                        items_04[i].wave_1c->Play_520C90(1);
                } else
                    ((TWavePlay51F*)items_04[i].wave_1c)->Play_520A80(1);
                items_04[i].state_20 = 1;
                items_04[i].time_24 = timeGetTime();
                return;
            }
        }
    }
#endif
}

// 0x520030 — pick an item by weighted random (no civ / player filter);
// 0 when the chosen item has no wave.
MATCH_FUNC(0x520030)
TSoundItem51F* C_cluster_51FB60::Pick_520030()
{
#ifndef MATCHED_NATIVE
    short n = count_02;
    if (n <= 0)
        return 0;
    int r = g_6645c4->world_41C->random_seed_90 * 100 / 0x7fff;
    for (int i = 0; i < n; i++) {
        r -= items_04[i].prob_14;
        if (r <= 0) {
            if (items_04[i].wave_1c)
                return &items_04[i];
            break;
        }
    }
#endif
    return 0;
}

// 0x5200A0 — stop every item wave that is still playing.
MATCH_FUNC(0x5200A0)
void C_cluster_51FB60::Stop_5200A0()
{
    if (count_02 > 0) {
        for (int i = 0; i < count_02; i++) {
            if (items_04[i].wave_1c && items_04[i].wave_1c->IsPlaying_520C40())
                items_04[i].wave_1c->Stop_520BA0();
        }
    }
}
