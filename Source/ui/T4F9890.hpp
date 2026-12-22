// T4F9890 - the 0x6258F8 lobby screen (reached through the panel system by
// name, 0x6504E8) as the comm object calls 0x4F9890: apply a player-setting
// change received from the host. Body matched in ui/C_vt6258F8.cpp; called
// from game/C_global_66451C.cpp (0x432ECC..).
#pragma once

#include "ui/C_vt6258F8.hpp"

class T4F9890 : public TRIBE_Screen_MP_Setup {
public:
    void M_4F9890(int id, int player, int arg);
};
