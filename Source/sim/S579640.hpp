// S579640 — 239-entry bounded dword table at +0x1A8 (body 0x579640 in
// sim/C_vt629C5C.cpp; TribeMainDecisionAIModule's T579640 forwards to it natively).
#pragma once

class S579640 {
public:
    char pad_00[PAD(106*4, 528)];
    int values[239];              // self[106...]

    int Get_579640(int a2);
};
