// T5200F0: the DirectSound owner (TSoundMixer) with the constructor and destructor its `new` and `delete` use.
#pragma once
#include "ptrint.h"
#include "sim/C_cluster_5200F0.hpp"

class T5200F0 : public TSoundMixer {
public:
    T5200F0(PTRINT hwnd, char* name);  // 0x5200F0
    ~T5200F0();                        // 0x520120
};
