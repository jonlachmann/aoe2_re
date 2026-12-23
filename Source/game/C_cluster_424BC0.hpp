// C_cluster_424BC0 — the 8-byte DirectPlay error reporter: the window handle
// (+0x00) and a last-error slot (+0x04). Ctor 0x424BC0 (C_cluster_424BC0.cpp);
// the report method 0x424C20 (hr, where) is called by the comm object (its
// +0x1604) and the lobby (TLobbyHandler +0x1C, T433550Node/T433550Rep views).
#pragma once
#include "ptrint.h"

#include "Function.hpp"

// was S424BC0
class TDPlayErrorReporter {
public:
    PTRINT hwnd_0;                  // +0x00 hwnd
    int lastError_4;                  // +0x04
    TDPlayErrorReporter* Init_424BC0(PTRINT v);  // 0x424BC0
    void Post_424BE0(int msg, int param);         // 0x424BE0 post WM_USER to the window
    void ReportError_424C20(long hr, const char* where);   // 0x424C20
};
