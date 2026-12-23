// TacticalAIGroup — tactical AI unit group (0x258 bytes; ctor 0x56F9C0, dtor 0x56FAF0).
// Groups form a circular doubly-linked list through +0x38/+0x3C whose sentinel
// is embedded in the tactical AI module (TribeTacticalAIModule +0xA1C).
#pragma once
#include "ptrint.h"

#include "Function.hpp"
#include "guest_ptr.hpp"

class TribeTacticalAIModule;
class C_vt629C5C_Owner;

// Bit set over a dword with the 32-entry mask table at 0x629BB8.
class C_vt629C38_Flags {
public:
    unsigned int bits;            // +0x0
    void Clear_577000(int bit);
    int Test_578230(int bit);
};

// vtable 0x629C38 (was C_vt629C38)
class TacticalAIGroup {
public:
    PTRINT vtbl_00;                  // +0x00 0x629C38
    char pad_04[0x10 - 0x04];     // +0x04 embedded object (0x4A6E60)
    int f10;                      // +0x10 (embedded +0x0C; 0x5774F0 clears it)
    char pad_14[0x38 - 0x14];
    GPTR(TacticalAIGroup) next_38;     // +0x38
    GPTR(TacticalAIGroup) prev_3c;     // +0x3C
    int id_40;                    // +0x40
    int f44;                      // +0x44
    int type_48;                  // +0x48
    int f4c;                      // +0x4C
    int units_50[40];             // +0x50
    int count_f0;                 // +0xF0
    int count_f4;                     // +0xF4
    int sub_f8;                   // +0xF8 task
    int target_id_fc;                     // +0xFC
    int f100;                     // +0x100
    float target_x_104;                   // +0x104 target tile x
    float target_y_108;                   // +0x108 target tile y
    float target_z_10c;                   // +0x10C target tile z
    int f110;                     // +0x110
    float x_114;                  // +0x114
    float y_118;                  // +0x118
    float z_11c;                  // +0x11C
    int f120;                     // +0x120
    int f124;                     // +0x124
    int f128;                     // +0x128
    int f12c;                     // +0x12C
    int time_130;                 // +0x130
    unsigned char task_repeat_134;           // +0x134 task repeat count (0x570BF0)
    char pad_135[3];
    int f138;                     // +0x138
    int f13c[20];                 // +0x13C
    int f18c;                     // +0x18C
    int time_190;                 // +0x190
    float f194;                   // +0x194 member centre (0x570150)
    float f198;                   // +0x198
    float f19c;                   // +0x19C
    C_vt629C38_Flags flags_1a0;   // +0x1A0
    int f1a4[40];                 // +0x1A4
    float random_x_244;                   // +0x244 random-move point x (0x570BF0)
    float f248;                   // +0x248
    float random_y_24c;                   // +0x24C random-move point y
    int f250;                     // +0x250
    int f254;                     // +0x254

    TacticalAIGroup();                 // 0x56F9C0

    int AddUnit_570790(int id);
    int Remove_570850(int i);
    void Drop_5716F0(int id);
    void Reset_571620(char a);
    const char* TypeName_570710();
    const char* TaskName_570AF0();
    int Split_5708B0(TribeTacticalAIModule* ai);
    int Load_56FB00(int fd);
    int Save_56FF90(int fd);
    int Remove_5707E0(int id);
    void Update_570150(TribeTacticalAIModule* ai);
    int Has_570A70(PTRINT id);
    int NthUnit_570AA0(int n);
    int Task_570BF0(TribeTacticalAIModule* ai, C_vt629C5C_Owner* player, int task, int force);
    int Check_571540(TribeTacticalAIModule* ai, C_vt629C5C_Owner* player);
    int Get_5716A0(int i);
    int Add_5716C0(int id);
    TacticalAIGroup* D_56FAD0(int flags);   // 0x56FAD0 scalar deleting dtor
};
