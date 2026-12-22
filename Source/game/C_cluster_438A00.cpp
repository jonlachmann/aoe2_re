// C_cluster_438A00 — bodies moved out of free_game.cpp by owner evidence
// (class map or same-class address neighbours); declarations are local views.
#include "Function.hpp"
#include "matched_mem.h"


// 0x438C00 — forward 50 through the object at +0x104.
#include "ui/S4BEF50.hpp"   // folded: T4BEFD0
#include "game/S438C00.hpp"
MATCH_FUNC(0x438C00)
int S438C00::M_438C00()
{
    return frameTimer_104->Avg_4BEFD0(50);
}
