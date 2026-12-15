// T4060A0 - the 0x4060A0 action-count check as the unit (app/C_vt61CE24.cpp,
// 0x4089C0 and its neighbour) calls it on its +0x130 action list. The body is matched
// as S4060A0::Check_4060A0 (app/S4060A0.hpp); host/matched_pe_aliases.cpp
// forwards this name to it natively.
#pragma once

class T4060A0 {
public:
    unsigned char Other_4060A0();
};
