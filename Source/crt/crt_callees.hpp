// CRT / library callees (LIBC, SmartHeap, the import thunks after them, THIS_COD): one
// declaration per name and parameter list, collected from the prototypes the TUs declared
// locally (structure pass 3). Scripts/tu_move.py includes it in a TU that merges files whose
// local prototypes of the same callee disagree, and drops the local ones it covers.
// C++ linkage throughout, so differing parameter lists are overloads (the fixed-arity
// sprintf/fscanf forms the matched bodies need, docs/matching.md, stay distinct);
// where the TUs disagreed only on the return type, the most common one is here and the
// others stay local to their TU (listed in a comment).
#pragma once

void __stdcall Hook_5F8F60(int);
void* __cdecl S576120_new_5F8F60(int);
void* __cdecl new_5F8F60(int);
void* __cdecl sub_5F8F60(int);
void* __cdecl sub_5F8F60(unsigned);
void* __cdecl malloc_5F8F80(int);
void* __cdecl sub_5F8F80(unsigned);
void* __cdecl sub_5F8F80(int);
void* __cdecl Calloc_5F8FF0(int, int);
void* __cdecl calloc_5F8FF0(int, int);
void* __cdecl calloc_5F8FF0(unsigned, unsigned);
void* __cdecl sub_5F8FF0(int, int);
void* __cdecl sub_5F8FF0(unsigned, unsigned);
void* __cdecl sub_5F8FF0(unsigned, int);
void __cdecl Free_5F90B0(void *);
void __cdecl S576120_delete_5F90B0(void *);
void __cdecl free_5F90B0(void *);
void __cdecl sub_5F90B0(void *);
int __cdecl sub_5F90B0(int);
void __cdecl sub_5F90B0(char *);
int __cdecl sub_5FCA14(void);
int __cdecl sub_5FCA14(float);
void __cdecl Set_5FCA3B(int);
void __cdecl srand_5FCA3B(unsigned);
void __cdecl srand_5FCA3B(int);
void __cdecl sub_5FCA3B(unsigned);
int __cdecl Rand_5FCA45(void);
int __cdecl rand_5FCA45(void);
int __cdecl sub_5FCA45(void);
char* __cdecl Hook_5FCB40(char *, char *, int);
char* __cdecl strncpy_5FCB40(char *, const char *, int);
void __cdecl sub_5FCB40(char *, char *, int);
char* __cdecl sub_5FCB40(char *, const char *, int);
void __cdecl sub_5FCB40(void *, void *, int);
char* __cdecl sub_5FCB40(char *, const char *, unsigned);
int __cdecl remove_5FCC68(const char *);
int __cdecl sub_5FCC68(char *);
int __cdecl sub_5FCC68(int);
int __cdecl sub_5FCC68(const char *);
char* __cdecl sub_5FCC80(char *, char *);
int __cdecl sub_5FCC80(char *, int);
int __cdecl fclose_5FCD00(void *);
int __cdecl sub_5FCD00(void *);
void __cdecl sub_5FCD00(int);
int __cdecl sub_5FCD56(char *, char *, ...);
char* __cdecl sub_5FCD8A(char *, int, void *);
void* __cdecl Open_5FCE01(const char *, const char *);
void* __cdecl fopen_5FCE01(const char *, const char *);
void* __cdecl sub_5FCE01(char *, char *);
void* __cdecl sub_5FCE01(const char *, const char *);
int __cdecl sprintf_5FCE14(char *, const char *, char *);
int __cdecl sprintf_5FCE14(char *, const char *, int);
int __cdecl sprintf_5FCE14(char *, const char *);
int __cdecl sprintf_5FCE14(char *, const char *, char *, char *);
int __cdecl sprintf_5FCE14(char *, const char *, char *, unsigned);
int __cdecl sprintf_5FCE14(char *, const char *, int, int, int, int);
int __cdecl sprintf_5FCE14(char *, const char *, ...);
int __cdecl sub_5FCE14(char *, char *, char *);
int __cdecl sub_5FCE14(char *, char *, char *, char *);
int __cdecl sub_5FCE14(char *, char *, ...);
int __cdecl sub_5FCE14(char *, const char *, ...);
int __cdecl sub_5FCE14(char *, char *, int, int, int, int, int);
int __cdecl sub_5FCFDC(char *);
int __cdecl sub_5FD067(char *);
int __cdecl sub_5FD067(const char *);
int __cdecl sub_5FD072(int);
int __cdecl sub_5FD0A0(int);
int __cdecl sub_5FD0F0(int);
int __cdecl sub_5FD11E(char *, char *, void *);
int __cdecl sub_5FD11E(char *, const char *, void *);
int __cdecl vsprintf_5FD11E(char *, const char *, char *);
char* __cdecl asctime_5FD16F(void *);
char* __cdecl sub_5FD16F(void *);
void* __cdecl localtime_5FD245(long *);
int* __cdecl localtime_5FD245(int *);
void* __cdecl sub_5FD245(int *);
void* __cdecl sub_5FD245(long *);
int __cdecl sub_5FD3A5(int *);
long __cdecl sub_5FD3A5(long *);
long __cdecl time_5FD3A5(long *);
int __cdecl time_5FD3A5(int *);
int __cdecl sub_5FD481(void *);
int __cdecl fprintf_5FD58E(void *, const char *);
int __cdecl fprintf_5FD58E(void *, const char *, int);
int __cdecl fprintf_5FD58E(void *, const char *, char *);
int __cdecl fprintf_5FD58E(void *, const char *, int, int, int);
int __cdecl sub_5FD58E(void *, const char *, ...);
void __cdecl sub_5FD62D(void *);
char* __cdecl Mbsncat_5FD66E(char *, const char *, unsigned);
char* __cdecl sub_5FD66E(char *, char *, int);
int __cdecl Ismbcspace_5FD716(unsigned);
int __cdecl sub_5FD716(unsigned);
char* __cdecl Mbsninc_5FD7A5(const char *, unsigned);
char* __cdecl sub_5FD7A5(char *, int);
char* __cdecl sub_5FD7C3(char *, char *);
int __cdecl sub_5FDA2B(int);
int __cdecl read_5FDADE(int, void *, unsigned);
int __cdecl sub_5FDADE(int, void *, int);
int __cdecl sub_5FDADE(int, int, int);
int __cdecl sub_5FDCD4(char *, int);
int __cdecl sub_5FDCD4(const char *, int, ...);
int __cdecl sub_5FDCD4(const char *, int, int);
int __cdecl sub_5FDCD4(char *, int, int);
int __cdecl sub_5FDCD4(int, int);
int __cdecl sub_5FDCD4(int, int, int);
int __cdecl sub_5FDFA4(int);
int __cdecl sub_5FDFB5(int, int, int);
int __cdecl sub_5FE04F(int, void *, int);
int __cdecl sub_5FE04F(int, const void *, int);
int __cdecl fscanf_5FE1FC(void *, const char *, char *);
int __cdecl fscanf_5FE1FC(void *, const char *, int *, int *, int *, int *, int *, int *, int *);
int __cdecl fscanf_5FE1FC(void *, const char *, short *);
int __cdecl fscanf_5FE1FC(void *, const char *, short *, short *);
int __cdecl fscanf_5FE1FC(void *, const char *, int *);
int __cdecl fscanf_5FE1FC(void *, const char *, int *, int *);
int __cdecl fscanf_5FE1FC(void *, const char *, char *, char *, char *, char *, char *, char *, char *, char *, char *, char *, char *, char *, char *, char *, char *, char *, char *, short *, short *, short *);
int __cdecl fscanf_5FE1FC(void *, const char *, char *, short *);
int __cdecl fscanf_5FE1FC(void *, const char *, short *, short *, short *, unsigned char *, float *);
int __cdecl fscanf_5FE1FC(void *, const char *, ...);
int __cdecl sub_5FE1FC(void *, const char *, ...);
int __cdecl sub_5FE1FC(void *, char *, ...);
int __cdecl sub_5FE1FC(char *, char *, char *);
void __cdecl sub_5FE314(int);
void* __cdecl sub_5FE400(void *, const void *, int);
char* __cdecl strtok_5FE735(char *, const char *);
char* __cdecl sub_5FE735(char *, char *);
void* __cdecl sub_5FE7E0(void *, const void *, unsigned);
int __cdecl findfirst_5FEB15(char *, void *);
int __cdecl sub_5FEB15(const char *, void *);
char* __cdecl sub_5FED10(char *, const char *, unsigned);
char* __cdecl sub_5FEE50(const char *, int);
char* __cdecl sub_5FEE50(char *, int);
char* __cdecl Hook_5FF0A3(void);
void __cdecl sub_5FF0E6(char *, char *, char *, char *, char *);
void __cdecl sub_5FF22D(int, int);
double __cdecl sub_5FF348(double);
int __cdecl sub_5FF460(char *, char *);
int __cdecl sub_5FF460(const char *, const char *);
char* __cdecl Mbschr_5FF4EC(const char *, unsigned);
char* __cdecl sub_5FF4EC(char *, int);
int __cdecl Mbscmp_5FF55F(const char *, const char *);
char* __cdecl Mbsinc_5FF5E6(const char *);
char* __cdecl Skip_5FF5E6(char *);
char* __cdecl Mbsdec_5FF5FD(const char *, const char *);
char* __cdecl sub_5FF5FD(char *, char *);
char* __cdecl Mbsnbcpy_5FF645(char *, const char *, unsigned);
char* __cdecl sub_5FF645(char *, char *, int);
unsigned int __cdecl Mbslen_5FF6C5(const char *);
int __cdecl sub_5FF6C5(char *);
char* __cdecl sub_5FF710(char *, char *);
int __cdecl Strncmp_5FF7F0(const char *, const char *, unsigned);
int __cdecl sub_5FF7F0(const char *, const char *, int);
char* __cdecl sub_5FF7F0(char *, const char *, int);
int __cdecl sub_5FF7F0(const char *, const char *, unsigned);
int __cdecl Mbscmp_5FF828(const char *, const char *);
int __cdecl sub_5FFB8D(void *, int, int);
int __cdecl sub_5FFB8D(void *, long, int);
int __cdecl fwrite_5FFC19(void *, int, int, void *);
int __cdecl sub_5FFC19(void *, int, int, void *);
unsigned int __cdecl fread_5FFD23(void *, int, int, void *);
int __cdecl sub_5FFD23(void *, int, int, void *);
unsigned __cdecl sub_5FFD23(void *, unsigned, unsigned, void *);
int __cdecl sub_5FFE0B(void *);
int __cdecl sub_5FFF63(int);
int __cdecl sub_6000C0(const char *, const char *, unsigned);
int __cdecl sub_6001EB(int, void *);
char* __cdecl sub_60020F(char *);
int __stdcall sub_6087E0(int, void *);
void __stdcall sub_6087E6(void);
void __stdcall sub_6087EC(char *, int);
char* __cdecl sub_6087FE(int, char *, int);
char* __cdecl sub_608887(char *);
char* __cdecl sub_608925(char *);
void __cdecl sub_619780(int, int, int, int);
void __cdecl sub_619820(int, int, int, int, int, int, int);
void __cdecl sub_619860(int);
int __cdecl sub_6198E0(void);
void __cdecl sub_619940(int, int);
void __cdecl sub_619980(int, int);
void __cdecl sub_6199C0(int);
void __cdecl sub_619A00(int, int, int, int);
void __cdecl sub_619BC0(int, int, int, int, int, int, int, int);
void __cdecl sub_619BC0(void *, int, int, int, int, int, int, int);
void __cdecl sub_61B1A0(int, int, int);
void __cdecl sub_61B1E0(int, int, int, int, int, int, int, int);

// Left local (return type differs from the line above, or a TU-local record type):
//   Hook_5F8F60(int) also declared returning int __cdecl
//   sub_5F8FF0(int, int) also declared returning LOADCLS(407360, 0x44) LOADCLS(4039B0, 0x40) LOADCLS(403CF0, 0x54) LOADCLS(406460, 0x60) LOADCLS(401000, 0x68) LOADCLS(402990, 0x40) LOADCLS(405680, 0x40) LOADCLS(406230, 0x44) #undef LOADCLS #endif #define G ((TGame405B70*)this->owner_04) #undef G #include "" extern void* __cdecl
//   sub_5F8FF0(int, int) also declared returning int __cdecl
//   sub_5FCA14(void) also declared returning long __cdecl
//   sub_5FCA3B(unsigned) also declared returning int __cdecl
//   sub_5FCB40(void *, void *, int) also declared returning int __cdecl
//   sub_5FCC68(char *) also declared returning void __cdecl
//   sub_5FCE14(char *, char *, ...) also declared returning char __cdecl
//   sub_5FD11E(char *, char *, void *) also declared returning void __cdecl
//   sub_5FD245(int *) also declared returning T505380Tm* __cdecl
//   sub_5FD3A5(int *) also declared returning void __cdecl
//   sub_5FD839(TTm41F200 *) returns int: TU-local type
//   sub_5FDA2B(int) also declared returning void __cdecl
//   sub_5FDFB5(int, int, int) also declared returning void __cdecl
//   sub_5FEB15(const char *, T5CA7E0Find *) returns long: TU-local type
//   sub_5FEB15(const char *, void *) also declared returning long __cdecl
//   sub_5FEB15(const char *, T5135Find *) returns long: TU-local type
//   sub_5FEB15(const char *, T6242DCFind *) returns long: TU-local type
//   sub_5FEB15(const char *, T4EAF20Find *) returns long: TU-local type
//   sub_5FEB15(const char *, T4920Find *) returns long: TU-local type
//   sub_5FEB15(const char *, T5002D0Find *) returns long: TU-local type
//   sub_5FEB15(const char *, T5053C0Find *) returns long: TU-local type
//   sub_5FEB15(const char *, T51BEE0Find *) returns long: TU-local type
//   sub_5FEB15(const char *, T51CD10Find *) returns long: TU-local type
//   sub_5FEBDF(long, T5CA7E0Find *) returns int: TU-local type
//   sub_5FEBDF(long, T5135Find *) returns int: TU-local type
//   sub_5FEBDF(long, T6242DCFind *) returns int: TU-local type
//   sub_5FEBDF(long, T4EAF20Find *) returns int: TU-local type
//   sub_5FEBDF(long, T4920Find *) returns int: TU-local type
//   sub_5FEBDF(long, T5002D0Find *) returns int: TU-local type
//   sub_5FEBDF(long, T5053C0Find *) returns int: TU-local type
//   sub_5FEBDF(long, T51BEE0Find *) returns int: TU-local type
//   sub_5FEBDF(long, T51CD10Find *) returns int: TU-local type
//   sub_5FF460(const char *, const char *) also declared returning char* __cdecl
//   sub_5FFE0B(void *) also declared returning long __cdecl
//   sub_6087F2(const char *) returns S423830Hostent*: TU-local type
