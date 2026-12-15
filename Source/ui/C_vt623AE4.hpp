// C_vt623AE4 — vtable class 0x623AE4. Owner header created by the S6 structure pass:
// methods are declared here as their bodies are folded out of TU-local views;
// the field layout and base class are not modelled yet.
#pragma once

#include "Function.hpp"
#include "C_vt6237E0.hpp"

class C_vt623AE4 : public C_vt6237E0 {   // ctor 0x4C9FA0 runs base ctor 0x4C0AE0
public:
    C_vt623AE4* Init_4C9FA0(int a1, int a2, int a3, int a4);
    C_vt623AE4* D_4C9FD0(int flags);   // 0x4C9FD0 scalar deleting dtor (slot 0)
    C_vt623AE4* Init_4CA000(int a1);
    char M_4CA020(int a1, int a2, int a3, int a4, char a5);
    char M_4CA060();
    void M_4CA070(int a1);             // slot 8
    void M_4CA390();                   // slot 0xC
    void M_4CA540();                   // slot 0x10
    void M_4CAC30();                   // slot 0x14
    void M_4CACC0();
};
