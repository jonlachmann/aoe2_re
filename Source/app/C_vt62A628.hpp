// C_vt62A628 — vtable class 0x62A628 (skeleton: Source/skeleton/sim/
// C_vt62A628_62A628.h holds all slots and lifted methods).
// The TU also carries unit-AI (C_vt61D890) bodies 0x416D20/0x416D50/0x4174A0.
#pragma once

#include "Function.hpp"

struct M416D50 { char pad_00[0x16]; short field_16; };
class C_vt62D238;
#include "ui/C_vt622368.hpp"   // folded: P405710, T407650Player, O4093F0, P416D50, T435AD0Owner, TrkGame45DB, DiamMapOwner, Info55FA40, Info569DD0, T582730Owner, T583930Info, Owner5685F0, Own52F480, Own52C930, T6280B4Player, T53D900Owner, T53ECA0Player, P53F200, T540E70Owner, T544AE0Owner, B544FD0, T5464C0Player, P5482B0, T628E24Player, T5485A0Player, T54B9D0Player, T54C3D0Player, T54C060Player, T54C850Player, O54CAB0, T54CC60Player, Info584AC0, Info584F20, TObOwner, POwner_4A7900, M6213Player, T621518Owner, C_vt621A28_Outer, TArrPlayer
struct O416D50 { char pad_00[8]; M416D50* master_08; C_vt622368* field_0c; };
#include "engine-late/C_vt62D238.hpp"   // folded: C_cluster_483790_World, C_cluster_5EA420, C_vt61D5A8_Table, CC40World, DiamMapGameWorld, E5E2Table, EJ_World55A010, G4D70World, G68A0Map, GWorld55D580, O5AADGm, O5AADWld2, ObjTab_496480, RmsWorld6239A8, S412C30World, S417A40World, S418930List, S4655B0World, S47A080World, S4873F0World, S48BWorld, S4ACC60World, S537710World, S57BAC0World, S595FC0World, S622368World, S62AWorld, ScoreWorld5C30C0, SGGame_4E43A0, SObjList98, SWorld98, T402AF0World, T407650World, T408A00World, T435AD0World, T440760World, T47AC40World, T47C270World, T48CC70World, T48D580Tab, T48DA30World, T48DC00World, T48E120World, T48E6A0World, T48E9F0World, T48F860World, T4926B0World, T4AB9A0World, T4ABBD0World, T505C60World, T507160World, T50A060World, T513EE0World, T514980World, T51E060World, T51E690World, T52F030World, T5306A0Mid, T530770World, T5308World, T531F60World, T533170Tables, T538150World, T53DAC0World, T53E1C0World, T53E790Objs, T53ECA0World, T53FE60World, T53World, T540C10World, T540E70World, T542410World, T542E00World, T543ED0World, T544AE0World, T5464C0World, T546CC0World, T547470World, T548BC0World, T54B2B0World, T54B9D0World, T54C3D0World, T54CAB0Tab, T54D820World, T577D20Objects, T583930World, T584300World, T585060World, T58BA90World, T58EA60World, T58EF30World, T5940C0World, T596FC0World, T5995D0World, T59DF30World, T5A02F0World, T5A2800World, T5AB8B0World, T5B4B10World, T5B7D90World, T5B9240World, T5B9740World, T5BEA60World, T5C2100World, T5E10World, T6205D0World, T621518World, T627094GroupWorld, T627094World, T6280B4World, T628368World, T6288B8World, T628B7CWorld, T628E24World, T628FE4World, T6290C4World, T629EF4World, T62A544World, T662World, T7409F4World, Table56C0A0, TArrWorld, Tbl584F20, Tbl62A1AC, TCmdWorld, TObWorld, TPathWorld_4A83B0, TrkWorld45DB, TWorld492040, U5410E0World, U544EA0World, U628D40World, W403FC0, W416D50, W54D120, W61C524, World_4954F0, World2_55F200, World524C10, World52C240, World52E420, World530460, World531470, World531550, World533B00, World533FF0, World55D4E0, World55D580, World55F200, World55F850, World5671F0, World56BE30
struct U416D50 { char pad_00[0xc]; C_vt622368* owner_0c; };

extern int g_6642ec;                 // +0x6642ec

class C_vt62A628 {
public:
    // Unit-AI vtable (0x61D890 family); only the slots the bodies here use are named.
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v0a(); virtual void v0b();
    virtual void v0c(); virtual void v0d(); virtual void v0e();
    virtual int V_3C(int id, int a, int b, int c, int d, int e);   // +0x3C
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
    virtual void v14();
    virtual void V_54(int f);                                      // +0x54
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v1a(); virtual void v1b(); virtual void v1c(); virtual void v1d();
    virtual void v1e(); virtual void v1f(); virtual void v20(); virtual void v21();
    virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25();
    virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v2a(); virtual void v2b(); virtual void v2c(); virtual void v2d();
    virtual void v2e(); virtual void v2f(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual int M_588830(int a1);                                  // +0xD8 (0x588830)
    virtual int M_588890();                                        // +0xDC (0x588890)

    U416D50* field_04;            // +0x04
    char pad_08[0x34 - 8];
    int field_34;                 // +0x34
    int field_38;                 // +0x38
    float field_3C;               // +0x3C
    float field_40;               // +0x40
    float field_44;               // +0x44
    char pad_48[0x58 - 0x48];
    int field_58;                 // +0x58
    int field_5C;                 // +0x5C
    char pad_60[0x134 - 0x60];
    int field_134;                // +0x134
    char pad_138[0x160 - 0x138];
    int* cols_160;                  // +0x160 (C_vt61D890 base)
    char pad_164[0x16c - 0x164];
    float hx_16c, hy_170;           // +0x16C home point (C_vt61D890 base; x87)
    float timer_174;                // +0x174
    char pad_178[0x180 - 0x178];
    void* path_180;                 // +0x180 (C_vt61D890 TPtList_4A6E60*)
    char pad_184[0x19c - 0x184];
    void* events_19C;               // +0x19C (C_vt61D890 S413Ent*); sizeof 0x1A0: new(0x1A0) before the ctor in the 0x535EE0 unit-AI factory

};
