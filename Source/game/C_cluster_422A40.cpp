// C_cluster_422A40 — bodies moved out of free_game.cpp by owner evidence
// (class map or same-class address neighbours); declarations are local views.
#include "Function.hpp"
#include "matched_mem.h"
#include "game/S422D50.hpp"
#include "game/T4ED280Global.hpp"

// Scalar deleting destructor wrappers.
extern int __cdecl sub_5F90B0(int a1);

// 0x422D00 — release the 51 pointer slots at +0x54, then clear +0x124.
class Sr422D00 {
public:
    char pad_00[0x54];
    void* array_54[0x33];         // +0x54..+0x11F
    char pad_120[0x124 - 0x120];
    int field_124;                // +0x124
    void M_422D00();
};

// 0x422A40 — helper call then release the pointer field at +0x128.
class Tr422D00 {
public:
    void Other_422D00();
};
class Tr58A7E0 {
public:
    void Other_58A7E0();
};
class Sr422A40 {
public:
    char pad_00[0x128];
    Tr58A7E0* field_128;          // +0x128
    void M_422A40();
};
extern int __cdecl sub_5F90B0(int a1);
MATCH_FUNC(0x422A40)
void Sr422A40::M_422A40()
{
    ((Tr422D00*)this)->Other_422D00();
    Tr58A7E0* p = this->field_128;
    if (p) {
        p->Other_58A7E0();
        sub_5F90B0((int)p);
    }
}

MATCH_FUNC(0x422A70)
int T4ED280Global::M_422A70()
{
    return *(int*)((char*)this + 0x128);
}

MATCH_FUNC(0x422CE0)
int S422D50::M_422CE0(int i)
{
    if (i >= 0 && i <= 0x32)
        return arr_54[i];
    return 0;
}
MATCH_FUNC(0x422D00)
void Sr422D00::M_422D00()
{
    for (int i = 0; i < 0x33; ++i) {
        void* p = array_54[i];
        if (p)
            sub_5F90B0((int)p);
        array_54[i] = 0;
    }
    field_124 = 0;
}
