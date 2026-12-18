// C_vt61C524 — vtable class 0x61C524 (skeleton: Source/skeleton/app/
// C_vt61C524_61C524.h holds all slots and lifted methods).
// This TU carries the 4 byte-verified methods. Slot +0x5C needs 23 placeholders
// before it; they occupy the implicit vptr so field_04 stays at +0x04.
#pragma once

#include "Function.hpp"

class U61C524;
class C_vt61CAB4;

// Owner-player view (unit +0x0C): +0x8C world object table.
class W61C524 { public: U61C524* Get_5EA420(int id); };
struct P61C524 {
    char pad_00[0x8c];
    W61C524* world_8c;            // +0x8C
    char pad_90[0x9c - 0x90];
    int id_9c;                    // +0x9C
};

// Master object view (unit +0x08).
struct M61C524 {
    char pad_00[4];
    unsigned char type_04;        // +0x04
    char pad_05[0x18 - 5];
    int field_18;                 // +0x18
    char pad_1c[0xc8 - 0x1c];
    int field_c8;                 // +0xC8
    int field_cc;                 // +0xCC
    char pad_d0[0x11c - 0xd0];
    int field_11c;                // +0x11C
    char pad_120[0x134 - 0x120];
    float field_134;              // +0x134 work range
    float field_138;              // +0x138
};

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
class U61C524 {
public:
    virtual void u_0();
    virtual void u_1();
    virtual void u_2();
    virtual void u_3();
    virtual void u_4();
    virtual void u_5();
    virtual void u_6();
    virtual void u_7();
    virtual void u_8();
    virtual void u_9();
    virtual void u_10();
    virtual void u_11();
    virtual void u_12();
    virtual void u_13();
    virtual void u_14();
    virtual void u_15();
    virtual void V_40(int v);                                // +0x40
    virtual void u_17();
    virtual void u_18();
    virtual void u_19();
    virtual void u_20();
    virtual void u_21();
    virtual void u_22();
    virtual void u_23();
    virtual void u_24();
    virtual void u_25();
    virtual void u_26();
    virtual void u_27();
    virtual void u_28();
    virtual void u_29();
    virtual void u_30();
    virtual void u_31();
    virtual void u_32();
    virtual void u_33();
    virtual void u_34();
    virtual void u_35();
    virtual void u_36();
    virtual void u_37();
    virtual void u_38();
    virtual void u_39();
    virtual void u_40();
    virtual void u_41();
    virtual void u_42();
    virtual void u_43();
    virtual void u_44();
    virtual void u_45();
    virtual void u_46();
    virtual void u_47();
    virtual void u_48();
    virtual void u_49();
    virtual void u_50();
    virtual void V_CC(U61C524* actor, short type, int a3);  // +0xCC
    virtual void V_D0(U61C524* actor);                       // +0xD0
    virtual void u_53();
    virtual void u_54();
    virtual char V_DC();                                     // +0xDC
    virtual void u_56();
    virtual void u_57();
    virtual void u_58();
    virtual void u_59();
    virtual void u_60();
    virtual void u_61();
    virtual void u_62();
    virtual void u_63();
    virtual void u_64();
    virtual void u_65();
    virtual void u_66();
    virtual void u_67();
    virtual void u_68();
    virtual void u_69();
    virtual float V_118();                                   // +0x118
    virtual void u_71();
    virtual void u_72();
    virtual void u_73();
    virtual void u_74();
    virtual void u_75();
    virtual void u_76();
    virtual void u_77();
    virtual void u_78();
    virtual void u_79();
    virtual void u_80();
    virtual void u_81();
    virtual void u_82();
    virtual void u_83();
    virtual void u_84();
    virtual void u_85();
    virtual void u_86();
    virtual void u_87();
    virtual void u_88();
    virtual void u_89();
    virtual void u_90();
    virtual void u_91();
    virtual void V_170(int a1, int a2, int a3, int a4, int a5, int a6);  // +0x170
    virtual void u_93();
    virtual void u_94();
    virtual void V_17C(float x, float y, float a3, int a4, int a5, int a6);  // +0x17C
    virtual void u_96();
    virtual void u_97();
    virtual void u_98();
    virtual void u_99();
    virtual void u_100();
    virtual void u_101();
    virtual void u_102();
    virtual void u_103();
    virtual void u_104();
    virtual void u_105();
    virtual void u_106();
    virtual void u_107();
    virtual void u_108();
    virtual void u_109();
    virtual void u_110();
    virtual void u_111();
    virtual void u_112();
    virtual void u_113();
    virtual void u_114();
    virtual void u_115();
    virtual void u_116();
    virtual void u_117();
    virtual void u_118();
    virtual void u_119();
    virtual void u_120();
    virtual void u_121();
    virtual void u_122();
    virtual void u_123();
    virtual void u_124();
    virtual void u_125();
    virtual void u_126();
    virtual void u_127();
    virtual void u_128();
    virtual void u_129();
    virtual void u_130();
    virtual void u_131();
    virtual void u_132();
    virtual void u_133();
    virtual void u_134();
    virtual void u_135();
    virtual void u_136();
    virtual void u_137();
    virtual void u_138();
    virtual void u_139();
    virtual void u_140();
    virtual void u_141();
    virtual void u_142();
    virtual void u_143();
    virtual void u_144();
    virtual void u_145();
    virtual void u_146();
    virtual void u_147();
    virtual void u_148();
    virtual void u_149();
    virtual void u_150();
    virtual void u_151();
    virtual void u_152();
    virtual void u_153();
    virtual void u_154();
    virtual void u_155();
    virtual void u_156();
    virtual void u_157();
    virtual void u_158();
    virtual void u_159();
    virtual void u_160();
    virtual void u_161();
    virtual void u_162();
    virtual void u_163();
    virtual void u_164();
    virtual void u_165();
    virtual void u_166();
    virtual void u_167();
    virtual void u_168();
    virtual void u_169();
    virtual void u_170();
    virtual void u_171();
    virtual void u_172();
    virtual void u_173();
    virtual void u_174();
    virtual void u_175();
    virtual void u_176();
    virtual void u_177();
    virtual void u_178();
    virtual void u_179();
    virtual void u_180();
    virtual void u_181();
    virtual void u_182();
    virtual void u_183();
    virtual void u_184();
    virtual void u_185();
    virtual void u_186();
    virtual void u_187();
    virtual void u_188();
    virtual void u_189();
    virtual void u_190();
    virtual void u_191();
    virtual void u_192();
    virtual void u_193();
    virtual void u_194();
    virtual void u_195();
    virtual void u_196();
    virtual void u_197();
    virtual void u_198();
    virtual void u_199();
    virtual void u_200();
    virtual void u_201();
    virtual void u_202();
    virtual void u_203();
    virtual void u_204();
    virtual void V_334(float x, float y, float z, U61C524* u);  // +0x334
    virtual void V_338(int target, U61C524* u);              // +0x338

    int id_04;                    // +0x04
    M61C524* master_08;           // +0x08
    P61C524* owner_0c;            // +0x0C
    char pad_10[0x20 - 0x10];
    int field_20;                 // +0x20
    char pad_24[0x38 - 0x24];
    float field_38;               // +0x38 x
    float field_3c;               // +0x3C y
    float field_40;               // +0x40 z
    char pad_44[0x48 - 0x44];
    unsigned char state_48;       // +0x48 (7+ = gone)
    char pad_49[0x164 - 0x49];
    int field_164;                // +0x164
    char pad_168[0x1c4 - 0x168];
    U61C524* field_1c4;           // +0x1C4

    G61C524* Get_52BDA0();
    int Zone_52BDB0(int x, int y);   // 0x52BDB0 zone byte at x,y
    void M_435830();
    float Dist_52B460(U61C524* t);   // 0x52B460
};

struct E_402890;   // TU-local view in app/C_vt61C524.cpp
class U_402110;   // TU-local view in app/C_vt61C524.cpp (target unit)
struct O_409BD0;   // TU-local views in app/C_vt61C524.cpp (0x409BD0 owner / task)
struct E_409BD0;
class C_vt61C524 {
public:
    virtual void Vt_0();
    virtual int Init_4097C0(U61C524* a1);  // slot +0x04
    virtual int Load_409660(int fd, int a2);   // slot +0x08 (0x409660)
    virtual C_vt61CAB4* MakeActionList_409810(int a1);  // slot +0x0C
    virtual void Vt_4();
    virtual void Vt_5();
    virtual void Vt_6();
    virtual void M_401500(char a1);  // slot +0x1C
    virtual void Vt_8();
    virtual void Vt_9();
    virtual char Update_401930();   // slot +0x28 (0x401930)
    virtual void Vt_11();
    virtual void Vt_12();
    virtual void Vt_13();
    virtual void Vt_14();
    virtual void Vt_15();
    virtual void M_409BD0(O_409BD0* o);  // slot +0x40 (0x409BD0)
    virtual void V_44(O_409BD0* o, E_409BD0* from, E_409BD0* to);  // slot +0x44
    virtual void Vt_18();
    virtual U61C524* Target_409E20();  // slot +0x4C
    virtual void Vt_20();
    virtual void SetTarget_402960(int a1);  // slot +0x54
    virtual void SetTarget2_409B50(U61C524* t);  // slot +0x58
    virtual void SetState_4015F0(unsigned char st);   // slot +0x5C

    int M_409560();
    void Save_4098D0(int fd);     // 0x4098D0 base save (slot +0x14)

    unsigned short actionType_04;      // +0x04
    char pad_06[2];               // +0x06
    U61C524* actor_08;            // +0x08 actor unit
    unsigned char state_0c;       // +0x0C
    char pad_0d[3];
    int target_10;                 // +0x10
    U61C524* target2_14;           // +0x14
    int targetId_18;                 // +0x18
    int target2Id_1C;             // +0x1C
    float targetX_20;               // +0x20
    float targetY_24;               // +0x24
    float targetZ_28;               // +0x28
    float timer_2C;               // +0x2C (x87: 0x403250 fld/fst, 0x401930 fadd/fstp; 1.0f store in 0x402F50)
    int task_30;                 // +0x30
    C_vt61CAB4* subActions_34;         // +0x34
    int field_38;                 // +0x38
    unsigned char field_3c;       // +0x3C
    unsigned char field_3d;       // +0x3D
    char pad_3e[2];
    // --- 0x61C524 (move-to action) ---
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

    void SetTarget_409AD0(int a1);     // unresolved callee at 0x409AD0
    void Relink_409880();         // slot +0x10
    bool Check_409A40();          // slots +0x20/+0x24
    bool Check_409A80();          // slot +0x24 of 0x61C9D4 / 0x61D2C4
    U61C524* Target2_409E40();          // slot +0x50
    unsigned short GetActionType_409A00();
    bool M_409A20(int unused);
    bool M_409A30(int a, int b);
    int M_4015E0();
    void Dtor_409630();
    int M_402230(int* out);
    void M_402850();
    C_vt61C524* D_401150(int flags);   // 0x401150 scalar deleting dtor
    void Dtor_4013E0();
    float TargetX_409DE0();
    float TargetY_409DF0();
    float TargetZ_409E00();
    void Remap_402890(M61C524* m, E_402890* from, E_402890* to);
    void StateName_409CC0(char* buf);
    void Save_4013F0(int fd);
    C_vt61C524* Init_4095A0(int a1, int a2, int a3);   // 0x4095A0 base-action load ctor body (vptr 0x61D2C0)
    C_vt61C524* Init_409600(int a1, int a2);           // 0x409600 base-action ctor body (vptr 0x61D2C0)
    int Retarget_402110(U_402110* t, int a2, int a3, int a4);   // 0x402110
};

// Actions the action classes queue on their +0x34 list (0x4073F0 move to a
// point, 0x407460 move to an object); both are 0x44 bytes.
class N4073F0 {
public:
    N4073F0(U61C524* unit, float x, float y, float z, float a5, int a6);
    void SetByte_409E10(unsigned char v);
    char pad_00[0x3d];
    unsigned char field_3d;       // +0x3D
    char pad_3e[0x44 - 0x3e];
};
class N407460 {
public:
    N407460(U61C524* unit, int target, float a3, int a4);
    void SetByte_409E10(unsigned char v);
    char pad_00[0x3d];
    unsigned char field_3d;       // +0x3D
    char pad_3e[0x44 - 0x3e];
};
