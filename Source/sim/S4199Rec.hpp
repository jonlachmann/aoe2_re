// S4199Rec — memory record (0x34 bytes) of the AI's +0x60 ring (sentinel + count),
// shared by sim/C_cluster_411D20.hpp (the AI expert base) and app/C_vt61D890.cpp.
#pragma once

struct S4199Vec { float x, y, z; S4199Vec() { x = 0; y = 0; z = 0; } void Zero() { x = 0; y = 0; z = 0; } };
struct S4199Rec {
    int f_0, f_4, time_8;
    S4199Vec pos_c;
    int target_18, class_1c;
    S4199Vec pos_20;
    S4199Rec* prev_2c;
    S4199Rec* next_30;
    void Reset() {
        time_8 = 0; f_0 = -1; f_4 = -1;
        pos_c.x = 0; pos_c.y = 0; pos_c.z = 0;
        target_18 = -1; class_1c = -1;
        pos_20.x = 0; pos_20.y = 0; pos_20.z = 0;
        next_30 = this; prev_2c = this;
    }
    S4199Rec() {
        // both vectors cleared through Zero() (0x411D20: the ring links then depend on the pos_20
        // stores in the scheduler; 0x412530: the y/z stores use a member-init base)
        f_0 = -1; f_4 = -1; time_8 = 0;
        pos_c.Zero();
        target_18 = -1; class_1c = -1;
        pos_20.Zero();
        next_30 = this; prev_2c = this;
    }
};
