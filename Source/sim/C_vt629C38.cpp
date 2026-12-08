// C_vt629C38 — bodies moved out of free_sim.cpp by owner evidence
// (class map or same-class address neighbours); declarations are local views.
#include "Function.hpp"
#include "matched_mem.h"
#include "C_cluster_520720.hpp"
#include <math.h>


// Scalar deleting destructor wrappers.
extern void __cdecl sub_5F90B0(void* p);

class Td56faf0 {
public:
    void Other_56faf0();
};
class Sd56FAD0 {
public:
    Sd56FAD0* D_56FAD0(int flags);
};
MATCH_FUNC(0x56FAD0)
Sd56FAD0* Sd56FAD0::D_56FAD0(int flags)
{
    ((Td56faf0*)this)->Other_56faf0();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

// ---- unit group methods (0x570790..) ----
#include "sim/C_vt629C5C.hpp"
#include "sim/C_vt62C1E0.hpp"   // game object g_6645c4
#include "engine-late/C_vt62D238.hpp"

// 0x570790 — append a unit id (max 40) and stamp the group's update time.
MATCH_FUNC(0x570790)
int C_vt629C38::AddUnit_570790(int id)
{
    if (count_f0 >= 40)
        return 0;
    units_50[count_f0] = id;
    count_f0++;
    time_190 = g_6645c4->field_41c->world_time_10;
    return 1;
}

// 0x570A70 — is the unit id in the group?
MATCH_FUNC(0x570A70)
int C_vt629C38::Has_570A70(int id)
{
    for (int i = 0; i < count_f0; i++) {
        if (units_50[i] == id)
            return 1;
    }
    return 0;
}

// 0x570AA0 — the n-th live (non -1) unit id, or -1.
MATCH_FUNC(0x570AA0)
int C_vt629C38::NthUnit_570AA0(int n)
{
    int i = 0;
    int j = -1;
    for (; i < count_f0 && j < n + 1; i++) {
        if (units_50[i] != -1)
            j++;
        if (j == n)
            return units_50[i];
    }
    return -1;
}

// 0x571540 — 0 when any member stands farther from the group target than the
// strategic-number range (sn[23] for type 0x6C, sn[41] otherwise).
MATCH_FUNC(0x571540)
int C_vt629C38::Check_571540(C_vt629C5C* ai, C_vt629C5C_Owner* player)
{
    if (type_48 == 0x68)
        return 1;
    for (int i = 0; i < count_f0; i++) {
        C_vt629C5C_Obj* o = player->Get_410F20(units_50[i]);
        if (o) {
            float d = o->Dist_52B510(x_114, y_118, z_11c) - 1.0f;
            if (d < 0.0f)
                d = 0.0f;
            double lim;
            if (type_48 == 0x6c)
                lim = ai->Get_579640(0x17);
            else
                lim = ai->Get_579640(0x29);
            if (d > lim)
                return 0;
        }
    }
    return 1;
}

// 0x5716A0 — entry i of the 20-entry +0x13C table (-1 out of range).
MATCH_FUNC(0x5716A0)
int C_vt629C38::Get_5716A0(int i)
{
    if (i >= 0 && i < 0x14)
        return f13c[i];
    return -1;
}

// 0x5716C0 — append into the +0x13C table, bounded by its +0x138 count.
MATCH_FUNC(0x5716C0)
int C_vt629C38::Add_5716C0(int id)
{
    int n = f138;
    if (n < 19) {
        f13c[n] = id;
        ++f138;
        return 1;
    }
    return 0;
}
