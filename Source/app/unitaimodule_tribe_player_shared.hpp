// unitaimodule_tribe_player_shared.hpp: TU-local records the files app/unitaimodule.cpp, sim/tribe_player.cpp defined identically (structure pass 5:
// one definition, included where each file had its first copy).
#pragma once

class S412C30AIx { public: int F_412C00(); };

struct S413Rec { int id; unsigned char val_4; unsigned char kind_5; char pad_6[2]; };

class T662AI {
public:
    virtual void m_0(); virtual void m_4(); virtual void m_8(); virtual void m_C(); virtual void m_10(); virtual void m_14(); virtual void m_18(); virtual void m_1C();
    virtual void m_20(); virtual void m_24(); virtual void m_28(); virtual void m_2C(); virtual void m_30(); virtual void m_34(); virtual void m_38(); virtual void m_3C();
    virtual void m_40(); virtual void m_44(); virtual void m_48(); virtual void m_4C(); virtual void m_50(); virtual void m_54(); virtual void m_58(); virtual void m_5C();
    virtual void m_60(); virtual void m_64(); virtual void m_68(); virtual void m_6C(); virtual void m_70(); virtual void m_74(); virtual void m_78(); virtual void m_7C();
    virtual void m_80(); virtual void m_84(); virtual void m_88(); virtual void m_8C(); virtual void m_90(); virtual void m_94(); virtual void m_98(); virtual void m_9C();
    virtual void m_A0(); virtual void m_A4(); virtual void m_A8(); virtual void m_AC(); virtual void m_B0(); virtual void m_B4(); virtual void m_B8(); virtual void m_BC();
    virtual int V_C0(int id, int f);       // +0xC0
    int Target_412C00();
};

// ---- 0x417A40: unit-AI notify handler (processNotify(event, time)) ----
// View types for this body (offsets from the asm); S417A40AI is a view of
// UnitAIModule itself. The catalog cuts this function at 0x4181C7 (1927 bytes);
// the real body runs to 0x418781 plus the switch tables (0x418784/0x4187B0).
struct S417A40Notify { int caller_0; int recip_4; int type_8; int p1_c; int p2_10; int p3_14; };

class S417A40Act {
public:
    virtual void a_0(); virtual void a_4(); virtual void a_8(); virtual void a_C(); virtual void a_10(); virtual void a_14(); virtual void a_18(); virtual void a_1C();
    virtual void a_20(); virtual void a_24(); virtual void a_28(); virtual void a_2C(); virtual void a_30(); virtual void a_34(); virtual void a_38(); virtual void a_3C();
    virtual void a_40(); virtual void a_44(); virtual void a_48(); virtual void a_4C(); virtual void a_50(); virtual void a_54(); virtual void a_58(); virtual void a_5C();
    virtual void a_60(); virtual void a_64(); virtual void a_68(); virtual void a_6C(); virtual void a_70(); virtual void a_74(); virtual void a_78(); virtual void a_7C();
    virtual void a_80(); virtual void a_84(); virtual void a_88(); virtual void a_8C(); virtual void a_90(); virtual void a_94(); virtual void a_98(); virtual void a_9C();
    virtual void a_A0(); virtual void a_A4(); virtual void a_A8(); virtual void a_AC(); virtual void a_B0(); virtual void a_B4(); virtual void a_B8(); virtual void a_BC();
    virtual int V_C0(int id, int f);   // +0xC0
};

class S418930Act { public: virtual void A0(); virtual void A4(); virtual void A8(); virtual void AC();
  virtual void A10(); virtual void A14(); virtual void A18(); virtual void A1C(); virtual void A20();
  virtual void A24(); virtual void A28(); virtual void A2C(); virtual void A30(); virtual void A34();
  virtual int Find_38(int a); };
