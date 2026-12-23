// win32_imports.hpp — the Win32 / multimedia / COM imports the matched bodies call: one
// prototype per import (structure pass 4). The TUs used to declare their own, with handle
// parameters as int or void*, pointer parameters as their own POINT/RECT/record views and
// some return types as int vs unsigned; here handles are void*, pointers to records void*
// (any object pointer converts), strings const char*, and the rest the common spelling.
// Not here yet: SelectObject, SelectClipRgn, SetBkMode, SetTextColor, GetNearestPaletteIndex
// and GetTextMetricsA keep per-TU prototypes: some TUs hold their HDC / HFONT / HRGN as int
// (TDrawArea::GetDC_45FE50, TPanel::clip_rgn_8c, the cv_ IAT-slot pointers), the others as
// void*; one prototype needs the GDI handles typed first (docs/type_consolidation.md, pass 4).
// Real `extern "C" __declspec(dllimport)` prototypes: VC6 calls through the IAT slot and
// caches it in a register (docs/agent_brief.md, proven fixes).
#pragma once
#include "ptrint.h"

extern "C" __declspec(dllimport) int __stdcall BringWindowToTop(int hwnd);
extern "C" __declspec(dllimport) long __stdcall CallWindowProcA(void* prev, void* hwnd, unsigned msg, UPTRINT wp, long lp);
extern "C" __declspec(dllimport) char* __stdcall CharUpperA(char* s);
extern "C" __declspec(dllimport) int __stdcall ClientToScreen(void* hwnd, void* pt);
extern "C" __declspec(dllimport) int __stdcall CloseClipboard(void);
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* h);
extern "C" __declspec(dllimport) long __stdcall CoCreateGuid(void* guid);
extern "C" __declspec(dllimport) long __stdcall CoCreateInstance(void* clsid, void* outer, unsigned long ctx, void* iid, void* out);
extern "C" __declspec(dllimport) long __stdcall CoInitialize(void* reserved);
extern "C" __declspec(dllimport) void __stdcall CoUninitialize(void);
extern "C" __declspec(dllimport) int __stdcall CompareStringA(unsigned long lcid, unsigned long flags, const char* s1, int n1, const char* s2, int n2);
extern "C" __declspec(dllimport) void* __stdcall CreateFileA(const char* name, unsigned long access, unsigned long share, void* sa, unsigned long disp, unsigned long flags, void* tmpl);
extern "C" __declspec(dllimport) void* __stdcall CreateFileMappingA(void* file, void* sa, unsigned long prot, unsigned long hi, unsigned long lo, const char* name);
extern "C" __declspec(dllimport) void* __stdcall CreateICA(const char* d, const char* dev, const char* o, const void* dm);
extern "C" __declspec(dllimport) int __stdcall CreateMutexA(int attrs, int owner, PTRINT name);
extern "C" __declspec(dllimport) void* __stdcall CreatePalette(const void* pal);
extern "C" __declspec(dllimport) void* __stdcall CreatePen(int style, int width, unsigned long color);
extern "C" __declspec(dllimport) void* __stdcall CreateSemaphoreA(void* sa, long init, long max, const char* name);
extern "C" __declspec(dllimport) void* __stdcall CreateWindowExA(unsigned long ex, const char* cls, const char* name, unsigned long style, int x, int y, int w, int h, void* parent, void* menu, void* inst, void* param);
extern "C" __declspec(dllimport) int __stdcall DefWindowProcA(void* hwnd, unsigned msg, int wp, PTRINT lp);
extern "C" __declspec(dllimport) int __stdcall DeleteDC(void* dc);
extern "C" __declspec(dllimport) int __stdcall DeleteFileA(const char* a1);
extern "C" __declspec(dllimport) int __stdcall DeleteObject(void* h);
extern "C" __declspec(dllimport) int __stdcall DestroyWindow(void* hwnd);
extern "C" __declspec(dllimport) int __stdcall DispatchMessageA(void* msg);
extern "C" __declspec(dllimport) int __stdcall DrawTextA(void* dc, const char* s, int n, int* rc, unsigned fmt);
extern "C" __declspec(dllimport) int __stdcall DrawTextExA(PTRINT dc, char* text, int n, void* r, unsigned fmt, void* params);
extern "C" __declspec(dllimport) int __stdcall FindClose(void* h);
extern "C" __declspec(dllimport) void* __stdcall FindFirstFileA(const char* name, void* data);
extern "C" __declspec(dllimport) int __stdcall FindNextFileA(void* h, void* data);
extern "C" __declspec(dllimport) void* __stdcall FindResourceA(void* mod, const char* name, const char* type);
extern "C" __declspec(dllimport) void* __stdcall FindWindowA(const char* cls, const char* name);
extern "C" __declspec(dllimport) int __stdcall FreeLibrary(int module);           // HMODULE as int, as ProgInfo::hInstance_410 and Hook_473AE0 keep it
extern "C" __declspec(dllimport) void* __stdcall GetActiveWindow(void);
extern "C" __declspec(dllimport) short __stdcall GetAsyncKeyState(int k);
extern "C" __declspec(dllimport) unsigned __stdcall GetCaretBlinkTime(void);
extern "C" __declspec(dllimport) int __stdcall GetClientRect(void* hwnd, void* r);
extern "C" __declspec(dllimport) void* __stdcall GetClipboardData(unsigned fmt);
extern "C" __declspec(dllimport) void* __stdcall GetCurrentProcess(void);
extern "C" __declspec(dllimport) void* __stdcall GetCurrentThread(void);
extern "C" __declspec(dllimport) int __stdcall GetCursorPos(void* pt);
extern "C" __declspec(dllimport) void* __stdcall GetDC(void* hwnd);
extern "C" __declspec(dllimport) int __stdcall GetDateFormatA(unsigned long locale, unsigned long flags, const void* date, const char* fmt, char* out, int len);
extern "C" __declspec(dllimport) int __stdcall GetDeviceCaps(void* dc, int index);
extern "C" __declspec(dllimport) unsigned __stdcall GetDriveTypeA(const char* root);
extern "C" __declspec(dllimport) void* __stdcall GetFocus(void);
extern "C" __declspec(dllimport) void* __stdcall GetForegroundWindow(void);
extern "C" __declspec(dllimport) int __stdcall GetKeyNameTextA(long lparam, char* buf, int size);
extern "C" __declspec(dllimport) short __stdcall GetKeyState(int vk);
extern "C" __declspec(dllimport) int __stdcall GetKeyboardState(unsigned char* keys);
extern "C" __declspec(dllimport) int __stdcall GetLastActivePopup(PTRINT hwnd);
extern "C" __declspec(dllimport) unsigned long __stdcall GetLastError(void);
extern "C" __declspec(dllimport) int __stdcall GetMessageA(void* msg, void* hwnd, unsigned lo, unsigned hi);
extern "C" __declspec(dllimport) unsigned long __stdcall GetModuleFileNameA(void* mod, char* buf, unsigned long size);
extern "C" __declspec(dllimport) void* __stdcall GetModuleHandleA(const char* name);
extern "C" __declspec(dllimport) int __stdcall GetObjectA(void* h, int n, void* out);
extern "C" __declspec(dllimport) unsigned __stdcall GetPaletteEntries(void* pal, unsigned start, unsigned n, void* out);
extern "C" __declspec(dllimport) void* __stdcall GetParent(void* hwnd);
extern "C" __declspec(dllimport) unsigned long __stdcall GetPriorityClass(void* process);
extern "C" __declspec(dllimport) void* __stdcall GetStockObject(int i);
extern "C" __declspec(dllimport) unsigned long __stdcall GetSysColor(int index);
extern "C" __declspec(dllimport) int __stdcall GetSystemMetrics(int index);
extern "C" __declspec(dllimport) unsigned __stdcall GetSystemPaletteEntries(void* dc, unsigned start, unsigned n, void* out);
extern "C" __declspec(dllimport) unsigned __stdcall GetTempFileNameA(const char* path, const char* prefix, unsigned unique, char* name);
extern "C" __declspec(dllimport) unsigned long __stdcall GetTempPathA(unsigned long n, char* buf);
extern "C" __declspec(dllimport) int __stdcall GetTextExtentPoint32A(void* dc, const char* s, int n, int* size);
extern "C" __declspec(dllimport) int __stdcall GetThreadPriority(void* thread);
extern "C" __declspec(dllimport) int __stdcall GetTimeFormatA(unsigned long locale, unsigned long flags, const void* time, const char* fmt, char* out, int len);
extern "C" __declspec(dllimport) int __stdcall GetVolumeInformationA(const char* root, char* volName, unsigned volNameSize, unsigned long* serial, unsigned long* maxLen, unsigned long* flags, char* fsName, unsigned fsNameSize);
extern "C" __declspec(dllimport) long __stdcall GetWindowLongA(void* hwnd, int index);
extern "C" __declspec(dllimport) int __stdcall GetWindowRect(void* hwnd, void* r);
extern "C" __declspec(dllimport) int __stdcall GetWindowThreadProcessId(void* hwnd, int* pid);
extern "C" __declspec(dllimport) void* __stdcall GlobalAlloc(unsigned flags, unsigned long size);
extern "C" __declspec(dllimport) void* __stdcall GlobalFree(void* mem);
extern "C" __declspec(dllimport) void* __stdcall GlobalHandle(const void* p);
extern "C" __declspec(dllimport) void* __stdcall GlobalLock(void* h);
extern "C" __declspec(dllimport) void __stdcall GlobalMemoryStatus(void* ms);
extern "C" __declspec(dllimport) void* __stdcall GlobalReAlloc(void* h, unsigned long n, unsigned flags);
extern "C" __declspec(dllimport) int __stdcall GlobalUnlock(void* h);
extern "C" __declspec(dllimport) int __stdcall InvalidateRect(void* hwnd, void* rect, int erase);
extern "C" __declspec(dllimport) int __stdcall IsClipboardFormatAvailable(unsigned fmt);
extern "C" __declspec(dllimport) int __stdcall IsDBCSLeadByte(unsigned char c);
extern "C" __declspec(dllimport) int __stdcall IsIconic(void* hwnd);
extern "C" __declspec(dllimport) int __stdcall IsWindow(void* hwnd);
extern "C" __declspec(dllimport) int __stdcall KillTimer(void* hwnd, unsigned id);
extern "C" __declspec(dllimport) int __stdcall LineTo(void* dc, int x, int y);
extern "C" __declspec(dllimport) void* __stdcall LoadCursorA(void* inst, const char* name);
extern "C" __declspec(dllimport) PTRINT __stdcall LoadIconA(PTRINT inst, void* name);
extern "C" __declspec(dllimport) int __stdcall LoadLibraryA(const char* name);
extern "C" __declspec(dllimport) void* __stdcall LoadResource(void* mod, void* res);
extern "C" __declspec(dllimport) int __stdcall LoadStringA(int a1, UPTRINT a2, char* a3, int a4);
extern "C" __declspec(dllimport) void* __stdcall LockResource(void* h);
extern "C" __declspec(dllimport) void* __stdcall MapViewOfFile(void* map, unsigned long access, unsigned long hi, unsigned long lo, unsigned long n);
extern "C" __declspec(dllimport) unsigned __stdcall MapVirtualKeyA(unsigned code, unsigned type);
extern "C" __declspec(dllimport) int __stdcall MessageBeep(unsigned type);
extern "C" __declspec(dllimport) int __stdcall MoveToEx(void* dc, int x, int y, void* pt);
extern "C" __declspec(dllimport) int __stdcall MoveWindow(void* hwnd, int x, int y, int w, int h, int repaint);
extern "C" __declspec(dllimport) int __stdcall OpenClipboard(void* hwnd);
extern "C" __declspec(dllimport) int __stdcall OpenFile(const char* name, void* of, unsigned style);
extern "C" __declspec(dllimport) void __stdcall OutputDebugStringA(const char* s);
extern "C" __declspec(dllimport) int __stdcall PeekMessageA(void* msg, void* hwnd, unsigned lo, unsigned hi, unsigned remove);
extern "C" __declspec(dllimport) int __stdcall PostMessageA(void* h, unsigned m, unsigned w, long l);
extern "C" __declspec(dllimport) void __stdcall PostQuitMessage(int code);
extern "C" __declspec(dllimport) unsigned __stdcall RealizePalette(void* dc);
extern "C" __declspec(dllimport) long __stdcall RegCloseKey(void* key);
extern "C" __declspec(dllimport) long __stdcall RegCreateKeyExA(void* key, const char* sub, unsigned long res, char* cls, unsigned long opt, unsigned long sam, void* sa, void** out, unsigned long* disp);
extern "C" __declspec(dllimport) long __stdcall RegQueryValueExA(void* key, const char* name, unsigned long* res, unsigned long* type, unsigned char* data, unsigned long* cb);
extern "C" __declspec(dllimport) short __stdcall RegisterClassA(void* wc);
extern "C" __declspec(dllimport) int __stdcall ReleaseDC(void* hwnd, void* dc);
extern "C" __declspec(dllimport) int __stdcall ReleaseMutex(PTRINT h);
extern "C" __declspec(dllimport) int __stdcall ReleaseSemaphore(void* h, long n, long* prev);
extern "C" __declspec(dllimport) int __stdcall ResizePalette(void* pal, unsigned n);
extern "C" __declspec(dllimport) int __stdcall ScreenToClient(void* hwnd, void* pt);
extern "C" __declspec(dllimport) void* __stdcall SelectPalette(void* dc, void* pal, int bg);
extern "C" __declspec(dllimport) int __stdcall SendMessageA(void* hwnd, unsigned msg, UPTRINT wp, PTRINT lp);
extern "C" __declspec(dllimport) unsigned long __stdcall SetBkColor(void* dc, unsigned long c);
extern "C" __declspec(dllimport) void* __stdcall SetCapture(void* hwnd);
extern "C" __declspec(dllimport) unsigned long __stdcall SetClassLongA(void* hwnd, int index, long v);
extern "C" __declspec(dllimport) void* __stdcall SetCursor(void* cursor);
extern "C" __declspec(dllimport) int __stdcall SetCursorPos(int x, PTRINT y);
extern "C" __declspec(dllimport) void* __stdcall SetFocus(void* hwnd);
extern "C" __declspec(dllimport) int __stdcall SetForegroundWindow(PTRINT hwnd);
extern "C" __declspec(dllimport) void __stdcall SetLastError(unsigned long a1);
extern "C" __declspec(dllimport) unsigned __stdcall SetPaletteEntries(void* pal, unsigned start, unsigned count, void* entries);
extern "C" __declspec(dllimport) int __stdcall SetPriorityClass(void* process, unsigned long cls);
extern "C" __declspec(dllimport) int __stdcall SetRect(void* rc, int l, int t, int r, int b);
extern "C" __declspec(dllimport) int __stdcall SetSysColors(int n, const int* elems, const unsigned long* vals);
extern "C" __declspec(dllimport) int __stdcall SetThreadPriority(void* thread, int prio);
extern "C" __declspec(dllimport) unsigned __stdcall SetTimer(void* h, unsigned id, unsigned ms, void* proc);
extern "C" __declspec(dllimport) long __stdcall SetWindowLongA(void* hwnd, int index, long v);
extern "C" __declspec(dllimport) int __stdcall SetWindowPos(void* hwnd, void* after, int x, int y, int w, int h, unsigned flags);
extern "C" __declspec(dllimport) int __stdcall SetWindowTextA(void* hwnd, const char* text);
extern "C" __declspec(dllimport) int __stdcall ShowWindow(void* hwnd, int cmd);
extern "C" __declspec(dllimport) int __stdcall SystemParametersInfoA(unsigned a, unsigned b, void* c, unsigned d);
extern "C" __declspec(dllimport) int __stdcall TextOutA(void* dc, int x, PTRINT y, const char* s, int n);
extern "C" __declspec(dllimport) int __stdcall TranslateMessage(void* msg);
extern "C" __declspec(dllimport) int __stdcall UnmapViewOfFile(const void* p);
extern "C" __declspec(dllimport) int __stdcall UpdateWindow(void* hwnd);
extern "C" __declspec(dllimport) int __stdcall ValidateRect(void* hwnd, void* rect);
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(void* h, unsigned long ms);
extern "C" __declspec(dllimport) unsigned __stdcall WinExec(const char* cmd, unsigned show);
extern "C" __declspec(dllimport) int __stdcall WinHelpA(void* hwnd, const char* file, unsigned cmd, unsigned long data);
extern "C" __declspec(dllimport) long __stdcall _hread(int fh, void* buf, long n);
extern "C" __declspec(dllimport) int __stdcall _lclose(int fh);
extern "C" __declspec(dllimport) long __stdcall _llseek(int fh, long off, int origin);
extern "C" __declspec(dllimport) unsigned __stdcall mciGetErrorStringA(int err, char* buf, unsigned len);
extern "C" __declspec(dllimport) int __stdcall mciSendCommandA(int a1, unsigned a2, unsigned a3, PTRINT a4);
extern "C" __declspec(dllimport) unsigned __stdcall mixerClose(int hmx);
extern "C" __declspec(dllimport) int __stdcall mixerGetControlDetailsA(int a1, void* a2, int a3);
extern "C" __declspec(dllimport) int __stdcall mixerGetLineControlsA(int a1, void* a2, int a3);
extern "C" __declspec(dllimport) int __stdcall mixerGetLineInfoA(int a1, void* a2, int a3);
extern "C" __declspec(dllimport) unsigned __stdcall mixerGetNumDevs(void);
extern "C" __declspec(dllimport) int __stdcall mixerOpen(int* a1, unsigned a2, int a3, int a4, int a5);
extern "C" __declspec(dllimport) unsigned long __stdcall timeGetTime(void);
extern "C" __declspec(dllimport) int __cdecl wsprintfA(char* buf, const char* fmt, ...);

// IAT slots some bodies call through as function-pointer globals (one declaration per slot;
// the guest-image storage behind them is seeded by Scripts/build_matched.sh, the native host
// installs trampolines into the ones the boot path uses: Source/host/matched_imports.cpp).
extern int (__stdcall *g_iat_SelectObject_61C038)(void* dc, int obj);   // 0x61C038 SelectObject
extern int (__stdcall *g_iat_CreateFontIndirectA_61C03C)(void* a1);   // 0x61C03C CreateFontIndirectA
extern int (__stdcall *g_iat_GetStockObject_61C040)(int a1);   // 0x61C040 GetStockObject
extern int (__stdcall *g_iat_GetPaletteEntries_61C05C)(void* a1, int a2, int a3, void* a4);   // 0x61C05C GetPaletteEntries
extern void (__stdcall *g_iat_SelectClipRgn_61C06C)(int dc, int rgn);   // 0x61C06C SelectClipRgn
extern void (__stdcall *g_iat_SetBkMode_61C074)(int dc, int mode);   // 0x61C074 SetBkMode
extern void (__stdcall *g_iat_TextOutA_61C078)(int dc, int x, int y, const char* text, int len);   // 0x61C078 TextOutA
extern void (__stdcall *g_iat_SetTextColor_61C07C)(int dc, int color);   // 0x61C07C SetTextColor
extern void (__stdcall *g_iat_GetTextExtentPoint32A_61C080)(int hdc, char* text, int len, int* size);   // 0x61C080 GetTextExtentPoint32A
extern void (__stdcall *g_iat_SetBkColor_61C084)(int a1, int a2);   // 0x61C084 SetBkColor
extern int (__stdcall *g_iat_CreateRectRgn_61C088)(int a1, int a2, int a3, int a4);   // 0x61C088 CreateRectRgn
extern int (__stdcall *g_iat_DeleteObject_61C098)(void* a1);   // 0x61C098 DeleteObject
extern int (__stdcall *g_iat_GetTextMetricsA_61C0A0)(int hdc, void* tm);   // 0x61C0A0 GetTextMetricsA
extern void (__stdcall *g_iat_GlobalFree_61C168)(void* a1);   // 0x61C168 GlobalFree
extern int (__stdcall *g_iat_MulDiv_61C1A4)(int a1, int a2, int a3);   // 0x61C1A4 MulDiv
extern unsigned long (__stdcall *g_iat_GetCurrentDirectoryA_61C1B4)(unsigned long n, char* buf);   // 0x61C1B4 GetCurrentDirectoryA
extern void (__stdcall *g_iat_InvalidateRect_61C278)(void* hwnd, int rect, int erase);   // 0x61C278 InvalidateRect
extern int (__stdcall *g_iat_GetWindowTextA_61C280)(void* hwnd, PTRINT buf, int n);   // 0x61C280 GetWindowTextA
extern void (__stdcall *g_iat_SetCursor_61C284)(int cursor);   // 0x61C284 SetCursor
extern void (__stdcall *g_iat_SetClassLongA_61C288)(void* hwnd, int index, int value);   // 0x61C288 SetClassLongA
extern int (__stdcall *g_iat_FillRect_61C294)(void* dc, void* rect, int brush);   // 0x61C294 FillRect
extern int (__stdcall *g_iat_IsIconic_61C2A0)(int a1);   // 0x61C2A0 IsIconic
extern void* (__stdcall *g_iat_GetDC_61C2B0)(void* a1);   // 0x61C2B0 GetDC
extern void (__stdcall *g_iat_ReleaseDC_61C2B4)(void* a1, void* a2);   // 0x61C2B4 ReleaseDC
extern short (__stdcall *g_iat_GetKeyState_61C2C0)(int a1);   // 0x61C2C0 GetKeyState
extern int (__stdcall *g_iat_GetClientRect_61C2C4)(void* hwnd, void* rect);   // 0x61C2C4 GetClientRect
extern int (__stdcall *g_iat_UpdateWindow_61C2CC)(void* hwnd);   // 0x61C2CC UpdateWindow
extern int (__stdcall *g_iat_CharUpperA_61C2D8)(char* a1);   // 0x61C2D8 CharUpperA
extern void (__stdcall *g_iat_DestroyWindow_61C2EC)(void* a1);   // 0x61C2EC DestroyWindow
extern int (__stdcall *g_iat_SendMessageA_61C2F4)(void* hwnd, int msg, PTRINT w, PTRINT l);   // 0x61C2F4 SendMessageA
extern void (__stdcall *g_iat_ShowWindow_61C2FC)(void* a1, int a2);   // 0x61C2FC ShowWindow
extern int (__stdcall *g_iat_SetFocus_61C300)(void* hwnd);   // 0x61C300 SetFocus
extern int (__stdcall *g_iat_SetTimer_61C304)(void* hwnd, int id, int ms, void* proc);   // 0x61C304 SetTimer
extern int (__stdcall *g_iat_LoadCursorA_61C308)(int a1, int a2);   // 0x61C308 LoadCursorA
extern int (__stdcall *g_iat_IsWindow_61C30C)(void* hwnd);   // 0x61C30C IsWindow
extern int (__stdcall *g_iat_KillTimer_61C314)(void* a1, int a2);   // 0x61C314 KillTimer
extern void (__stdcall *g_iat_SetWindowTextA_61C318)(int a1, char* a2);   // 0x61C318 SetWindowTextA
extern int (__stdcall *g_iat_SetCapture_61C31C)(int a1);   // 0x61C31C SetCapture
extern int (__stdcall *g_iat_ReleaseCapture_61C320)();   // 0x61C320 ReleaseCapture
extern int (__stdcall *g_iat_GetCapture_61C324)();   // 0x61C324 GetCapture
extern int (__stdcall *g_iat_PostMessageA_61C32C)(void* hwnd, int msg, int w, unsigned int l);   // 0x61C32C PostMessageA
extern int (__stdcall *g_iat_CallWindowProcA_61C364)(int proc, void* hwnd, int msg, PTRINT w, UPTRINT l);   // 0x61C364 CallWindowProcA
extern void* (__stdcall *g_iat_GetWindowLongA_61C370)(int a1, int a2);   // 0x61C370 GetWindowLongA
extern int (__stdcall *g_iat_CreateWindowExA_61C398)(int ex, char* cls, char* name, int style, int x, int y, int w, int h, int parent, int menu, int inst, void* param);   // 0x61C398 CreateWindowExA
extern void* (__stdcall *g_iat_GetFocus_61C39C)();   // 0x61C39C GetFocus
extern int (__stdcall *g_iat_timeGetTime_61C3C8)();   // 0x61C3C8 timeGetTime
extern int (__stdcall *g_iat_mixerSetControlDetails_61C3D4)(int a1, int* a2, int a3);   // 0x61C3D4 mixerSetControlDetails
extern void (__stdcall *g_iat_CoCreateGuid_61C404)(void* cs);   // 0x61C404 CoCreateGuid
