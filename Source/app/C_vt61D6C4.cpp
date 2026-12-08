#include "C_vt61D6C4.hpp"


// Scalar deleting destructor wrappers.
extern void __cdecl sub_5F90B0(void* p);

class Td4118b0 {
public:
    void Other_4118b0();
};
class Sd411820 {
public:
    Sd411820* D_411820(int flags);
};
MATCH_FUNC(0x411820)
Sd411820* Sd411820::D_411820(int flags)
{
    ((Td4118b0*)this)->Other_4118b0();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

// Slots [0, n) start at value 0, the rest (up to 8) at -1.
MATCH_FUNC(0x411840)
C_vt61D6C4* C_vt61D6C4::Init_411840(int n)
{
    int i;
    this->field_04 = 0;
    this->field_08 = 0;
    this->count_6c = n;
    this->vtbl_00 = (void*)0x61d6c4;
    for (i = 0; i < this->count_6c; i++)
    {
        if (i >= 8)
            return this;
        this->value_0c[i] = 0;
        this->field_2c[i] = -1;
        this->field_4c[i] = -1;
    }
    for (; i < 8; i++)
    {
        this->value_0c[i] = -1;
        this->field_2c[i] = -1;
        this->field_4c[i] = -1;
    }
    return this;
}

MATCH_FUNC(0x4118B0)
void C_vt61D6C4::Init_4118B0()
{
    *(int*)((char*)this) = 0x61d6c4;
    *(int*)((char*)this + 8) = 0;
    *(int*)((char*)this + 4) = 0;
}

// 0x4118C0 — the +0x0C value at index (bounded by the +0x6C count), else -1.
MATCH_FUNC(0x4118C0)
int C_vt61D6C4::Get_4118C0(int index)
{
    if (index < 0 || index >= count_6c)
        return -1;
    return value_0c[index];
}

MATCH_FUNC(0x4118E0)
void C_vt61D6C4::Add_4118E0(int index, int v)
{
    if (index >= 0 && index < this->count_6c)
        this->value_0c[index] += v;
}
