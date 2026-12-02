// C_cluster_438A00 — bodies moved out of free_game.cpp by owner evidence
// (class map or same-class address neighbours); declarations are local views.
#include "Function.hpp"
#include "matched_mem.h"


// 0x438C00 — forward 50 through the object at +0x104.
class T4BEFD0 {
public:
    int Other_4BEFD0(int a1);
};
class S438C00 {
public:
    char pad_00[0x104];
    T4BEFD0* field_104;

    int M_438C00();
};
MATCH_FUNC(0x438C00)
int S438C00::M_438C00()
{
    return field_104->Other_4BEFD0(50);
}
