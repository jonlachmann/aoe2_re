#include "C_vt6280B4.hpp"


// 0x53CD40 — thiscall forwarder to 0x4098D0.
class T4098D0 {
public:
    void Other_4098D0(int a1);
};
class S53CD40 {
public:
    void M_53CD40(int a1);
};
MATCH_FUNC(0x53CD40)
void S53CD40::M_53CD40(int a1)
{
    ((T4098D0*)this)->Other_4098D0(a1);
}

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

// 0x53CF70 — vtable +0x28 update: a failed action (status 1..5) clears the
// list, resets the position and calls +0x54(0). Then by state: 10 = count the
// +0x2C delay down by the world tick (to state 6 at 0), 6 = pick a target via
// 0x53D0E0 (queue it, else state 10), 100 = stop the unit and re-target, then
// state 6; 1 = done (returns 1). Case order follows the body addresses.
MATCH_FUNC(0x53CF70)
unsigned char C_vt6280B4::Update_53CF70()
{
    if (actions_34->Check_4060A0())
    {
        unsigned char r = actions_34->Status_10();
        if (r > 0 && r <= 5)
        {
            actions_34->Clear_4058C0();
            x_20 = -1.0f;
            y_24 = -1.0f;
            z_28 = -1.0f;
            slot_21(0);
        }
    }
    switch (state_0c)
    {
    case 10:
        speed_2c -= unit_08->player_0c->world_8c->tick_a8;
        if (speed_2c <= 0.0)
        {
            SetState_53CD90(6);
            return 0;
        }
        break;
    case 6:
    {
        int t = M_53D0E0();
        if (t)
        {
            actions_34->Clear_4058C0();
            M_53D4A0(t);
            return 0;
        }
        SetState_53CD90(10);
        break;
    }
    case 100:
        ((T6280B4UnitV*)unit_08)->Stop_B0();
        ((T6280B4UnitV*)unit_08)->Set_4C(*unit_08->player_0c->world_8c->field_4c);
        SetState_53CD90(6);
        return 0;
    case 1:
        return 1;
    }
    return 0;
}
