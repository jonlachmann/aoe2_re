// S40GetBulk — shared declaration (identical copies were in app/C_vt61CE24.cpp, app/free_app.cpp).
// The 0x40A320..0x40A460 getters are C_vt61D324 methods (app/C_vt61D324.cpp).
#pragma once
#include "ptrint.h"

class S40GetBulk {
public:
    float Get_407C70();
    float Angle_407C80();
    int WaypointCount_407CA0();
    PTRINT GetPath_407CE0();
    int MoveTime_407CF0();
    int Get_40A390();
    char* Get_40C520();
};
