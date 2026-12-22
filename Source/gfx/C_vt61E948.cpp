// TDebugLog — vtable class 0x61E948 (0xCEC logging/device object).
// Bodies moved out of gfx/free_gfx.cpp by owner evidence: the constructor
// 0x440A90 writes the literal vtable and every body below is called on the
// same object. Raw vtbl_00 stays an int so the native layout is unchanged.
#include "C_vt61E948.hpp"
#include "globals.hpp"   // structure pass 2: named guest data
#include "matched_mem.h"

extern void __cdecl sub_5F90B0(void* p);
extern void __cdecl Hook_4378C0(void* a1, int a2, void* a3);
extern void __cdecl Hook_4378C0_2Arg(void* a1, int a2);
extern unsigned int (__stdcall *cv_61c3c8)();

// 0x440B30 — install the vtable at 0x61E948 and forward to the 0x440F00 body.
#include "game/T440B30.hpp"

// Scalar deleting destructor wrappers.
class Td440b30 {
public:
    void Other_440b30();
};

// 0x440A90 — constructor body of the 0xCEC logging/device object (vtable
// 0x61E948). It clears the +0x04/+0x10/+0x1C/+0x20/+0x24/+0x28/+0x2C scalars and
// the +0xC68/+0xBE8/+0xCE8 tail fields, then drives the matched 0x440D00/
// 0x440BC0/0x440C00/0x440CC0 setters with zero. The original also calls
// 0x440D40(0,1), 0x4378C0(this,"log",0) and 0x440C40(); those three are still
// lifted and omitted here so the body can run natively without stubs.
MATCH_FUNC(0x440A90)
TDebugLog* TDebugLog::Init_440A90()
{
    int zero = 0;
    int* f = (int*)this;
    f[0x24 / 4] = zero;
    f[0x28 / 4] = zero;
    f[0] = 0x61e948;
    f[0x0c / 4] = zero;
    f[0x10 / 4] = zero;
    f[0x20 / 4] = zero;
    f[0x1c / 4] = zero;
    *(unsigned char*)&this->probe_name[0] = 0;
    *(unsigned char*)&this->probe_path[0] = 0;
    f[0xce8 / 4] = zero;
    f[0x2c / 4] = zero;
    SetSequence_440D00(zero);
    SetTimestamp_440BC0(zero);
    SetDateTime_440C00(zero);
    SetFlush_440CC0(zero);
    Open_440D40((char*)zero, 1);
    Hook_4378C0_2Arg(this, (int)g_str_logging_65136C);
    LogTime_440C40();
    return this;
}

// 0x440B10 — scalar deleting destructor of the vtable-0x61E948 class.
MATCH_FUNC(0x440B10)
TDebugLog* TDebugLog::D_440B10(int flags)
{
    ((Td440b30*)this)->Other_440b30();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

MATCH_FUNC(0x440B30)
void T440B30::Other_440B30()
{
    *(void**)this = (void*)0x61E948;
    ((TDebugLog*)this)->Close_440F00();
}

// 0x440B40..0x440CC0 — five toggle setters on the same object: when the +0x2C
// logger is absent, report the new state through the empty 0x4378C0 stub.
extern "C" int* __stdcall sub_440F70(int flag);

MATCH_FUNC(0x440B40)
void TDebugLog::SetToFile_440B40(int a1)
{
    if (logger_2c == 0)
        Hook_4378C0(this, 0x65137c, sub_440F70(a1));
    if (a1)
        to_file_0c = 1;
    else
        to_file_0c = 0;
}

MATCH_FUNC(0x440B80)
void TDebugLog::SetToOutput_440B80(int a1)
{
    if (logger_2c == 0)
        Hook_4378C0(this, 0x651390, sub_440F70(a1));
    if (a1)
        to_output_10 = 1;
    else
        to_output_10 = 0;
}

MATCH_FUNC(0x440BC0)
void TDebugLog::SetTimestamp_440BC0(int a1)
{
    if (logger_2c == 0)
        Hook_4378C0(this, 0x6513a8, sub_440F70(a1));
    if (a1)
        timestamp_04 = 1;
    else
        timestamp_04 = 0;
}

MATCH_FUNC(0x440C00)
void TDebugLog::SetDateTime_440C00(int a1)
{
    if (logger_2c == 0)
        Hook_4378C0(this, 0x6513c4, sub_440F70(a1));
    if (a1)
        date_time_08 = 1;
    else
        date_time_08 = 0;
}

MATCH_FUNC(0x440CC0)
void TDebugLog::SetFlush_440CC0(int a1)
{
    if (logger_2c == 0)
        Hook_4378C0(this, 0x651404, sub_440F70(a1));
    if (a1)
        flush_18 = 1;
    else
        flush_18 = 0;
}

// 0x440C40 — report elapsed milliseconds through the +0x2C logger slot. Read
// timeGetTime, seed a time_t through 0x5FD3A5 and resolve the struct tm through
// 0x5FD245, then form (now - +0x24) as a 64-bit delta scaled by 0.001 into a
// float. When +0x2C is clear, format the tm through 0x5FD16F (or use the 0x651400
// fallback when it is null) and log this object, format 0x6513D8, that string,
// and the elapsed float as a double through the empty 0x4378C0 logger.
extern void __cdecl sub_5FD3A5(int* a1);
extern void* __cdecl sub_5FD245(int* a1);
extern char* __cdecl sub_5FD16F(void* a1);
extern void __cdecl Hook_4378C0_V(int a1, ...);
MATCH_FUNC(0x440C40)
void TDebugLog::LogTime_440C40()
{
    int v5;
    unsigned int v2 = cv_61c3c8();
    sub_5FD3A5(&v5);
    void* v3 = sub_5FD245(&v5);
    unsigned int delta = v2 - (unsigned int)start_ms_24;
    __int64 v6 = (__int64)delta;
    float elapsed = (float)v6 * 0.001f;
    if (logger_2c != 0)
        return;
    char* date;
    if (v3 == 0)
        date = g_str_x_651400;
    else
        date = sub_5FD16F(v3);
    Hook_4378C0_V((int)this, (int)g_str_time_s_f_sec_elapsed_6513D8, (int)date,
                  (double)elapsed);
}

MATCH_FUNC(0x440D00)
void TDebugLog::SetSequence_440D00(int a1)
{
    if (a1 != 0)
    {
        sequence_14 = 1;
        seq_no_28 = 0;
    }
    else
        sequence_14 = 0;
    if (logger_2c == 0)
        Hook_4378C0(this, 0x651420, M_440F70(a1));
}

// Native scaffolding for the two still-lifted 0x440A90 tail calls: the empty
// logger 0x440D40(0,1) and the 0x440C40 finaliser.
extern void* __cdecl sub_5FCE01(char* a1, char* a2);
extern void __cdecl sub_4378C0(int a1, ...);
extern int __cdecl sub_5FCE14(char* dst, char* fmt, ...);
#pragma intrinsic(strcpy)

// 0x440D40 — probe for a free 0x66955C-named file. Copy a2 into +0xC68 (or the
// 0x6514A8 default when the buffer is empty), then, when +0x0C is set and the
// +0x1C/+0x20 probe flags allow a retry, stamp timeGetTime into +0x24 and scan
// 25 names: with a3, the 0x651164 prefix is included; without it, only the name
// and 0x66955C suffix. Each candidate opens through 0x5FCE01(path,"wt"); the
// first hit sets +0x1C, logs the path through 0x4378C0 and reports elapsed time
// through LogTime_440C40. A second c:\ fallback loop tries the same 25 slots, then
// sets +0x20/+0x1C on exhaustion and returns. Exhaustion in either loop ends the
// member; hit paths set +0x1C before the log and elapsed-time report.
MATCH_FUNC(0x440D40)
void TDebugLog::Open_440D40(char* a1, int a2)
{
    char* v4 = probe_name;
    if (a1 == 0)
    {
        if (*v4 == 0)
            strcpy(v4, g_str_aoelog_6514A8);
    }
    else
        strcpy(v4, a1);
    if (to_file_0c != 0 && (opened_1c == 0 || fallback_20 != 0))
    {
        start_ms_24 = (int)cv_61c3c8();
        for (int i = 1; i <= 25; i++)
        {
            if (a2 != 0)
            {
                if (i == 1)
                    sub_5FCE14(probe_path, "%s%s%s.txt",
                               g_str_c_651164, v4,
                               g_66955C);
                else
                    sub_5FCE14(probe_path, "%s%s%s%.2d.txt",
                               g_str_c_651164, v4,
                               g_66955C, i - 1);
            }
            else
            {
                if (i == 1)
                    sub_5FCE14(probe_path, "%s%s.txt", v4,
                               g_66955C);
                else
                    sub_5FCE14(probe_path, "%s%s%.2d.txt", v4,
                               g_66955C, i - 1);
            }
            void* p = sub_5FCE01(probe_path, g_str_wt_651488);
            file_ce8 = p;
            if (p != 0)
            {
                opened_1c = 1;
                sub_4378C0((int)this, (int)g_str_log_file_s_is_opened_651454,
                           (int)ADDR((char*)this + 0xbe8));
                LogTime_440C40();
                return;
            }
        }
        for (int j = 1; j <= 25; j++)
        {
            if (j == 1)
                sub_5FCE14(probe_path, "c:\\%s.txt", v4);
            else
                sub_5FCE14(probe_path, "c:\\%s%.2d.txt", v4, j - 1);
            void* p = sub_5FCE01(probe_path, g_str_wt_651488);
            file_ce8 = p;
            if (p != 0)
            {
                opened_1c = 1;
                sub_4378C0((int)this, (int)g_str_log_file_s_is_opened_651454,
                           (int)ADDR((char*)this + 0xbe8));
                LogTime_440C40();
                return;
            }
        }
        fallback_20 = 1;
        opened_1c = 0;
    }
}
#pragma function(strcpy)

// 0x440F00 — teardown body: only with +0x0C set, log the probe path, run the
// 0x440C40 probe close, log the clear state, then fclose/clear +0xCE8 and
// clear the +0x1C found flag.
extern "C" int __cdecl sub_5FCD00(void* f);   // fclose
MATCH_FUNC(0x440F00)
void TDebugLog::Close_440F00()
{
    if (to_file_0c)
    {
        if (probe_path && !logger_2c)
            Hook_4378C0(this, (int)g_str_closing_debug_log_file_s_6514C4, probe_path);
        LogTime_440C40();
        if (!logger_2c)
            Hook_4378C0_2Arg(this, (int)g_str_log_file_is_closed_6514B0);
        if (file_ce8)
        {
            sub_5FCD00(file_ce8);
            file_ce8 = 0;
        }
        opened_1c = 0;
    }
}

// 0x440F70 — stdcall: the log-format table for flag (0x6514FC set / 0x6514E4
// clear) passed to the 0x4378C0 logger by the probe members above.
extern int g_6514FC;
extern int g_6514E4;
MATCH_FUNC(0x440F70)
extern "C" int* __stdcall sub_440F70(int flag)
{
    return flag ? &g_6514FC : &g_6514E4;
}
