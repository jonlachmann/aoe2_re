// basegame_rge_game_world_shared2.hpp: TU-local records the files app/basegame.cpp, engine-late/rge_game_world.cpp defined identically (structure pass 5:
// one definition, included where each file had its first copy).
#pragma once
#include "ptrint.h"

// 0x41DC80 — parse LOGDIR:/LOGNAME: out of the module path and build the
// 0xCEC logging/device object from the config's +0x518 path. The body keeps a
// 0x100 path buffer, uses 0x5FCB40 (bounded copy), 0x5FD7C3 (substring search)
// and the 0x5FD7A5/0x5FD716/0x5FD66E character walk into 0x651164/0x66955C, and
// finally constructs the 0x440A90 object at +0x1C8 (with +0x1D0 and 0x664540
// passed to its setters).
// Shared with Source/gfx/free_gfx.cpp: the 0xCEC object's constructor body is
// modelled there as Init_440A90 (0x440A90) and its setters SetToFile_440B40/SetToOutput_440B80/
// SetTimestamp_440BC0 are byte-verified members of the same class.
#include "gfx/C_vt61E948.hpp"   // TDebugLog
class S440B40 {
public:
    char pad_00[sizeof(TDebugLog)];
    S440B40();
    S440B40* Init_440A90();
    void SetToFile_440B40(int a1);
    void SetToOutput_440B80(int a1);
    void SetTimestamp_440BC0(PTRINT a1);
};

// The 0x4B8 draw system at +0x68 (ctor 0x45DDB0).
#include "gfx/C_cluster_45DF20.hpp"
class T41D7F0Draw {
public:
    void* pad_00[3];
    void* back_area_0c;                 // +0x0C primary draw area
    char pad_10[sizeof(TDrawSystem) - 4 * sizeof(void*)];
    T41D7F0Draw();
    int HasMode_45E2C0(int w, int a2, int bpp);
    int Open_45E4C0(PTRINT inst, PTRINT hwnd, PTRINT pal, char fullscreen, char mode,
                 int w, int h, int flag);
};
