#include "C_vt61CD2C.hpp"
#include <math.h>

// 0x407650 — slot +0x28 update of the move action.
// WIP: only diff is cases 1/13 (notify 0x1FA/0x1F9): original loads unit_08 into
// esi and copies it to ecx; ours loads straight into ecx (2 bytes short).
WIP_FUNC(0x407650)
char C_vt61CD2C::Update_407650()
{
    if ((target_10 != 0 && target_10->state_48 >= 7) ||
        (target_18 != -1 && unit_08->owner_0c->world_8c->Get_5EA420(target_18) == 0))
    {
        V_54(0);
        if (flag_3c == 1)
            return 5;
        unit_08->Notify_170(unit_08->id_04, unit_08->id_04, 0x1fb, 0x262, target_18, 0);
        return 4;
    }
    if (target_1c != -1 && unit_08->owner_0c->world_8c->Get_5EA420(target_1c) == 0)
        V_58(0);

    switch (state_0c)
    {
    case 3:
        if (M_4079B0() == 1 && unit_08->Act_52BDA0() != 0 &&
            unit_08->Act_52BDA0()->Get_412BD0() != 0x2c7)
        {
            SetState_5C(1);
            break;
        }
        {
            if (target_10 != 0)
            {
                x_20 = target_10->x_38;
                y_24 = target_10->y_3c;
                z_28 = target_10->z_40;
            }
            int a = 0;
            int b = -1;
            int c = 0;
            if (unit_08->Act_52BDA0() != 0 && unit_08->Act_52BDA0()->Get_412BD0() == 0x2c7)
            {
                a = 1;
                if (unit_08->Act_52BDA0()->F_419810() == 1)
                {
                    b = unit_08->Act_52BDA0()->field_184;
                    c = unit_08->Act_52BDA0()->F_419960();
                    unit_08->Act_52BDA0()->F_419980();
                }
                else
                {
                    float dx = x_20 - unit_08->x_38;
                    float dy = y_24 - unit_08->y_3c;
                    if ((float)sqrt(dx * dx + dy * dy) < 3.0f)
                        c = 0;
                    else
                        c = 1;
                }
            }
            int r;
            if (target_10 != 0)
                r = unit_08->Move_304(target_10->id_04, x_20, y_24, z_28, range_40, a, c, b);
            else
                r = unit_08->Move_304(-1, x_20, y_24, z_28, range_40, a, c, b);
            if (r == 1)
                SetState_5C(4);
            else
                SetState_5C(13);
        }
        break;
    case 4:
        if (target_10 != 0)
        {
            float dx = x_20 - target_10->x_38;
            float dy = y_24 - target_10->y_3c;
            if (dx < -0.5 || dx > 0.5 || dy < -0.5 || dy > 0.5)
            {
                char f = flag_3d;
                if (f == 0)
                {
                    unit_08->Notify_170(unit_08->id_04, unit_08->id_04, 0x1fc, 0, 0, 0);
                    SetState_5C(3);
                    break;
                }
                if (f == 1)
                {
                    SetState_5C(3);
                    break;
                }
            }
        }
        {
            int r = unit_08->Check_2A4();
            if (r == 1)
                SetState_5C(13);
            else if (r == 2)
                SetState_5C(1);
        }
        break;
    case 1:
        if (flag_3c == 0)
            unit_08->Notify(0x1fa, 0x262, 0, 0);
        return 1;
    case 13:
        if (flag_3c == 0)
            unit_08->Notify(0x1f9, 0x262, 0, 0);
        return 3;
    }
    return 0;
}
