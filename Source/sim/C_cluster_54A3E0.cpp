// C_cluster_54A3E0 — bodies moved out of free_sim.cpp by owner evidence
// (class map or same-class address neighbours); declarations are local views.
#include "Function.hpp"
#include "matched_mem.h"
#include "C_cluster_520720.hpp"
#include <math.h>
#include "sim/Aa53F020.hpp"
#include "sim/Bb53F020.hpp"
#include "sim/Cc53F020.hpp"
#include "sim/Bb53F040.hpp"
#include "sim/Cb53F040.hpp"

// 0x54A430 — helper test then nested field at +0xc8.
class Th54A3E0 {
public:
    int Other_54A3E0();
};
class Sc54A430 {
public:
    char pad_00[8];
    Aa53F020* field_08;           // +8
    int M_54A430();
};

// 0x54A450 — helper test then nested field at +0x18.
class Sc54A450 {
public:
    char pad_00[8];
    Aa53F020* field_08;           // +8
    int M_54A450();
};
extern float g_61c584;
// 0x54A3E0 — for a class-4 unit with a positive +0x44 amount: the world's
// +0x44 table entry +0x1904 (type 0x250) or +0x1E98; else 0.
#include "sim/C_vt62C1E0.hpp"   // game object g_6645c4
#include "engine-late/C_vt62D238.hpp"
struct M54A3E0 { char pad_00[0x10]; short id_10; char pad_12[0x16 - 0x12]; short class_16; };
struct U54A3E0 { char pad_00[8]; M54A3E0* master_08; char pad_0c[0x44 - 0x0c]; float f44; };
struct T54A3E0Tbl { char pad_00[0x1904]; int f1904; char pad_1908[0x1e98 - 0x1908]; int f1e98; };
// WIP (1 byte long): the original keeps the master in ecx (reusing the unit
// register) and loads g_6645c4 into eax; ours picks eax for the master and
// ecx for the global (6-byte mov). Tried: a master local, an early return,
// one reused char* variable, permute.py --climb 3 (no change).
WIP_FUNC(0x54A3E0)
int Th54A3E0::Other_54A3E0()
{
    char* p = *(char**)((char*)this + 8);
    if (((U54A3E0*)p)->f44 > g_61c584) {
        p = (char*)((U54A3E0*)p)->master_08;
        if (((M54A3E0*)p)->class_16 == 4) {
            T54A3E0Tbl* t = *(T54A3E0Tbl**)((char*)g_6645c4->field_41c + 0x44);
            if (((M54A3E0*)p)->id_10 == 0x250)
                return t->f1904;
            return t->f1e98;
        }
    }
    return 0;
}

MATCH_FUNC(0x54A430)
int Sc54A430::M_54A430()
{
    int r = ((Th54A3E0*)this)->Other_54A3E0();
    if (r)
        return r;
    return ((Cc53F020*)((Bb53F020*)this->field_08)->field_08)->field_c8;
}
MATCH_FUNC(0x54A450)
int Sc54A450::M_54A450()
{
    int r = ((Th54A3E0*)this)->Other_54A3E0();
    if (r)
        return r;
    return ((Cb53F040*)((Bb53F040*)this->field_08)->field_08)->field_18;
}
