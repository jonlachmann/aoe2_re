// C_vt6222D4 — vtable class 0x6222D4 (skeleton: Source/skeleton/ui/
// C_vt6222D4_6222D4.h holds all slots and lifted methods).
// This TU carries the vtable-pointer store (0x4A8310) and the initializer
// (0x4A8320). The object is huge (~0xce63c bytes): the initializer clears
// three large regions at +0x14, +0xfe18 and +0x4f61c, then sets the four
// tail fields at +0xce62c..+0xce638.
#pragma once

#include "Function.hpp"

extern void* __cdecl sub_5F8F60(int n);
extern void __cdecl sub_5F90B0(void* p);

// Growable id set filled by 0x4A9A00: data, count, (unused), capacity.
class TIdSet_4A9A00 {
public:
    int* data_00;                 // +0x00
    int count_04;                 // +0x04
    int field_08;                 // +0x08
    int cap_0c;                   // +0x0C
    // Append v unless present; grow to count+1 (at least cap+0x20) when full.
    void AddUnique(int v)
    {
        int j;
        for (j = 0; j < count_04 && j < cap_0c; j++)
            if (data_00[j] == v)
                return;
        if (count_04 > cap_0c - 1) {
            int n = count_04 + 1;
            int nc;
            if (n < cap_0c) {
                nc = n;
            } else {
                nc = cap_0c + 0x20;
                if (nc <= n)
                    nc = n;
            }
            int* p = (int*)sub_5F8F60(nc * 4);
            if (p) {
                for (j = 0; j < cap_0c && j < nc; j++)
                    p[j] = data_00[j];
                sub_5F90B0(data_00);
                data_00 = p;
                cap_0c = nc;
            }
        }
        data_00[count_04] = v;
        count_04++;
    }
};

class C_vt6222D4 {
public:
    void SetVt_4A8310();
    bool M_4A8320(int a1, int a2, int a3, int a4);
    C_vt6222D4* Hook_4A8240(int a1, int a2, int a3, int a4, int a5);
    bool Blocked_4A9680(int x, int y, int* ids, int n);
    void CopyIds_4A9A00(TIdSet_4A9A00* set);

    int vtbl_00;
    int field_04;
    int field_08;
    int field_0c;
    int field_10;
    char region_14[0xfe04];       // 0x14..0xfe18
    char region_fe18[0x3f804];    // 0xfe18..0x4f61c
    char region_4f61c[0x7f010];   // 0x4f61c..0xce62c
    int field_ce62c;
    int field_ce630;
    char field_ce634;
    char pad_ce635[3];
    int field_ce638;              // +0xCE638 id count (0x4A9710)
    int list_ce63c[0x80];         // +0xCE63C ids collected by 0x4A9710
    int field_ce83c;
    int field_ce840;
    int field_ce844;
    int field_ce848;
    C_vt6222D4* D_4A82F0(int flags);   // 0x4A82F0 scalar deleting dtor
};
