#include "C_vt6280B4.hpp"

// 0x53CD90 — vtable +0x5C: store the state byte, then 4 = queue a 0x44 move
// action to (+0x20,+0x24,+0x28) via ctor 0x4073F0, 5 = copy the +0x10 target
// position and queue a 0x407460 action (range 1.0 for unit 0x252 vs target
// kind 0x50), 10 = set +0x2C speed. A queued action re-enters with state 6;
// a failed new calls slot +0x54(0) and resets the position to -1. Source
// case order 4,5,10 gives the EH state numbers (0, 1).
MATCH_FUNC(0x53CD90)
void C_vt6280B4::SetState_53CD90(unsigned char s)
{
    state_0c = s;
    switch (s)
    {
    case 4:
    {
        actions_34->Clear_4058C0();
        T53CD90Action4* a = new T53CD90Action4(unit_08, x_20, y_24, z_28, 0, owner_30->field_34);
        if (a)
        {
            actions_34->M_405F00(a);
            SetState_53CD90(6);
            return;
        }
        slot_21(0);
        x_20 = -1.0f;
        y_24 = -1.0f;
        z_28 = -1.0f;
        break;
    }
    case 5:
    {
        actions_34->Clear_4058C0();
        float range = 0.0f;
        x_20 = target_10->x_38;
        y_24 = target_10->y_3c;
        z_28 = target_10->z_40;
        if (unit_08->proto_08->id_10 == 0x252 && target_10->proto_08->kind_04 == 0x50)
            range = 1.0f;
        T53CD90Action5* a = new T53CD90Action5(unit_08, target_10, range, owner_30->field_34);
        if (a)
        {
            actions_34->M_405F00(a);
            SetState_53CD90(6);
            return;
        }
        slot_21(0);
        x_20 = -1.0f;
        y_24 = -1.0f;
        z_28 = -1.0f;
        break;
    }
    case 10:
        if (unit_08 && unit_08->player_0c->field_9c == 0)
        {
            speed_2c = 0.5f;
            return;
        }
        speed_2c = 1.0f;
        return;
    }
}
