// S4781E0Entry — shared declaration (identical copies were in ui/C_cluster_473C10.cpp, ui/free_ui.cpp)
#pragma once
#include "guest_ptr.hpp"

struct S4781E0Entry {
    GPTR(void) ptr; // +0 (8-byte entry)
    char b4;        // +4 (read as 2 bytes)
    char b5;        // +5
    short pad6;
};
