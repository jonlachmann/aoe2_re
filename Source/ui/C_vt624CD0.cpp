// C_vt624CD0 — panel_ez screen with vtable 0x624CD0 (87 slots). Deleting dtor
// 0x4E95B0 (slot 0) runs the dtor body 0x4E95D0.
#include "Function.hpp"
#include "C_vt624CD0.hpp"

extern void __cdecl sub_5F90B0(void* p);

class Td4e95d0 {
public:
    void Other_4e95d0();
};
MATCH_FUNC(0x4E95B0)
C_vt624CD0* C_vt624CD0::D_4E95B0(int flags)
{
    ((Td4e95d0*)this)->Other_4e95d0();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}


// 0x4E95D0 — dtor: release the child panels (0x4A2120), then the screen base
// dtor 0x4B9B50 (address-suffixed dtor view, like 0x503E00).

class B4E95D0 {
public:
    virtual void vslot_00(int a1);
    ~B4E95D0();                   // 0x4B9B50
    void Destroy_4A2120(void* slot);
    char pad_04[0x7e4 - 4];
};
class C_vt624CD0_4E95D0 : public B4E95D0 {
public:
    virtual void vslot_00(int a1);
    ~C_vt624CD0_4E95D0();
    char pad_7e4[0x810 - 0x7e4];
    void* f_810;                  // +0x810
    char pad_814[0x820 - 0x814];
    void* f_820;                  // +0x820
    void* f_824;                  // +0x824
    void* f_828[8];               // +0x828
    void* f_848[8];               // +0x848
    void* f_868;                  // +0x868
    char pad_86c[0x870 - 0x86c];
    void* f_870;                  // +0x870
    void* f_874;                  // +0x874
};
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x4E95D0)
C_vt624CD0_4E95D0::~C_vt624CD0_4E95D0()
{
    Destroy_4A2120(&f_810);
    Destroy_4A2120(&f_820);
    Destroy_4A2120(&f_824);
    Destroy_4A2120(&f_868);
    Destroy_4A2120(&f_870);
    Destroy_4A2120(&f_874);
    for (int i = 0; i < 8; i++)
    {
        Destroy_4A2120(&f_828[i]);
        Destroy_4A2120(&f_848[i]);
    }
}
#endif

// 0x4E96A0 — slot +0xC4 child notify: cancel returns to the main menu (last
// campaign scenario, +0x80C clear) or to the campaign screen, start runs the
// scenario (0x4E98A0), quit leaves through 0x41F5F0, and a scenario button
// (id 0x65..0x6C) selects that scenario and starts it.
#include "sim/C_vt62C1E0.hpp"
#include "ui/C_cluster_49F630.hpp"
class T4E96A0Menu {              // local view kept: real ctor (0x4EB4B0) for the new-expression EH state
public:
    T4E96A0Menu();
    char pad_00[0xd2c];
};
class T4E96A0Camp {              // local view kept: real ctor (0x4E8620) for the new-expression EH state
public:
    T4E96A0Camp();
    char pad_00[0x98c];
};
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x4E96A0)
int C_vt624CD0::Notify_4E96A0(C_vt621F6C* who, int code, int id1, int id2)
{
    if (who == f_824 && code == 1) {
        if (g_6645c4->Get_5B4560() == 8 && !f_80c) {
            g_6645c4->M_5BC9F0(0);
            g_6645c4->Hook_421E60();
            new T4E96A0Menu();
            g_66EA48.M_49F770("Main Menu", 0);
        } else {
            g_6645c4->Hook_421E60();
            new T4E96A0Camp();
            g_66EA48.M_49F770("Campaign Game Screen", 0);
        }
        g_66EA48.M_49F960("Game Mission Dialog");
        return 1;
    }
    if (who == f_820 && code == 1) {
        M_4E98A0();
        return 1;
    }
    if (who == f_868 && code == 1) {
        g_6645c4->M_5BC9F0(0);
        g_6645c4->M_41F5F0();
        return 1;
    }
    if (who && (code == 1 || code == 7) && (unsigned)id1 >= 0x65 && (unsigned)id1 <= 0x6c) {
        int idx = id1 - 0x65;
        g_6645c4->SetInt_5B4530(1);
        g_6645c4->SetByte_5B4570((unsigned char)(idx + 1));
        scen_7e4 = idx + 1;
        M_4E98A0();
        return 1;
    }
    return M_4A6360((class T4A6360Panel*)who, code, id1, id2);
}
#endif

// 0x4E9BD0 — reset the child panel pointers and the two button tables.
MATCH_FUNC(0x4E9BD0)
void C_vt624CD0::Init_4E9BD0()
{
    f_810 = 0;
    f_820 = 0;
    f_824 = 0;
    f_868 = 0;
    f_808 = 0;
    f_870 = 0;
    for (int i = 0; i < 8; i++) {
        f_828[i] = 0;
        f_848[i] = 0;
    }
    scen_7e4 = 0;
}
