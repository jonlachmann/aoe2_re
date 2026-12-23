// tcommandqueue.cpp: TU050 of the original link order (0x437100-0x4378D0), low confidence; name: inferred: core nv:0x437740 TCommandQueue.
// Classes: nv:0x437410 nv:0x437740
// Assembled by Scripts/tu_move.py from Source/game/C_cluster_437410.cpp, Source/game/C_cluster_437740.cpp, Source/ui/C_pnl_edit.cpp; functions in address order (docs/source_layout.md).
// Left in their files (boundary not settled by the evidence): 0x4378C0.

// ---- from Source/game/C_cluster_437740.cpp
#include "ptrint.h"
#include "C_cluster_437740.hpp"
#include <string.h>
#include "globals.hpp"
extern PTRINT g_last_pending_msg_66536c;              // 0x66536C last taken message buffer
extern void __cdecl Hook_4378C0_V(PTRINT a1, ...);

// 0x437520 — store a message in the next ring slot (+0x8EC wraps at count):
// reset a live slot, copy the buffer, fill the row, bump the 8x4 tally at
// +0x8FC and track its maximum (+0x980/+0x984/+0x988); +0 = slot used.

class T4378C0Hook { public: void Hook_4378C0(); };
extern PTRINT g_last_turn_msg_665368;              // 0x665368 last taken message buffer (by turn)

// 36-byte record row (ctor 0x4373F0, dtor 0x4371D0); the _4371D0 suffix
// names the dtor for match.py.
struct T437210Row_4371D0 {
    int field_0;                  // +0x00
    int field_4;                  // +0x04
    unsigned char field_8;        // +0x08
    char pad_9[3];
    char* field_c;                // +0x0C owned buffer, field_14 bytes
    int field_10;                 // +0x10
    int field_14;                 // +0x14
    int field_18;                 // +0x18
    int field_1c;                 // +0x1C
    int field_20;                 // +0x20
    T437210Row_4371D0();          // 0x4373F0
    ~T437210Row_4371D0();         // 0x4371D0
};
typedef T437210Row_4371D0 T437210Row;

// ---- from Source/game/C_cluster_437410.cpp
// C_cluster_437410 — bodies moved out of free_game.cpp by owner evidence
// (class map or same-class address neighbours); declarations are local views.
#include "Function.hpp"
#include "C_cluster_437410.hpp"
#include "matched_mem.h"

// 0x437410 — free __cdecl call with two zero arguments.
extern int __stdcall sub_437420(int a1, int a2);

// 0x437420 — filtered stride-0x24 scan over the +0x114 table: count entries
// whose +0x04 value lies in [a1,a2] (or a1/a2 are both zero) and, for entries
// whose +0x14 is positive, dispatch the +0x740 callback with the index.
class T437420Entry {
public:
    char pad_00[4];
    unsigned int field_04;          // +0x04 value
    char pad_08[0x14 - 0x08];
    unsigned int field_14;          // +0x14
};

// 0x437100 — initializer: clamp the first argument to at least 0x14 and store
// it at +0x08; clear +0x00/+0x04/+0x10C/+0x8E8/+0x8EC/+0x8F0, set +0x110 = 1,
// fill the 0x1F4-int table at +0x118 with -1 and the 0x20-int table at +0x8FC
// with 0, invoke 0x437210(count), then set +0x984/+0x988 = -1, clear
// +0x980/+0x97C/+0x98C/+0x114 and return this. The fills are plain loops
// (VC6 turns them into rep stosd with the lea edi first; memset puts it last).
MATCH_FUNC(0x437100)
TCommandQueue* TCommandQueue::Init_437100(int a1)
{
    if (a1 < 0x14)
        a1 = 0x14;
    count = a1;
    last_0 = 0;
    last_index_4 = 0;
    seqTurn_10c = 0;
    next_8ec = 0;
    field_8f0 = 0;
    seq_110 = 1;
    field_8e8 = 0;
    for (int i = 0; i < 0x1f4; i++)
        table_118[i] = -1;
    for (int j = 0; j < 0x20; j++)
        cmdTally_8fc[j] = 0;
    maxPlayer_984 = -1;
    maxCmds_980 = 0;
    maxTurn_988 = -1;
    tallyCol_97c = 0;
    field_98c = 0;
    records = 0;
    Resize_437210(count);
    return this;
}

// 0x4371A0 — delete[] the record array (row dtor 0x4371D0).
MATCH_FUNC(0x4371A0)
void TCommandQueue::Free_4371A0()
{
    if (records)
        delete[] (T437210Row*)records;
}

// 0x4371D0 — row dtor: reset the row (state -1) and free its +0xC buffer.
MATCH_FUNC(0x4371D0)
T437210Row_4371D0::~T437210Row_4371D0()
{
    field_0 = 0;
    field_4 = 0;
    field_8 = 0;
    field_10 = 0;
    field_14 = 0;
    field_18 = 0;
    field_1c = -1;
    if (field_c)
        delete field_c;
    field_c = 0;
}

// 0x437210 — grow the record array to n+1 rows (fails when n < count):
// new[] of 36-byte rows (ctor 0x4373F0, dtor 0x4371D0), copy every live row
// (count +0x14 nonzero) with a fresh copy of its +0xC buffer, delete[] the old
// array, then records = new, count = n (+4 = n too).
MATCH_FUNC(0x437210)
int TCommandQueue::Resize_437210(unsigned n)
{
#ifdef MATCHED_NATIVE
    // ponytail: native boot keeps the pre-match stub result; the rows' ctor
    // (0x4373F0) is still a weak stub, so new[] here faults. Drop when it's native.
    return 0;
#endif
    if (n < count)
        return 0;
    T437210Row* p = new T437210Row[n + 1];
    if (p == 0)
        return 0;
    last_index_4 = n;
    if (records != 0)
    {
        for (unsigned i = 0; i <= count; i++)
        {
            if (((T437210Row*)records)[i].field_14 != 0)
            {
                p[i].field_0 = 0;
                p[i].field_4 = 0;
                p[i].field_8 = 0;
                p[i].field_10 = 0;
                p[i].field_14 = 0;
                p[i].field_18 = 0;
                p[i].field_1c = -1;
                p[i].field_0 = ((T437210Row*)records)[i].field_0;
                p[i].field_4 = ((T437210Row*)records)[i].field_4;
                p[i].field_8 = ((T437210Row*)records)[i].field_8;
                int len = ((T437210Row*)records)[i].field_14;
                char* src = ((T437210Row*)records)[i].field_c;
                p[i].field_c = new char[len + 1];
                if (p[i].field_c != 0)
                    memcpy(p[i].field_c, src, len);
                p[i].field_10 = ((T437210Row*)records)[i].field_10;
                p[i].field_14 = ((T437210Row*)records)[i].field_14;
                p[i].field_18 = ((T437210Row*)records)[i].field_18;
            }
        }
        delete[] (T437210Row*)records;
    }
    records = (R437490Row*)p;
    count = n;
    return 1;
}

MATCH_FUNC(0x4373F0)
TCommandQueue* TCommandQueue::Init_4373F0()
{
    int zero = 0;
    *(int*)((char*)this) = zero;
    this->last_index_4 = zero;
    *(unsigned char*)((char*)this + 8) = zero;
    this->f_10 = zero;
    this->f_14 = zero;
    this->f_18 = zero;
    this->f_1c = -1;
    this->f_c = zero;
    return this;
}

MATCH_FUNC(0x437410)
int __cdecl sub_437410()
{
    return sub_437420(0, 0);
}

MATCH_FUNC(0x437420)
int C_cluster_437410::M_437420(unsigned int a1, unsigned int a2)
{
    int n = 0;
    for (unsigned int i = 0; i <= entry_count_04; i++)
    {
        unsigned int v = ((T437420Entry*)((char*)entries_114 + i * 0x24))->field_04;
        if ((v >= a1 && v <= a2) || (a1 == 0 && a2 == 0))
        {
            n++;
            if (((T437420Entry*)((char*)entries_114 + i * 0x24))->field_14 > 0)
                MarkRecord_437740(i);
        }
    }
    return n;
}

// 0x437490 — for every record whose key matches, whose count is nonzero and
// whose state is still -1, report the entry through the empty 0x4378C0 logger
// and mark it through 0x437740.
// Indexed records[i] in every use (no row-pointer local) and one && test:
// a local row pointer makes VC6 hoist the key into a register.
MATCH_FUNC(0x437490)
void TCommandQueue::FlushPlayer_437490(PTRINT key)
{
    Hook_4378C0_V(g_debug_log_669558, 0x650EAC, key);
    for (unsigned int i = 0; i <= last_index_4; i++)
    {
        if (records[i].player_10 == key && records[i].size_14 > 0 && records[i].state_1c == -1)
        {
            Hook_4378C0_V(g_debug_log_669558, 0x650E64, i, records[i].seq_8, records[i].turn_4,
                          records[i].player_10, records[i].size_14, records[i].field_18,
                          records[i].order_0);
            this->MarkRecord_437740(i);
        }
    }
}

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x437520)
int TCommandQueue::Add_437520(int a1, PTRINT a2, int a3, int a4, unsigned char a5, int a6, int a7)
{
    int idx = next_8ec;
    next_8ec = idx + 1;
    if (idx + 1 == count)
        next_8ec = 0;
    if (records[idx].size_14 != 0)
    {
        R437490Row* r = &records[idx];
        r->order_0 = 0;
        r->turn_4 = 0;
        r->seq_8 = 0;
        r->player_10 = 0;
        r->size_14 = 0;
        r->field_18 = 0;
        r->state_1c = -1;
        if (r->data_c != 0)
            operator delete(r->data_c);
        r->data_c = 0;
    }
    R437490Row* r = &records[idx];
    r->data_c = (void*)(PTRINT)operator new(a3 + 1);
    if (r->data_c != 0)
        memcpy(r->data_c, (void*)a2, a3);
    records[idx].size_14 = a3;
    records[idx].seq_8 = (unsigned char)a5;
    records[idx].turn_4 = a1;
    records[idx].player_10 = a4;
    records[idx].order_0 = a4 * 1000 + (unsigned char)a5;
    records[idx].field_18 = a6;
    records[idx].state_1c = -1;
    if (a7 > 0 && a7 < 9)
    {
        int k = a7 - 1;           // tally rows: table_8fc as [8][4]
        ((int(*)[4])cmdTally_8fc)[k][tallyCol_97c]++;
        if (((int(*)[4])cmdTally_8fc)[k][tallyCol_97c] > maxCmds_980)
        {
            maxCmds_980 = ((int(*)[4])cmdTally_8fc)[k][tallyCol_97c];
            maxPlayer_984 = a7;
            maxTurn_988 = a1;
        }
    }
    last_0 = idx;
    return 1;
}
#endif

// 0x4376D0 — a quarter of the sum of tally row `row` (+0x8FC, [8][4]).
MATCH_FUNC(0x4376D0)
int TCommandQueue::Tally_4376D0(int row)
{
    int sum = 0;
    for (int k = 0; k < 4; k++)
        sum += ((int(*)[4])cmdTally_8fc)[row][k];
    return (int)(sum * 0.25);
}

MATCH_FUNC(0x437710)
void TCommandQueue::GetHighest_437710(int* a, int* b, int* c)
{
    *a = this->maxCmds_980;
    *b = this->maxPlayer_984;
    *c = this->maxTurn_988;
}

// 0x437740 — when the index is below count, mark dword +28 in the 36-byte
// record and return the byte index times nine; invalid indices pass through.
MATCH_FUNC(0x437740)
int TCommandQueue::MarkRecord_437740(unsigned index)
{
    int result = index;
    if (index < this->count) {
        result = 9 * index;
        *(int*)((char*)this->records + 4 * result + 28) = 1;
    }
    return result;
}

// 0x437760 — take the first pending row (count nonzero, state -1): return its
// buffer (also kept in 0x66536C), its count through a1, and mark it.
MATCH_FUNC(0x437760)
PTRINT TCommandQueue::NextPending_437760(int* a1)
{
    for (unsigned i = 0; i <= last_index_4; i++)
    {
        if (records[i].size_14 > 0 && records[i].state_1c == -1)
        {
            g_last_pending_msg_66536c = (PTRINT)records[i].data_c;
            *a1 = records[i].size_14;
            MarkRecord_437740(i);
            return g_last_pending_msg_66536c;
        }
    }
    return 0;
}

// 0x4377C0 — take the pending row for turn `t` with the lowest +0 sequence:
// return its buffer (also kept in 0x665368), its count through a2 (when
// *a2 is nonzero), and mark it. Stale rows (older turn, t > 15) hit the
// empty 0x4378C0 hook.
MATCH_FUNC(0x4377C0)
PTRINT TCommandQueue::NextForTurn_4377C0(unsigned int t, int* a2)
{
    unsigned int best = 0xffffffff;
    int found = -1;
    for (unsigned i = 0; i <= last_index_4; i++)
    {
        if (records[i].order_0 && records[i].size_14 && records[i].state_1c == -1)
        {
            if ((unsigned)records[i].turn_4 < t && t > 0xf)
                ((T4378C0Hook*)this)->Hook_4378C0();
            if ((unsigned)records[i].order_0 < best && (unsigned)records[i].turn_4 == t)
            {
                best = records[i].order_0;
                found = i;
            }
        }
    }
    if (found == -1)
        return 0;
    if (*a2)
        *a2 = records[found].size_14;
    g_last_turn_msg_665368 = (PTRINT)records[found].data_c;
    MarkRecord_437740(found);
    return g_last_turn_msg_665368;
}

// 0x437880 — repeat counter: a new key restarts it at 1 (returns 1); the
// same key bumps +0x110 and returns it, 0 once it reaches 0xFF.
// Store +0x110 before +0x10C and assign the result separately from its
// declaration: then VC6 stores imm 1 and loads `mov al,1` (Scripts/permute.py).
MATCH_FUNC(0x437880)
unsigned char TCommandQueue::NextSeq_437880(int a1)
{
    if (a1 != seqTurn_10c)
    {
        seq_110 = 1;
        seqTurn_10c = a1;
        unsigned char r;
        r = 1;
        return r;
    }
    if ((unsigned char)++seq_110 < 0xff)
        return seq_110;
    return 0;
}
