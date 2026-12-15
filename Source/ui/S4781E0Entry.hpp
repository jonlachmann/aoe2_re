// S4781E0Entry — shared declaration (identical copies were in ui/C_cluster_473C10.cpp, ui/free_ui.cpp)
#pragma once
#include "guest_ptr.hpp"

struct S4781E0Entry {
    GPTR(void) graphic_00; // +0 (8-byte entry)
    char damage_percent_04;        // +4 (read as 2 bytes)
    char apply_mode_05;        // +5
    short pad6;
};
