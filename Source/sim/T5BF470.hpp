// T5BF470 — scenario trigger (0x40 bytes, no vtable; ctor 0x5BEF30 via the
// S5BEF30 view, allocated by the trigger system S5BFCC0::Add_5C05B0).
// +0x00 state (1/2 = objective kinds 0x5C0850 lists), +0x04 / +0x05 flags
// (+0x05 active), +0x08 objective order / time, +0x0C description text,
// +0x10 description string id, +0x14 name string (0x499C40 assign),
// +0x18/+0x1C/+0x20 condition array / order / count (S5BDBD0 items),
// +0x28/+0x2C/+0x30 effect array / order / count (S5BE940 items),
// +0x3C owning trigger system. Methods 0x5BEF30..0x5BFC40.
#pragma once
#include "ptrint.h"

#include "Function.hpp"

class S5BFCC0;
class T5BF470 {
public:
    int state_0;                // +0x00 state
    unsigned char loop_4;      // +0x04
    unsigned char active_5;      // +0x05 active
    char pad_06[2];
    int order_8;                // +0x08 objective order / time
    void* text_c;                // +0x0C description text
    int textId_10;               // +0x10 description string id
    void* name_14;               // +0x14 name string
    PTRINT* array_18;         // +0x18 conditions
    int* condOrder_1c;     // +0x1C condition order
    int count_20;               // +0x20 condition count
    int field_24;               // +0x24
    PTRINT* array_28;         // +0x28 effects
    int* effOrder_2c;      // +0x2C effect order
    int count_30;               // +0x30 effect count
    int field_34;               // +0x34
    int timer_38;               // +0x38
    S5BFCC0* owner_3c;               // +0x3C owner (S5BFCC0)

    void Tick_5BF470(int n);
    T5BF470* Init_5BEF30(S5BFCC0* owner);   // 0x5BEF30 (body: S5BEF30 view)
    void Free_5BF270();                         // 0x5BF270 teardown
    void* AddCond_5BF570(int a1);            // 0x5BF570 append a new condition
    PTRINT Get_5BF6B0(int index);               // condition by index
    int Get_5BF820();                        // +0x30 (code-folded)
    void* AddEff_5BF830(int a1);             // 0x5BF830 append a new effect
    PTRINT Get_5BF970(int index);               // effect by index
    int* Get_5BFA50();                       // +0x2C effect order (code-folded)
    void SetName_5BFAF0(PTRINT a1);                   // assign the +0x14 name
    void SetByte_5BFB10(unsigned char v);    // +0x05
    void SetInt_5BFB20(PTRINT v);               // +0x08 (code-folded)
    void SetByte_5BFBA0(unsigned char v);    // +0x04
    char Get_5BFBC0();                       // 0x5BFBC0 +0x05 active
    void M_5BFBD0(char** text, int* id);     // 0x5BFBD0 +0x0C / +0x10
    int Get_5BFBF0();                        // 0x5BFBF0 +0x00 kind
    char Get_5BFC00();                       // +0x04
    void FixIndex_5BFC10(int removed);              // 0x5BFC10 index fix-up
    bool Remove_5BF6D0(int index);           // delete condition index
    int Move_5BF790(int from, int to);       // condition order move
    bool Remove_5BF990(int index);           // delete effect index
    int Move_5BFA60(int from, int to);       // effect order move
    void SetText_5BFB30(PTRINT text, int id);   // +0x0C text / +0x10 id
    void SetState_5BFB50(int state);         // +0x00 (+ objectives notify)
    char Check_5BFC40();                     // all conditions/effects valid
    void Save_5BF300(int fd);                // 0x5BF300
    int Get_47D9F0();                        // 0x47D9F0 +0x08 time
};

// 0x5BEF80 — the trigger's load constructor (new'd by the trigger system's
// load 0x5BFD10); address-named ctor class over the same layout.
class Trig_5BEF80 : public T5BF470 {
public:
    Trig_5BEF80(int fd, S5BFCC0* owner);    // 0x5BEF80
};

// Views kept under their original names because other TUs (or the native
// aliases) bind to their mangled names: the raw ctor (int owner), the +0x14
// name getter (ui/C_scr_sed.cpp), the text/id getter and the +0x00 getter
// (host/matched_pe_aliases.cpp).
class S5BEF30 {
public:
    int field_0;
    unsigned char field_4;
    unsigned char field_5;
    char pad_06[0x8 - 0x06];
    int field_8;
    PTRINT field_c;
    int field_10;
    PTRINT field_14;
    PTRINT field_18;
    PTRINT field_1c;
    int field_20;
    int field_24;
    PTRINT field_28;
    PTRINT field_2c;
    int field_30;
    int field_34;
    int field_38;
    PTRINT field_3c;
    S5BEF30* Init_5BEF30(PTRINT v);
};
class S5BFBB0 {
public:
    char pad_00[PAD(0x14, 32)];
    PTRINT field_14;
    void Get_5BFBB0(PTRINT* out);
};
class S5BFBD0 {
public:
    char pad_00[PAD(0xc, 16)];
    PTRINT field_c;
    int field_10;
    void M_5BFBD0(PTRINT* a, int* b);
};
class S5BFBF0 {
public:
    int Get_5BFBF0();
};
