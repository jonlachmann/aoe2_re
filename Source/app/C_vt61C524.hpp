// C_vt61C524 — vtable class 0x61C524 (skeleton: Source/skeleton/app/
// C_vt61C524_61C524.h holds all slots and lifted methods).
// This TU carries the 4 byte-verified methods. Slot +0x5C needs 23 placeholders
// before it; they occupy the implicit vptr so field_04 stays at +0x04.
#pragma once

#include "Function.hpp"
#include "app/C_vt61D2C0.hpp"

class C_vt61CE24;
class C_vt61CAB4;

// Owner-player view (unit +0x0C): +0x8C world object table.
#include "engine-late/C_vt62D238.hpp"   // folded: C_cluster_483790_World, C_cluster_5EA420, C_vt61D5A8_Table, CC40World, DiamMapGameWorld, E5E2Table, EJ_World55A010, G4D70World, G68A0Map, GWorld55D580, O5AADGm, O5AADWld2, ObjTab_496480, RmsWorld6239A8, S412C30World, S417A40World, S418930List, S4655B0World, S47A080World, S4873F0World, S48BWorld, S4ACC60World, S537710World, S57BAC0World, S595FC0World, S622368World, S62AWorld, ScoreWorld5C30C0, SGGame_4E43A0, SObjList98, SWorld98, T402AF0World, T407650World, T408A00World, T435AD0World, T440760World, T47AC40World, T47C270World, T48CC70World, T48D580Tab, T48DA30World, T48DC00World, T48E120World, T48E6A0World, T48E9F0World, T48F860World, T4926B0World, T4AB9A0World, T4ABBD0World, T505C60World, T507160World, T50A060World, T513EE0World, T514980World, T51E060World, T51E690World, T52F030World, T5306A0Mid, T530770World, T5308World, T531F60World, T533170Tables, T538150World, T53DAC0World, T53E1C0World, T53E790Objs, T53ECA0World, T53FE60World, T53World, T540C10World, T540E70World, T542410World, T542E00World, T543ED0World, T544AE0World, T5464C0World, T546CC0World, T547470World, T548BC0World, T54B2B0World, T54B9D0World, T54C3D0World, T54CAB0Tab, T54D820World, T577D20Objects, T583930World, T584300World, T585060World, T58BA90World, T58EA60World, T58EF30World, T5940C0World, T596FC0World, T5995D0World, T59DF30World, T5A02F0World, T5A2800World, T5AB8B0World, T5B4B10World, T5B7D90World, T5B9240World, T5B9740World, T5BEA60World, T5C2100World, T5E10World, T6205D0World, T621518World, T627094GroupWorld, T627094World, T6280B4World, T628368World, T6288B8World, T628B7CWorld, T628E24World, T628FE4World, T6290C4World, T629EF4World, T62A544World, T662World, T7409F4World, Table56C0A0, TArrWorld, Tbl584F20, Tbl62A1AC, TCmdWorld, TObWorld, TPathWorld_4A83B0, TrkWorld45DB, TWorld492040, U5410E0World, U544EA0World, U628D40World, W403FC0, W416D50, W54D120, W61C524, World_4954F0, World2_55F200, World524C10, World52C240, World52E420, World530460, World531470, World531550, World533B00, World533FF0, World55D4E0, World55D580, World55F200, World55F850, World5671F0, World56BE30
#include "ui/C_vt622368.hpp"   // folded: O4090D0, Ow403250, P403490, S417A40Player, S418930Player, SPlayer98, T4355E0Owner, T435E30Owner, T4866B0Player, T531BF0Owner, T542E00Player, T54B2B0Player, T570150Owner, T586570Player, TCmdObjOwner, TPathOwner_4A83B0, U544EA0Player, Owner529B90, T435AD0Player, T48F990Player, TUGPlayer_488930, TActPlayer, P61C524

// Master object view (unit +0x08).
#include "ui/C_vt620E50.hpp"   // folded: M61C524, S412C30Master

// Object returned by the unit's 0x52BDA0 getter.
class G61C524 {
public:
    virtual void g_0();
    virtual void g_1();
    virtual void g_2();
    virtual void g_3();
    virtual void g_4();
    virtual void g_5();
    virtual void g_6();
    virtual void g_7();
    virtual void g_8();
    virtual void g_9();
    virtual void g_10();
    virtual void g_11();
    virtual void g_12();
    virtual void g_13();
    virtual void g_14();
    virtual void g_15();
    virtual void g_16();
    virtual void g_17();
    virtual void g_18();
    virtual void g_19();
    virtual void g_20();
    virtual void g_21();
    virtual void g_22();
    virtual void g_23();
    virtual void g_24();
    virtual void g_25();
    virtual void g_26();
    virtual void g_27();
    virtual void g_28();
    virtual void g_29();
    virtual void g_30();
    virtual void g_31();
    virtual void g_32();
    virtual void g_33();
    virtual void g_34();
    virtual void g_35();
    virtual void g_36();
    virtual void g_37();
    virtual void g_38();
    virtual void g_39();
    virtual void g_40();
    virtual void g_41();
    virtual void g_42();
    virtual void g_43();
    virtual void g_44();
    virtual void g_45();
    virtual void g_46();
    virtual void g_47();
    virtual void g_48();
    virtual void g_49();
    virtual int V_C8(int a1);                               // +0xC8
};

// Unit view (the action's actor at +0x08).
#include "app/C_vt61CE24.hpp"   // folded: U61C524

struct E_402890;   // TU-local view in app/C_vt61C524.cpp
class C_vt61CE24;   // TU-local view in app/C_vt61C524.cpp (target unit)
struct O_409BD0;   // TU-local views in app/C_vt61C524.cpp (0x409BD0 owner / task)
struct E_409BD0;
class C_vt61C524 : public C_vt61D2C0 {
public:
    // Overrides of base-action slots (declared virtual in C_vt61D2C0).
    virtual void M_401500(char a1);   // override (slot +0x1C)
    virtual char Update_401930();   // override (slot +0x28)
    virtual void SetTarget_402960(C_vt627094* a1);   // override (slot +0x54)
    virtual void SetState_4015F0(unsigned char st);   // override (slot +0x5C)

    int field_40;                 // +0x40
    int field_44;                 // +0x44
    int field_48;                 // +0x48
    float field_4c;                // +0x4C
    float field_50;                // +0x50
    short field_54;               // +0x54
    short field_56;               // +0x56
    unsigned char field_58;       // +0x58
    unsigned char field_59;       // +0x59
    unsigned char field_5a;       // +0x5A
    char pad_5b;
    float field_5c;               // +0x5C
    float field_60;               // +0x60
    float field_64;               // +0x64

    int M_4015E0();
    int M_402230(int* out);
    void M_402850();
    C_vt61C524* D_401150(int flags);   // 0x401150 scalar deleting dtor
    void Dtor_4013E0();
    void Remap_402890(C_vt620E50* m, E_402890* from, E_402890* to);
    void Save_4013F0(int fd);
    int Retarget_402110(C_vt61CE24* t, int a2, int a3, int a4);   // 0x402110
};

// Actions the action classes queue on their +0x34 list (0x4073F0 move to a
// point, 0x407460 move to an object); both are 0x44 bytes.
class N4073F0 {
public:
    N4073F0(C_vt61CE24* unit, float x, float y, float z, float a5, int a6);
    void SetByte_409E10(unsigned char v);
    char pad_00[0x3d];
    unsigned char field_3d;       // +0x3D
    char pad_3e[0x44 - 0x3e];
};
class N407460 {
public:
    N407460(C_vt61CE24* unit, int target, float a3, int a4);
    void SetByte_409E10(unsigned char v);
    char pad_00[0x3d];
    unsigned char field_3d;       // +0x3D
    char pad_3e[0x44 - 0x3e];
};
