// Forced into the host files when they are built for the original exe (VC6).
#define AOE_ORIGINAL 1
#define for if (0) ; else for   // VC6 leaks the loop variable
#define SIGTRAP 5
#include <stdlib.h>
#define raise(n) __asm int 3
#define usleep(n) Sleep((n) / 1000)
extern "C" void __stdcall Sleep(unsigned long);
extern "C" void __cdecl _exit(int);
#define _Exit _exit
