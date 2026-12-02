#include "C_vt61C62C.hpp"

extern int __cdecl rand_5FCA45();

// 0x402AF0 — slot +0x28 update: random wander (state 3 picks a map point and
// queues a 0x61CD2C move action), waits in states 4/6 on the action list.
MATCH_FUNC(0x402AF0)
char C_vt61C62C::Update_402AF0()
{
    if (timer_2c > 0.0)
        timer_2c -= unit_08->owner_0c->world_8c->dt_a8;

    switch (state_0c)
    {
    case 4:
        if (timer_2c <= 0.0)
            SetState_5C(6);
        switch (list_34->State_10())
        {
        case 1:
        case 3:
            SetState_5C(3);
            return 0;
        }
        break;
    case 6:
        if (timer_2c <= 0.0)
            SetState_5C(4);
        switch (list_34->State_10())
        {
        case 1:
            SetState_5C(3);
            break;
        }
        break;
    case 3:
    {
        T402AF0Map* map = unit_08->owner_0c->world_8c->map_34;
        x_20 = (float)(rand_5FCA45() * map->w_08 / 32767);
        y_24 = (float)(rand_5FCA45() * map->h_0c / 32767);
        z_28 = unit_08->z_40;
        if (x_20 <= 0.0f)
            x_20 = 1.0f;
        if (x_20 > (float)(map->w_08 - 1))
            x_20 = (float)(map->w_08 - 1);
        if (y_24 <= 0.0f)
            y_24 = 1.0f;
        if (y_24 > (float)(map->h_0c - 1))
            y_24 = (float)(map->h_0c - 1);
        T402AF0Move* m = new T402AF0Move(unit_08, x_20, y_24, z_28, target_30->field_24, unit_08->field_10);
        if (m == 0)
        {
            SetState_5C(3);
            return 0;
        }
        list_34->M_405F00(m);
        SetState_5C(4);
        break;
    }
    case 1:
        return 1;
    }
    return 0;
}


// Scalar deleting destructor wrappers.
extern int __cdecl sub_5F90B0(int a1);

class Td540780 {
public:
    void Other_540780();
};
class Sd403DC0 {
public:
    Sd403DC0* D_403DC0(int flags);
};
MATCH_FUNC(0x403DC0)
Sd403DC0* Sd403DC0::D_403DC0(int flags)
{
    ((Td540780*)this)->Other_540780();
    if (flags & 1)
        sub_5F90B0((int)this);
    return this;
}


MATCH_FUNC(0x409A10)
int C_vt61C62C::M_409A10()
{
    return 0;
}

MATCH_FUNC(0x409CB0)
void C_vt61C62C::M_409CB0(int a, int b, int c)
{
    (void)a; (void)b; (void)c;
}
