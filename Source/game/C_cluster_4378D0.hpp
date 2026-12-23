// TServiceProviderList — the 0x2584-byte DirectPlay service-provider list: 100
// 0x60-byte rows and the row count at +0x2580. Constructor 0x4378D0
// enumerates the providers through DirectPlayEnumerateA with the callback
// 0x437AD0; accessors 0x437950..0x437AA0. Owner header created by the S7
// structure pass from the per-function views of C_cluster_4378D0.cpp.
// The screen at ui/C_vt6251E4 keeps one at +0x9F8 (its T4F0D70Svc view).
#pragma once
#include "ptrint.h"

#include "Function.hpp"

struct G4379E0 { int d0, d1, d2, d3; };   // provider GUID

struct R437990Row {               // 0x60 bytes
    char name_0[0x50];            // +0x00
    G4379E0* guid_50;             // +0x50
    int field_54;                 // +0x54
    int field_58;                 // +0x58
    int usable_5c;                 // +0x5C usable (DirectPlayCreate worked)
};

// was C_cluster_4378D0
class TServiceProviderList {
public:
    R437990Row rows[100];         // +0x0000
    int count_2580;               // +0x2580 row count (last row index)
    TServiceProviderList* EnumProviders_4378D0();
    int GetCount_437950();
    int Inc_437960();
    int* Get_437970(int a2);
    int SetName_437990(int i, char* name);
    G4379E0 GetGuid_4379E0(int i);
    void SetGuid_437A40(int i, PTRINT v);
    int GetUsable_437A70(int i);
    void SetUsable_437AA0(int i, int v);
};
