// DiplomacyAIModule — "Diplomacy AI" module (vtable 0x61D460, id 0x3EB), derived from
// the AI module base AIModule (ctor 0x411450). Per-player tables indexed by
// player number 1..N-1: +0xF4 and +0x11C (both default 0x31) and +0x144 flags.
#pragma once
#include "ptrint.h"

#include "Function.hpp"
#include "C_vt61D604.hpp"

// Per-player record in the scenario's player array (+0x4C).
struct P61D460Rec {
    char pad_00[PAD(0x84, 152)];
    struct R61D460* field_84;     // +0x84 (0x4A2060 getter)
    char pad_88[PAD(0xa2 - 0x88, 46)];
    unsigned char field_a2;       // +0xA2
};
struct R61D460 { PTRINT Get_4A2060(); };

struct S61D460Scen {
    char pad_00[PAD(0x48, 104)];
    short count_48;               // +0x48 player count
    char pad_4a[0x4c - 0x4a];
    P61D460Rec** players_4c;      // +0x4C
};

struct W61D460 {
    char pad_00[PAD(0x8c, 228)];
    S61D460Scen* scen_8c;         // +0x8C
    char pad_90[PAD(0x9c - 0x90, 8)];
    int field_9c;                 // +0x9C (own/gaia player number)
    char pad_a0[PAD(0xd4 - 0xa0, 72)];
    unsigned char* field_d4;      // +0xD4 per-player byte table
};

class T61D460Player {
public:
    virtual void p_0(); virtual void p_1(); virtual void p_2(); virtual void p_3();
    virtual void p_4(); virtual void p_5(); virtual void p_6(); virtual void p_7();
    virtual void p_8(); virtual void p_9(); virtual void p_10(); virtual void p_11();
    virtual void p_12(); virtual void p_13(); virtual void p_14(); virtual void p_15();
    virtual void p_16(); virtual void p_17();
    virtual int V_48(int id);      // +0x48
    virtual void p_19();
    virtual void p_20(); virtual void p_21();
    virtual int V_58(int player);  // +0x58
    char pad_04[PAD(0xf0 - 4, 248)];
    W61D460* world_f0;            // +0xF0
};

// vtable 0x61D460 (was C_vt61D460)
class DiplomacyAIModule : public AIModule {
public:
    T61D460Player* player_f0;     // +0xF0
    int field_f4[10];             // +0xF4
    int field_11c[10];            // +0x11C
    unsigned char field_144[10];  // +0x144

    DiplomacyAIModule* Init_40CA70(int a1, int a2);
    void Dtor_40CBA0();
    int Save_40CC70(int fd);
    int M_40CFE0();
    int IsAlliedWithUs_40D320(int p);
    int Get_40CCC0(int p, int kind);
    void Set_40CE70(int p, int kind, int v);
    int M_40CF70(int p);
    int M_40D030(int a1, int a2, int a3, int a4);
    int M_40D160(int a1, int a2);
    int IsEnemy_40D230(int p);
    int IsNeutral_40D280(int p);
    int IsAlly_40D2D0(int p);
    int M_40CBD0(int a1);
    void Add_40CD50(int p, int kind, int d);
    int Set_40CFB0(int index, unsigned char value);   // 0x40CFB0 +0x144[index] for a valid player
    DiplomacyAIModule* D_40CAD0(int flags);   // 0x40CAD0 scalar deleting dtor (slot 0)
};
