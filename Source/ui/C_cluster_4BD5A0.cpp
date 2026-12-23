#include "ptrint.h"
#include "ui/C_pnl_lst.hpp"

// 0x4BD5E0 — empty the list: tail jump to slot +0x120.
MATCH_FUNC(0x4BD5E0)
void TListPanel::Clear_4BD5E0()
{
    ClearLines_120();
}
