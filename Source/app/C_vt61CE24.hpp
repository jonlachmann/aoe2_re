// C_vt61CE24 — vtable class 0x61CE24 (skeleton: Source/skeleton/app/
// C_vt61CE24_61CE24.h holds all 204 slots and every lifted method).
// This TU carries the 48 byte-verified methods. The layout is partial: only
// the offsets those methods touch are reconstructed. Fields at +0x08, +0x10,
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
    Vector3 Cross(const Vector3& o) const;        // 0x5CFCF0
    float Angle(const Vector3& o) const;          // 0x5CFF30 acos of the dot product
    friend Vector3 operator*(float s, const Vector3& v);  // 0x5CFB60 (cdecl)
    float Magnitude() const { return (float)sqrt(x * x + y * y + z * z); }
    void Normalize() { float m = Magnitude(); x /= m; y /= m; z /= m; }
};

// 3x4 float matrix (rotation about an axis).
class Matrix3 {
public:
    float m[12];
    void Rotation_4875B0(float angle, Vector3* axis);  // 0x4875B0
    Vector3 operator*(const Vector3& v) const;        // 0x487670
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

// Forward target used by the 0x407E30/407FB0/408010/408030 wrappers.
class T4058C0Target {
public:
    virtual void Vt_00();
    virtual void Vt_04();
    virtual void Vt_08();
    virtual void Vt_0C();         // slot +0x0C (0x4088C0)
    virtual unsigned char State_10();  // slot +0x10 (0x4088C0)
    char pad_04[4];
    void* field_08;               // +0x08 (0x4088C0)

    void Clear_4058C0();          // unresolved callee at 0x4058C0
    void Hook_405FD0();           // unresolved callee at 0x405FD0
    void Clear_405860();          // unresolved callee at 0x405860
    void Method_405880(void* a1); // unresolved callee at 0x405880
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
    // Only the virtual slots up to +0x40 are needed here: 0x4921B0/0x4921D0
    // dispatch through slot +0x40 on this object.
    virtual void slot_000();
    virtual void M_407E50(int a1, int a2, int a3, int a4, int a5);  // slot +0x04
    virtual void M_407E30();      // slot +0x08
    virtual void slot_003();
    virtual void slot_004();
    virtual void slot_005();
    virtual void slot_006();
    virtual void slot_007();
    virtual void slot_008();
    virtual void slot_009();
    virtual void slot_010();
    virtual void M_407FB0();      // slot +0x2C
    virtual void M_407FD0(void* a1);  // slot +0x30
    virtual void slot_013();
    virtual void slot_014();
    virtual void slot_015();
    virtual void Vat_40(void* p);
    virtual void slot_017();
    virtual void slot_018();
    virtual void slot_019();
    virtual void slot_020();
    virtual void slot_021();
    virtual void slot_022();
    virtual void M_408010(int a1);  // slot +0x5C
    virtual void slot_024();
    virtual void slot_025();
    virtual void slot_026();
    virtual void slot_027();
    virtual void M_408030();      // slot +0x70
    virtual void slot_029();
    virtual void slot_030();
    virtual void slot_031();
    virtual void slot_032();
    virtual void slot_033();
    virtual void slot_034();
    virtual void slot_035();
    virtual void slot_036();
    virtual void slot_037();
    virtual void slot_038();
    virtual void slot_039();
    virtual void slot_040();
    virtual void slot_041();
    virtual void slot_042();
    virtual void slot_043();
    virtual void slot_044();
    virtual void slot_045();
    virtual void slot_046();
    virtual void slot_047();
    virtual void slot_048();
    virtual void slot_049();
    virtual void slot_050();
    virtual void slot_051();
    virtual void slot_052();
    virtual void slot_053();
    virtual void slot_054();
    virtual void slot_055();
    virtual void slot_056();
    virtual void slot_057();
    virtual void slot_058();
    virtual void slot_059();
    virtual void slot_060();
    virtual void slot_061();
    virtual void slot_062();
    virtual void M_407B50(void* a1);  // slot +0xFC
    virtual void slot_064();
    virtual void slot_065();
    virtual void slot_066();
    virtual void slot_067();
    virtual void slot_068();
    virtual void slot_069();
    virtual float Vat_118();           // slot +0x118
    virtual void slot_071();
    virtual void slot_072();
    virtual void slot_073();
    virtual void slot_074();
    virtual void slot_075();
    virtual void slot_076();
    virtual void slot_077();
    virtual void slot_078();
    virtual void slot_079();
    virtual void slot_080();
    virtual void slot_081();
    virtual void slot_082();
    virtual void slot_083();
    virtual void slot_084();
    virtual void slot_085();
    virtual void slot_086();
    virtual void slot_087();
    virtual void slot_088();
    virtual void slot_089();
    virtual void slot_090();
    virtual void slot_091();
    virtual void slot_092();
    virtual void slot_093();
    virtual void slot_094();
    virtual void slot_095();
    virtual void slot_096();
    virtual void slot_097();
    virtual void slot_098();
    virtual void slot_099();
    virtual void slot_100();
    virtual void slot_101();
    virtual void slot_102();
    virtual void slot_103();
    virtual void slot_104();
    virtual void slot_105();
    virtual void slot_106();
    virtual void slot_107();
    virtual void slot_108();
    virtual void slot_109();
    virtual void slot_110();
    virtual void slot_111();
    virtual void slot_112();
    virtual void slot_113();
    virtual void slot_114();
    virtual void slot_115();
    virtual void slot_116();
    virtual void slot_117();
    virtual void slot_118();
    virtual void slot_119();
    virtual void slot_120();
    virtual void slot_121();
    virtual void slot_122();
    virtual void slot_123();
    virtual void slot_124();
    virtual void slot_125();
    virtual void slot_126();
    virtual void slot_127();
    virtual void slot_128();
    virtual void slot_129();
    virtual void slot_130();
    virtual void slot_131();
    virtual void slot_132();
    virtual void slot_133();
    virtual void slot_134();
    virtual void slot_135();
    virtual void slot_136();
    virtual void slot_137();
    virtual void slot_138();
    virtual void slot_139();
    virtual void slot_140();
    virtual void slot_141();
    virtual void slot_142();
    virtual void slot_143();
    virtual void slot_144();
    virtual void slot_145();
    virtual void slot_146();
    virtual void slot_147();
    virtual void slot_148();
    virtual void slot_149();
    virtual void slot_150();
    virtual void Vat_25C(Vector3* dir, Vector3* up);  // slot +0x25C
    virtual void slot_152();
    virtual void slot_153();
    virtual void slot_154();
    virtual void slot_155();
    virtual void slot_156();
    virtual void Vat_274(int a);       // slot +0x274
    virtual void slot_158();
    virtual void Vat_27C(float speed); // slot +0x27C
    virtual void slot_160();
    virtual void slot_161();
    virtual void slot_162();
    virtual void slot_163();
    virtual void slot_164();
    virtual void slot_165();
    virtual void slot_166();
    virtual void slot_167();
    virtual void slot_168();
    virtual void slot_169();
    virtual float Vat_2A8(int terrain);  // slot +0x2A8
    virtual void slot_171();
    virtual void slot_172();
    virtual void slot_173();
    virtual float Vat_2B8();           // slot +0x2B8
    virtual void slot_175();
    virtual void slot_176();
    virtual void slot_177();
    virtual void slot_178();
    virtual void slot_179();
    virtual void slot_180();
    virtual void slot_181();
    virtual void slot_182();
    virtual void slot_183();
    virtual void slot_184();
    virtual void slot_185();
    virtual void slot_186();
    virtual void slot_187();
    virtual void slot_188();
    virtual void Vat_2F4();
    virtual void slot_190();
    virtual void slot_191();
    virtual void slot_192();
    virtual void slot_193();
    virtual void Vat_308(void* a1, int a2, int a3, int a4, int a5, int a6);
    virtual void Vat_30C(short id);  // slot +0x30C (0x4088C0)
    virtual void slot_196();
    virtual void slot_197();
    virtual void slot_198();
    virtual void slot_199();
    virtual void slot_200();
    virtual void slot_201();
    virtual int M_407E80(int a1, int a2, int a3, int a4, int a5);  // slot +0x328
    virtual void* Vat_32C();

    int field_04;                 // +0x04 owning player id
    void* field_08;               // +0x08, generic subobject pointer
    int field_0C;                 // +0x0C
    void* field_10;               // +0x10, generic subobject pointer
    char pad_14[0x18 - 0x14];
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
    char pad_50[0x76 - 0x50];
    char field_76;                // +0x76
    char pad_77[0x78 - 0x77];
    int field_78;                 // +0x78 target object id
    char pad_7c[0xA4 - 0x7C];
    float field_A4;               // +0xA4
    float field_A8;               // +0xA8, trail distance carry
    char pad_AC[0xB8 - 0xAC];
    float field_B8;               // +0xB8
    char pad_BC[0xC0 - 0xBC];
    char field_C0;                // +0xC0, terrain sounds enabled
    char pad_C1[0xD8 - 0xC1];
    int* records;                 // +0xD8, 12-byte stride
    int count;                    // +0xDC
    char pad_E0[0xE4 - 0xE0];
    S407CB0Vec3 vec_E4;           // +0xE4
    S407CB0Vec3 vec_F0;           // +0xF0
    Vector3 vec_FC;               // +0xFC
    void* field_108;              // +0x108, generic subobject pointer
    char pad_10C[0x110 - 0x10C];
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
    void Hook_48C330(int a1, int a2, int a3, int a4, int a5);  // unresolved callee at 0x48C330

    void M_408060(void* a1, int a2, int a3, int a4);
    unsigned char Base_48D490();  // base update (0x48D490)
    void Post_48D550();           // 0x48D550
    unsigned char Update_4088C0();
    float SetLocation_529E50(float x, float y, float z);  // base-class method (C_vt627094)
    float SetLocation_48CF00(float x, float y, float z);
    int UpdateSpeed_491CF0(Vector3* target, float t, int mode);
    int M_4079B0();
    void M_52AF30();
    void M_48D470(void* p);
    bool M_407B30();
    int M_407B40();
    int M_407B80(int unused);
    float Get_407B90(int unused);
    int M_407BA0();
    float Get_407BB0();
    bool M_407BC0(int unused);
    bool M_407BD0(int unused);
    bool M_407BE0();
    void M_407BF0(int a, int b, int c, int d, int e, int f);
    int M_407C30(int a, int b, int c, int d, int e, int f);
    void M_407C50(int unused);
    int M_407C60(int unused);
    float Get_407C70();
    float Get_407C80();
    void Set_407C90();
    int Get_407CA0();
    S407CB0Vec3 CopyE4_407CB0();
    int Get_407CE0();
    int Get_407CF0();
    S407CB0Vec3 CopyF0_407D00();
    void M_408650(int unused);
    void Wrap_408660();
    void Wrap_408670();
    float Get_408BC0();
    float Get_41A0A0(int a, int b, int c, int d);
    char Dec_41A410(int unused);
    float Get_4747F0(int unused);
    float Get_474800();
    unsigned char M_48CB90();
    void Set_48CBB0();
    double Get_48E2D0();
    void SetByte_48E330(unsigned char v);
    int Get_48E340(int index);
    float M_48F470();
    float M_48F520();
    void Rotate_48F6A0(float angle);
    float Range_48F860(float a1, float a2, float a3, int a4);
    void M_48F950(int v);
    int Get_48F970();
    double Get_4919A0(int unused);
    int Dir_4919E0(Vector3* a, Vector3* b, Vector3* out);
    float TurnAngle_491AA0(Vector3* a, Vector3* b, float scale, int* clamped);
    int Classify_491B50(Vector3* a, Vector3* b, Vector3* c);
    Vector3 Project_492040(Vector3* dir, float t);
    int IsMode_52C620(int mode);  // 0x52C620, not yet reconstructed
    int UseCC_4921B0();
    int UseC8_4921D0();
    int M_4921F0();
    void M_52A440(int v);
    bool Less_52AE20();
    void Set_52B330(unsigned short a, int b);
    char Get_52BC80();
    void SetByte_52BC90(unsigned char v);
    int Get_52C6A0();

    int Value()
    {
        if (!field_24)
            return 0;
        return ((S52AE20A*)field_24)->field_4;
    }
};
