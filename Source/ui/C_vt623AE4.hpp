// RGE_RMM_Standard_Module — vtable class 0x623AE4. Owner header created by the S6 structure pass:
// methods are declared here as their bodies are folded out of TU-local views;
// the field layout and base class are not modelled yet.
#pragma once
#include "ptrint.h"

#include "Function.hpp"
#include "C_vt6237E0.hpp"

// vtable 0x623AE4 (was C_vt623AE4)
class RGE_RMM_Standard_Module : public RGE_RMM_Database_Module {   // ctor 0x4C9FA0 runs base ctor 0x4C0AE0
public:
    RGE_RMM_Standard_Module* Ctor_4C9FA0(PTRINT a1, PTRINT a2, PTRINT a3, PTRINT a4);
    RGE_RMM_Standard_Module* D_4C9FD0(int flags);   // 0x4C9FD0 scalar deleting dtor (slot 0)
    RGE_RMM_Standard_Module* Init_4CA000(int a1);
    char Generate_4CA020(PTRINT a1, int a2, int a3, int a4, char a5);
    char Reset_4CA060();
    void Dtor_4C9FF0();
    void InitLands_4CA070(int a1);             // slot 8
    void InitTerrain_4CA390();                   // slot 0xC
    void InitObjects_4CA540();                   // slot 0x10
    void InitElevation_4CAC30();                   // slot 0x14
    void InitShallows_4CACC0();
};
