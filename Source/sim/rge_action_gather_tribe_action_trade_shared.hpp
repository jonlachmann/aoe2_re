// rge_action_gather_tribe_action_trade_shared.hpp: TU-local records the files sim/rge_action_gather.cpp, sim/tribe_action_trade.cpp defined identically (structure pass 5:
// one definition, included where each file had its first copy).
#pragma once

#ifndef MATCHED_NATIVE
struct P403DE0 { char pad_00[0xa8]; float* field_a8; };     // owner player
#endif

#ifndef MATCHED_NATIVE
struct U403DE0 { char pad_00[8]; M401930* master_08; P403DE0* owner_0c; };
#endif

#ifndef MATCHED_NATIVE
// Unit task list at [unit+0x6C] (0x52BDA0 getter), used by 0x404850.
class I403FC0 {
public:
    virtual void i0(); virtual void i1(); virtual void i2(); virtual void i3();
    virtual void i4(); virtual void i5(); virtual void i6(); virtual void i7();
    virtual void i8(); virtual void i9(); virtual void i10(); virtual void i11();
    virtual void i12(); virtual void i13(); virtual void i14(); virtual void i15();
    virtual int Find_40(int type, int target, int a3, int a4);   // +0x40
    virtual void i17(); virtual void i18(); virtual void i19();
    virtual void i20(); virtual void i21(); virtual void i22(); virtual void i23();
    virtual void i24(); virtual void i25(); virtual void i26(); virtual void i27();
    virtual void i28(); virtual void i29(); virtual void i30(); virtual void i31();
    virtual void i32(); virtual void i33(); virtual void i34(); virtual void i35();
    virtual void i36(); virtual void i37(); virtual void i38(); virtual void i39();
    virtual void i40(); virtual void i41(); virtual void i42(); virtual void i43();
    virtual void i44(); virtual void i45(); virtual void i46();
    virtual int Pick_BC(int v);   // +0xBC
    int GetA_412C10();            // 0x412C10
    int GetB_412C20();            // 0x412C20
};
#endif

#ifndef MATCHED_NATIVE
class N403FC0 {                   // owner +0x78 (0x49A6F0 nearest drop site)
public:
    RGE_Static_Object* NearestReachable_49A6F0(int type1, int type2, float x, float y, char byOwner,
                                     unsigned char owner, U403FC0* ref);
};
#endif

#ifndef MATCHED_NATIVE
class P403FC0 {                   // owner player
public:
    virtual void p0(); virtual void p1(); virtual void p2(); virtual void p3();
    virtual void p4(); virtual void p5(); virtual void p6(); virtual void p7();
    virtual void p8(); virtual void p9(); virtual void p10(); virtual void p11();
    virtual void p12(); virtual void p13(); virtual void p14(); virtual void p15();
    virtual void p16(); virtual void p17(); virtual void p18(); virtual void p19();
    virtual void p20(); virtual void p21();
    virtual void V_58(int id, int type, int amount);     // +0x58
    virtual void p23(); virtual void p24(); virtual void p25(); virtual void p26();
    virtual void p27(); virtual void p28(); virtual void p29();
    virtual void V_78(short type, float amount, int a3);   // +0x78
    char pad_04[0x78 - 4];
    N403FC0* field_78;            // +0x78
    char pad_7c[0x8c - 0x7c];
    RGE_Game_World* world_8c;            // +0x8C
    char pad_90[0x9c - 0x90];
    int player_id_9c;             // +0x9C
    char pad_a0[0xa8 - 0xa0];
    float* field_a8;              // +0xA8
    int Get_48F970();             // 0x48F970
};
#endif
