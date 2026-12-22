// T5200F0.hpp: TU-local records the files app/basegame.cpp, engine-late/rge_game_world.cpp, gfx/rge_game_info.cpp defined identically (structure pass 5:
// one definition, included where each file had its first copy).
#pragma once

#ifndef MATCHED_NATIVE
class T5200F0 {                     // 0x7B0 game/options screen
public:
    char pad[0xc]; int fc; char pad2[0x7b0 - 0x10];
    T5200F0(int hwnd, char* name);  // 0x5200F0
    ~T5200F0();                     // 0x520120
    int M_520400();
    void M_520410(int v, int b);
};
#endif
