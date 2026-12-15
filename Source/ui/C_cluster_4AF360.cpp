#include "C_cluster_4AF360.hpp"

MATCH_FUNC(0x4AF360)
void C_cluster_4AF360::M_4AF360(int a1, int a2, int a3, int a4, int a5, int a6)
{
    shapeX_194 = a3;
    shapeY_198 = a4;
    field_19c = a5;
    centerShape_190 = a6;
    SetShape_4AF4D0(0, a1, a2);
}

extern void* __cdecl sub_5F8FF0(unsigned int a1, int a2);

// 0x499C40 — replace a heap string: free the existing pointer, then allocate
// strlen(source)+1 and inline-copy the source into it.
extern void* __cdecl sub_5F8FF0(unsigned int a1, int a2);

// 0x4AF400 — reset the +0x148/+0x204 fields, dispatch slot +0xF4 with 0,
// release and clear +0x208, then when the short argument is non-zero allocate
// a +0x208 array through 0x5F8FF0(count, 4), record the +0x20C length and copy
// the argument words into it.
// S4AF400: ui/C_cluster_4AF360.hpp

extern void __cdecl Free_5F90B0(void* p);


#include "ui/C_pnl_btn_views.hpp"   // S4AF4B0 / S4AF3E0 / S4AF3A0 / S4AF2E0 / S4AF7D0

// sub_4AF490 (VA 0x4AF490) - member: field_148 = 3, then the word arg at +0x200.

// 0x4AF3E0 — store two arguments then vtable call with constant one.

// 0x4AF3A0 — six-argument orchestrator on the shared 0x4AFxxx object: sets
// the +0x1EC/+0x1F0 pair, then the +0x1A4 indexed entry, then the
// +0x1F4/+0x1F44/+0x1F48 triple.

MATCH_FUNC(0x4AF3A0)
void S4AF3A0::Setup_4AF3A0(int a1, int a2, int a3, int a4, int a5, int a6)
{
    SetTextPos_4AF3E0(a5, a6);
    SetText_4AF510(0, a1);
    SetFont_4AF7D0(a2, a3, a4);
}
MATCH_FUNC(0x4AF3E0)
void S4AF3E0::SetTextPos_4AF3E0(int a1, int a2)
{
    this->textX_1ec = a1;
    this->textY_1f0 = a2;
    ((VT4AF3E0*)*(void**)this)->slot_20(1);
}

MATCH_FUNC(0x4AF490)
void C_cluster_4AF360::SetMultiState_4AF490(short v)
{
    buttonType_148 = 3;
    stateCount_200 = v;
}
MATCH_FUNC(0x4AF4B0)
void S4AF4B0::SetNotifyIds_4AF4B0(short index, int a, int b)
{
    *(int*)((char*)this + 0xf8 + index * 4) = a;
    *(int*)((char*)this + 0x11c + index * 4) = b;
}

MATCH_FUNC(0x4AF400)
void S4AF400::SetRadioGroup_4AF400(int* a1, short a2)
{
    buttonType_148 = 2;
    isDown_204 = 0;
    SetState_F4(0);
    if (radioGroup_208)
    {
        Free_5F90B0(radioGroup_208);
        radioGroup_208 = 0;
    }
    if (a2)
    {
        radioCount_20c = a2;
        radioGroup_208 = (int*)sub_5F8FF0(a2, 4);
        for (short i = 0; i < a2; i++)
            radioGroup_208[i] = a1[i];
    }
}

MATCH_FUNC(0x4AF4D0)
void C_cluster_4AF360::SetShape_4AF4D0(short index, int value, short flag)
{
    if (shapes_158[index] != value || shapeFrames_17c[index] != flag) {
        shapes_158[index] = value;
        shapeFrames_17c[index] = flag;
        SetRedraw_20(1);
    }
}
