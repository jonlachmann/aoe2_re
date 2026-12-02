#include "C_cluster_4AF360.hpp"

MATCH_FUNC(0x4AF360)
void C_cluster_4AF360::M_4AF360(int a1, int a2, int a3, int a4, int a5, int a6)
{
    field_194 = a3;
    field_198 = a4;
    field_19c = a5;
    field_190 = a6;
    M_4AF4D0(0, a1, a2);
}

extern void* __cdecl sub_5F8FF0(unsigned int a1, int a2);

// 0x499C40 — replace a heap string: free the existing pointer, then allocate
// strlen(source)+1 and inline-copy the source into it.
extern void* __cdecl sub_5F8FF0(unsigned int a1, int a2);

// 0x4AF400 — reset the +0x148/+0x204 fields, dispatch slot +0xF4 with 0,
// release and clear +0x208, then when the short argument is non-zero allocate
// a +0x208 array through 0x5F8FF0(count, 4), record the +0x20C length and copy
// the argument words into it.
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
    virtual void slot_061(int a1);

    char pad_04[0x148 - 0x04];
    int field_148;                // +0x148
    char pad_14c[0x204 - 0x14c];
    int field_204;                // +0x204
    int* field_208;                // +0x208
    short field_20c;              // +0x20C

    void M_4AF400(int* a1, short a2);
};

extern void __cdecl Free_5F90B0(void* p);


class S4AF4B0 {
public:
    char pad_00[0xf8];
    void Set_4AF4B0(short index, int a, int b);
};

// sub_4AF490 (VA 0x4AF490) - member: field_148 = 3, then the word arg at +0x200.
class S4AF490 {
public:
    char pad_00[0x148];
    int field_148;
    char pad_14c[0x200 - 0x14c];
    short field_200;
    void M_4AF490(short v);
};

// 0x4AF3E0 — store two arguments then vtable call with constant one.
struct VT4AF3E0 {
    char pad_00[0x20];
    void (__stdcall *slot_20)(int a1);
};
class S4AF3E0 {
public:
    char pad_00[0x1ec];
    int field_1ec;                // +0x1ec
    int field_1f0;                // +0x1f0
    void M_4AF3E0(int a1, int a2);
};

// 0x4AF3A0 — six-argument orchestrator on the shared 0x4AFxxx object: sets
// the +0x1EC/+0x1F0 pair, then the +0x1A4 indexed entry, then the
// +0x1F4/+0x1F44/+0x1F48 triple.
class S4AF3A0 {
public:
    void M_4AF3E0(int a1, int a2);
    void M_4AF510(int a1, int a2);
    void M_4AF7D0(int a1, int a2, int a3);
    void M_4AF3A0(int a1, int a2, int a3, int a4, int a5, int a6);
};

MATCH_FUNC(0x4AF3A0)
void S4AF3A0::M_4AF3A0(int a1, int a2, int a3, int a4, int a5, int a6)
{
    M_4AF3E0(a5, a6);
    M_4AF510(0, a1);
    M_4AF7D0(a2, a3, a4);
}
MATCH_FUNC(0x4AF3E0)
void S4AF3E0::M_4AF3E0(int a1, int a2)
{
    this->field_1ec = a1;
    this->field_1f0 = a2;
    ((VT4AF3E0*)*(void**)this)->slot_20(1);
}

MATCH_FUNC(0x4AF490)
void S4AF490::M_4AF490(short v)
{
    field_148 = 3;
    field_200 = v;
}
MATCH_FUNC(0x4AF4B0)
void S4AF4B0::Set_4AF4B0(short index, int a, int b)
{
    *(int*)((char*)this + 0xf8 + index * 4) = a;
    *(int*)((char*)this + 0x11c + index * 4) = b;
}

MATCH_FUNC(0x4AF400)
void S4AF400::M_4AF400(int* a1, short a2)
{
    field_148 = 2;
    field_204 = 0;
    slot_061(0);
    if (field_208)
    {
        Free_5F90B0(field_208);
        field_208 = 0;
    }
    if (a2)
    {
        field_20c = a2;
        field_208 = (int*)sub_5F8FF0(a2, 4);
        for (short i = 0; i < a2; i++)
            field_208[i] = a1[i];
    }
}

MATCH_FUNC(0x4AF4D0)
void C_cluster_4AF360::M_4AF4D0(short index, int value, short flag)
{
    if (array_158[index] != value || array_17c[index] != flag) {
        array_158[index] = value;
        array_17c[index] = flag;
        Vt_20(1);
    }
}
