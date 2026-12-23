// S47C4Screen - the 0x47C4-byte main-menu screen as its constructor 0x425750
// and methods are declared (game/free_game.cpp). MATCHED_NATIVE keeps the host
// bring-up signature (7 ints) that the native body in game/free_game.cpp and
// the native path of app/C_vt61DF78.cpp (0x41DE50) use.
#pragma once
#include "ptrint.h"

struct R16;   // by-value rect (game/free_game.cpp)

class S47C4Screen {
public:
#ifdef MATCHED_NATIVE
    int Init_425750(PTRINT hwnd, PTRINT cfg, int obj664524,
                 int b0, int b1, int b2, int b3);
#else
    S47C4Screen* Init_425750(PTRINT hwnd, unsigned char nplayers, int obj664524, R16 rect);
    void ClearReceivingFile_430A70();
    void InitPlayer_42DEC0(unsigned int a1, int a2, char* a3, char* a4);
    void ClearSerials_42AE00();
    void M_42AE50();
    void ResetSend_42FD60();
    void ResetRecv_42FD20();
    void ResetPingTimes_42D1D0();
    void ClearRecvWindow_4308C0();
#endif
};
