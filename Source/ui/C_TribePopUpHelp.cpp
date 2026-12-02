#include "C_TribePopUpHelp.hpp"
#include "matched_mem.h"

#include "sim/C_vt62C1E0.hpp"   // game object g_6645c4
extern int (__stdcall *g_61C2A0)(int a1);

MATCH_FUNC(0x407C20)
int C_TribePopUpHelp::M_407C20(int a, int b, int c)
{
    (void)a; (void)b; (void)c;
    return 0;
}

MATCH_FUNC(0x407C40)
int C_TribePopUpHelp::M_407C40(int a, int b, int c, int d, int e)
{
    (void)a; (void)b; (void)c; (void)d; (void)e;
    return 0;
}

// 0x4A0C10 — release the +0x20 subtree's +0x38 buffer through its +0x8C size,
// append the +0x24 node, then optionally replay it with the +0xF3 byte.
extern void (__stdcall *g_61c06c)(int a1, int a2);
class T4A0C20 {
public:
    void M_460660(void* a1);
    void M_460180(void* a1, int a2);
};
class S4A0C10 {
public:
    char pad_00[0x20];
    void* field_20;               // +0x20 subtree
    char node_24[0x8c - 0x24];    // +0x24..+0x8C
    int field_8c;                 // +0x8C size
    char pad_90[0xf3 - 0x90];
    unsigned char field_f3;       // +0xF3
    void M_4A0C10(int a1);
};

MATCH_FUNC(0x4A0C10)
void S4A0C10::M_4A0C10(int a1)
{
    int* p = (int*)field_20;
    int v = *(int*)((char*)p + 0x38);
    if (v)
        g_61c06c(v, field_8c);
    ((T4A0C20*)field_20)->M_460660(node_24);
    if (a1)
        ((T4A0C20*)field_20)->M_460180(node_24, field_f3);
}

MATCH_FUNC(0x4A1E20)
void C_TribePopUpHelp::M_4A1E20(int v)
{
    if (v == field_78)
        return;
    field_78 = v;
    slot_08(1);
    if (field_3c) {
        T4A1E20Sub* sub = field_3c;
        sub->Vat_d0(field_78);
    }
}

// 0x4A1440 — reject when any of the +0x20/+0x70/+0x6C gates, the 0x6645C4 +0x30
// gate or the +0x20 object's +0x04 word is missing; then when +0x38 is set,
// walk the +0x58 chain dispatching slot +0x20, invoke the +0x40 object's
// +0x24 three-argument slot when its +0x7C gate is set, call own slot +0x30,
// clear +0x38 and mark +0x84 = 1; finally walk the chain again dispatching
// slot +0x54 and clear +0x84. Returns 0.
MATCH_FUNC(0x4A1440)
int C_TribePopUpHelp::M_4A1440()
{
    if (field_20 == 0 || field_70 == 0 || field_6c == 0)
        return 0;
    if (*(int*)(((char*)ADDR(g_6645c4)) + 0x30) == 0)
        return 0;
    if (g_61C2A0(((T4A1440Field20*)field_20)->field_4) != 0)
        return 0;
    if (field_38 != 0)
    {
        for (T4A1440Node* n = field_58; n; n = n->field_8)
            ((T4A1440Obj*)n->obj_0)->Vt_08(field_38);
        if (field_40 != 0 && ((T4A1440Field40*)field_40)->field_7c != 0)
            ((T4A1440Field40*)field_40)->Vt_09((int)this, (int)this, field_38);
        this->slot_12();
        field_38 = 0;
        field_84 = 1;
    }
    for (T4A1440Node* n = field_58; n; n = n->field_8)
        ((T4A1440Obj*)n->obj_0)->Vt_21();
    field_84 = 0;
    return 0;
}
