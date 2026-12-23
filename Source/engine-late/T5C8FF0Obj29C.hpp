// T5C8FF0Obj29C.hpp: TU-local records the files engine-late/tribe_world.cpp, engine-late/tribe_world_5CE750.cpp defined identically (structure pass 5:
// one definition, included where each file had its first copy).
#pragma once

class T5C8FF0Obj29C {                                                                               // 0x591BC0
public:
    T5C8FF0Obj29C(int fd, int a2);
    T5C8FF0Obj29C(T5C8FF0Obj29C* src, T5C8FF0Obj29C* a2);   // 0x591C10 copy
    ~T5C8FF0Obj29C();             // 0x592960
    void Save_593590(int fd);
    int Setup_593D50(int player); // 0x593D50
    void Clear_5945E0();
    void Layout_594060();
    char pad_00[PAD(0x24, 68)];
    int player_24;                // +0x24
    char pad_28[PAD(4, 8)];
};
