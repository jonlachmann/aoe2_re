// C_vt627428 — vtable class 0x627428 (skeleton: Source/skeleton/sim/
// C_vt627428_627428.h holds all slots and lifted methods).
// This TU carries the 10 byte-verified methods. The layout is partial: fields
// at +0x08/+0x24 are generic pointers because two methods address different
// subobjects there; each body casts to its own helper type.
#pragma once

#include "Function.hpp"

struct S531B00Node {
    char pad_00[4];
    int field_4;
};

class S535EC0Sub {
public:
    char pad_00[0x16];
    short field_16;
    char pad_18[0x1fa - 0x18];
    short field_1fa;             // +0x1FA
};

struct Spr627428 { char pad_00[5]; unsigned char color_5; };

class C_vt61CE24;
class S534940Target;

class C_vt627428 {
public:
    char pad_00[4];
    int field_04;                 // +0x04
    void* field_08;               // +0x08, generic subobject pointer
    class Owner531120* owner_0C;  // +0x0C, owning player
    void* field_10;               // +0x10 target object
    char pad_14[0x18 - 0x14];
    void* field_18;               // +0x18 sprite/animation object
    int field_1c;                  // +0x1C footprint active
    C_vt627428* field_20;         // +0x20 garrison building
    void* field_24;               // +0x24, generic subobject pointer
    char pad_28[0x30 - 0x28];
    float hp_30;                  // +0x30
    char field_34;                // +0x34
    unsigned char field_35;       // +0x35
    unsigned char field_36;       // +0x36 flags
    char pad_37;
    float x_38;                   // +0x38
    float y_3c;                   // +0x3C
    float field_40;               // +0x40
    float field_44;               // +0x44
    char field_48;                // +0x48
    unsigned char field_49;       // +0x49
    unsigned char field_4A;       // +0x4A
    char field_4B;                // +0x4B
    short field_4C;               // +0x4C
    char field_4E;                // +0x4E
    char pad_4F[0x58 - 0x4F];
    int field_58;                 // +0x58
    char pad_5C[0x68 - 0x5C];
    unsigned char field_68;       // +0x68 (0x52F8A0)
    char pad_69[0x6C - 0x69];
    int field_6C;                 // +0x6C
    char pad_70[0xb8 - 0x70];
    float field_b8;               // +0xB8 heading angle (0x434FB0)
    char pad_bc[0x114 - 0xbc];
    int field_114;                // +0x114 resource-lookup result
    char pad_118[0x130 - 0x118];
    class Acts531120* acts_130;   // +0x130
    char pad_134[0x138 - 0x134];
    struct Spr627428* field_138[9]; // +0x138 attached sprites
    char pad_15c[0x160 - 0x15c];
    char field_160;               // +0x160
    char field_161;               // +0x161
    char pad_162[0x164 - 0x162];
    int field_164;                // +0x164 (0x434FB0)
    float field_168;              // +0x168
    char field_16C;               // +0x16C
    char pad_16D[3];
    float field_170;              // +0x170
    float field_174;              // +0x174
    float field_178;              // +0x178
    short field_17C;              // +0x17C
    char pad_17E[2];
    int field_180;                // +0x180
    char field_184;               // +0x184
    char pad_185[3];
    int field_188;                // +0x188
    float field_18C;              // +0x18C
    float field_190;              // +0x190
    char field_194;               // +0x194
    char field_195;               // +0x195
    char pad_196[2];
    int field_198;                // +0x198
    char field_19C;               // +0x19C
    char field_19D;               // +0x19D
    char pad_19E[2];
    int field_1A0;                // +0x1A0
    char field_1A4;               // +0x1A4
    char pad_1A5[3];
    int field_1A8;                // +0x1A8
    char pad_1AC[0x1B4 - 0x1AC];
    char field_1B4;               // +0x1B4 (0x52F300)
    char pad_1B5[0x1B8 - 0x1B5];
    void* field_1B8;              // +0x1B8 action list (0x52E380)
    class T406170* field_1BC;     // +0x1BC
    int field_1C0;                // +0x1C0
    int field_1c4;                // +0x1C4 footprint blocked
    int* table[4];                // +0x1C8
    char pad_1D8[0x1DC - 0x1D8];
    short* id_1DC;                // +0x1DC
    short field_1E0;              // +0x1E0 carried-list capacity
    short field_1E2;              // +0x1E2
    short field_1E4;              // +0x1E4 carried total
    char field_1E6;               // +0x1E6
    char pad_1E7;
    class Acts531120* acts_1E8;   // +0x1E8
    unsigned char field_1EC;      // +0x1EC carried-list change count
    char field_1ED;              // +0x1ED
    short field_1EE;              // +0x1EE
    int field_1F0;                // +0x1F0
    int field_1F4;                // +0x1F4
    int field_1F8;                // +0x1F8
    int field_1FC;                // +0x1FC rally point set (0x532030)
    float f200;                   // +0x200 rally x
    float f204;                   // +0x204 rally y
    char pad_208[0x20C - 0x208];
    int field_20C;                // +0x20C
    char pad_210[0x214 - 0x210];
    int field_214;                // +0x214 group entry (0x52CF70)
    float field_218;              // +0x218
    char pad_21C;
    char field_21D;               // +0x21D
    char pad_21E[0x224 - 0x21E];
    int field_224[6];             // +0x224..+0x238 (0x52D170 clear)
    int field_23C;                // +0x23C
    int field_240;                // +0x240
    int field_244;                // +0x244
    char field_248;               // +0x248
    unsigned char field_249;      // +0x249
    char pad_24A[0x24C - 0x24A];
    int field_24C;                // +0x24C
    char pad_250[0x251 - 0x250];
    unsigned char field_251;      // +0x251
    char pad_252[0x254 - 0x252];
    int field_254;                // +0x254 (cleared by 0x52DB60)

    int M_536CA0();
    int M_537090(int a1);
    void M_537290(float* acc, float v);
    void M_5372E0(float* acc, float v);
    void M_52DA70();
    void M_52DB60();
    void Vt_52E380();
    int Neighbours_52F030(C_vt627428** out);
    void Connect_52F210(int recurse);
    void M_52F300();
    short M_52F7A0();
    void M_531770();
    char M_532B80(class T532C10Proto* p, float x, float y, float dx, float dy, float* ox, float* oy);
    char M_532C10(class T532C10Proto* p, float x, float y, float* ox, float* oy);
    bool M_5353E0();
    void M_535440(C_vt627428* o, int a2);
    void M_535480();
    bool Less_52AE20();
    void Base_407FB0();
    void Base_408030();
    void Base_434BC0();
    void Base_435A50(C_vt627428* o, int a2);
    void Vt_527A10(int a1, int a2, int a3);
    void Vt_527A90(int a1, int a2, int a3);
    int Get_52CB50();
    int Get_52CB60();
    int Diff_531B00();
    int Get_531F00(int index);
    static bool __stdcall M_535E70(int id);
    char Check_535E90(int a2);
    unsigned char IsOther_535EC0();
    int Tick_537D50();
    int Pop_537D70();
    float M_537D90();
    void M_537DB0();
    void M_5306F0(int a1, int a2);
    void M_530AC0();
    void M_530CA0(short type, short amt);
    void M_530E00(int index);
    void M_531BF0();
    void Scan_531D80(int* ids, int* count, int max, int* allied);
    short M_530F40(int a1);
    void M_530FA0();
    void M_531050();
    void Reset_52D170();
    void SetState_52DD40(unsigned char st);
    void Base_533B00(unsigned char st);
    int Load_52D630(int fd, int a2);
    int Init_52D2E0(struct Master52D2E0* m, class Owner531120* o, float x, float y, float z);
    void M_530770();
    void Cancel_52F320();
    float Cost_531F60(float x, float y, float a3, float a4);
    void M_531120();
    void M_52C190(unsigned char v);
    void M_532C60(unsigned char v);
    char M_52F5D0(float amt);
    bool M_534940(S534940Target* target, int a2);
    bool sub_434FB0(S534940Target* target, int a2);
    bool sub_534C10(float x, float y, float f3, int a2, float fa, float fb, float dz, S534940Target* target);
    void M_52F510();
    int Vt_52F700(short* a, short* b, short* c, char* d, int e);
    int M_531B50(int a1);
    void M_531F30(int a1, int a2, int a3);
    int M_531380(short* b, short* c);
    int M_537B60(short* a, short* b, short* c, int d, int e);
    void M_537B30(int a1, int a2, int a3, int a4);
    void M_533A60(int a1);
    bool M_537770();
    void M_537C90();
    void M_537CD0(int a1);
    void M_537710(int a1);
    void M_537150();
    int M_531740();
    void M_531BC0(int a1);
    char Research_530A20(int tech, int a2);
    void SetType_533A80(class M533A80* t);
    char Repair_536B20(float amount);
    char Repair_536BE0(float amount, class Own536B20* payer, int a3);
    char Repair_52DC20(float amount, class Own536B20* payer, int a3);  // slot +0x370
    char Guard_5377F0(void* target);
    char Alert_538150(unsigned char prio);
    void Resume_538200();
    void Attach_537510(class Item537510* o);
    void Detach_537590(class Item537510* o);
    void M_5339E0(int a1, char a2);
    void M_533A00(float a1, char a2);
    void M_533A30(float a1, char a2);
    int M_536FF0(int a1);
    bool M_537790(unsigned char id, void* a2);
    void M_537880(void* a1, float a2, float a3, float a4, int a5, int a6);
    void M_5377F0(void* a1);
    void M_538150(int a1);
    char M_534E10(C_vt627428* a1, int a2, int a3, int a4, int a5, float a6);
    float M_534700(C_vt627428* a1);
    void M_534FB0(short* a, short* b);
    void M_535020(short* a, short* b);
    void M_533FC0();
    float M_531400(C_vt627428* a1);
    void M_530360(C_vt627428* a1);
    void M_5303E0(C_vt627428* a1);
    void M_5306A0();
    int M_530460(class Unit530460* u, float x, float y);
    char M_52DBA0(float a1);
    void M_52F840();
    void M_52DB00();
    char Vt_52E420();
    void Vt_52EFF0(float v, char id);
    void Vt_52F850(int a1);
    void Vt_52F7F0(void* src);
    void M_52EA20(void* p, char area, int a3, int a4);
    void M_52EA90(void* p, char area, int a3, int a4);
    void M_531550(char terrain);
    void M_531720();
    void Vt_5317D0(int a1, int a2, int a3, int a4);
    void M_531860(int a1, int a2, int a3, int a4);
    void M_5318E0(int a1, int a2, int a3);
    void Base_5276E0(int a1, int a2, int a3, int a4);
    bool Vt_531B20();
    void M_531960();
    int Vt_532FB0(int a1, int a2, int a3, int a4, int a5);
    int Base_434970(int a1, int a2, int a3, int a4, int a5);
    int Load_533170(int fd, int a2);  // C_vt627844 load (0x532DE0)
    int Load_4349F0(int fd, int a2);  // 0x4349F0 C_vt61E328 load
    class T545050* Vt_533510();
    void Save_533570(int fd);
    void Base_434B20(int fd);     // 0x434B20 C_vt61E328 save
    int Task_5354D0(int id, int a2);
    int Task_535660(int id, int a2);
    int Task_5357F0(int id, int a2);
    int Task_535980(int id, int a2);
    int Task_535B50(int id, int a2);
    int Task_535CE0(int id, int a2);
    int Task_537DE0(int id, int a2);

    float Sub_48E2D0();
    void M_530AD0(short type, short amt);
    void M_531470(char terrain);
    void M_52F320();
    void M_537610();
    void M_537690();
    float M_5371A0();
    void M_5370E0(int a1, int a2);
    int M_537C50();
    float M_5308A0(float a1, float a2, float a3);
    int M_5382B0(int id, int a2);
    int CanUse_537330(class Owner531120* p, int type, int a3);
    void Repair_536CE0(C_vt627428* t);
    void Work_536E80(C_vt627428* t, unsigned char mode);
    int Scan_5362A0(C_vt627428* from, int x, int y, float x0, float y0, float x1, float y1,
                    class Map531550* map, C_vt627428* last, float* angle, int* count);
    int M_536450(C_vt627428* from);
    void M_5350A0();
    void MakeAI_535EE0();
    char Splash_536730(float x, float y, float z, int a4, C_vt627428* skip, C_vt627428* target);
    void SetState_533B00(unsigned char state);
    void Damage_533FF0(int a1, int a2, float a3, class Owner531120* a4, class C_vt61E328* a5, int a6);  // C_vt627844 slot +0x78
    int M_538470(int a1, int a2);
    char Spawn_534770(float x, float y, float z, int a4);
    char Base_435170(float x, float y, float z, int a4);
    void SetOwner_534580(class Owner531120* p);
    void SetOwner_52EDA0(class Owner531120* p);
    void Save_52EAF0(int fd);
    void Base_408960(class Owner531120* p);
    void M_527680();
    void M_5275B0();
    int M_538560(float a1, float a2, float a3, int a4, int a5, int a6);
    void M_537F70(int kind, C_vt61CE24* target, float x, float y, float z);
    C_vt627428* D_52CB70(int flags);   // 0x52CB70 scalar deleting dtor
    void M_52F020(int a1);
    char FindSpot_532030(class T532C10Proto* p, float* ox, float* oy);
    void Damage_52F8A0(int a1, int a2, float a3, class Owner531120* a4, class C_vt61E328* a5, int a6);  // slot +0x78
    void M_532CC0(int a1);
};
