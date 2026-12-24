// The Windows calls the game makes before it has a window: registry, language.dll strings,
// timers, memory, small system queries. Imports bind to these by name (native_bind.py); what is
// missing still reports itself as `stub: NAME`. Windows, input, drawing and sound belong to the
// SDL3 backend (docs/sdl3_port_plan.md), not here.
//
// Types: a handle is a small number, because the game often keeps one in an int. Win32's 32-bit
// `unsigned long` is `unsigned` here: callers' structs and out parameters are read as 32 bits.
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include <time.h>
#include <unistd.h>
#include <string>
#include <vector>

void* fopen_5FCE01(const char* name, const char* mode);   // matched_files.cpp: finds names in any case
typedef unsigned char u8;

static __thread unsigned g_last_error;
extern "C" void SetLastError(unsigned long e) { g_last_error = (unsigned)e; }
extern "C" unsigned long GetLastError() { return g_last_error; }

// ---- time
extern "C" unsigned timeBeginPeriod(unsigned) { return 0; }
extern "C" unsigned timeEndPeriod(unsigned) { return 0; }
unsigned (*g_test_clock)();      // host/world_test.cpp
extern "C" unsigned long timeGetTime()
{
    if (g_test_clock)
        return g_test_clock();
    timespec t;
    clock_gettime(CLOCK_MONOTONIC, &t);
    // The game compares these as signed numbers, which goes wrong (chat lines vanish) on a computer that has been on for
    // 25 days. So the clock is that of this run, from somewhere in the first three days: maps are seeded with it.
    unsigned long long now = t.tv_sec * 1000ull + t.tv_nsec / 1000000;
    static const unsigned long long start = now - 60000 - (unsigned long long)time(0) * 7919 % (1u << 28);
    return (unsigned)(now - start);
}
extern "C" unsigned long GetTickCount() { return timeGetTime(); }

// ---- memory. A handle is the pointer itself, so locking gives it back.
extern "C" void* GlobalAlloc(unsigned, unsigned long n) { return calloc(1, n * 2 + 64); }
extern "C" void* GlobalFree(void* p) { free(p); return 0; }
extern "C" void* GlobalLock(void* p) { return p; }
extern "C" int GlobalUnlock(void*) { return 1; }
extern "C" void* GlobalHandle(const void* p) { return (void*)p; }
extern "C" void* GlobalReAlloc(void* p, unsigned long n, unsigned) { return realloc(p, n * 2 + 64); }

// Eight 32-bit fields. The game asks for 64 MB in all: report plenty that still fits a signed int.
extern "C" void GlobalMemoryStatus(void* out)
{
    unsigned* m = (unsigned*)out;
    m[0] = 32;
    m[1] = 25;
    m[2] = m[4] = m[6] = 0x7fff0000;
    m[3] = m[5] = m[7] = 0x60000000;
}

// ---- registry: one text file in the run folder, a value a line: key<TAB>name<TAB>type<TAB>hex
struct RegValue { std::string key, name; unsigned type; std::string data; };
static std::vector<RegValue> g_reg;
static std::vector<std::string> g_reg_keys;
static const char REG_FILE[] = "registry.txt";
static const char GAME_KEY[] = "HKLM\\Software\\Microsoft\\Microsoft Games\\Age of Empires\\2.0";

static RegValue* RegFind(const std::string& key, const char* name)
{
    for (size_t i = 0; i < g_reg.size(); i++)
        if (!strcasecmp(g_reg[i].key.c_str(), key.c_str()) && !strcasecmp(g_reg[i].name.c_str(), name))
            return &g_reg[i];
    return 0;
}

static void RegPut(const std::string& key, const char* name, unsigned type, const void* data, unsigned n)
{
    RegValue* v = RegFind(key, name);
    if (!v) {
        g_reg.push_back(RegValue());
        v = &g_reg.back();
        v->key = key;
        v->name = name;
    }
    v->type = type;
    v->data.assign((const char*)data, n);
}

static void RegLoad()
{
    static bool done;
    if (done)
        return;
    done = true;
    // What the installer and a five second measurement on the first run would have left.
    unsigned mhz = 1000;
    RegPut(GAME_KEY, "Processor Speed", 4, &mhz, 4);
    FILE* f = fopen(REG_FILE, "r");
    if (!f)
        return;
    char line[4096];
    while (fgets(line, sizeof line, f)) {
        char* key = strtok(line, "\t\n");
        char* name = strtok(0, "\t\n");
        char* type = strtok(0, "\t\n");
        char* hex = strtok(0, "\t\n");
        if (!key || !name || !type)
            continue;
        std::string data;
        unsigned b;
        for (; hex && sscanf(hex, "%2x", &b) == 1; hex += 2)
            data += (char)b;
        RegPut(key, name, (unsigned)atoi(type), data.data(), (unsigned)data.size());
    }
    fclose(f);
}

static bool RegSave()
{
    std::string tmp = std::string(REG_FILE) + ".new";
    FILE* f = fopen(tmp.c_str(), "w");
    if (!f)
        return false;
    for (size_t i = 0; i < g_reg.size(); i++) {
        const RegValue& v = g_reg[i];
        fprintf(f, "%s\t%s\t%u\t", v.key.c_str(), v.name.c_str(), v.type);
        for (size_t k = 0; k < v.data.size(); k++)
            fprintf(f, "%02x", (u8)v.data[k]);
        fputc('\n', f);
    }
    bool ok = !ferror(f);
    return fclose(f) == 0 && ok && rename(tmp.c_str(), REG_FILE) == 0;
}

static const std::string* RegKey(void* h)
{
    size_t i = (size_t)h - 1;
    return i < g_reg_keys.size() ? &g_reg_keys[i] : 0;
}

extern "C" long RegCreateKeyExA(void* root, const char* sub, unsigned long, char*, unsigned long, unsigned long,
                                void*, void** out, unsigned* disposition)
{
    RegLoad();
    unsigned r = (unsigned)(size_t)root;
    std::string key = r == 0x80000001 ? "HKCU" : r == 0x80000002 ? "HKLM" : "";
    if (key.empty()) {
        const std::string* base = RegKey(root);
        if (!base)
            return 6;   // ERROR_INVALID_HANDLE
        key = *base;
    }
    g_reg_keys.push_back(key + "\\" + sub);
    *out = (void*)g_reg_keys.size();
    if (disposition)
        *disposition = 2;   // REG_OPENED_EXISTING_KEY
    return 0;
}

extern "C" long RegCloseKey(void*) { return 0; }

extern "C" long RegSetValueExA(void* h, const char* name, unsigned long, unsigned long type, const void* data,
                               unsigned long n)
{
    const std::string* key = RegKey(h);
    if (!key)
        return 6;
    RegPut(*key, name, (unsigned)type, data, (unsigned)n);
    return RegSave() ? 0 : 5;
}

extern "C" long RegQueryValueExA(void* h, const char* name, unsigned*, unsigned* type, u8* data, unsigned* n)
{
    const std::string* key = RegKey(h);
    if (!key)
        return 6;
    const RegValue* v = RegFind(*key, name);
    if (!v)
        return 2;   // ERROR_FILE_NOT_FOUND
    unsigned have = n ? *n : 0, need = (unsigned)v->data.size();
    if (type)
        *type = v->type;
    if (n)
        *n = need;
    if (!data)
        return 0;
    if (have < need)
        return 234;   // ERROR_MORE_DATA
    memcpy(data, v->data.data(), need);
    return 0;
}

// ---- libraries. None can run here; language.dll is read for its string table.
struct Library { std::string name; std::vector<u8> file; };
static std::vector<Library*> g_libs;
enum { FIRST_LIB = 0x10000000 };   // clear of the game's own module handle, 0x400000

extern "C" int LoadLibraryA(const char* name)
{
    for (size_t i = 0; i < g_libs.size(); i++)
        if (!strcasecmp(g_libs[i]->name.c_str(), name))
            return FIRST_LIB + (int)i;
    FILE* f = (FILE*)fopen_5FCE01(name, "rb");
    if (!f) {
        g_last_error = 126;   // ERROR_MOD_NOT_FOUND
        return 0;
    }
    Library* l = new Library;
    l->name = name;
    u8 buf[65536];
    for (size_t n; (n = fread(buf, 1, sizeof buf, f)) > 0;)
        l->file.insert(l->file.end(), buf, buf + n);
    fclose(f);
    g_libs.push_back(l);
    return FIRST_LIB + (int)g_libs.size() - 1;
}

extern "C" int FreeLibrary(int) { return 1; }

// EBUEula.dll shows Microsoft's licence on the first run and answers 1 once it is accepted.
// It is x86 code; the user accepted the licence when they installed the game.
static int EbuEula(void*, char*, char*, int) { return 1; }

extern "C" void* GetProcAddress(int, const char* name)
{
    if (!strcasecmp(name, "EBUEula"))
        return (void*)EbuEula;
    fprintf(stderr, "native: GetProcAddress(%s): not available\n", name);
    return 0;
}

static unsigned At(const std::vector<u8>& f, size_t o, int n)
{
    unsigned v = 0;
    if (o + n <= f.size())
        while (n--)
            v = v << 8 | f[o + n];
    return v;
}

// file offset of an address in the image, 0 when it is in no section
static size_t FileOffset(const std::vector<u8>& f, unsigned rva)
{
    size_t pe = At(f, 0x3c, 4), s = pe + 24 + At(f, pe + 20, 2);
    for (unsigned i = 0, n = At(f, pe + 6, 2); i < n; i++, s += 40) {
        unsigned va = At(f, s + 12, 4), raw = At(f, s + 16, 4);
        if (rva >= va && rva - va < raw)
            return At(f, s + 20, 4) + (rva - va);
    }
    return 0;
}

// entry of a resource directory: by id, or the first when id < 0. 0 when there is none
static unsigned Entry(const std::vector<u8>& f, size_t dir, int id)
{
    unsigned named = At(f, dir + 12, 2), n = named + At(f, dir + 14, 2);
    for (unsigned i = id < 0 ? 0 : named; i < n; i++)
        if (id < 0 || At(f, dir + 16 + i * 8, 4) == (unsigned)id)
            return At(f, dir + 20 + i * 8, 4);
    return 0;
}

// UTF-16 to Windows-1252, the code page of the game's western fonts
static char Narrow(unsigned c)
{
    static const unsigned short high[32] = {
        0x20ac, 0, 0x201a, 0x192, 0x201e, 0x2026, 0x2020, 0x2021, 0x2c6, 0x2030, 0x160, 0x2039, 0x152, 0, 0x17d, 0,
        0, 0x2018, 0x2019, 0x201c, 0x201d, 0x2022, 0x2013, 0x2014, 0x2dc, 0x2122, 0x161, 0x203a, 0x153, 0, 0x17e, 0x178 };
    if (c < 0x100)
        return (char)c;
    for (int i = 0; i < 32; i++)
        if (high[i] == c)
            return (char)(0x80 + i);
    return '?';
}

extern "C" int LoadStringA(int module, unsigned id, char* out, int n)
{
    id &= 0xffff;   // Windows uses the low word only; the campaign texts have ids above it
    unsigned lib = (unsigned)(module - FIRST_LIB);
    if (lib >= g_libs.size() || n <= 0)
        return 0;
    const std::vector<u8>& f = g_libs[lib]->file;
    size_t pe = At(f, 0x3c, 4), root = FileOffset(f, At(f, pe + 24 + 96 + 2 * 8, 4));
    if (At(f, 0, 2) != 0x5a4d || !root)
        return 0;
    const unsigned SUB = 0x80000000, STRINGS = 6;   // blocks of 16 strings, then languages
    unsigned type = Entry(f, root, STRINGS);
    unsigned block = type & SUB ? Entry(f, root + (type & ~SUB), (int)(id >> 4) + 1) : 0;
    unsigned lang = block & SUB ? Entry(f, root + (block & ~SUB), -1) : 0;
    size_t at = lang && !(lang & SUB) ? FileOffset(f, At(f, root + lang, 4)) : 0;
    if (!at)
        return 0;
    for (unsigned i = id & 15; i; i--)
        at += 2 + 2 * At(f, at, 2);
    int len = (int)At(f, at, 2);
    if (len > n - 1)
        len = n - 1;
    for (int i = 0; i < len; i++)
        out[i] = Narrow(At(f, at + 2 + 2 * i, 2));
    out[len] = 0;
    return len;
}

// ---- strings and folders
extern "C" int IsDBCSLeadByte(u8) { return 0; }

// 1, 2 or 3 for less, equal, greater; the game sorts list rows with it, lengths -1 and case ignored
extern "C" int CompareStringA(unsigned, unsigned flags, const char* a, int, const char* b, int)
{
    int c = flags & 1 ? strcasecmp(a, b) : strcoll(a, b);
    return c < 0 ? 1 : c > 0 ? 3 : 2;
}
extern "C" unsigned GetCaretBlinkTime() { return 530; }

extern "C" char* CharUpperA(char* s)
{
    if ((size_t)s < 0x10000) {   // a single character
        size_t c = (size_t)s & 0xff;
        return (char*)(c >= 'a' && c <= 'z' ? c - 32 : c);
    }
    for (char* p = s; *p; p++) {
        u8 c = (u8)*p;
        if ((c >= 'a' && c <= 'z') || (c >= 0xe0 && c != 0xf7 && c != 0xff))
            *p = (char)(c - 32);
    }
    return s;
}

// The game's paths are relative to its folder; matched_files.cpp takes "C:\" as that folder.
extern "C" unsigned long GetCurrentDirectoryA(unsigned long n, char* out)
{
    if (n < 4)
        return 4;
    strcpy(out, "C:\\");
    return 3;
}

// ---- one instance at a time, screen saver: nothing to do
extern "C" int CreateMutexA(int, int, int) { g_last_error = 0; return 1; }
extern "C" int ReleaseMutex(int) { return 1; }
extern "C" void* FindWindowA(const char*, const char*) { return 0; }   // no help program
extern "C" int SystemParametersInfoA(unsigned action, unsigned, void* out, unsigned)
{
    if ((action == 0x10 || action == 0x53) && out)   // is a screen saver on?
        *(int*)out = 0;
    return 1;
}

// ---- icons and cursors: the backend draws its own, a handle is enough
extern "C" int LoadIconA(int, void*) { return 1; }
extern "C" void* LoadCursorA(void*, const char*) { return (void*)1; }

// ---- the window class: kept for the backend, which sends its events to `proc`
struct WindowClass { unsigned style; int (*proc)(void*, unsigned, int, int); };   // the head of WNDCLASSA
WindowClass g_window_class;
extern "C" short RegisterClassA(void* wc)
{
    g_window_class = *(WindowClass*)wc;
    return 1;
}

extern "C" int MessageBoxA(int, const char* text, const char* caption, unsigned)
{
    fprintf(stderr, "native: message box \"%s\": %s\n", caption ? caption : "", text ? text : "");
    return 1;
}
extern "C" int MulDiv(int a, int b, int c)   // rounded to nearest, away from zero at half
{
    if (!c)
        return -1;
    long long p = (long long)a * b, h = (c < 0 ? -(long long)c : c) / 2;
    return (int)((p < 0 ? p - h : p + h) / c);
}

// imm32: no input method editor. SDL delivers composed text itself (platform/window.cpp).
int sub_5ED9D6(long, int) { return 0; }        // ImmAssociateContext
int sub_5ED9E2(void*) { return 0; }            // ImmGetContext
int sub_5ED9DC(int, int) { return 0; }         // ImmSetOpenStatus
int sub_5ED9E8(int) { return 0; }              // ImmGetOpenStatus
long sub_5ED9FA(long) { return 0; }            // ImmGetDefaultIMEWnd
void sub_5ED9F4(int, int, int, int) {}         // ImmNotifyIME
void sub_5ED9EE(void*, int) {}                 // ImmReleaseContext
extern "C" int ImmGetOpenStatus(void*) { return 0; }
extern "C" int SetRect(int* r, int l, int t, int rt, int b)
{
    r[0] = l;
    r[1] = t;
    r[2] = rt;
    r[3] = b;
    return 1;
}

// ---- dates and times as text, for the names of saved and recorded games: the local time in a picture of letters
static int Picture(const char* fmt, char* out, int len)
{
    time_t now = time(0);
    tm t;
    localtime_r(&now, &t);
    std::string s;
    for (const char* p = fmt; *p;) {
        if (*p == '\'') {   // text in quotes; two quotes in it are one
            for (p++; *p && (*p != '\'' || p[1] == '\''); p++) {
                if (*p == '\'')
                    p++;
                s += *p;
            }
            if (*p)
                p++;
            continue;
        }
        int n = 1;
        while (p[n] == *p)
            n++;
        const char* f = *p == 'd' ? (n == 4 ? "%A" : n == 3 ? "%a" : n == 2 ? "%d" : "%e") : *p == 'M' ? (n == 4 ? "%B" : n == 3 ? "%b" : "%m")
            : *p == 'y' ? (n > 2 ? "%Y" : "%y") : *p == 'H' ? "%H" : *p == 'h' ? "%I" : *p == 'm' ? "%M" : *p == 's' ? "%S" : *p == 't' ? "%p" : 0;
        char text[64];
        if (f) {
            strftime(text, sizeof text, f, &t);
            s += *text == ' ' || (n == 1 && *text == '0' && text[1]) ? text + 1 : text;
        } else
            s.append(p, n);
        p += n;
    }
    if (!len)
        return (int)s.size() + 1;
    if ((int)s.size() >= len)
        return 0;
    strcpy(out, s.c_str());
    return (int)s.size() + 1;
}
extern "C" int GetDateFormatA(unsigned long, unsigned long, const void*, const char* fmt, char* out, int len) { return Picture(fmt, out, len); }
extern "C" int GetTimeFormatA(unsigned long, unsigned long, const void*, const char* fmt, char* out, int len) { return Picture(fmt, out, len); }
