// TCommandLog — the command log / replay recorder (comm handler +0x1610):
// typed records (0 sync, 1 command, 2 turn, 3) with a sequence byte, written
// while recording (+0x00) and read back on playback (+0x04, "Replaying Started").
// This TU carries the
// byte-verified reset pair 0x4241B0/0x4242F0 and their shared caller 0x423AC0.
// Fields +0x00/+0x04/+0x08/+0x14/+0x524/+0x544 are proven across those bodies.
#pragma once
#include "ptrint.h"

#include "Function.hpp"

// was C_cluster_423AC0
class TCommandLog {
public:
    int recording_0;                  // +0x00
    int playing_4;                  // +0x04
    int file_8;                  // +0x08
    int syncCountdown_c;                  // +0x0C countdown (0x424560)
    int syncInterval_10;                 // +0x10 countdown reload
    unsigned char seq_14;       // +0x14 sequence byte
    char pad_15[0x18 - 0x15];
    int useSeq_18;                 // +0x18 sequence bytes enabled
    int log_1c;                 // +0x1C log file handle (0x424200)
    char buf_20[0x400];           // +0x20 log line buffer
    char text_420[0x104];         // +0x420 (copied by 0x426420)
    int field_524;                // +0x524
    int field_528;                // +0x528 (0x4F0A50 game screen, via g_comm_handler_664520+0x1610)
    int field_52c;                // +0x52C
    int field_530;                // +0x530
    int field_534;                // +0x534
    int field_538;                // +0x538
    int field_53c;                // +0x53C
    int mode_540;                // +0x540 0..3 mode
    int field_544;                // +0x544
    int field_548;                // +0x548

    void CloseRecord_4241B0();
    int WriteSeq_424320();
    int ReadSeq_424350();
    int WriteTurn_424560(unsigned a1, unsigned a2, unsigned a3);
    int ReadTurn_424620(int* a1, int* a2, int* a3); // 0x424620
    int WriteSync_424720();
    int ReadSync_424850(int dt); // 0x424850
    int M_424A60(int a1, int a2, int a3); // 0x424A60
    int M_424AF0(int* a1, int* a2, int* a3); // 0x424AF0
    int ReadCommand_424430(PTRINT* a1, int* a2, int* a3); // 0x424430
    int WriteCommand_4243A0(PTRINT a1, int a2, unsigned int a3); // 0x4243A0
    void ClosePlayback_4242F0();
    void Reset_423AC0();
    int WriteHeader_423AE0();               // 0x423AE0 write the file header
    int ReadHeader_423D70();               // 0x423D70 read the file header
    int StartPlayback_424240(char* name);     // 0x424240 open for playback
    void Close_4240E0();
    int StartRecord_424110(char* name);
};

// 0x423A70 ctor view of the same 0x54C object as TCommandLog (callers in app/C_vt61DF78.cpp and game/free_game.cpp use this name).
class S423A70 {
public:
    int recording_0;
    int playing_4;
    int file_8;
    char pad_0c[0x14 - 0x0c];
    unsigned char seq_14;
    char pad_15[0x1c - 0x15];
    int log_1c;
    char pad_20[0x420 - 0x20];
    unsigned char field_420;
    char pad_421[0x524 - 0x421];
    int field_524;
    int field_528;
    int field_52c;
    int field_530;
    char pad_534[0x53c - 0x534];
    int field_53c;
    int field_540;
    char pad_544[0x548 - 0x544];
    int field_548;
    S423A70* Init_423A70();
};
