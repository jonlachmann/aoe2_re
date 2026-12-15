// Comm-object (C_global_66451C) row-table bodies; the class-map cluster
// "C_cluster_42AEE0" is the same object (0x425750 calls 0x42AE50 on itself).
#include "C_global_66451C.hpp"

extern void __cdecl Free_5F90B0(void* p);



// 0x42AF40 — count occupied 56-byte records under the +0x1DD8 base pointer.
MATCH_FUNC(0x42AF40)
int C_global_66451C::Count_42AF40()
{
    int result = 0;
    int* v2 = &rows_1DD8->field_4;
    int v3 = 502;
    do {
        if (*v2)
            ++result;
        v2 += 14;
        --v3;
    } while (v3);
    return result;
}

MATCH_FUNC(0x42AF60)
void C_global_66451C::ClearGtdAcks_42AF60(int arg)
{
    for (int k = 0; k < 0x1f6; k++)
        rows_1DD8[k].slot_10[arg] = 0;
}

// 0x42AE50 — release the 0x1F5 records in the +0x1DDC 0x18-stride array and
// the 0x1F5 rows in the +0x1DD8 0x38-stride array: free each head pointer and
// zero the head fields; the wide rows also clear their +0x10 0x28-byte tail.
// One shared unsigned counter for both loops: separate per-loop counters make
// VC6 compute the second row pointer as `mov esi,ebx; add esi,edx`.
MATCH_FUNC(0x42AE50)
void C_global_66451C::M_42AE50()
{
    unsigned int i;
    for (i = 0; i < 0x1F5; i++)
    {
        R42AE50Row18* e = rows_1DDC + i;
        if (e->field_0 != 0)
            Free_5F90B0((void*)e->field_0);
        e->field_0 = 0;
        e->field_4 = 0;
        e->field_8 = 0;
        e->field_c = 0;
        e->field_10 = 0;
    }
    for (i = 0; i < 0x1F5; i++)
    {
        S42AF60Row* e = rows_1DD8 + i;
        e->field_0 = 0;
        if (e->field_8 != 0)
            Free_5F90B0((void*)e->field_8);
        e->field_8 = 0;
        e->field_4 = 0;
        e->field_c = 0;
        for (int k = 0; k < 10; k++)
            e->slot_10[k] = 0;
    }
}

// 0x42AEE0 — drop every stored +0x1DDC block whose key matches the player's
// +0x1E44 entry: free the head pointer and clear the row.
MATCH_FUNC(0x42AEE0)
void C_global_66451C::FreeGtdFrom_42AEE0(int player)
{
    for (unsigned int i = 0; i <= 501; i++)
    {
        if (rows_1DDC[i].field_c == dpId_1e44[player])
        {
            R42AE50Row18* e = rows_1DDC + i;
            if (e->field_0 != 0)
                Free_5F90B0((void*)e->field_0);
            e->field_0 = 0;
            e->field_4 = 0;
            e->field_8 = 0;
            e->field_c = 0;
            e->field_10 = 0;
        }
    }
}

// 0x42AF90 — forget player `player`: clear its row slots (0x42AF60) and its
// stored blocks (0x42AEE0).
MATCH_FUNC(0x42AF90)
void C_global_66451C::ClearPlayerGtd_42AF90(int player)
{
    ClearGtdAcks_42AF60(player);
    FreeGtdFrom_42AEE0(player);
}

#ifndef MATCHED_NATIVE
#include <string.h>
extern "C" void* __cdecl sub_5F8F60(unsigned int n);
extern void __cdecl sub_4378C0(int a1, ...);
extern int g_669558;
extern int g_665348;
extern "C" __declspec(dllimport) unsigned long __stdcall timeGetTime(void);
typedef void (__cdecl *Log2Fn_42AFB0)(int h, const char* s);

// 0x42AFB0 — store a copy of a guaranteed-delivery block in the first free
// +0x1DDC row (unless (id, key) is already stored); 1 always.
// WIP: one SIB order only: the `rows[i].field_8 = size` store is
// [ebx+edx+8] in the original, ours [edx+ebx+8]. Tried (rows + i)->,
// (i + rows)->, i[rows], char-offset casts, a cached rows local (worse),
// permute.py (+--types) stuck at 14.
// W5-01: same SIB-order family as 0x414D30/0x416610/0x41C330 (see the
// 0x414D30 note in app/C_vt61D890.cpp): context-dependent, not spelling.
WIP_FUNC(0x42AFB0)
int C_global_66451C::StoreGtd_42AFB0(int id, void* data, unsigned int size, int key, int a5)
{
    unsigned int i;
    for (i = 0; i <= 0x1f5; i++) {
        if (rows_1DDC[i].field_4 == id && rows_1DDC[i].field_c == key)
            return 1;
    }
    for (i = 0; i < 0x1f5; i++) {
        if (rows_1DDC[i].field_8 == 0 && size) {
            rows_1DDC[i].field_8 = size;
            R42AE50Row18* e = &rows_1DDC[i];
            e->field_0 = (int)sub_5F8F60(e->field_8);
            if (e->field_0) {
                memcpy((void*)e->field_0, data, e->field_8);
                e->field_8 = size;
            }
            rows_1DDC[i].field_4 = id;
            rows_1DDC[i].field_c = key;
            rows_1DDC[i].field_10 = a5;
            return 1;
        }
    }
    ((Log2Fn_42AFB0)sub_4378C0)(g_669558, "+++ DID NOT STORE:  ");
    return 1;
}

// 0x42B0B0 — queue a guaranteed-delivery message in the first free +0x1DD8
// row: copy of the data, the per-player flags (count+1 ints), the time.
MATCH_FUNC(0x42B0B0)
int C_global_66451C::QueueGtd_42B0B0(int id, void* data, unsigned int size, int* flags)
{
    if (multiplayer_10e4) {
        if (!gtdEnabled_1dcc)
            ((Log2Fn_42AFB0)sub_4378C0)(g_669558, "+++!RGEGTD Store");
        else {
            for (unsigned int i = 0; i < 0x1f5; i++) {
                if (rows_1DD8[i].field_4 == 0) {
                    rows_1DD8[i].field_c = size;
                    if (size) {
                        S42AF60Row* e = &rows_1DD8[i];
                        e->field_8 = (int)sub_5F8F60(e->field_c);
                        if (e->field_8) {
                            memcpy((void*)e->field_8, data, e->field_c);
                            e->field_c = size;
                        }
                    }
                    rows_1DD8[i].field_4 = id;
                    memcpy(rows_1DD8[i].slot_10, flags, count_12d8 * 4 + 4);
                    rows_1DD8[i].field_0 = timeGetTime();
                    return 1;
                }
            }
            return 0;
        }
    }
    return 0;
}

// 0x42B1C0 — send the guaranteed-delivery ACK 'A' {v} to `player`.
#include "game/C_cluster_424BC0.hpp"
MATCH_FUNC(0x42B1C0)
int C_global_66451C::SendGtdAck_42B1C0(int v, int player)
{
    if (!gtdEnabled_1dcc) {
        ((Log2Fn_42AFB0)sub_4378C0)(g_669558, "!RGEGTD Ack");
        return 0;
    }
    char* m = (char*)sub_5F8F60(8);
    m[0] = 0x41;
    *(int*)(m + 4) = v;
    if (g_665348) {
        long hr = Send_427510(g_665348, dpId_1e44[player], 0, m, 8);
        bytesTx_12c0 += 8;
        fastTxBytes_4718 += 8;
        Free_5F90B0(m);
        if (!hr)
            return 1;
        errors_1604->ReportError_424C20(hr, "GTD ACK");
    }
    return 0;
}
#endif
