// T425750.hpp: TU-local records the files app/basegame.cpp, engine-late/rge_game_world.cpp, gfx/rge_game_info.cpp defined identically (structure pass 5:
// one definition, included where each file had its first copy).
#pragma once

#ifndef MATCHED_NATIVE
class T425750 {                     // 0x47C4 main-menu screen
public:
    char pad[0x47c4];
    T425750(int hwnd, char opt, int obj, Rect16_425750 r);   // 0x425750
    void M_408650(int unused);
    void M_425650(int a1);
    void M_425680(int a1);
    void M_4256A0(int a1);
    void M_42FD00(int a1);
};
#endif
