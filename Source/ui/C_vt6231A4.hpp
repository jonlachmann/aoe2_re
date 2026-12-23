// C_vt6231A4 — vtable class 0x6231A4. Owner header created by the S6 structure pass:
// methods are declared here as their bodies are folded out of TU-local views;
// the field layout and base class are not modelled yet.
#pragma once

#include "Function.hpp"
#include "ui/C_vt6230B0.hpp"

class C_vt6231A4 : public C_vt6230B0 {
public:
    void SetPos_4B9EF0(int a1, int a2, int a3, int a4);   // slot +0x0C (rect layout)
    C_vt6231A4* D_4B9E40(int flags);   // 0x4B9E40 scalar deleting dtor (slot 0)
    void Dtor_4B9E60();
    C_vt6231A4* Ctor_4B9E20();
};
