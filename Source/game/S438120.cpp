#include "game/S438120.hpp"

// The +0x100/+0x104 objects are the 0x2BC UI-state panels (0x4BEF50); the
// +0x2A4 field at that offset is refreshed by 0x4BF110.
class S4BEF50 {
public:
    void M_4BF110();
};

// 0x438820 — refresh the +0x104 panel's +0x2A4 clock and clear the +0x23C flag.
MATCH_FUNC(0x438820)
void S438120::M_438820()
{
    field_104->M_4BF110();
    field_23c = 0;
}
