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

// 0x542410 — work rate for a carrying class-4 unit by resource (+0x4C):
// the world rate table (+0x44) has one column set for the listed builder /
// shore types and one for the rest; 0 when not carrying or no match.
#include "sim/C_vt62C1E0.hpp"   // game object g_6645c4
class T542410Rates {
public:
    char pad_0000[0x1904];
    int r1904, pad_1908, r190c, pad_1910, r1914;     // +0x1904..
    char pad_1918[0x1e78 - 0x1918];
    int r1e78;                    // +0x1E78
    char pad_1e7c[0x1e8c - 0x1e7c];
    int r1e8c, pad_1e90, r1e94, r1e98, pad_1e9c, r1ea0;   // +0x1E8C..
    char pad_1ea4[0x2288 - 0x1ea4];
    int r2288, r228c;             // +0x2288
};
class T542410World { public: char pad_00[0x44]; T542410Rates* rates_44; };
class T542410Master { public: char pad_00[0x10]; short id_10; char pad_12[4]; short class_16; };
class T542410Unit {
public:
    char pad_00[8];
    T542410Master* master_08;     // +0x08
    char pad_0c[0x44 - 0x0c];
    float carry_44;               // +0x44
    char pad_48[0x4c - 0x48];
    short res_4c;                 // +0x4C
};
class T542410Action {
public:
    char pad_00[8];
    T542410Unit* unit_08;         // +0x08
    int Rate_542410();
};
static inline T542410Rates* Rates542410() { return ((T542410World*)g_6645c4->field_41c)->rates_44; }
MATCH_FUNC(0x542410)
int T542410Action::Rate_542410()
{
    T542410Unit* u = unit_08;
    if (u->carry_44 > 0.0f && u->master_08->class_16 == 4) {
        short id = u->master_08->id_10;
        if (id != 0x53 && id != 0x7b && id != 0x7c && id != 0x7a && id != 0x103 && id != 0x78
            && id != 0x38 && id != 0x243 && id != 0x250 && id != 0x76 && id != 0x9c) {
            switch (u->res_4c) {
            case 1:
                return Rates542410()->r1ea0;
            case 2:
                return Rates542410()->r1e8c;
            case 56:
                return Rates542410()->r1e94;
            case 3:
                return Rates542410()->r228c;
            case 0:
                return Rates542410()->r1e98;
            }
        } else {
            switch (u->res_4c) {
            case 1:
                return Rates542410()->r190c;
            case 2:
                return Rates542410()->r1914;
            case 56:
                return Rates542410()->r1e78;
            case 3:
                return Rates542410()->r2288;
            case 0:
                return Rates542410()->r1904;
            }
        }
    }
    return 0;
}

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
