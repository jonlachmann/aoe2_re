// C_cluster_4AF360 — ui cluster anchored at 0x4AF360. This TU carries the
// byte-verified two-table setter (0x4AF4D0): int table +0x158, short table
// +0x17C, and the shared self-refresh slot +0x20.
#pragma once

#include "Function.hpp"

class C_cluster_4AF360 {
public:
    virtual void slot_00();
    virtual void slot_01();
    virtual void slot_02();
    virtual void slot_03();
    virtual void slot_04();
    virtual void slot_05();
    virtual void slot_06();
    virtual void slot_07();
    virtual void SetRedraw_20(int v);

    char pad_4[0x144];
    int buttonType_148;   // +0x148
    char pad_14c[0xc];
    int shapes_158[9];             // +0x158, int values
    short shapeFrames_17c[10];          // +0x17C, short flags
    int centerShape_190;                // +0x190
    int shapeX_194;                // +0x194
    int shapeY_198;                // +0x198
    int field_19c;                // +0x19C
    char pad_1a0[0x60];
    short stateCount_200;   // +0x200

    void M_4AF360(int a1, int a2, int a3, int a4, int a5, int a6);
    void SetShape_4AF4D0(short index, int value, short flag);
    void SetMultiState_4AF490(short v);
};

// 0x4AF400 view (body in ui/C_cluster_4AF360.cpp; callers in ui/C_cluster_4ED280.cpp, ui/C_scr_sed.cpp).
class S4AF400 {
public:
    virtual void slot_000();
    virtual void slot_001();
    virtual void slot_002();
    virtual void slot_003();
    virtual void slot_004();
    virtual void slot_005();
    virtual void slot_006();
    virtual void slot_007();
    virtual void slot_008();
    virtual void slot_009();
    virtual void slot_010();
    virtual void slot_011();
    virtual void slot_012();
    virtual void slot_013();
    virtual void slot_014();
    virtual void slot_015();
    virtual void slot_016();
    virtual void slot_017();
    virtual void slot_018();
    virtual void slot_019();
    virtual void slot_020();
    virtual void slot_021();
    virtual void slot_022();
    virtual void slot_023();
    virtual void slot_024();
    virtual void slot_025();
    virtual void slot_026();
    virtual void slot_027();
    virtual void slot_028();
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
    virtual void SetState_F4(int a1);

    char pad_04[0x148 - 0x04];
    int buttonType_148;                // +0x148
    char pad_14c[0x204 - 0x14c];
    int isDown_204;                // +0x204
    int* radioGroup_208;                // +0x208
    short radioCount_20c;              // +0x20C

    void SetRadioGroup_4AF400(int* a1, short a2);
};
