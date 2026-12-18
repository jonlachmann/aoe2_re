// C_vt6288B8 — 24-slot unit action (vtable 0x6288B8) on the RGE action base
// (0x409xxx slots; +0x08 unit, +0x0C state, +0x10 target, +0x20..+0x28 goal,
// +0x34 sub-action list, slot +0x5C set state).
#pragma once

#include "Function.hpp"

class T6288B8Master {             // unit +0x08
public:
    char pad_00[4];
    unsigned char kind_04;        // +0x04
    char pad_05[0x10 - 5];
    short id_10;                  // +0x10
    char pad_12[0x34 - 0x12];
    float size_34;                // +0x34 half-width (0x543560)
    float size_38;                // +0x38 half-depth
    char pad_3c[0x108 - 0x3c];
    short work_id_108;            // +0x108
    short work_id_10a;            // +0x10A
    char pad_10c[0x134 - 0x10c];
    float f134;                   // +0x134 range (passed as bits to 0x543560)
    char pad_138[0x144 - 0x138];
    short w144;                   // +0x144
    char pad_146[0x14a - 0x146];
    short w14a;                   // +0x14A
    char pad_14c[0x158 - 0x14c];
    int f158;                     // +0x158
};
class T6288B8Unit;
class T6288B8Arr { public: T6288B8Unit* Find_49A6F0(int type1, int type2, float x, float y, int a5, int a6, T6288B8Unit* ref); };
struct T6288B8Gfx { char pad_00[0x35b4]; int f35b4; char pad_35b8[4]; int f35bc; };
class T6288B8World {
public:
    char pad_00[0x44];
    T6288B8Gfx* gfx_44;           // +0x44
    void* Find_5EA420(int id);
};
class T6288B8Player {             // unit +0x0C
public:
    char pad_00[0x78];
    T6288B8Arr* arr_78;           // +0x78
    char pad_7c[0x8c - 0x7c];
    T6288B8World* world_8c;       // +0x8C
    int M_48F970();
};
class T6288B8Snd { public: void Play_51FF10(int a, int b, int c, int d, int e); };
class T6288B8List { public: void Clear_4058C0(); void Prepend_405F00(void* a); };
#define T6288B8_PAD4(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3();
class T6288B8Unit {
public:
    virtual void u000(); virtual void u004(); virtual void u008(); virtual void u00c();
    virtual void u010(); virtual void u014(); virtual void u018(); virtual void u01c();
    virtual void u020(); virtual void u024(); virtual void u028(); virtual void u02c();
    virtual void u030(); virtual void u034(); virtual void u038(); virtual void u03c();
    virtual void Gfx_40(int g);  // +0x40
    virtual void u044(); virtual void u048(); virtual void u04c(); virtual void u050();
    virtual void u054(); virtual void u058(); virtual void u05c(); virtual void u060();
    virtual void u064(); virtual void u068(); virtual void u06c(); virtual void u070();
    virtual void u074(); virtual void u078(); virtual void u07c(); virtual void u080();
    virtual void u084();
    virtual void SetTask_88(short id, int a2);  // +0x88
    virtual void u08c(); virtual void u090(); virtual void u094(); virtual void u098();
    virtual void u09c(); virtual void u0a0(); virtual void u0a4();
    virtual void Notify_A8(T6288B8Unit* o, float x, float y, float z);  // +0xA8
    virtual void u0ac(); virtual void u0b0(); virtual void u0b4(); virtual void u0b8();
    virtual void u0bc(); virtual void u0c0(); virtual void u0c4(); virtual void u0c8();
    virtual void u0cc(); virtual void u0d0(); virtual void u0d4();
    virtual int Busy_D8();  // +0xD8
    virtual void u0dc(); virtual void u0e0(); virtual void u0e4(); virtual void u0e8();
    virtual void u0ec(); virtual void u0f0(); virtual void u0f4(); virtual void u0f8();
    virtual void u0fc(); virtual void u100(); virtual void u104(); virtual void u108();
    virtual void u10c(); virtual void u110(); virtual void u114(); virtual void u118();
    virtual void u11c(); virtual void u120(); virtual void u124(); virtual void u128();
    virtual void u12c(); virtual void u130(); virtual void u134(); virtual void u138();
    virtual float Value_13C();  // +0x13C
    virtual void u140(); virtual void u144(); virtual void u148(); virtual void u14c();
    virtual void u150(); virtual void u154(); virtual void u158(); virtual void u15c();
    virtual void u160(); virtual void u164(); virtual void u168(); virtual void u16c();
    virtual void Note_170(int a, int b, int c, int d, int e, int f);  // +0x170
    virtual void u174(); virtual void u178(); virtual void u17c(); virtual void u180();
    virtual void u184(); virtual void u188(); virtual void u18c(); virtual void u190();
    virtual void u194(); virtual void u198(); virtual void u19c(); virtual void u1a0();
    virtual void u1a4(); virtual void u1a8(); virtual void u1ac(); virtual void u1b0();
    virtual void u1b4(); virtual void u1b8(); virtual void u1bc(); virtual void u1c0();
    virtual void u1c4(); virtual void u1c8(); virtual void u1cc(); virtual void u1d0();
    virtual void u1d4(); virtual void u1d8(); virtual void u1dc(); virtual void u1e0();
    virtual void u1e4(); virtual void u1e8(); virtual void u1ec(); virtual void u1f0();
    virtual void u1f4(); virtual void u1f8(); virtual void u1fc(); virtual void u200();
    virtual void u204(); virtual void u208(); virtual void u20c(); virtual void u210();
    virtual void u214(); virtual void u218(); virtual void u21c(); virtual void u220();
    virtual void u224(); virtual void u228(); virtual void u22c(); virtual void u230();
    virtual void u234(); virtual void u238(); virtual void u23c(); virtual void u240();
    virtual void u244(); virtual void u248(); virtual void u24c(); virtual void u250();
    virtual void u254(); virtual void u258(); virtual void u25c(); virtual void u260();
    virtual void u264(); virtual void u268(); virtual void u26c(); virtual void u270();
    virtual void u274(); virtual void u278(); virtual void u27c(); virtual void u280();
    virtual void u284(); virtual void u288(); virtual void u28c(); virtual void u290();
    virtual void u294(); virtual void u298(); virtual void u29c(); virtual void u2a0();
    virtual void u2a4(); virtual void u2a8(); virtual void u2ac(); virtual void u2b0();
    virtual void u2b4(); virtual void u2b8(); virtual void u2bc(); virtual void u2c0();
    virtual void u2c4(); virtual void u2c8(); virtual void u2cc(); virtual void u2d0();
    virtual void u2d4(); virtual void u2d8(); virtual void u2dc(); virtual void u2e0();
    virtual void u2e4(); virtual void u2e8(); virtual void u2ec();
    virtual char Turn_2F0(T6288B8Unit* t, float x, float y);  // +0x2F0
    int id_04;                    // +0x04
    T6288B8Master* master_08;     // +0x08
    void* owner_0c;               // +0x0C (T6288B8Player)
    char pad_10[0x38 - 0x10];
    float x_38, y_3c, z_40;       // +0x38
    float work_44;                // +0x44 work rate
    unsigned char state_48;       // +0x48
    char pad_49[3];
    short task_4c;                // +0x4C
    char pad_4e[0x1c4 - 0x4e];
    T6288B8Unit* parent_1c4;      // +0x1C4
    float Dist_52B460(T6288B8Unit* o);  // 0x52B460 (C_vt627094)
};
class T6288B8Type {
public:
    char pad_00[0x14];
    short id_14;                  // +0x14 task id
    char pad_16[0x24 - 0x16];
    float range_24;               // +0x24
    char pad_28[0x34 - 0x28];
    int f34;                      // +0x34
    int f38;                      // +0x38
    int gfx_3c;                   // +0x3C
    int f40;                      // +0x40
    T6288B8Snd* snd_44;           // +0x44
};
// Sub-actions 0x543560 queues on +0x34 (0x407460 move to an object,
// 0x4073F0 move to a point: 0x44 bytes; 0x401170: 0x68 bytes).
class T6288B8MoveObj {
public:
    T6288B8MoveObj(T6288B8Unit* unit, T6288B8Unit* target, float range, int a4);
    void SetByte_409E10(unsigned char v);
    char pad_00[0x3d];
    unsigned char f3d;            // +0x3D
    char pad_3e[0x44 - 0x3e];
};
class T6288B8MovePt {
public:
    T6288B8MovePt(T6288B8Unit* unit, float x, float y, float z, float range, int a6);
    void SetByte_409E10(unsigned char v);
    char pad_00[0x3d];
    unsigned char f3d;            // +0x3D
    char pad_3e[0x44 - 0x3e];
};
class T6288B8Attack {
public:
    T6288B8Attack(T6288B8Unit* unit, T6288B8Unit* target, int a3, int a4, int a5, float a6, float a7, short a8, short a9);
    void SetByte_409E10(unsigned char v);
    char pad_00[0x3d];
    unsigned char f3d;            // +0x3D
    char pad_3e[0x68 - 0x3e];
};

class C_vt6288B8 {
public:
    T6288B8_PAD4(v0) T6288B8_PAD4(v1) T6288B8_PAD4(v2) T6288B8_PAD4(v3)
    T6288B8_PAD4(v4)
    virtual void GetTarget2_50();
    virtual void SetTarget_54(T6288B8Unit* t);           // +0x54 set target
    virtual void SetTarget2_58(T6288B8Unit* target);      // +0x58
    virtual void SetState_5C(int v);                  // +0x5C set state

    short code_04;                // +0x04
    short pad_06;
    T6288B8Unit* unit_08;         // +0x08
    unsigned char state_0c;       // +0x0C
    char pad_0d[3];
    T6288B8Unit* target_10;       // +0x10
    T6288B8Unit* target2_14;      // +0x14 (slot +0x58)
    int target_id_18;  // +0x18
    int target2_id_1c;  // +0x1C
    float x_20, y_24, z_28;       // +0x20 goal
    float timer_2c;               // +0x2C
    T6288B8Type* type_30;         // +0x30
    T6288B8List* actions_34;      // +0x34
    void *f_38;  // +0x38
    char pad_3C[0x4];
    int f40;                      // +0x40 target class (10: none)
    int f44;                      // +0x44 group gathered (0x544AE0)
    int f48;                      // +0x48 drop-site id
    short w4c;                    // +0x4C
    char pad_4e[2];
    float f50;                    // +0x50
    float f54;                    // +0x54

    C_vt6288B8* Init_5433C0(int a1, T6288B8Type* a2, float x, float y, float z);
    void Save_543420(int file);                  // slot +0x14
    int Stop_544990();                              // slot +0x2C
    int Work_5449D0(class U5449D0Obj* o, float x, float y, float z);   // slot +0x30
    void Hook_409AD0(T6288B8Unit* t);
    void Done_543480(unsigned char ok);
    int M_544960();
    void SetTarget_544AB0(T6288B8Unit* t);
    void Collect_544AE0(class T544AE0Unit* u, T544AE0Unit* origin);
    int Value_547F20();           // 0x547F20 (C_vt628D40 helper)
    void SetState_543560(unsigned char s);
};
