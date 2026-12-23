// CRT / library callees (LIBC, SmartHeap, the import thunks after them): one prototype per
// callee, named after the library function (data/crt_ident.json) with its address
// (structure pass 4; pass 3 had collected every TU's local prototypes here as overloads).
// C++ linkage; the TUs include this instead of declaring their own, and the matched CRT
// bodies in crt/free_crt*.cpp define these names.
// Not here: the variadic family (sprintf 0x5FCE14, fprintf 0x5FD58E, sscanf 0x5FCD56,
// fscanf 0x5FE1FC, _open 0x5FDCD4) keeps per-TU prototypes: the matched bodies call some of
// them through fixed-arity prototypes on purpose (a variadic prototype makes VC6 flush
// pending stack pops; docs/agent_brief.md, proven fixes), so one variadic prototype would
// move them.
#pragma once
#include "ptrint.h"
#include <stdarg.h>

// struct tm (localtime / mktime / asctime) and struct hostent (gethostbyname)
struct TTm { int sec, min, hour, mday, mon, year, wday, yday, isdst; };
struct THostent { char* h_name; char** h_aliases; short h_addrtype; short h_length; unsigned char** h_addr_list; };   // address bytes read unsigned

// 0x5F8F60 (??2@YAPAXI@Z)
void* __cdecl new_5F8F60(UPTRINT);
// 0x5F8F80 (_malloc)
void* __cdecl malloc_5F8F80(unsigned int);
// 0x5F8FF0 (_calloc)
void* __cdecl calloc_5F8FF0(unsigned int, unsigned int);
// 0x5F90B0 (_free)
void __cdecl free_5F90B0(void*);
void __cdecl free_5F90B0(PTRINT p);         // int-pointer form (ui/tu_4BE0F0.cpp keeps its buffers as ints)
// 0x5F9200 (__heapchk)
void __cdecl heapchk_5F9200(void);
// 0x5F94D0 (@_shi_initPageHeaders@4)
void* __cdecl shi_initPageHeaders_5F94D0(void);
// 0x5F9930 (@_shi_deletePage@8)
int __fastcall shi_deletePage_5F9930(int, int);
// 0x5FA280 (_MemPoolFree@4)
void __stdcall sub_5FA280(void* p);
// 0x5FA940 (_MemSizePtr@4)
int __stdcall MemSizePtr_5FA940(int p);
// 0x5FB490 (@_shi_initPool@36)
int __fastcall Hook_5FB490(int, int, int, int, int, int, int, int, int);
// 0x5FBCE0 (@_shi_sysSize@4)
int __fastcall shi_sysSize_5FBCE0(int);
// 0x5FCA14 (__ftol)
long __cdecl ftol_5FCA14(void);
// 0x5FCA3B (___set_app_type)
void __cdecl srand_5FCA3B(unsigned int seed);   // (the bytes are also ___set_app_type's)
// 0x5FCA45 (_rand)
int __cdecl rand_5FCA45(void);
// 0x5FCB40 (_strncpy)
char* __cdecl strncpy_5FCB40(char*, const char*, unsigned int);
// 0x5FCC3E (_remove)
int __cdecl remove_5FCC3E(const char* path);
// 0x5FCC68 (__unlink)
int __cdecl unlink_5FCC68(const char* path);
// 0x5FCC80 (_strstr)
char* __cdecl strstr_5FCC80(const char* s, const char* sub);
// 0x5FCD00 (_fclose)
int __cdecl fclose_5FCD00(void*);
// 0x5FCD8A (_fgets)
char* __cdecl fgets_5FCD8A(char*, int, void*);
// 0x5FCDE1 (__fsopen)
void* __cdecl fsopen_5FCDE1(const char* name, const char* mode, int share);
// 0x5FCE01 (_fopen)
void* __cdecl fopen_5FCE01(const char*, const char*);
// 0x5FCFDC (_atol)
long __cdecl atol_5FCFDC(const char*);
// 0x5FD067 (_atoi)
int __cdecl atoi_5FD067(const char*);
// 0x5FD072 (_isalpha)
int __cdecl isalpha_5FD072(int);
// 0x5FD0A0 (_isdigit)
int __cdecl isdigit_5FD0A0(int);
// 0x5FD0F0 (_isalnum)
int __cdecl isalnum_5FD0F0(int);
// 0x5FD11E (_vsprintf)
int __cdecl vsprintf_5FD11E(char*, const char*, va_list);
// vsprintf for a function whose last named parameter is `fmt` and that ends in `...`
#ifdef MATCHED_NATIVE
int VSprintf(char* out, const char* fmt, __builtin_va_list ap);   // host/matched_crt.cpp
#define VSPRINTF(out, fmt) ({ __builtin_va_list ap_; __builtin_va_start(ap_, fmt); int n_ = VSprintf(out, fmt, ap_); __builtin_va_end(ap_); n_; })
#else
#define VSPRINTF(out, fmt) vsprintf_5FD11E(out, fmt, (char*)&fmt + 4)
#endif
// 0x5FD16F (_asctime)
char* __cdecl asctime_5FD16F(const TTm* tm);
// 0x5FD245 (_localtime)
TTm* __cdecl localtime_5FD245(const void* t);
// 0x5FD3A5 (_time)
long __cdecl time_5FD3A5(void*);
// 0x5FD481 (_fflush)
int __cdecl fflush_5FD481(void*);
// 0x5FD518 (__flushall)
void __cdecl flushall_5FD518(void);
// 0x5FD521 (_flsall)
void __cdecl flsall_5FD521(int);
// 0x5FD5C0 (__onexit)
void* __cdecl onexit_5FD5C0(void* fn);
// 0x5FD62D (_atexit)
int __cdecl atexit_5FD62D(void* fn);
// 0x5FD66E (__mbsncat)
char* __cdecl mbsncat_5FD66E(char*, const char*, int);
// 0x5FD716 (__ismbcspace)
int __cdecl ismbcspace_5FD716(unsigned int);
// 0x5FD7A5 (__mbsninc)
char* __cdecl mbsninc_5FD7A5(const char*, int);
// 0x5FD7C3 (__mbsstr)
char* __cdecl mbsstr_5FD7C3(char*, char*);
// 0x5FD839 (_mktime)
long __cdecl mktime_5FD839(TTm* tm);
// 0x5FD847 (__make_time_t)
long __cdecl make_time_t_5FD847(TTm* tm, int ultflag);
// 0x5FDA2B (__close)
int __cdecl close_5FDA2B(int);
// 0x5FDADE (__read)
int __cdecl read_5FDADE(PTRINT, void*, unsigned int);
int __cdecl read_5FDADE(PTRINT fh, PTRINT buf, unsigned int n);   // int-pointer form (ui/tu_4BE0F0.cpp)
// 0x5FDCEB (__sopen)
void __cdecl sopen_5FDCEB(int, int, int, int);
// 0x5FDFA4 (__tell)
long __cdecl tell_5FDFA4(int fh);
// 0x5FDFB5 (__lseek)
long __cdecl lseek_5FDFB5(int, long, int);
// 0x5FE04F (__write)
int __cdecl write_5FE04F(PTRINT, void*, int);
// 0x5FE261 (_doexit)
void __cdecl doexit_5FE261(int, int, int);
// 0x5FE314 (__commit)
void __cdecl commit_5FE314(int);
// 0x5FE400 (_memcpy)
void* __cdecl memcpy_5FE400(void*, const void*, int);
// 0x5FE735 (_strtok)
char* __cdecl strtok_5FE735(char*, const char*);
// 0x5FE7E0 (_memmove)
void* __cdecl memmove_5FE7E0(void*, const void*, unsigned);
// 0x5FEB15 (__findfirst)
long __cdecl findfirst_5FEB15(const char*, void*);
// 0x5FEBDF (__findnext)
int __cdecl findnext_5FEBDF(long, void*);
#ifdef MATCHED_NATIVE
// Callers declare struct _finddata_t with long fields, 8 bytes here: go by where the name is.
// A raw char buffer has the 32-bit layout.
long FindFirstData(const char* spec, void* out, int name_offset);
int FindNextData(long h, void* out, int name_offset);
template <class T> inline long findfirst_5FEB15(const char* spec, T* out)
{
    return FindFirstData(spec, out, (int)__builtin_offsetof(T, name));
}
template <class T> inline int findnext_5FEBDF(long h, T* out)
{
    return FindNextData(h, out, (int)__builtin_offsetof(T, name));
}
inline long findfirst_5FEB15(const char* spec, char* out) { return FindFirstData(spec, out, 20); }
inline int findnext_5FEBDF(long h, char* out) { return FindNextData(h, out, 20); }
#endif
// 0x5FED10 (_strncat)
char* __cdecl strncat_5FED10(char*, const char*, unsigned);
// 0x5FEE50 (_strchr)
char* __cdecl strchr_5FEE50(const char*, int);
// 0x5FF0A3 (__getdrive)
char* __cdecl getdrive_5FF0A3(void);
// 0x5FF0E6 (__splitpath)
void __cdecl splitpath_5FF0E6(char*, char*, char*, char*, char*);
// 0x5FF22D (__getcwd)
char* __cdecl getcwd_5FF22D(char* buf, int maxlen);
// 0x5FF240 (__getdcwd)
char* __cdecl getdcwd_5FF240(int drive, char* buf, int maxlen);
// 0x5FF348 (_ceil)
double __cdecl ceil_5FF348(double);
// 0x5FF460 (__strcmpi)
int __cdecl strcmpi_5FF460(const char*, const char*);
// 0x5FF4EC (__mbschr)
char* __cdecl mbschr_5FF4EC(const char*, UPTRINT);
// 0x5FF55F (__mbscmp)
int __cdecl mbscmp_5FF55F(const char*, const char*);
// 0x5FF5E6 (__mbsinc)
char* __cdecl mbsinc_5FF5E6(const char*);
// 0x5FF5FD (__mbsdec)
char* __cdecl mbsdec_5FF5FD(const char*, const char*);
// 0x5FF645 (__mbsncpy)
char* __cdecl mbsncpy_5FF645(char*, const char*, unsigned int);
// 0x5FF6C5 (__mbslen)
unsigned int __cdecl mbslen_5FF6C5(const char*);
// 0x5FF710 (__mbscat)
char* __cdecl mbscat_5FF710(char*, char*);
// 0x5FF7F0 (_strncmp)
int __cdecl strncmp_5FF7F0(const char*, const char*, unsigned);
// 0x5FF828 (__mbsicmp)
int __cdecl mbsicmp_5FF828(const char*, const char*);
// 0x5FF9BF (_qsort)
void __cdecl qsort_5FF9BF(void* base, unsigned int n, unsigned int size, int (__cdecl* cmp)(const void*, const void*));
// 0x5FFB8D (_fseek)
int __cdecl fseek_5FFB8D(void*, int, int);
// 0x5FFC19 (_fwrite)
int __cdecl fwrite_5FFC19(void*, int, int, void*);
// 0x5FFD23 (_fread)
unsigned int __cdecl fread_5FFD23(void*, int, int, void*);
// 0x5FFE0B (_ftell)
long __cdecl ftell_5FFE0B(void*);
// 0x5FFF63 (__eof)
int __cdecl eof_5FFF63(int);
// 0x6000C0 (__strnicmp)
int __cdecl strnicmp_6000C0(const char*, const char*, unsigned int);
// 0x6001EB (_fputc)
int __cdecl fputc_6001EB(int, void*);
// 0x60020F (__mbsupr)
char* __cdecl mbsupr_60020F(char*);
// 0x600377 (__amsg_exit)
void __cdecl amsg_exit_600377(int);
// 0x6003C0 (_longjmp)
void __cdecl longjmp_6003C0(void*, int);
// 0x6005A4 (_abort)
void __cdecl abort_6005A4(void);
// 0x600DEC (?terminate@@YAXXZ)
void __cdecl sub_600DEC(void);
// 0x600E98 (__setdefaultprecision)
void __cdecl setdefaultprecision_600E98(void);
// 0x600EE8 (__ms_p5_mp_test_fdiv)
int __cdecl ms_p5_mp_test_fdiv_600EE8(void);
// 0x602730 (__filbuf)
int __cdecl filbuf_602730(PTRINT);
// 0x602809 (__openfile)
void* __cdecl openfile_602809(const char* name, const char* mode, int share, void* stream);
// 0x602979 (__getstream)
void* __cdecl getstream_602979(void);
// 0x603310 (__isctype)
int __cdecl isctype_603310(int, int);
// 0x6033D9 (__tzset)
void __cdecl tzset_6033D9(void);
// 0x603E44 (__setmbcp)
void __cdecl setmbcp_603E44(int);
// 0x6043AA (__mbsnbcnt)
int __cdecl mbsnbcnt_6043AA(PTRINT, int);
// 0x606923 (__control87)
int __cdecl control87_606923(int, int);
// 0x606958 (__controlfp)
void __cdecl controlfp_606958(int, int);
// 0x6070DA (_ungetc)
void __cdecl ungetc_6070DA(int, int);
// 0x607382 (__fcloseall)
void __cdecl fcloseall_607382(void);
// 0x607A46 (_x_ismbbtype)
void __cdecl x_ismbbtype_607A46(int, int, int);
// 0x6087A9 (__strdup)
char* __cdecl strdup_6087A9(const char*);
// 0x6087E0 (WSAStartup)
int __stdcall sub_6087E0(int version, void* data);   // WSAStartup thunk
// 0x6087E6 (WSACleanup)
int __stdcall sub_6087E6(void);   // WSACleanup thunk
// 0x6087EC (gethostname)
int __stdcall sub_6087EC(char* name, int len);   // gethostname thunk
// 0x6087F2 (gethostbyname)
THostent* __stdcall sub_6087F2(const char* name);   // gethostbyname thunk
// 0x6087FE (__itoa)
char* __cdecl itoa_6087FE(PTRINT, char*, int);
// 0x608887 (__strupr)
char* __cdecl strupr_608887(char*);
// 0x608925 (__strlwr)
char* __cdecl strlwr_608925(char*);
