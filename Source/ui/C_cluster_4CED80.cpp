#include "C_cluster_4CED80.hpp"

extern float g_61c584;
MATCH_FUNC(0x4CED60)
char* C_cluster_4CED80::Ref_4CED60(int index)
{
    return (char*)this + 0xd + (index << 8);
}

MATCH_FUNC(0x4CED70)
int C_cluster_4CED80::Get_4CED70(int index)
{
    return *(int*)((char*)this + 0x1010 + index * 4);
}

MATCH_FUNC(0x4CED80)
int C_cluster_4CED80::Get_4CED80(int index)
{
    if (index < 0 || index >= 0x10)
        return 0;
    return *(int*)((char*)this + 0x1930 + index * 4);
}


// S4CEDA0: ui/C_cluster_4CED80.hpp
MATCH_FUNC(0x4CEDA0)
int S4CEDA0::Get_4CEDA0(int index)
{
    if (index < 0 || index >= 0x10)
        return 0;
    return *(int*)((char*)this + 0x1970 + index * 4);
}

MATCH_FUNC(0x4CEDC0)
int C_cluster_4CED80::Get_4CEDC0(int index)
{
    if (index < 0 || index >= 0x10)
        return 0;
    return *(int*)((char*)this + 0x19b0 + index * 4);
}

// sub_4CEDE0 (VA 0x4CEDE0, 0xD bytes) - member: tail-calls the object at +4
// when present.
class T595FC0 {
public:
    void Update_595FC0();
};

MATCH_FUNC(0x4CEDE0)
void C_cluster_4CED80::M_4CEDE0()
{
    char* a = *(char**)((char*)this + 4);
    if (a != 0)
        ((T595FC0*)a)->Update_595FC0();
}

// 0x4CF690 / 0x4CF6C0 — count the 16 players with 0x4CEDC0 set (and, for
// 0x4CF6C0, 0x4CED80 == 1).
MATCH_FUNC(0x4CF690)
int C_cluster_4CED80::CountActive_4CF690()
{
    int n = 0;
    for (int i = 0; i < 16; i++) {
        if (Get_4CEDC0(i))
            n++;
    }
    return n;
}

MATCH_FUNC(0x4CF6C0)
int C_cluster_4CED80::CountType1_4CF6C0()
{
    int n = 0;
    for (int i = 0; i < 16; i++) {
        if (Get_4CEDC0(i) && Get_4CED80(i) == 1)
            n++;
    }
    return n;
}

MATCH_FUNC(0x5C1410)
int C_cluster_4CED80::Set_5C1410(int value)
{
    int result = value;
    if (result < 0)
        result = 0;
    else if (result > 0x10)
        result = 0xf;
    return this->field_4CD4 = result;
}

MATCH_FUNC(0x5C1A00)
int C_cluster_4CED80::Get_5C1A00(int a2)
{
    return this->records[180 * this->field_4CD4 + 15 * a2];
}

// 0x5C21A0 — any of the 16 slots (0x4CEDC0 active) has one of its 12
// entries set (0x5C1A00 after selecting the slot with 0x5C1410).
MATCH_FUNC(0x5C21A0)
int C_cluster_4CED80::AnyActive_5C21A0()
{
    for (int i = 0; i < 0x10; i++) {
        if (Get_4CEDC0(i)) {
            Set_5C1410(i);
            for (int j = 0; j < 0xc; j++) {
                if (Get_5C1A00(j))
                    return 1;
            }
        }
    }
    return 0;
}
