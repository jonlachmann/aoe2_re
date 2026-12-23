// Native C library for the matched build: the statically linked VC6 CRT functions the game
// calls by address name (crt/crt_callees.hpp). Without these the generated stubs answer 0:
// malloc gives null and strncmp calls everything equal. Built by Scripts/build_matched.sh.
//
// Left out on purpose:
// - the C-linkage sub_5FCE14: TUs declare it both fixed-arity and variadic, and arm64 passes
//   those differently. Same for the forms that carry pointers as int (sub_5FCE14_3 and up).
// Files are in matched_files.cpp.
#include <ctype.h>
#include <math.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include <time.h>
#include "crt/crt_callees.hpp"

extern unsigned char g_mbctype_plus1_772bc1[256];   // _mbctype + 1; bit 4 = lead byte

// ---- memory (pairs with the free() in crt/free_crt.cpp)
void* malloc_5F8F80(unsigned int n) { return calloc(n * (size_t)2 + 64, 1); }   // as new_5F8F60, crt/free_crt.cpp
void sub_5F90B0(void* p) { free(p); }
void* memcpy_5FE400(void* d, const void* s, int n) { return memmove(d, s, (unsigned)n); }
void* memmove_5FE7E0(void* d, const void* s, unsigned int n) { return memmove(d, s, n); }
void qsort_5FF9BF(void* base, unsigned int n, unsigned int size, int (*cmp)(const void*, const void*)) { qsort(base, n, size, cmp); }
double ceil_5FF348(double v) { return ceil(v); }
void abort_6005A4() { abort(); }

// ---- strings
char* strncpy_5FCB40(char* d, const char* s, unsigned int n) { return strncpy(d, s, n); }
char* strncat_5FED10(char* d, const char* s, unsigned n) { return strncat(d, s, n); }
int strncmp_5FF7F0(const char* a, const char* b, unsigned n) { return strncmp(a, b, n); }
int strnicmp_6000C0(const char* a, const char* b, unsigned int n) { return strncasecmp(a, b, n); }
int strcmpi_5FF460(const char* a, const char* b) { return strcasecmp(a, b); }
char* strstr_5FCC80(const char* s, const char* sub) { return (char*)strstr(s, sub); }
char* strchr_5FEE50(const char* s, int c) { return (char*)strchr(s, c); }
char* strtok_5FE735(char* s, const char* sep) { return strtok(s, sep); }

char* strupr_608887(char* s)
{
    for (char* p = s; *p; p++)
        if (*p >= 'a' && *p <= 'z')
            *p -= 0x20;
    return s;
}

char* mbsupr_60020F(char* s) { return strupr_608887(s); }   // single-byte code pages

char* strlwr_608925(char* s)
{
    for (char* p = s; *p; p++)
        if (*p >= 'A' && *p <= 'Z')
            *p += 0x20;
    return s;
}

// ---- characters and numbers. VC6's tables cover -1..255 in the C locale.
int isalpha_5FD072(int c) { return (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z'); }
int isdigit_5FD0A0(int c) { return c >= '0' && c <= '9'; }
int isalnum_5FD0F0(int c) { return isalpha_5FD072(c) || isdigit_5FD0A0(c); }

// 32-bit long, wrapping on overflow
long atol_5FCFDC(const char* s)
{
    while (*s == ' ' || (*s >= 9 && *s <= 13))
        s++;
    char sign = *s;
    if (sign == '-' || sign == '+')
        s++;
    unsigned v = 0;
    while (*s >= '0' && *s <= '9')
        v = v * 10 + (*s++ - '0');
    return (int)(sign == '-' ? 0u - v : v);
}

char* itoa_6087FE(int value, char* out, int radix)
{
    char tmp[33];
    int n = 0;
    bool neg = radix == 10 && value < 0;
    unsigned v = neg ? 0u - (unsigned)value : (unsigned)value;
    do {
        unsigned d = v % radix;
        tmp[n++] = (char)(d < 10 ? '0' + d : 'a' + d - 10);
        v /= radix;
    } while (v);
    char* p = out;
    if (neg)
        *p++ = '-';
    while (n)
        *p++ = tmp[--n];
    *p = 0;
    return out;
}

// the game's own generator: replays and multiplayer depend on its sequence and its seed
int __cdecl rand_5FCA45();
extern "C" int rand() { return rand_5FCA45(); }

// ---- multibyte strings: counts are characters, not bytes
static int CharLen(const char* p)
{
    if (*p == 0)
        return 0;
    return (g_mbctype_plus1_772bc1[(unsigned char)*p] & 4) && p[1] ? 2 : 1;
}

char* mbsinc_5FF5E6(const char* p) { return (char*)p + ((g_mbctype_plus1_772bc1[(unsigned char)*p] & 4) ? 2 : 1); }

char* mbsdec_5FF5FD(const char* start, const char* p)
{
    if (start >= p)
        return 0;
    const char* prev = start;
    for (const char* q = start; q < p; q += CharLen(q) ? CharLen(q) : 1)
        prev = q;
    return (char*)prev;
}

char* mbscpy_5FF700(char*, const char*);
char* mbscpy_5FF700(char* d, const char* s) { return strcpy(d, s); }

unsigned int mbslen_5FF6C5(const char* s)
{
    unsigned n = 0;
    for (; *s; s += CharLen(s))
        n++;
    return n;
}

char* mbsninc_5FD7A5(const char* s, int n)
{
    if (!s)
        return 0;
    while (n-- > 0 && *s)
        s += CharLen(s);
    return (char*)s;
}

// white space as in the C locale; 0x8140 is the double-byte space
int __cdecl ismbcspace_5FD716(unsigned int c) { return c == ' ' || (c >= 9 && c <= 13) || c == 0x8140; }

char* mbschr_5FF4EC(const char* s, unsigned int c)
{
    for (;; s += CharLen(s)) {
        unsigned v = (unsigned char)*s;
        if (CharLen(s) == 2)
            v = v << 8 | (unsigned char)s[1];
        if (v == c)
            return (char*)s;
        if (!*s)
            return 0;
    }
}

int mbscmp_5FF55F(const char* a, const char* b)
{
    int r = strcmp(a, b);
    return r < 0 ? -1 : r > 0;
}

int mbsicmp_5FF828(const char* a, const char* b)
{
    int r = strcasecmp(a, b);
    return r < 0 ? -1 : r > 0;
}

char* mbscat_5FF710(char* d, char* s) { return strcat(d, s); }

char* mbsncat_5FD66E(char* d, const char* s, int n)
{
    int bytes = (int)(mbsninc_5FD7A5(s, n) - s);
    strncat(d, s, bytes);
    return d;
}

// like strncpy, the rest of the n is filled with zeros
char* mbsncpy_5FF645(char* d, const char* s, unsigned int n)
{
    char* p = d;
    for (; n && *s; n--)
        for (int k = CharLen(s); k; k--)
            *p++ = *s++;
    while (n--)
        *p++ = 0;
    return d;
}

// ---- sprintf 0x5FCE14, the forms every TU declares alike. A missing format (a string
// lookup that is still a stub) gives an empty string.
static int Format(char* dst, const char* fmt, va_list ap)
{
    if (!fmt) {
        *dst = 0;
        return 0;
    }
    return vsprintf(dst, fmt, ap);
}
int VSprintf(char* dst, const char* fmt, va_list ap) { return Format(dst, fmt, ap); }   // crt_callees.hpp, VSPRINTF
#define FORMAT(dst, fmt) \
    va_list ap; \
    va_start(ap, fmt); \
    int n = Format(dst, fmt, ap); \
    va_end(ap); \
    return n;
int vsprintf_5FD11E(char* dst, const char* fmt, va_list ap) { return Format(dst, fmt, ap); }
static int FormatArgs(char* dst, const char* fmt, ...) { FORMAT(dst, fmt) }
int sub_5FCE14(char* dst, const char* fmt, ...) { FORMAT(dst, fmt) }
int sprintf_5FCE14(char* dst, const char* fmt, ...) { FORMAT(dst, fmt) }
int sprintf_5FCE14(char* dst, const char* fmt, char* a) { return FormatArgs(dst, fmt, a); }
int sprintf_5FCE14(char* dst, const char* fmt, char* a, char* b) { return FormatArgs(dst, fmt, a, b); }
int sprintf_5FCE14(char* dst, const char* fmt, char* s, unsigned v) { return FormatArgs(dst, fmt, s, v); }

// ---- time: the game's time_t is 32 bits
long time_5FD3A5(void* out)
{
    int t = (int)time(0);
    if (out)
        *(int*)out = t;
    return t;
}

static void FromHost(TTm* d, const struct tm& s)
{
    d->sec = s.tm_sec; d->min = s.tm_min; d->hour = s.tm_hour;
    d->mday = s.tm_mday; d->mon = s.tm_mon; d->year = s.tm_year;
    d->wday = s.tm_wday; d->yday = s.tm_yday; d->isdst = s.tm_isdst;
}

static struct tm ToHost(const TTm* s)
{
    struct tm d;
    memset(&d, 0, sizeof(d));
    d.tm_sec = s->sec; d.tm_min = s->min; d.tm_hour = s->hour;
    d.tm_mday = s->mday; d.tm_mon = s->mon; d.tm_year = s->year;
    d.tm_wday = s->wday; d.tm_yday = s->yday; d.tm_isdst = s->isdst;
    return d;
}

TTm* localtime_5FD245(const void* t)
{
    static TTm result;
    time_t v = *(const int*)t;
    struct tm* h = v < 0 ? 0 : localtime(&v);
    if (!h)
        return 0;
    FromHost(&result, *h);
    return &result;
}

char* asctime_5FD16F(const TTm* tm)
{
    static char text[32];
    if (!tm)
        return 0;
    struct tm h = ToHost(tm);
    return asctime_r(&h, text);
}

long make_time_t_5FD847(TTm* tm, int local)
{
    struct tm h = ToHost(tm);
    time_t t = local ? mktime(&h) : timegm(&h);
    if (t < 0 || t > 0x7fffffff)
        return -1;
    FromHost(tm, h);
    return (long)t;
}

// ---- paths: drive "C:", directory with its last slash, name, extension with its dot
static void Part(char* out, const char* from, const char* to, unsigned max)
{
    if (!out)
        return;
    unsigned n = (unsigned)(to - from);
    if (n > max - 1)
        n = max - 1;
    memcpy(out, from, n);
    out[n] = 0;
}

void splitpath_5FF0E6(char* path, char* drive, char* dir, char* name, char* ext)
{
    const char* p = path;
    const char* d = p[0] && p[1] == ':' ? p + 2 : p;
    Part(drive, p, d, 3);
    const char* file = d;
    const char* dot = 0;
    const char* q = d;
    for (; *q; q++) {
        if (*q == '/' || *q == '\\') {
            file = q + 1;
            dot = 0;
        } else if (*q == '.')
            dot = q;
    }
    if (!dot)
        dot = q;
    Part(dir, d, file, 256);
    Part(name, file, dot, 256);
    Part(ext, dot, q, 256);
}

// Called by every remaining stub (Scripts/native_bind.py): names it once, so that a missing
// function shows up instead of quietly answering 0. AOE_STUB_ABORT=1 stops at the first one.
extern "C" void NativeStub(const char* name, int* hit)
{
    if (*hit)
        return;
    *hit = 1;
    fflush(stdout);
    fprintf(stderr, "stub: %s\n", name);
    if (getenv("AOE_STUB_ABORT"))
        abort();
}

// the one C-linkage sprintf spelling that is always declared variadic (app/basegame.cpp)
extern "C" int sub_5FCE14_sprintf(char* out, const char* fmt, ...)
{
    va_list ap;
    va_start(ap, fmt);
    int r = vsprintf(out, fmt, ap);
    va_end(ap);
    return r;
}

// _onexit: the destructors of the global objects (host/native_main.cpp runs their constructors)
void* onexit_5FD5C0(void* fn) { return atexit((void (*)())fn) == 0 ? fn : 0; }
