// C_cluster_542410 — bodies moved out of free_sim.cpp by owner evidence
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

// 0x542660 — helper test then nested field at +0xc8.
class Th542410 {
public:
    int Other_542410();
};
class Sc542660 {
public:
    char pad_00[8];
    Aa53F020* field_08;           // +8
    int M_542660();
};

// 0x542680 — helper test then nested field at +0x18.
class Sc542680 {
public:
    char pad_00[8];
    Aa53F020* field_08;           // +8
    int M_542680();
};
MATCH_FUNC(0x542660)
int Sc542660::M_542660()
{
    int r = ((Th542410*)this)->Other_542410();
    if (r)
        return r;
    return ((Cc53F020*)((Bb53F020*)this->field_08)->field_08)->field_c8;
}
MATCH_FUNC(0x542680)
int Sc542680::M_542680()
{
    int r = ((Th542410*)this)->Other_542410();
    if (r)
        return r;
    return ((Cb53F040*)((Bb53F040*)this->field_08)->field_08)->field_18;
}
