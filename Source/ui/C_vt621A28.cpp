#include "C_vt621A28.hpp"

// Vtable view for the slot +0x284 call.
class C_vt621A28_VT {
public:
#define V4(n) virtual void v##n##_0(); virtual void v##n##_1(); virtual void v##n##_2(); virtual void v##n##_3();
    V4(0) V4(1) V4(2) V4(3) V4(4) V4(5) V4(6) V4(7) V4(8) V4(9)
    V4(10) V4(11) V4(12) V4(13) V4(14) V4(15) V4(16) V4(17) V4(18) V4(19)
    V4(20) V4(21) V4(22) V4(23) V4(24) V4(25) V4(26) V4(27) V4(28) V4(29)
    V4(30) V4(31) V4(32) V4(33) V4(34) V4(35) V4(36) V4(37) V4(38) V4(39)
    virtual void v_280();
    virtual void Notify_284(void* p);
    V4(41) V4(42) V4(43) V4(44) V4(45) V4(46)
    virtual void v_2e8(); virtual void v_2ec(); virtual void v_2f0();
    virtual void Sync_2F4();
#undef V4
};


// 0x49ADC0 — pass the dword at +0 to the CRT-backed helper.
extern void __cdecl sub_5F90B0(void* p);

#ifndef MATCHED_NATIVE
// Constructor/destructor shapes for the 0x621A28 unit, written as real C++
// ctors/dtors so VC6 emits the EH frames. The base subobject is the 0x419FA0
// unit (dtor 0x526980); its stand-ins only provide the calls.
class C_vt621A28_Calls {
public:
    void Reset_492210();
    void Setup_48C330(int a1, int a2, int a3, int a4, int a5);
    void Load_48C430(int a1, int a2);
};
class C_vt621A28_Base {
public:
    C_vt621A28_Base(int a1, int a2, int a3, int a4, int a5, int a6);   // 0x419FA0
    C_vt621A28_Base(int a1, int a2, int a3);                           // 0x41A160 (load)
    ~C_vt621A28_Base();                                                // 0x526980
    virtual void vslot_00();
};

// The field clears sit in an inline intermediate base so the EH state-0
// store lands after them (as in the original) and before the +0x128 store.
class C_vt621A28_Mid : public C_vt621A28_Base {
public:
    C_vt621A28_Mid(int a1, int a2, int a3, int a4, int a5) : C_vt621A28_Base(a1, a2, a3, a4, a5, 0)
    {
        f_a8 = 0;
        f_ac = 0;
        f_b0 = 0;
        f_b4 = 0;
        f_b8 = 0;
        f_bc = 0;
        f_c0 = 0;
        f_c4 = 0;
        f_c8 = 0;
        f_cc = -1;
        f_d0 = -1;
        f_d4 = 0;
        f_d5 = 0;
        f_d8 = 0;
        f_e4 = 0;
        f_e8 = 0;
        f_ec = 0;
        f_f0 = 1.0f;
        f_f4 = 0;
        f_f8 = 0;
        f_fc = 0;
        f_100 = 0;
        f_104 = -1.0f;
        f_108 = 0;
        f_10c = 0;
        f_110 = 0;
        f_114 = 0;
        f_118 = 0;
        f_11c = 0;
        f_120 = 0;
        f_124 = 0;
    }
    // 0x48C0B0's load path: base 0x41A160(a1, a2, 0), same clears.
    C_vt621A28_Mid(int a1, int a2) : C_vt621A28_Base(a1, a2, 0)
    {
        f_a8 = 0;
        f_ac = 0;
        f_b0 = 0;
        f_b4 = 0;
        f_b8 = 0;
        f_bc = 0;
        f_c0 = 0;
        f_c4 = 0;
        f_c8 = 0;
        f_cc = -1;
        f_d0 = -1;
        f_d4 = 0;
        f_d5 = 0;
        f_d8 = 0;
        f_e4 = 0;
        f_e8 = 0;
        f_ec = 0;
        f_f0 = 1.0f;
        f_f4 = 0;
        f_f8 = 0;
        f_fc = 0;
        f_100 = 0;
        f_104 = -1.0f;
        f_108 = 0;
        f_10c = 0;
        f_110 = 0;
        f_114 = 0;
        f_118 = 0;
        f_11c = 0;
        f_120 = 0;
        f_124 = 0;
    }
    char pad_04[0xa8 - 4];
    int f_a8, f_ac, f_b0, f_b4, f_b8, f_bc;   // +0xA8..+0xBC
    char f_c0;                                // +0xC0
    char pad_c1[3];
    int f_c4, f_c8;                           // +0xC4/+0xC8
    int f_cc, f_d0;                           // +0xCC/+0xD0
    char f_d4, f_d5;                          // +0xD4/+0xD5
    char pad_d6[2];
    int f_d8;                                 // +0xD8
    char pad_dc[8];
    int f_e4, f_e8, f_ec;                     // +0xE4..+0xEC
    float f_f0;                               // +0xF0
    int f_f4, f_f8, f_fc, f_100;              // +0xF4..+0x100
    float f_104;                              // +0x104
    int f_108, f_10c, f_110, f_114, f_118, f_11c, f_120, f_124, f_128;
};
// 0x48BF30 — constructor: base 0x419FA0(a1..a5, 0), clear the 0x621A28
// fields (+0xF0 = 1.0f, +0x104 = -1.0f, +0xCC/+0xD0 = -1), vtable, reset via
// 0x492210 and with a6 != 0 the 0x48C330 setup (a1..a5).
class C_vt621A28_Ctor_48BF30 : public C_vt621A28_Mid {
public:
    C_vt621A28_Ctor_48BF30(int a1, int a2, int a3, int a4, int a5, int a6);
};
MATCH_FUNC(0x48BF30)
C_vt621A28_Ctor_48BF30::C_vt621A28_Ctor_48BF30(int a1, int a2, int a3, int a4, int a5, int a6)
    : C_vt621A28_Mid(a1, a2, a3, a4, a5)
{
    f_128 = 0;
    *(int*)this = 0x621a28;
    ((C_vt621A28_Calls*)this)->Reset_492210();
    if (a6)
        ((C_vt621A28_Calls*)this)->Setup_48C330(a1, a2, a3, a4, a5);
}
#endif

class Td48c1f0 {
public:
    void Other_48c1f0();
};
MATCH_FUNC(0x48C090)
C_vt621A28* C_vt621A28::D_48C090(int flags)
{
    ((Td48c1f0*)this)->Other_48c1f0();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

#ifndef MATCHED_NATIVE
// 0x48C0B0 — load constructor: base 0x41A160(a1, a2, 0), the same field
// clears as 0x48BF30, vtable, reset via 0x492210 and with a3 != 0 the
// 0x48C430 load (a1, a2).
class C_vt621A28_Ctor_48C0B0 : public C_vt621A28_Mid {
public:
    C_vt621A28_Ctor_48C0B0(int a1, int a2, int a3);
};
MATCH_FUNC(0x48C0B0)
C_vt621A28_Ctor_48C0B0::C_vt621A28_Ctor_48C0B0(int a1, int a2, int a3)
    : C_vt621A28_Mid(a1, a2)
{
    f_128 = 0;
    *(int*)this = 0x621a28;
    ((C_vt621A28_Calls*)this)->Reset_492210();
    if (a3)
        ((C_vt621A28_Calls*)this)->Load_48C430(a1, a2);
}
#endif

#ifndef MATCHED_NATIVE
// 0x48C1F0 — destructor body: vtable, reset via 0x492210, then the base
// dtor 0x526980.
class C_vt621A28_Dtor_48C1F0 : public C_vt621A28_Base {
public:
    ~C_vt621A28_Dtor_48C1F0();
    virtual void vslot_00();
};
MATCH_FUNC(0x48C1F0)
C_vt621A28_Dtor_48C1F0::~C_vt621A28_Dtor_48C1F0()
{
    ((C_vt621A28_Calls*)this)->Reset_492210();
}
#endif

// 0x48C240 — init: reset the movement state, the base 0x41A1D0 init, then a
// random facing among the sprite's facets (flag bit 1) wrapped to [0, 2pi];
// resync through slot +0x2F4.
// WIP: ours loads facets (+0x60) into ax for the > 1 test and reuses it; the original
// compares memory and reloads it through a copied pointer (mov edx,eax). Tried locals,
// casts, inline helpers for the test and the angle.
// W4-03: cached `s = sprite_10`, an inline member RandFacing() on a sprite
// view, explicit n local, `1 < facets`/`>= 2`: no change (19 lines).
#ifndef MATCHED_NATIVE
extern int __cdecl rand_5FCA45();
static inline float RandFacing_48C240(C_vt621A28_Sprite* s)
{
    int n = s->facets_60;
    int r = rand_5FCA45() * n / 32767;
    return (float)(r * (6.2831853 / n));
}
// W5-04: sprite local inside the if, this-taking RandFacing/CanFace helpers, inline int
// n/r/a: no change (the original reloads facets through a copied pointer).
WIP_FUNC(0x48C240)
void C_vt621A28::Init_48C240(int a1, int a2, int a3, int a4, int a5)
{
    ((C_vt621A28_Calls*)this)->Reset_492210();
    Init_41A1D0(a1, a2, a3, a4, a5);
    if (sprite_10 && (sprite_10->flags_70 & 2) && sprite_10->facets_60 > 1) {
        float a = RandFacing_48C240(sprite_10);
        f_b8 = a;
        if (a < 0.0f) {
            f_b8 = a + 6.2831855f;
            ((C_vt621A28_VT*)this)->Sync_2F4();
            return;
        }
        if (a > 6.2831855f) {
            f_b8 = a - 6.2831855f;
            ((C_vt621A28_VT*)this)->Sync_2F4();
            return;
        }
    }
    ((C_vt621A28_VT*)this)->Sync_2F4();
}
#endif

// 0x48CB50 — slot +0x5C: the base 0x41A3E0, then clear the +0xAC/+0xB0/
// +0xB4/+0xC4/+0xBC movement fields and resync through slot +0x2F4.
MATCH_FUNC(0x48CB50)
void C_vt621A28::Set_48CB50(int a1)
{
    Base_41A3E0(a1);
    f_ac = 0;
    f_b0 = 0;
    f_b4 = 0;
    f_c4 = 0;
    f_bc = 0;
    ((C_vt621A28_VT*)this)->Sync_2F4();
}

// 0x48D490 — slot +0x24 update: step the mover by the frame time, take its
// speed, fire the arrival notification once, then the base update 0x41A2C0.
MATCH_FUNC(0x48D490)
unsigned char C_vt621A28::Update_48D490()
{
    if (mover_110 != 0) {
        mover_110->Step_4A68C0(this, outer_0c->clock_8c->Get_5EB2F0());
        speed_a4 = mover_110->vel.Magnitude();
        if (arrived_118 == 1) {
            ((C_vt621A28_VT*)this)->Notify_284(block_11c);
            arrived_118 = 0;
            count_128++;
        } else {
            count_128 = 0;
        }
    } else {
        speed_a4 = 0;
    }
    return Update_41A2C0();
}

// 0x48E8F0 — master-type change: when the current sprite (+0x10) is the old
// master's moving (+0xC8) or standing (+0xCC) sprite, switch to the new
// master's one through slot +0x40; then the base 0x52A8B0.
struct T48E8F0Master {
    char pad_00[0xc8];
    void* sprite_c8;              // +0xC8
    void* sprite_cc;              // +0xCC
};
class T48E8F0 {
public:
    virtual void v00(); virtual void v04(); virtual void v08(); virtual void v0c();
    virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1c();
    virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2c();
    virtual void v30(); virtual void v34(); virtual void v38(); virtual void v3c();
    virtual void SetSprite_40(void* s);
    int id_04;                    // +0x04
    T48E8F0Master* master_08;     // +0x08
    int pad_0c;
    void* sprite_10;              // +0x10
    void Base_52A8B0(T48E8F0Master* m);
    void Change_48E8F0(T48E8F0Master* m);
};
MATCH_FUNC(0x48E8F0)
void T48E8F0::Change_48E8F0(T48E8F0Master* m)
{
    void* s;
    if (sprite_10 == master_08->sprite_c8)
        s = m->sprite_c8;
    else if (sprite_10 == master_08->sprite_cc)
        s = m->sprite_cc;
    else
        goto done;
    if (s)
        SetSprite_40(s);
done:
    Base_52A8B0(m);
}

// 0x492210 — reset the movement state: targets/flags cleared, vcall +0x1F4,
// directions (1,0,0) / (0,0,-1), both paths and the mover freed.
MATCH_FUNC(0x492210)
void C_vt621A28::Reset_492210()
{
    f_cc = f_d0 = -1;
    f_a8 = 0;
    f_ac = 0;
    f_b0 = 0;
    f_b4 = 0;
    f_b8 = 0;
    f_bc = 0;
    f_c4 = 0;
    f_c8 = 0;
    f_d4 = 0;
    f_d5 = 0;
    ((C_vt621A28_VT*)this)->v31_1();
    dir_f0 = C_vt621A28_Dir(1.0f, 0.0f, 0.0f);
    f_e4 = 0;
    f_e8 = 0;
    f_ec = 0;
    dir_fc = C_vt621A28_Dir(0.0f, 0.0f, -1.0f);
    if (path_108) {
        delete path_108;
        path_108 = 0;
    }
    if (path_10c) {
        delete path_10c;
        path_10c = 0;
    }
    if (mover_110) {
        operator delete(mover_110);
        mover_110 = 0;
    }
    pad_114 = 0;
    arrived_118 = 0;
    count_128 = 0;
}
