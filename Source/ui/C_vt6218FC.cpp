// C_vt6218FC — vtable class 0x6218FC. Authoritative owner TU for the base
// formation/form-list class (anchor 0x488330): its scalar deleting destructor
// and destructor body, in address order. The +0xA8 order-list view is shared
// through ui/TUGOrder.hpp.
#include "ui/C_vt6218FC.hpp"
#include "ui/TUGOrder.hpp"

extern void __cdecl sub_5F90B0(void* p);

MATCH_FUNC(0x488330)
C_vt6218FC* C_vt6218FC::D_488330(int flags)
{
    ((C_vt6218FC*)this)->Other_488350();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

// 0x488350 — vtable-0x6218FC destructor body: delete the +0xA8 order list.
MATCH_FUNC(0x488350)
void C_vt6218FC::Other_488350()
{
    TUGOrder* p = a8;
    *(int*)this = 0x6218fc;
    if (p)
        delete p;
}

// Accessor view for the base vtable slot at +0x98, used by 0x488380.
class T488380Vt {
public:
    virtual void s00(); virtual void s01(); virtual void s02(); virtual void s03();
    virtual void s04(); virtual void s05(); virtual void s06(); virtual void s07();
    virtual void s08(); virtual void s09(); virtual void s10(); virtual void s11();
    virtual void s12(); virtual void s13(); virtual void s14(); virtual void s15();
    virtual void s16(); virtual void s17(); virtual void s18(); virtual void s19();
    virtual void s20(); virtual void s21(); virtual void s22(); virtual void s23();
    virtual void s24(); virtual void s25(); virtual void s26(); virtual void s27();
    virtual void s28(); virtual void s29(); virtual void s30(); virtual void s31();
    virtual void s32(); virtual void s33(); virtual void s34(); virtual void s35();
    virtual void s36(); virtual void s37(); virtual void s38(int a, int b);   // +0x98
};

// 0x488380 — reject near-parallel input (dot not above 0.05), then normalize
// the a/b copies and their cross product: write the three vectors into
// +0x40/+0x4C/+0x58 (duplicated into +0x10/+0x1C/+0x28 when c==1) and call
// the base slot +0x98 with (0,1).
MATCH_FUNC(0x488380)
int C_vt6218FC::M_488380(Vector3 a, Vector3 b, int c)
{
    float dot = a.x*b.x + b.y*a.y + b.z*a.z;
    if (dot < -0.05f)
        goto fail;
    if (dot <= 0.05f) {
        Vector3 ca = a;
        Vector3 cr;
        Vector3 cb = b;
        Vector3 cc;
        cr = cb.Cross(ca);
        cc = cr;
        ca.Normalize();
        cb.Normalize();
        cc.Normalize();
        if (c == 1) {
            vec_40 = ca;
            vec_10 = ca;
            vec_4c = cb;
            vec_1c = cb;
            vec_58 = cc;
            vec_28 = cc;
            ((T488380Vt*)this)->s38(0, 1);
            return 1;
        }
        vec_40 = ca;
        vec_4c = cb;
        vec_58 = cc;
        ((T488380Vt*)this)->s38(0, 1);
        return 1;
    }
fail:
    return 0;
}
