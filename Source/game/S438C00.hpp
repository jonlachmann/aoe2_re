// S438C00 - the object whose +0x104 member 0x438C00 forwards 50 to (0x4BEFD0).
// M_438C00 is matched in game/C_cluster_438A00.cpp; game/C_global_66451C.cpp
// calls it.
#pragma once

class T4BEFD0;

class S438C00 {
public:
    char pad_00[0x104];
    T4BEFD0* frameTimer_104;

    int M_438C00();
};
