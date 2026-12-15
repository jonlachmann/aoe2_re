// C_vt621110 — base vtable class 0x621110. Derived 0x620C7C (C_vt620C7C)
// overrides the early slots and appends +0x64. Fields and the shared slots live
// here; raw pad_00 keeps the guest vptr slot (no real vptr natively).
#pragma once

#include "Function.hpp"

struct S47A080Obj;
struct S47A080Player;
class C_vt621110;
// World argument of the master-object make slots (+0x1C, 0x4742C0..0x4778C0):
// its +0x8C object pool hands out recycled objects by type (0x5EA880).
class T5EA880 {
public:
    void* M_5EA880(char type);
};
struct S4778C0Arg {
    char pad_00[0x8c];
    T5EA880* field_8c;            // +0x8C
};
// A recycled object: slot +0x04 re-initialises it.
class T4778C0Ret {
public:
    virtual void v00();
    virtual void V_4(void* owner, S4778C0Arg* arg, int a2, int a3, int a4); // +0x04
};
struct S47ADB0Arg;
struct S47A930Arg;
class C_cluster_51FB60;
class S4779C8 {
public:
    char pad_00[0x60];
    short field_60;               // +0x60
    char pad_62[0x70 - 0x62];
    unsigned char field_70;       // +0x70 flags (bit 2: 0x5D5210)
    char pad_71;
    short field_72;               // +0x72
};

class C_vt621110 {
public:
    char pad_00[4];
    unsigned char type_04;        // +0x04 (0x50 = building class)
    char pad_05[0x10 - 0x05];
    short id_10;                  // +0x10 master id
    char pad_12[0x16 - 0x12];
    short cls_16;                 // +0x16
    class S4779C8* field_18;      // +0x18 standing graphic (0x5D5210)
    char pad_1c[0x34 - 0x1c];
    float radius_x_34;            // +0x34
    float radius_y_38;            // +0x38
    float height_3C;              // +0x3C
    char pad_40[0x53 - 0x40];
    unsigned char flag_53;        // +0x53
    char pad_54[0x5C - 0x54];
    short border_terrain_a_5C;    // +0x5C
    short border_terrain_b_5E;    // +0x5E
    short foundation_a_60;        // +0x60
    short foundation_b_62;        // +0x62
    float alt_radius_x_64;        // +0x64
    float alt_radius_y_68;        // +0x68
    unsigned char terrain_mode_6C; // +0x6C
    char pad_6D;
    short terrain_table_6E;       // +0x6E
    char pad_70[0xB0 - 0x70];
    char field_B0;                // +0xB0
    char pad_B1[0xB4 - 0xB1];
    unsigned char field_B4;       // +0xB4 (bit 0: 0x5D5210 outline arg)
    char pad_B5[0xB8 - 0xB5];
    float field_B8;               // +0xB8 outline half-width (0x47AC40)
    float field_BC;               // +0xBC outline half-height
    char pad_C0[0xC4 - 0xC0];
    float field_C4;               // +0xC4
    class S4779C8* field_C8;      // +0xC8
    class S4779C8* field_CC;      // +0xCC
    float field_D0;               // +0xD0
    char field_D4;                // +0xD4
    short field_D6;               // +0xD6
    char field_D8;                // +0xD8
    int field_DC;                 // +0xDC
    char field_E0;                // +0xE0
    char pad_E1[0xE4 - 0xE1];
    float field_E4;               // +0xE4
    float field_E8;               // +0xE8
    float field_EC;               // +0xEC
    float field_F0;               // +0xF0
    float field_F4;               // +0xF4
    int field_F8;                 // +0xF8
    short field_FC;               // +0xFC
    char pad_FE[0x100 - 0xFE];
    float field_100;              // +0x100
    float field_104;              // +0x104
    short field_108;              // +0x108
    short field_10A;              // +0x10A
    char field_10C;               // +0x10C
    char pad_10D[0x110 - 0x10D];
    class C_cluster_51FB60* field_110; // +0x110
    class C_cluster_51FB60* field_114; // +0x114

    float Get_473C70();
    float Get_473C80();
    float Get_473C90();
    float Get_473CA0();
    float Get_477990(int unused);
    float Get_4779A0(int unused);
    float Get_4779B0(int unused);
    void Vt_477B50(C_vt621110* src);
    void Vt_477BD0(float v, char id);
    void Vt_477C00(float v, char id);
    void Vt_477C30(float v, char id);
    int Vt_477A40(float a, float b);
    char M_47A930(float* px, float* py, S47A930Arg* arg, char flag);
    void Vt_477C90(int stream);
    void* Vt_4778C0(S4778C0Arg* arg, int a2, int a3, int a4);
    void* Vt_477AE0();
    int Vt_4779C0();
    void Vt_477AA0(float v);
    int Vt_47ADB0(S47ADB0Arg* arg);
    char CheckPlacement_47A080(S47A080Player* player, float x, float y, int* out_id,
                               char check_visible, char check_terrain, int unused6,
                               char use_alt_radius, char ignore_height, char check_objects,
                               S47A080Obj* skip, int unused11);
    C_vt621110* D_4772D0(int flags);   // 0x4772D0 scalar deleting dtor (slot 0)
    void M_4778B0();
    char Footprint_47AAE0(void* tbl, float x, float y, short* a, short* b, short* c, short* d,
                          short* e, short* f, short* g, short* h);   // 0x47AAE0
    void Outline_47AC40(void* area, short sx, short sy, void* pal, int frame, int a6,
                        int outline, unsigned char color);   // 0x47AC40 (slot +0x38)
};

// Own-vtable view for the slot calls (no real vptr in the layout): +0x24
// 0x47A080, +0x28 0x47A930, +0x38 0x47AC40 (placement preview, 0x5D5210).
class C_vt621110_VT {
public:
    virtual void V00(); virtual void V04(); virtual void V08(); virtual void V0C();
    virtual void V10(); virtual void V14(); virtual void V18(); virtual void V1C();
    virtual void V20();
    virtual char CheckPlacement_24(S47A080Player* player, float x, float y, int* out_id,
                                   char check_visible, char check_terrain, int unused6,
                                   char use_alt_radius, char ignore_height, char check_objects,
                                   S47A080Obj* skip, int unused11);
    virtual char Snap_28(float* px, float* py, S47A930Arg* arg, char flag);
    virtual void V2C(); virtual void V30(); virtual void V34();
    virtual void Outline_38(void* area, short sx, short sy, int color, int a5, int a6, char a7,
                            char a8);
};
