// TDebugLog — vtable class 0x61E948 (0xCEC logging/device object). Bodies
// live in gfx/C_vt61E948.cpp; the raw vtbl_00 int keeps the guest layout
// natively (no real vptr).
#pragma once
#include "ptrint.h"

#include "Function.hpp"

// vtable 0x61E948 (was C_vt61E948)
class TDebugLog {
public:
    PTRINT vtbl_00;                  // +0x00 vtable 0x61E948
    int timestamp_04;
    int date_time_08;
    int to_file_0c;
    int to_output_10;
    int sequence_14;                 // +0x14 state flag
    int flush_18;
    int opened_1c;                 // +0x1C probe-found flag
    int fallback_20;                 // +0x20 no-name fallback flag
    int start_ms_24;                 // +0x24 elapsed stamp
    int seq_no_28;                 // +0x28 reset by SetSequence_440D00
    int logger_2c;                 // +0x2C logger pointer
    char pad_30[0xbe8 - 0x30];
    char probe_path[0xc68 - 0xbe8];   // +0xBE8 formatted probe path
    char probe_name[0xce8 - 0xc68];   // +0xC68 probe name
    void* file_ce8;              // +0xCE8 probe file handle
    int* M_440F70(PTRINT a1);        // 0x440F70 called with this in ecx (thiscall
                                  // shape) although the callee ignores ecx
    TDebugLog* Init_440A90();
    void SetToFile_440B40(int a1);
    void SetToOutput_440B80(int a1);
    void SetTimestamp_440BC0(PTRINT a1);
    void SetDateTime_440C00(PTRINT a1);
    void SetFlush_440CC0(PTRINT a1);
    void SetSequence_440D00(PTRINT a1);
    void Open_440D40(char* a1, int a2);
    void LogTime_440C40();
    void Close_440F00();
    TDebugLog* D_440B10(int flags);   // 0x440B10 scalar deleting dtor
};
