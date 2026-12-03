#include "C_vt62A628.hpp"

MATCH_FUNC(0x416D20)
void C_vt62A628::M_416D20()
{
    if (field_34 == -1)
        return;
    field_58 = field_34;
    field_5C = field_38;
    field_34 = -1;
    field_38 = -1;
    field_3C = -1.0f;
    field_40 = -1.0f;
    field_44 = -1.0f;
}

// Snapshot the current target, then aim at object `id` at (x, y, z); the
// +0x38 slot takes the object's master type word when it exists.
MATCH_FUNC(0x416D50)
void C_vt62A628::Set_416D50(int id, float x, float y, float z)
{
    field_58 = field_34;
    field_5C = field_38;
    field_34 = id;
    field_3C = x;
    field_40 = y;
    field_44 = z;
    O416D50* o = field_04->owner_0c->world_8c->Get_5EA420(id);
    if (o != 0)
        field_38 = o->master_08->field_16;
}
