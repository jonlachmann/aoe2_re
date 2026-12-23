// S4A9F20 - 0x4A9F20 rounds the +0x14 field up to a multiple of four (matched
// in ui/free_ui.cpp; called by the ui/C_pnl_pic.cpp picture load/save).
#pragma once

class S4A9F20 {
public:
    char pad_00[PAD(20, 36)];
    int width_14;                 // +20

    int RoundWidth_4A9F20();
};
