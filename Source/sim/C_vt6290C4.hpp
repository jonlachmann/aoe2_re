// TRIBE_Action_Make_Tech — unit action, vtable 0x6290C4 (dtor 0x54ABC0), code 0x67:
// researches technology +0x40 through the owner's tech tree (+0x102C).
#pragma once
#include "ptrint.h"

#include "Function.hpp"

class T6290C4Tech {
public:
    short Progress_59167D(short id);
    char Research_590793(short id, float rate);
    void Cancel_5910EE(short id, int a2);
    char Start_590E73(short id, int a2, short* cost, int a4);
};
#include "engine-late/C_vt62D238.hpp"   // folded: T6290C4World
class T6290C4Player {
public:
    virtual void p00(); virtual void p01(); virtual void p02(); virtual void p03();
    virtual void p04(); virtual void p05(); virtual void p06(); virtual void p07();
    virtual void p08(); virtual void p09(); virtual void p0a(); virtual void p0b();
    virtual void p0c(); virtual void p0d(); virtual void p0e(); virtual void p0f();
    virtual void p10(); virtual void p11(); virtual void p12(); virtual void p13();
    virtual void p14(); virtual void p15(); virtual void p16(); virtual void p17();
    virtual void p18(); virtual void p19(); virtual void p1a(); virtual void p1b();
    virtual void p1c(); virtual void p1d(); virtual void p1e(); virtual void p1f();
    virtual void p20(); virtual void p21(); virtual void p22(); virtual void p23();
    virtual void p24(); virtual void p25(); virtual void p26(); virtual void p27();
    virtual void p28(); virtual void p29(); virtual void p2a(); virtual void p2b();
    virtual void p2c(); virtual void p2d(); virtual void p2e(); virtual void p2f();
    virtual void p30(); virtual void p31(); virtual void p32(); virtual void p33();
    virtual void p34(); virtual void p35(); virtual void p36(); virtual void p37();
    virtual void p38(); virtual void p39(); virtual void p3a(); virtual void p3b();
    virtual void p3c(); virtual void p3d(); virtual void p3e(); virtual void p3f();
    virtual void p40(); virtual void p41(); virtual void p42(); virtual void p43();
    virtual void p44(); virtual void p45(); virtual void p46(); virtual void p47();
    virtual void p48(); virtual void p49(); virtual void p4a(); virtual void p4b();
    virtual void p4c(); virtual void p4d(); virtual void p4e(); virtual void p4f();
    virtual void p50(); virtual void p51(); virtual void p52(); virtual void p53();
    virtual void p54(); virtual void p55(); virtual void p56(); virtual void p57();
    virtual void p58(); virtual void p59(); virtual void p5a(); virtual void p5b();
    virtual void p5c(); virtual void p5d();
    virtual void Done_178(int tech, int unit, int a3, int a4);  // +0x178
    virtual void Done_17C(int tech, int unit, int a3);          // +0x17C
    char pad_04[PAD(0x8c - 0x04, 160)];
    RGE_Game_World* world_8c;       // +0x8C
    char pad_90[PAD(0x9c - 0x90, 24)];
    int id_9c;                    // +0x9C
    char pad_a0[PAD(0x102c - 0xa0, 4172)];
    T6290C4Tech* tech_102c;       // +0x102C
    int IsHuman_48F970();
};
#include "ui/C_vt620C7C.hpp"   // folded: TCmdObjType, Type563200, M403FC0, Kind52C930, T543ED0Master, T628B7CMaster, T548BC0Master, T628FE4Master, T6290C4Master, T54B2B0Master, C_vt621A28_Master
#include "app/C_vt61CE24.hpp"   // folded: O416D50, T54C060Unit, T548BC0Obj, T628E24Unit, U54CFB0, U5449D0Obj, U406830, T53F670Obj, T546CC0Obj, T6290C4Unit, G62C7CCObj

#include "app/C_vt61D2C0.hpp"   // folded: C_vt6290C4_Base
// vtable 0x6290C4 (was C_vt6290C4)
class TRIBE_Action_Make_Tech : public RGE_Action {
public:
    short type_40;                // +0x40 technology id
    short pad_42;
    int f44;                      // +0x44
    void Progress_54AFA0(short* type, short* pct, int a3, int a4);
    void Start_54AD30(char ok);
    char Update_54ADE0();
    int Cancel_54AF10();
    TRIBE_Action_Make_Tech* D_54ABC0(int flags);   // 0x54ABC0 scalar deleting dtor
    void Save_54AD00(PTRINT a1);
    TRIBE_Action_Make_Tech* Init_54ABE0(PTRINT a1, int a2, int a3);
};
