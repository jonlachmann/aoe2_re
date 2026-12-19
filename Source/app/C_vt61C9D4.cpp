// C_vt61C9D4 — unit action class 0x61C9D4 (action type 0xD; base: the
// 0x4095A0/0x409600 action in app/C_vt61C524.cpp). This TU carries the
// load-ctor wrapper 0x405680 and the type-0xD ctor 0x4056B0 (a real C++ ctor
// over the BActApp view), both moved out of app/free_app.cpp.
#include "sim/C_vt61C9D4.hpp"
#include "Function.hpp"
#include "app/C_vt61C524.hpp"   // base action: Init_4095A0 / Init_409600

// 0x405680 — three-argument constructor wrapper with type word 0xd.
extern char g_vt_61C9D4;
MATCH_FUNC(0x405680)
C_vt61C9D4* C_vt61C9D4::Init_405680(int a1, int a2)
{
    ((C_vt61C524*)this)->Init_4095A0(a1, a2, 1);
    *(void**)this = &g_vt_61C9D4;
    this->actionType_04 = 0xd;
    return this;
}

#ifndef MATCHED_NATIVE
void __cdecl sub_4BE980(int fd, char* buf, int n);
extern float g_6611fc;
// Action base: 0x4095A0 load ctor, 0x409600 ctor, 0x409630 dtor.
#include "app/BActApp.hpp"
// 0x4056B0 — type-0xD action ctor: base 0x409600(unit, 1), target a2.
class T_4056B0 : public BActApp {
public:
    short type_04;                // +0x04
    T_4056B0(void* unit, int a2);
    void Hook_409AD0(int t);
};
MATCH_FUNC(0x4056B0)
T_4056B0::T_4056B0(void* unit, int a2) : BActApp(unit, 1)
{
    this->type_04 = 0xd;
    Hook_409AD0(a2);
}

// 0x405710 — type-0xD slot +0x1C: when asked and the actor has a 0x52BDA0
// object and a target, notify it (slot +0x10: message 0x2BD with both owners,
// the target id and point, 2.0, 100); then state 1.
#include "ui/C_vt622368.hpp"   // folded: P405710, T407650Player, O4093F0, P416D50, T435AD0Owner, TrkGame45DB, DiamMapOwner, Info55FA40, Info569DD0, T582730Owner, T583930Info, Owner5685F0, Own52F480, Own52C930, T6280B4Player, T53D900Owner, T53ECA0Player, P53F200, T540E70Owner, T544AE0Owner, B544FD0, T5464C0Player, P5482B0, T628E24Player, T5485A0Player, T54B9D0Player, T54C3D0Player, T54C060Player, T54C850Player, O54CAB0, T54CC60Player, Info584AC0, Info584F20, TObOwner, POwner_4A7900, M6213Player, T621518Owner, C_vt621A28_Outer, TArrPlayer
struct U405710 {
    char pad_00[4];
    int id_04;                    // +0x04
    char pad_08[4];
    C_vt622368* owner_0c;            // +0x0C
    char pad_10[0x38 - 0x10];
    float x_38, y_3c, z_40;       // +0x38
};
class N405710 {
public:
    virtual void n0(); virtual void n1(); virtual void n2(); virtual void n3();
    virtual void V_10(int player, int msg, int id, int owner, float x, float y,
                      float z, float r, int a9, int a10, int a11);   // +0x10
};
class A405710 {
public:
    N405710* Get_52BDA0();
    char pad_00[0xc];
    C_vt622368* owner_0c;            // +0x0C
};
MATCH_FUNC(0x405710)
void C_vt61C9D4::M_405710(char a1)
{
    if (a1 && ((A405710*)actor_08)->Get_52BDA0() && target_10)
        ((A405710*)actor_08)->Get_52BDA0()->V_10(((A405710*)actor_08)->owner_0c->player_id, 0x2bd,
            ((U405710*)target_10)->id_04, ((U405710*)target_10)->owner_0c->player_id,
            ((U405710*)target_10)->x_38, ((U405710*)target_10)->y_3c,
            ((U405710*)target_10)->z_40, 2.0f, 0, 0, 100);
    SetState_4015F0(1);
}
#endif
