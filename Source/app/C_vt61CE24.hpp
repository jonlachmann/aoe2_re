// C_vt61CE24 — vtable class 0x61CE24 (skeleton: Source/skeleton/app/
// C_vt61CE24_61CE24.h holds all 204 slots and every lifted method).
// Authoritative declaration: every TU that uses this class includes this
// header. The vtable below lists all 204 slots; the data layout is partial
// (only the offsets the matched methods touch are reconstructed). Evidence
// points at C_vt627094 as an ancestor (slots 3/10/60/61/140 are its bodies,
// SetLocation_48CF00 calls its 0x529E50), but the chain has intermediate
// vtables and the field types disagree, so no base is introduced yet. Fields at +0x08, +0x10,
// +0x18 and +0x24 are generic pointers because different methods address
// different subobjects there; each body casts to its own helper type.
#pragma once

#include "Function.hpp"
#include <math.h>

// Engine float 3-vector. The arithmetic operators are out-of-line engine
// helpers that build their result in a static temp (0x7715F0) and copy it out.
class Vector3 {
public:
    float x, y, z;
    Vector3 operator+(const Vector3& o) const;   // 0x5CFC00
    Vector3 operator-(const Vector3& o) const;   // 0x5CFC50
    Vector3 operator-() const;                    // 0x5CFCA0
    Vector3 operator*(float s) const;             // 0x5CFB10
    Vector3 operator/(float s) const;             // 0x5CFBB0
    Vector3 Cross(const Vector3& o) const;        // 0x5CFCF0
    float Angle(const Vector3& o) const;          // 0x5CFF30 acos of the dot product
    float SegDist_5CFDF0(const Vector3& a, const Vector3& b, int* inside) const; // 0x5CFDF0 distance to segment a-b
    friend Vector3 operator*(float s, const Vector3& v);  // 0x5CFB60 (cdecl)
    float Magnitude() const { return (float)sqrt(x * x + y * y + z * z); }
    void Normalize() { float m = Magnitude(); x /= m; y /= m; z /= m; }
    Vector3& operator+=(const Vector3& o) { x += o.x; y += o.y; z += o.z; return *this; }
};

// 3x4 float matrix (rotation about an axis).
class Matrix3 {
public:
    float m[12];
    void Rotation_4875B0(float angle, Vector3* axis);  // 0x4875B0
    Vector3 Mul_487670(const Vector3& v) const;       // 0x487670
    Vector3 operator*(const Vector3& v) const;        // 0x487670 (same body; callers use the operator)
};

// The pair of vec getters return the position/direction vectors by value.
typedef Vector3 S407CB0Vec3;

// Map tile (28 bytes) and the owner chain [this+0x0C]->+0x8C->+0x34 to the map
// row table used by 0x492040.
struct TTile492040 {
    char pad_00[5];
    unsigned char f5;             // +0x05
    char pad_06[28 - 6];
};
struct TMap492040 {
    char pad_00[0x8e8c];
    TTile492040** rows;           // +0x8E8C
};
struct TWorld492040 {
    char pad_00[0x34];
    TMap492040* map;              // +0x34
};
struct TOwner492040 {
    char pad_00[0x8c];
    TWorld492040* world;          // +0x8C
};
// Movement record at [this+0x110]: position + per-time velocity.
struct TPath492040 {
    Vector3 pos;                  // +0x00
    Vector3 vel;                  // +0x0C
};
// Subobject at [this+0x10] read by 0x48F6A0.
struct T48F6A0Sub {
    char pad_00[0x60];
    short f60;                    // +0x60
};

// Subobject at [this+0x08] used by the 0x408660/0x408670 forwarders.
class S408660Target {
public:
    virtual void Vat_0();
    virtual void Vat_1();
    virtual void Vat_2();
    virtual void Vat_3();
    virtual void Vat_4();
    virtual void Vat_5();
    virtual void Vat_6();
    virtual void Vat_7();
    virtual void Vat_8();
    virtual void Vat_9();
    virtual void Vat_10();
    virtual void Vat_11();
    virtual void Vat_30(int arg);
    virtual void Vat_34(int arg);
};

// Subobject at [this+0x08] used by 0x4921B0/0x4921D0.
class S492100Sub {
public:
    char pad_00[0xc8];
    int* field_c8;
    int* field_cc;
};

// Subobject at [this+0x08] used by 0x4921F0.
class T4921F0 {
public:
    char pad_00[0x18];
    char* field_18;
};

// Subobject at [this+0x18] forwarded to by 0x52A440.
class T41A820 {
public:
    void Other_41A820(int v);
};

// Subobjects used by the inlined compare in 0x52AE20.
class S52AE20A {
public:
    char pad_00[4];
    int field_4;
};

class S52AE20B {
public:
    char pad_00[0x30];
    unsigned char field_30;
};

class C_vt61CE24;

// Unit AI notify object at +0x6C (0x408200, 0x408C40): free_app.cpp S412BE0 / S416DA0.
class T61CE24AI {
public:
    void SetA_412BE0(int v);
    void SetB_412BF0(int v);
    void Set_416DA0(int id, int type, float x, float y, float z);
    void Notify_4199C0(int a, int b, Vector3 pos, int target, Vector3 pos2);
    void Flush_416ED0();
    void SetStance_4174A0(unsigned char v);   // 0x4174A0 (+0x169 stance)

    char pad_00[0x16c];
    float goal_x_16c;             // +0x16C formation slot point x (0x4701F0)
    float goal_z_170;             // +0x170 formation slot point z (0x4701F0)
    char pad_174[0x190 - 0x174];
    unsigned char byte_190;       // +0x190 group stance vote (0x46B080)
};

// Unit action (list +0x130 entries): slot +0x18 type, +0x34 retarget test,
// +0x4C target (0x408370).
class T61CE24Action {
public:
    virtual void s00(); virtual void s01(); virtual void s02(); virtual void s03();
    virtual void s04(); virtual void s05();
    virtual short GetType_18();   // +0x18
    virtual void s07(); virtual void s08(); virtual void s09(); virtual void s0a();
    virtual void s0b(); virtual void s0c();
    virtual int Retarget_34(void* target, float x, float y, float z);  // +0x34
    virtual void s0e(); virtual void s0f(); virtual void s10(); virtual void s11();
    virtual void s12();
    virtual void* Target_4C();    // +0x4C
    short type_04;                // +0x04 (0x4089E0)
    char pad_06[0xc - 6];
    unsigned char byte_0c;        // +0x0C state (0x408A00, 0x408BD0)
    float Time_409DE0();          // 0x409DE0
};

// Forward target used by the 0x407E30/407FB0/408010/408030 wrappers.
class T61CE24Action;
class T4058C0Target {
public:
    virtual void Vt_00();
    virtual void Vt_04();
    virtual T61CE24Action* Add_08(void* task, void* target, float x, float y, float z);  // slot +0x08 (0x408370)
    virtual void Vt_0C();         // slot +0x0C (0x4088C0)
    virtual unsigned char State_10();  // slot +0x10 (0x4088C0)
    virtual void Vt_14();
    virtual void Update_18(int a1);    // slot +0x18 (0x408990)
    T4058C0Target(C_vt61CE24* owner);  // 0x405790 (0x407F50)
    char pad_04[4];
    void* field_08;               // +0x08 (0x4088C0)

    void Clear_4058C0();          // unresolved callee at 0x4058C0
    void Hook_405FD0();           // unresolved callee at 0x405FD0
    void Clear_405860();          // unresolved callee at 0x405860
    void Method_405880(void* a1); // unresolved callee at 0x405880
    int Get_4060F0();             // 0x4060F0 (0x4088A0)
    int Find_4060B0(int a1);      // 0x4060B0 (0x4087D0)
    void Load_4057F0(int fd);     // 0x4057F0 (0x407ED0)
    int Find_406110(void* target, float x, float y, float z);  // 0x406110 (0x408200)
    int Can_406140(void* target, float x, float y, float z);   // 0x406140 (0x408370)
    T61CE24Action* Cur_406170();  // 0x406170 current action
    void* Get_4061B0();           // 0x4061B0 (0x408370)
    unsigned char State_4060A0(); // 0x4060A0 action count
};

// Target object at [*[a1+0x88]] used by 0x407B50.
class T5DDB50Target {
public:
    void Hook_5DDB50(int a1, int a2);  // unresolved callee at 0x5DDB50
};

// Subobject at [this+0x08] used by 0x4079B0.
class T52B460Target {
public:
    float Method_52B460(int a1);         // unresolved callee at 0x52B460
    float Method_52B510(int a1, int a2, int a3);  // unresolved callee at 0x52B510
};

// Subobject at [this+0x20] used by 0x52AF30. It dispatches slot +0xEC (index
// 59) and receives the outer object as its only argument.
class T52AF30Sub {
public:
    virtual void Vt_0();
    virtual void Vt_1();
    virtual void Vt_2();
    virtual void Vt_3();
    virtual void Vt_4();
    virtual void Vt_5();
    virtual void Vt_6();
    virtual void Vt_7();
    virtual void Vt_8();
    virtual void Vt_9();
    virtual void Vt_10();
    virtual void Vt_11();
    virtual void Vt_12();
    virtual void Vt_13();
    virtual void Vt_14();
    virtual void Vt_15();
    virtual void Vt_16();
    virtual void Vt_17();
    virtual void Vt_18();
    virtual void Vt_19();
    virtual void Vt_20();
    virtual void Vt_21();
    virtual void Vt_22();
    virtual void Vt_23();
    virtual void Vt_24();
    virtual void Vt_25();
    virtual void Vt_26();
    virtual void Vt_27();
    virtual void Vt_28();
    virtual void Vt_29();
    virtual void Vt_30();
    virtual void Vt_31();
    virtual void Vt_32();
    virtual void Vt_33();
    virtual void Vt_34();
    virtual void Vt_35();
    virtual void Vt_36();
    virtual void Vt_37();
    virtual void Vt_38();
    virtual void Vt_39();
    virtual void Vt_40();
    virtual void Vt_41();
    virtual void Vt_42();
    virtual void Vt_43();
    virtual void Vt_44();
    virtual void Vt_45();
    virtual void Vt_46();
    virtual void Vt_47();
    virtual void Vt_48();
    virtual void Vt_49();
    virtual void Vt_50();
    virtual void Vt_51();
    virtual void Vt_52();
    virtual void Vt_53();
    virtual void Vt_54();
    virtual void Vt_55();
    virtual void Vt_56();
    virtual void Vt_57();
    virtual void Vt_58();
    virtual void Vat_EC(C_vt61CE24* owner);
};

// Types used by SetLocation_48CF00 (0x48CF00).
struct T48CF00Tile {
    char pad_00[5];
    unsigned char field_05;       // +0x05 terrain id
};

struct T48CF00Unit {
    char pad_00[0x34];
    float field_34;               // +0x34 radius x
    float field_38;               // +0x38 radius y
    char pad_3c[0x6e - 0x3c];
    short field_6e;               // +0x6e terrain sound table index
    char pad_70[0xd6 - 0x70];
    short field_d6;               // +0xd6 trail graphic id
    unsigned char field_d8;       // +0xd8 trail mode
    char pad_d9[0xdc - 0xd9];
    float field_dc;               // +0xdc trail spacing
};

struct T48CF00Graphic {
    char pad_00[0x18];
    int field_18;                 // +0x18
};

struct T48CF00Sound {
    int field_00;
    int field_04;
    int field_08;
    int field_0c;
};

struct T48CF00Map {
    char pad_00[8];
    int field_08;                 // +0x08 width
};

class T48CF00Effects {
public:
    void Add_524420(int id, float x, float y, float z, int player, int flags, int extra);
};

struct T48CF00Proto {
    char pad_00[0x10];
    int field_10;                 // +0x10
    char pad_14[0x34 - 0x14];
    T48CF00Map* field_34;         // +0x34
    char pad_38[0x44 - 0x38];
    int* field_44;                // +0x44
    char pad_48[0x64 - 0x48];
    T48CF00Sound** field_64;      // +0x64
    char pad_68[0x70 - 0x68];
    T48CF00Effects* field_70;     // +0x70
};

struct T48CF00Owner {
    char pad_00[0x74];
    T48CF00Graphic** field_74;    // +0x74
    char pad_78[0x8c - 0x78];
    T48CF00Proto* field_8c;       // +0x8c
};

// Types used by Range_48F860 (0x48F860).
class T48F860Target {
public:
    virtual void Vt_00(); virtual void Vt_01(); virtual void Vt_02(); virtual void Vt_03();
    virtual void Vt_04(); virtual void Vt_05(); virtual void Vt_06(); virtual void Vt_07();
    virtual void Vt_08(); virtual void Vt_09(); virtual void Vt_10(); virtual void Vt_11();
    virtual void Vt_12(); virtual void Vt_13(); virtual void Vt_14(); virtual void Vt_15();
    virtual void Vt_16(); virtual void Vt_17(); virtual void Vt_18(); virtual void Vt_19();
    virtual void Vt_20(); virtual void Vt_21(); virtual void Vt_22(); virtual void Vt_23();
    virtual void Vt_24(); virtual void Vt_25(); virtual void Vt_26(); virtual void Vt_27();
    virtual void Vt_28(); virtual void Vt_29();
    virtual int Kind_78();        // slot +0x78
    char pad_04[0xb0 - 4];
    float field_b0;               // +0xB0
    int M_46C0E0(int player);
    int M_46C690(int player);
};
class T48F860World {
public:
    T48F860Target* Find_5EB0F0(int id);
};
struct T48F860Owner {
    char pad_00[0x8c];
    T48F860World* world_8c;       // +0x8C
};
struct T48F860Proto {             // [this+0x08]
    char pad_00[0xc4];
    float range_c4;               // +0xC4
};
struct T48F860Sub {               // [this+0x10]
    char pad_00[0x64];
    float scale_64;               // +0x64
};

class C_vt61CE24 {
public:
    // Full vtable 0x61CE24 (204 slots, data/class_map.json order). Unreconstructed
    // slots, and repeats of a folded body already named once, stay slot_NNN.
    virtual C_vt61CE24* D_407D30(int flags);                     // +0x000 0x407D30
    virtual void M_407E50(int a1, int a2, int a3, int a4, int a5); // +0x004 0x407E50
    virtual void M_407E30();                                     // +0x008 0x407E30
    virtual void slot_003();                                     // +0x00C 0x5276E0
    virtual void slot_004();                                     // +0x010 0x5278A0
    virtual void slot_005();                                     // +0x014 0x527940
    virtual void slot_006();                                     // +0x018 0x527A10
    virtual void slot_007();                                     // +0x01C 0x527A90
    virtual void slot_008();                                     // +0x020 0x5294D0
    virtual unsigned char Update_4088C0();                       // +0x024 0x4088C0
    virtual void slot_010();                                     // +0x028 0x529870
    virtual void M_407FB0();                                     // +0x02C 0x407FB0
    virtual void M_407FD0(void* a1);                             // +0x030 0x407FD0
    virtual void slot_013();                                     // +0x034 0x529DB0
    virtual float SetLocation_48CF00(float x, float y, float z); // +0x038 0x48CF00
    virtual float SetZ_48D400(float z);                          // +0x03C 0x48D400
    virtual void SetGraphic_48CAE0(void* p);                     // +0x040 0x48CAE0
    virtual void slot_017();                                     // +0x044 0x52A410
    virtual void M_52A440(int v);                                // +0x048 0x52A440
    virtual void M_408960(int a1);                                // +0x04C 0x408960
    virtual void slot_020();                                     // +0x050 0x52A5A0
    virtual void slot_021();                                     // +0x054 0x52A680
    virtual void slot_022();                                     // +0x058 0x52A710
    virtual void M_408010(int a1);                               // +0x05C 0x408010
    virtual void M_408990(int a1);                                // +0x060 0x408990
    virtual void slot_025();                                     // +0x064 0x52AC50
    virtual void slot_026();                                     // +0x068 0x52AA10
    virtual void slot_027();                                     // +0x06C 0x52AB60
    virtual void M_408030();                                     // +0x070 0x408030
    virtual void slot_029();                                     // +0x074 0x52A9E0
    virtual void slot_030();                                     // +0x078 0x52B220
    virtual void slot_031();                                     // +0x07C 0x52B2C0
    virtual void Turn_48E940(int steps);                                     // +0x080 0x48E940
    virtual bool M_407B30();                                     // +0x084 0x407B30
    virtual void Set_52B330(unsigned short a, int b);            // +0x088 0x52B330
    virtual void slot_035();                                     // +0x08C 0x52B350
    virtual void slot_036();                                     // +0x090 0x407C00
    virtual void slot_037();                                     // +0x094 0x52B3A0
    virtual int M_407B40();                                      // +0x098 0x407B40
    virtual void slot_039();                                     // +0x09C 0x408050
    virtual void M_408060(void* a1, float a2, float a3, float a4); // +0x0A0 0x408060
    virtual int M_4080A0(void* a1, float a2, float a3, float a4, float* a5); // +0x0A4 0x4080A0
    virtual char M_408200(C_vt61CE24* target, float x, float y, float z); // +0x0A8 0x408200
    virtual void M_408330(void* a1, float a2, float a3, float a4); // +0x0AC 0x408330
    virtual void M_4088A0(); // +0x0B0 0x4088A0
    virtual void M_408650(int unused);                           // +0x0B4 0x408650
    virtual void Wrap_408660();                                  // +0x0B8 0x408660
    virtual void Wrap_408670();                                  // +0x0BC 0x408670
    virtual void M_48D470(void* p);                              // +0x0C0 0x48D470
    virtual void* M_48CB20();                                    // +0x0C4 0x48CB20
    virtual void* M_408680(void* a1, float a2, float a3, float a4); // +0x0C8 0x408680
    virtual void slot_051();                                     // +0x0CC 0x41A3F0
    virtual char Dec_41A410(int unused);                         // +0x0D0 0x41A410
    virtual unsigned char M_48CB90();                            // +0x0D4 0x48CB90
    virtual int M_408A90();                                      // +0x0D8 0x408A90
    virtual bool Less_52AE20();                                  // +0x0DC 0x52AE20
    virtual void slot_056();                                     // +0x0E0 0x52AE50
    virtual void M_52AF30();                                     // +0x0E4 0x52AF30
    virtual void slot_058();                                     // +0x0E8 0x52AF50
    virtual void slot_059();                                     // +0x0EC 0x52AF90
    virtual void slot_060();                                     // +0x0F0 0x52AFE0
    virtual void slot_061();                                     // +0x0F4 0x52B110
    virtual void slot_062();                                     // +0x0F8 0x52AFB0
    virtual void M_407B50(void* a1);                             // +0x0FC 0x407B50
    virtual int M_407B80(int unused);                            // +0x100 0x407B80
    virtual char Get_52BC80();                                   // +0x104 0x52BC80
    virtual void SetByte_52BC90(unsigned char v);                // +0x108 0x52BC90
    virtual float Get_407B90(int unused);                        // +0x10C 0x407B90
    virtual float Get_407C70();                                  // +0x110 0x407C70
    virtual float Get_407C80();                                  // +0x114 0x407C80
    virtual float Get_48E2D0();                                  // +0x118 0x48E2D0 (float: 0x43ECC0 spills it as a dword)
    virtual float Get_474800();                                  // +0x11C 0x474800
    virtual float Get_4747F0(int unused);                        // +0x120 0x4747F0
    virtual void slot_073();                                     // +0x124 0x474800
    virtual float F_474800();                               // +0x128 0x474800
    virtual void slot_075();                                     // +0x12C 0x474800
    virtual int CanStand_48D680(float x, float y, int* ids, int n); // +0x130 0x48D680
    virtual int CanStand_48D580(float x, float y); // +0x134 0x48D580
    virtual int M_407BA0();                                      // +0x138 0x407BA0
    virtual float Get_407BB0();                                  // +0x13C 0x407BB0
    virtual void slot_080();                                     // +0x140 0x407BB0
    virtual void slot_081();                                     // +0x144 0x407BB0
    virtual void SetByte_48E330(unsigned char v);                // +0x148 0x48E330
    virtual unsigned char M_48E300();                            // +0x14C 0x48E300
    virtual unsigned char M_408B90();                            // +0x150 0x408B90
    virtual bool M_407BC0(int unused);                           // +0x154 0x407BC0
    virtual bool M_407BD0(int unused);                           // +0x158 0x407BD0
    virtual bool M_407BE0();                                     // +0x15C 0x407BE0
    virtual float Get_408BC0();                                  // +0x160 0x408BC0
    virtual bool M_408A00();                                // +0x164 0x408A00
    virtual void slot_090();                                     // +0x168 0x52BCA0
    virtual void slot_091();                                     // +0x16C 0x4378C0
    virtual void M_407BF0(int a, int b, int c, int d, int e, int f); // +0x170 0x407BF0
    virtual void slot_093();                                     // +0x174 0x407C10
    virtual void slot_094();                                     // +0x178 0x407C00
    virtual int M_407C30(int a, int b, int c, int d, int e, int f); // +0x17C 0x407C30
    virtual void slot_096();                                     // +0x180 0x407C20
    virtual void slot_097();                                     // +0x184 0x407C00
    virtual void slot_098();                                     // +0x188 0x407C00
    virtual void slot_099();                                     // +0x18C 0x407C00
    virtual void slot_100();                                     // +0x190 0x407C00
    virtual void slot_101();                                     // +0x194 0x407C00
    virtual void slot_102();                                     // +0x198 0x407C00
    virtual void slot_103();                                     // +0x19C 0x407C00
    virtual void slot_104();                                     // +0x1A0 0x407C00
    virtual void slot_105();                                     // +0x1A4 0x407C20
    virtual void slot_106();                                     // +0x1A8 0x407C00
    virtual void slot_107();                                     // +0x1AC 0x407C10
    virtual void slot_108();                                     // +0x1B0 0x407C10
    virtual void slot_109();                                     // +0x1B4 0x407B40
    virtual void slot_110();                                     // +0x1B8 0x407B40
    virtual int Path_48D820(int id, int a2, int a3, int a4, int a5, int a6); // +0x1BC 0x48D820
    virtual int Path_48D790(int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8, int a9); // +0x1C0 0x48D790
    virtual int Path_48D8D0(int id, int a2, float* out);        // +0x1C4 0x48D8D0
    virtual int Path_48DA30(int id, int a2, int a3, int a4, int a5, void* a6); // +0x1C8 0x48DA30
    virtual int Path_48DC00(int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8,
                            int a9, int a10, int a11, void* a12); // +0x1CC 0x48DC00
    virtual int Line_48DCD0(int a1, float* x, float* y, void* pts); // +0x1D0 0x48DCD0
    virtual void slot_117();                                     // +0x1D4 0x407C30
    virtual void slot_118();                                     // +0x1D8 0x407C40
    virtual int Line_48E120(int* from, int* to, int* out, int a4, int a5, int a6); // +0x1DC 0x48E120
    virtual bool M_4089C0();                                     // +0x1E0 0x4089C0
    virtual int M_4089E0();                                // +0x1E4 0x4089E0
    virtual int Get_48E340(int index);                           // +0x1E8 0x48E340
    virtual int AddRec_48E370(float x, float y, float z);                                     // +0x1EC 0x48E370
    virtual void Set_407C90();                                   // +0x1F0 0x407C90
    virtual void Clear_48E4C0();                                 // +0x1F4 0x48E4C0
    virtual int Get_407CA0();                                    // +0x1F8 0x407CA0
    virtual void* CopyPath_48E5C0(int* out);                                     // +0x1FC 0x48E5C0
    virtual float PathDist_48E710(float x, float y, float z);                                     // +0x200 0x48E710
    virtual float PathDist_48E6A0();                                     // +0x204 0x48E6A0
    virtual void* PathTo_48E790(int* pt, int a2, int a3);                                     // +0x208 0x48E790
    virtual int M_408BD0();                                // +0x20C 0x408BD0
    virtual int PathTime_48E9F0();                                     // +0x210 0x48E9F0
    virtual void M_407C50(int unused);                           // +0x214 0x407C50
    virtual int Get_52C6A0();                                    // +0x218 0x52C6A0
    virtual void slot_135();                                     // +0x21C 0x407B40
    virtual void slot_136();                                     // +0x220 0x407B40
    virtual void slot_137();                                     // +0x224 0x407B40
    virtual float Get_41A0A0(int a, int b, int c, int d);        // +0x228 0x41A0A0
    virtual int Load_407ED0(int fd, int a2);                     // +0x22C 0x407ED0
    virtual void slot_140();                                     // +0x230 0x526E10
    virtual void* Make_5274A0();                                     // +0x234 0x5274A0
    virtual void slot_142();                                     // +0x238 0x527500
    virtual S407CB0Vec3 CopyE4_407CB0();                         // +0x23C 0x407CB0
    virtual int Get_407CE0();                                    // +0x240 0x407CE0
    virtual int M_408C00();                                // +0x244 0x408C00
    virtual int M_408C20(int a1);                                // +0x248 0x408C20
    virtual void slot_147();                                     // +0x24C 0x407C40
    virtual int SetPath_48EEB0(void* pts, int a2, int a3, int mode);                                     // +0x250 0x48EEB0
    virtual int SetPending_48EFC0(void* pts, int a2, int a3, int mode);                                     // +0x254 0x48EFC0
    virtual void Halt_48F170();                                     // +0x258 0x48F170
    virtual void Face_48F190(Vector3* dir, Vector3* up);         // +0x25C 0x48F190
    virtual Vector3 PathPos_48F230();                                     // +0x260 0x48F230
    virtual void SetPathPos_48F2A0(Vector3* v);                                     // +0x264 0x48F2A0
    virtual Vector3 PathVel_48F350();                                     // +0x268 0x48F350
    virtual void SetPathVel_48F3C0(Vector3* v);                                     // +0x26C 0x48F3C0
    virtual float M_48F470();                                    // +0x270 0x48F470
    virtual void SetPathZ_48F490(float a);                       // +0x274 0x48F490
    virtual float M_48F520();                                    // +0x278 0x48F520
    virtual void SetSpeed_48F540(float speed);                   // +0x27C 0x48F540
    virtual void Advance_48F5D0(float t);                        // +0x280 0x48F5D0
    virtual void SetPos_48F660(Vector3* p);                                     // +0x284 0x48F660
    virtual void Rotate_48F6A0(float angle);                     // +0x288 0x48F6A0
    virtual int Moving_48F7F0();                                 // +0x28C 0x48F7F0
    virtual void Stop_48F830();                                  // +0x290 0x48F830
    virtual float Range_48F860(float a1, float a2, float a3, int a4); // +0x294 0x48F860
    virtual int Get_407CF0();                                    // +0x298 0x407CF0
    virtual void M_48F950(int v);                                // +0x29C 0x48F950
    virtual int Get_48F970();                                    // +0x2A0 0x48F970
    virtual int slot_169();                                      // +0x2A4 0x48F980
    virtual double Get_4919A0(int unused);                       // +0x2A8 0x4919A0
    virtual int Dir_4919E0(Vector3* a, Vector3* b, Vector3* out); // +0x2AC 0x4919E0
    virtual float TurnAngle_491AA0(Vector3* a, Vector3* b, float scale, int* clamped); // +0x2B0 0x491AA0
    virtual int Classify_491B50(Vector3* a, Vector3* b, Vector3* c); // +0x2B4 0x491B50
    virtual float Speed_491CA0();                                // +0x2B8 0x491CA0
    virtual int UpdateSpeed_491CF0(Vector3* target, float t, int mode); // +0x2BC 0x491CF0
    virtual Vector3 Project_492040(Vector3* dir, float t);       // +0x2C0 0x492040
    virtual int PathFlag_492180();                                     // +0x2C4 0x492180
    virtual S407CB0Vec3 CopyF0_407D00();                         // +0x2C8 0x407D00
    virtual int UseCC_4921B0();                                  // +0x2CC 0x4921B0
    virtual int UseC8_4921D0();                                  // +0x2D0 0x4921D0
    virtual int M_4921F0();                                      // +0x2D4 0x4921F0
    virtual void slot_182();                                     // +0x2D8 0x407B40
    virtual void slot_183();                                     // +0x2DC 0x407C50
    virtual void slot_184();                                     // +0x2E0 0x407B80
    virtual int M_407C60(int unused);                            // +0x2E4 0x407C60
    virtual void slot_186();                                     // +0x2E8 0x41A210
    virtual void Set_48CBB0();                                   // +0x2EC 0x48CBB0
    virtual bool Turn_48CC70(C_vt61CE24* t, float x, float y); // +0x2F0 0x48CC70
    virtual void SyncFacing_48CE80();                            // +0x2F4 0x48CE80
    virtual int Clear_48DFC0(int x0, int y0, int x1, int y1, float range);                                     // +0x2F8 0x48DFC0
    virtual int Line_48DE30(int* from, int* to, float range, int* out);                                     // +0x2FC 0x48DE30
    virtual int Init_48C330(int a1, int a2, int a3, int a4, int a5); // +0x300 0x48C330
    virtual int SetPath_48EAE0(int a1, float x, float y, float z, int a5, int a6, int a7, int a8); // +0x304 0x48EAE0
    virtual void Order_408370(void* a1, float a2, float a3, float a4, int a5, int a6); // +0x308 0x408370
    virtual void Attach_408770(short id);                        // +0x30C 0x408770
    virtual void M_4087D0(int a1);                                // +0x310 0x4087D0
    virtual void M_408830(int a1);                               // +0x314 0x408830
    virtual void M_408850(void* a1);                             // +0x318 0x408850
    virtual void M_408880(int a1);                               // +0x31C 0x408880
    virtual void* M_408AB0(void* a1, float a2, float a3, float a4, int a5); // +0x320 0x408AB0
    virtual void M_408C40(int kind, C_vt61CE24* target, float x, float y, float z); // +0x324 0x408C40
    virtual int M_407E80(int a1, int a2, int a3, int a4, int a5); // +0x328 0x407E80
    virtual void* Make_407F50();                              // +0x32C 0x407F50

    int field_04;                 // +0x04 owning player id
    void* field_08;               // +0x08, generic subobject pointer
    int field_0C;                 // +0x0C
    void* field_10;               // +0x10, generic subobject pointer
    void* field_14;               // +0x14, previous graphic (0x48CAE0)
    void* field_18;               // +0x18, generic subobject pointer
    T48CF00Tile* field_1C;        // +0x1C, current map tile
    T52AF30Sub* field_20;         // +0x20, subobject dispatched by 0x52AF30
    void* field_24;               // +0x24, generic subobject pointer
    int field_28;                 // +0x28
    char pad_2c[0x35 - 0x2c];
    unsigned char byte_35;        // +0x35
    char pad_36[0x38 - 0x36];
    float field_38;              // +0x38
    float field_3C;               // +0x3C
    float field_40;               // +0x40
    int field_44;                 // +0x44
    unsigned char state_48;       // +0x48
    char pad_49[0x4C - 0x49];
    unsigned short field_4C;      // +0x4C
    char byte_4e;                 // +0x4E
    char field_4F;                // +0x4F
    char pad_50[0x6C - 0x50];
    T61CE24AI* field_6C;          // +0x6C unit AI (may be null)
    char pad_70[0x76 - 0x70];
    char field_76;                // +0x76
    char pad_77[0x78 - 0x77];
    int field_78;                 // +0x78 target object id
    char pad_7c[0xA4 - 0x7C];
    float field_A4;               // +0xA4
    float field_A8;               // +0xA8, trail distance carry
    char pad_AC[0xB8 - 0xAC];
    float field_B8;               // +0xB8
    float field_BC;               // +0xBC last turn time (0x48CC70)
    char field_C0;                // +0xC0, terrain sounds enabled
    char pad_C1[0xD4 - 0xC1];
    unsigned char byte_D4;        // +0xD4 (set by 0x48E330)
    char pad_D5[0xD8 - 0xD5];
    int* records;                 // +0xD8, 12-byte stride
    int count;                    // +0xDC
    int field_E0;                 // +0xE0 (cleared by 0x48E4C0)
    S407CB0Vec3 vec_E4;           // +0xE4
    S407CB0Vec3 vec_F0;           // +0xF0
    Vector3 vec_FC;               // +0xFC
    void* field_108;              // +0x108, generic subobject pointer
    void* field_10C;              // +0x10C, pending path (0x48EAE0)
    void* field_110;              // +0x110, generic subobject pointer
    int field_114;                // +0x114
    char pad_118[0x12c - 0x118];
    char byte_12c;                // +0x12C
    char pad_12d[0x130 - 0x12d];
    T4058C0Target* field_130;     // +0x130
    char byte_134;                // +0x134

    void Hook_526CA0();           // unresolved callee at 0x526CA0
    void Hook_529AF0();           // unresolved callee at 0x529AF0
    void Hook_52A990();           // unresolved callee at 0x52A990
    void Hook_48C240(int a1, int a2, int a3, int a4, int a5);  // unresolved callee at 0x48C240
    int Init_41A210(int a1, int a2, int a3, int a4, int a5);  // base init 0x41A210 (C_vt61DA40)
    void Reset_492210();          // 0x492210
    void SetGraphic_52A380(void* g);  // base 0x52A380 (C_vt627094 slot +0x40)
    void Set_52C120();            // 0x52C120 (C_vt627094)

    void Base_52A460(int a1);     // 0x52A460 (C_vt627094)
    void M_48E8F0(int a1);        // 0x48E8F0
    int Grow_48E4F0(int n);       // 0x48E4F0 grow the +0xD8 record array
    int Load_48C430(int fd, int a2);  // 0x48C430 base load
    C_vt61CE24* Base_529AB0();    // 0x529AB0 (C_vt627094)
    void Dtor_407DC0();         // destructor body (0x407DC0), called by D_407D30
    unsigned char Base_48D490();  // base update (0x48D490)
    void Goto_492350(int x0, int y0, int x1, int y1);  // 0x492350
    char Near_4923D0(int x0, int y0, int x1, int y1, int* outX, int* outY);  // 0x4923D0
    char CanReach_4926B0(int x, int y);  // 0x4926B0
    void Post_48D550();           // 0x48D550
    float SetLocation_529E50(float x, float y, float z);  // base-class method (C_vt627094)
    float SetZ_52A340(float z);   // base-class method 0x52A340 (C_vt627094)
    float Diff_48CBC0(C_vt61CE24* t, float x, float y);  // 0x48CBC0 facing delta (facing units)
    float Dist_52B460(void* o);   // 0x52B460 (C_vt627094 Dist_52B460), used by the AI experts
    float Dist_52B510(float x, float y, float z);  // 0x52B510 (C_vt627094) distance to a point
    T61CE24AI* AI_52BDA0();       // 0x52BDA0 folded [this+0x6C] getter
    void SetFacing_52C200(int facing);  // 0x52C200 (C_vt61DA40)
    void Face_52C470(const Vector3& dir, int unused);  // 0x52C470 (C_vt61DA40)
    int M_4079B0();
    int IsMode_52C620(int mode);  // 0x52C620, not yet reconstructed

    int Value()
    {
        if (!field_24)
            return 0;
        return ((S52AE20A*)field_24)->field_4;
    }
};
