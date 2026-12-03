#include "C_vt62B750.hpp"
#include "ui/C_vt622368.hpp"
#include "engine-late/C_vt62D238.hpp"

// The +0x1C5C list (C_vt621EC8, ui/C_vt621EC8.cpp): short count at +0x08.
class T62B750List {
public:
    char pad_00[8];
    short count_8;                // +0x08
    void* AddHead_499D90(S622368Ent* data);
    void Remove_499DD0(S622368Ent* data, void* node);
    void MoveAfter_49A0E0(S622368Ent* data, int index);
};
extern "C" int __cdecl rand(void);


// Scalar deleting destructor wrappers.
extern void __cdecl sub_5F90B0(void* p);

class Td5a44b0 {
public:
    void Other_5a44b0();
};
class Sd5A4330 {
public:
    Sd5A4330* D_5A4330(int flags);
};
MATCH_FUNC(0x5A4330)
Sd5A4330* Sd5A4330::D_5A4330(int flags)
{
    ((Td5a44b0*)this)->Other_5a44b0();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

// 0x5A46A0 — accumulate the world's frame seconds (+0x1C34), then the
// player's update (0x4AC440).
MATCH_FUNC(0x5A46A0)
void C_vt62B750::Update_5A46A0()
{
    time_1C34 = world_8c->delta_sec_a8 + time_1C34;
    ((C_vt622368*)this)->M_4AC440();
}

// 0x5A46C0 — clear five consecutive (offset pair) dwords from 0x1C40 through
// 0x1C58 and return the first dword past the cleared tail (0x1C5C).
MATCH_FUNC(0x5A46C0)
int* C_vt62B750::ClearTail_5A46C0()
{
    int* result = (int*)this + 1810;
    int v2 = 5;
    do {
        *(result - 2) = 0;
        *result = 0;
        result += 4;
        --v2;
    } while (v2);
    return result;
}

// 0x5A46E0 — object added: a type-0x7E object goes on the +0x1C5C list at a
// random position, then the base handler (0x5A0F60).
MATCH_FUNC(0x5A46E0)
void C_vt62B750::Added_5A46E0(S622368Ent* e, int a2, int a3)
{
    if (e->rec_8->id_10 == 0x7e) {
        list_1C5C->AddHead_499D90(e);
        list_1C5C->MoveAfter_49A0E0(e, rand() * (list_1C5C->count_8 - 1) / 0x7fff);
    }
    M_5A0F60(e, a2, a3);
}

// 0x5A4750 — object removed: drop a type-0x7E object from the +0x1C5C list,
// then the base handler (0x5A1020).
MATCH_FUNC(0x5A4750)
void C_vt62B750::Removed_5A4750(S622368Ent* e, int a2, int a3, int a4)
{
    if (e->rec_8->id_10 == 0x7e)
        list_1C5C->Remove_499DD0(e, 0);
    M_5A1020(e, a2, a3, a4);
}
