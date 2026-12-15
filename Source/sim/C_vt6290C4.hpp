// C_vt6290C4 — unit action, vtable 0x6290C4 (dtor 0x54ABC0), code 0x67:
// researches technology +0x40 through the owner's tech tree (+0x102C).
#pragma once

#include "Function.hpp"

class T6290C4Tech {
public:
    short Progress_59167D(short id);
    char Research_590793(short id, float rate);
    void Cancel_5910EE(short id, int a2);
    char Start_590E73(short id, int a2, short* cost, int a4);
};
class T6290C4World { public: char pad_00[0xa8]; float dt_a8; int Difficulty_5EA3A0(); };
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
    char pad_04[0x8c - 0x04];
    T6290C4World* world_8c;       // +0x8C
    char pad_90[0x9c - 0x90];
    int id_9c;                    // +0x9C
    char pad_a0[0x102c - 0xa0];
    T6290C4Tech* tech_102c;       // +0x102C
    int IsHuman_48F970();
};
class T6290C4Master { public: char pad_00[0x10]; short id_10; char pad_12[0x104 - 0x12]; float rate_104; };
class T6290C4Unit {
public:
    virtual void u00(); virtual void u01(); virtual void u02(); virtual void u03();
    virtual void u04(); virtual void u05(); virtual void u06(); virtual void u07();
    virtual void u08(); virtual void u09(); virtual void u0a(); virtual void u0b();
    virtual void u0c(); virtual void u0d(); virtual void u0e(); virtual void u0f();
    virtual void u10(); virtual void u11(); virtual void u12(); virtual void u13();
    virtual void u14(); virtual void u15(); virtual void u16(); virtual void u17();
    virtual void u18(); virtual void u19(); virtual void u1a(); virtual void u1b();
    virtual void u1c(); virtual void u1d(); virtual void u1e(); virtual void u1f();
    virtual void u20(); virtual void u21(); virtual void u22(); virtual void u23();
    virtual void u24(); virtual void u25(); virtual void u26(); virtual void u27();
    virtual void u28(); virtual void u29(); virtual void u2a(); virtual void u2b();
    virtual void u2c(); virtual void u2d(); virtual void u2e(); virtual void u2f();
    virtual void u30(); virtual void u31(); virtual void u32(); virtual void u33();
    virtual void u34(); virtual void u35(); virtual void u36(); virtual void u37();
    virtual void u38(); virtual void u39(); virtual void u3a(); virtual void u3b();
    virtual void u3c(); virtual void u3d(); virtual void u3e(); virtual void u3f();
    virtual void u40(); virtual void u41(); virtual void u42(); virtual void u43();
    virtual void u44(); virtual void u45(); virtual void u46(); virtual void u47();
    virtual void u48(); virtual void u49(); virtual void u4a(); virtual void u4b();
    virtual void u4c(); virtual void u4d(); virtual void u4e(); virtual void u4f();
    virtual void u50(); virtual void u51(); virtual void u52(); virtual void u53();
    virtual void u54(); virtual void u55(); virtual void u56(); virtual void u57();
    virtual void u58(); virtual void u59(); virtual void u5a(); virtual void u5b();
    virtual void Sound_170(int a1, int a2, int a3, int a4, int a5, int a6); // +0x170
    int id_04;                    // +0x04
    T6290C4Master* master_08;     // +0x08
    T6290C4Player* owner_0c;      // +0x0C
};

class C_vt6290C4 {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v0a(); virtual void v0b();
    virtual void v0c(); virtual void v0d(); virtual void v0e(); virtual void v0f();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
    virtual void v14(); virtual void v15(); virtual void v16();
    virtual void SetState_5C(int s);   // +0x5C
    short type_04;                // +4
    char pad_6[0x2];
    T6290C4Unit* unit_08;         // +0x08
    unsigned char state_0c;       // +0x0C
    char pad_0d[0x40 - 0x0d];
    short type_40;                // +0x40 technology id
    short pad_42;
    int f44;                      // +0x44
    void Progress_54AFA0(short* type, short* pct, int a3, int a4);
    void Start_54AD30(char ok);
    char Update_54ADE0();
    int Cancel_54AF10();
    C_vt6290C4* D_54ABC0(int flags);   // 0x54ABC0 scalar deleting dtor
    void Save_54AD00(int a1);
    C_vt6290C4* Init_54ABE0(int a1, int a2, int a3);
};
