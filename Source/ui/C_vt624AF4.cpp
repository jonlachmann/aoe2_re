// C_vt624AF4 — panel_ez screen with vtable 0x624AF4 (87 slots). Deleting dtor
// 0x4E8860 (slot 0) runs the dtor body 0x4E8940.
#include "Function.hpp"

extern void __cdecl sub_5F90B0(void* p);

class Td4e8940 {
public:
    void Other_4e8940();
};
class Sd4E8860 {
public:
    Sd4E8860* D_4E8860(int flags);
};
MATCH_FUNC(0x4E8860)
Sd4E8860* Sd4E8860::D_4E8860(int flags)
{
    ((Td4e8940*)this)->Other_4e8940();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}


// 0x4E8940 — dtor: release the child panels (0x4A2120), then the screen base
// dtor 0x4B9B50 (address-suffixed dtor view, like 0x503E00).

class B4E8940 {
public:
    virtual void vslot_00(int a1);
    ~B4E8940();                   // 0x4B9B50
    void Destroy_4A2120(void* slot);
    char pad_04[0x7e4 - 4];
};
class C_vt624AF4_4E8940 : public B4E8940 {
public:
    virtual void vslot_00(int a1);
    ~C_vt624AF4_4E8940();
    void* f_7e4;                  // +0x7E4
    char pad_7e8[0x7fc - 0x7e8];
    void* f_7fc;                  // +0x7FC
    void* f_800;                  // +0x800
    void* f_804;                  // +0x804
    void* f_808;                  // +0x808
    void* f_80c;                  // +0x80C
    void* f_810[8];               // +0x810
    char pad_830[0x8d0 - 0x830];
    void* f_8d0[8];               // +0x8D0
    char pad_8f0[0x970 - 0x8f0];
    void* f_970;                  // +0x970
    void* f_974;                  // +0x974
    void* f_978;                  // +0x978
    void* f_97c;                  // +0x97C
    void* f_980;                  // +0x980
    void* f_984;                  // +0x984
    void* f_988;                  // +0x988
};
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x4E8940)
C_vt624AF4_4E8940::~C_vt624AF4_4E8940()
{
    Destroy_4A2120(&f_7e4);
    Destroy_4A2120(&f_984);
    Destroy_4A2120(&f_988);
    Destroy_4A2120(&f_7fc);
    Destroy_4A2120(&f_800);
    Destroy_4A2120(&f_804);
    Destroy_4A2120(&f_808);
    Destroy_4A2120(&f_80c);
    Destroy_4A2120(&f_970);
    Destroy_4A2120(&f_974);
    Destroy_4A2120(&f_978);
    Destroy_4A2120(&f_97c);
    Destroy_4A2120(&f_980);
    for (int i = 0; i < 8; i++)
    {
        Destroy_4A2120(&f_810[i]);
        Destroy_4A2120(&f_8d0[i]);
    }
}
#endif
