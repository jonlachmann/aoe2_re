// TCommandQueue — this-edge cluster; bounded record array.
#pragma once
#include "ptrint.h"

#include "Function.hpp"

// Record layout used by 0x437490/0x437760: 36 bytes with the key at +0x10,
// the byte mode at +0x08, the state at +0x1C and the count at +0x14.
struct R437490Row {
    int order_0;                  // +0x00
    int turn_4;                  // +0x04
    unsigned char seq_8;        // +0x08
    char pad_9[0x0c - 0x9];
    void* data_c;                  // +0x0C
    int player_10;                 // +0x10 key
    unsigned size_14;            // +0x14 count
    int field_18;                 // +0x18
    int state_1c;                 // +0x1C state, -1 when pending
    char pad_20[4];               // +0x20..+0x24
    R437490Row* Init_4373F0();    // 0x4373F0 ctor: an empty row
};

// was C_cluster_437740
class TCommandQueue {
public:
    int last_0;                  // +0x00
    unsigned last_index_4;             // +0x04 last record index
    unsigned count;               // +0x08 bound used by 0x437740
    char pad_c[0x10c - 0xc];
    int seqTurn_10c;                // +0x10C
    unsigned char seq_110;      // +0x110
    char pad_111[0x114 - 0x111];
    R437490Row* records;          // +0x114, stride 36 bytes
    int table_118[0x1f4];         // +0x118..+0x8E8 filled with -1
    int field_8e8;                // +0x8E8
    int next_8ec;                // +0x8EC
    int field_8f0;                // +0x8F0
    char pad_8f4[0x8fc - 0x8f4];  // +0x8F4..+0x8FC
    int cmdTally_8fc[0x20];          // +0x8FC..+0x97C cleared
    int tallyCol_97c;                // +0x97C
    int maxCmds_980;                // +0x980
    int maxPlayer_984;                // +0x984
    int maxTurn_988;                // +0x988
    int field_98c;                // +0x98C

    int M_437410();               // 0x437410 M_437420(0, 0): every row
    int M_437420(unsigned int a1, unsigned int a2); // 0x437420 mark the rows of turns a1..a2
    int Resize_437210(unsigned n);
    void MarkRecord_437740(unsigned index);
    void FlushPlayer_437490(PTRINT key);
    int Add_437520(int a1, PTRINT a2, int a3, int a4, unsigned char a5, int a6, int a7); // 0x437520
    PTRINT NextPending_437760(int* a1);        // 0x437760
    PTRINT NextForTurn_4377C0(unsigned int t, int* a2); // 0x4377C0
    unsigned char NextSeq_437880(int a1); // 0x437880
    TCommandQueue* Init_437100(int a1);
    void Free_4371A0();           // 0x4371A0 delete[] records
    int Tally_4376D0(int row);    // 0x4376D0 quarter of a +0x8FC tally row
    void GetHighest_437710(int* a, int* b, int* c);
};
