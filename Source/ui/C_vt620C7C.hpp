// C_vt620C7C — derived vtable class 0x620C7C (base C_vt621110, 0x621110).
// It overrides slots +0x04/+0x08/+0x0C/+0x10/+0x30/+0x34 and appends +0x64;
// the fields are inherited from C_vt621110. Only the implemented overrides are
// declared here; lifted ones (474480/474510/4746F0/474740/474260) come later.
#pragma once

#include "C_vt621110.hpp"

class C_vt620C7C : public C_vt621110 {
public:
    void Vt_474480(C_vt620C7C* src);
    void Vt_474510(float v, char id);
    void Vt_474550(float v, int id);
    void Vt_474590(float v, int id);
    void Vt_4746F0(int a1);
    void Vt_474740(int a1);
    void* Vt_474260();
    void* Vt_4742C0(S4778C0Arg* arg, int a2, int a3, int a4);   // +0x1C make
    int M_474400(short id);
    C_vt620C7C* D_473CB0(int flags);   // 0x473CB0 scalar deleting dtor
    void Save_474610(int fd);

    char field_118;               // +0x118
};

// 0x47A910 view (body in ui/C_vt620C7C.cpp; also called from ui/C_vt622368.cpp).
class S47A910 {
public:
    void M_47A910(unsigned char v);
};
