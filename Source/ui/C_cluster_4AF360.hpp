// C_cluster_4AF360 — ui cluster anchored at 0x4AF360. This TU carries the
// byte-verified two-table setter (0x4AF4D0): int table +0x158, short table
// +0x17C, and the shared self-refresh slot +0x20.
#pragma once

#include "Function.hpp"

class C_cluster_4AF360 {
public:
    virtual void slot_00();
    virtual void slot_01();
    virtual void slot_02();
    virtual void slot_03();
    virtual void slot_04();
    virtual void slot_05();
    virtual void slot_06();
    virtual void slot_07();
    virtual void Vt_20(int v);

    char pad_04[0x158 - 4];
    int array_158[9];             // +0x158, int values
    short array_17c[10];          // +0x17C, short flags
    int field_190;                // +0x190
    int field_194;                // +0x194
    int field_198;                // +0x198
    int field_19c;                // +0x19C

    void M_4AF360(int a1, int a2, int a3, int a4, int a5, int a6);
    void M_4AF4D0(short index, int value, short flag);
};
