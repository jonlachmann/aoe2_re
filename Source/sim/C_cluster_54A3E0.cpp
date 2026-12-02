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
