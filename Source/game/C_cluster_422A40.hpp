// C_cluster_422A40 — the chat log object: the S422D50 arrays (player flags
// +0x04/+0x2C, the 51-line ring +0x54), ring wrap +0x120, ring index +0x124
// and the on-screen chat object +0x128 (0x58A780 family). Owner header created
// by the S6 structure pass; S7 folded the per-function views of
// C_cluster_422A40.cpp (S422980, Sr422A80, S422DD0, S422DE0) into it.
// game/T4ED280Global.hpp is another view of the same object (0x422A70/0x422E10).
#pragma once

#include "Function.hpp"
#include "game/S422D50.hpp"

class Tr58A7E0;   // chat display object (sim/S58A780.hpp)
// was C_cluster_422A40
class TChatLog : public S422D50 {
public:
    int wrapped_120;                // +0x120 ring wrapped
    int lineIndex_124;                // +0x124 ring index
    Tr58A7E0* display_128;          // +0x128 chat display
    TChatLog* Init_422980(int a1);
    void Destroy_422A40();
    int AddLine_422A80(const char* from, const char* text, int player, int priv);
    void ClearLines_422D00();
    void M_422DD0();
    int M_422DE0(int a);
};
