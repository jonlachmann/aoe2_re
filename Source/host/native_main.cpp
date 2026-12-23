// Entry point of the native game: the matched WinMain, called directly. No emulation layer:
// what is missing says so (`stub: NAME`, see Scripts/native_bind.py). Run it with
// Scripts/run_native.sh, which keeps the game's writes out of the user's install.
#include <execinfo.h>
#include <signal.h>
#include <sys/ucontext.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include "host/matched_guest_image.h"

int sub_47AE20(int hInstance, int hPrevInstance, char* lpCmdLine, int nCmdShow);

// The original's global constructors, in the order of its table at 0x64D004 (_cinit calls them
// before WinMain). Each also registers its destructor with atexit.
void sub_43E7C0();
void sub_43EB30();
void sub_465490();
void sub_4654C0();
void sub_48BAC0();
void sub_4927C0();
void sub_49F4A0();
void sub_4A6E30();
void sub_4A76D0();
void sub_55A590();
void sub_55A5E0();
void sub_55A630();
void sub_5BD500();
void sub_5CFAE0();
static void (*const g_constructors[])() = {
    sub_43E7C0, sub_43EB30, sub_465490, sub_4654C0, sub_48BAC0,
    sub_4927C0, sub_49F4A0, sub_4A6E30, sub_4A76D0, sub_55A590,
    sub_55A5E0, sub_55A630, sub_5BD500, sub_5CFAE0,
};

void SetupWorldTest();               // world_test.cpp
#ifdef __APPLE__
const char* PlatformAppFolder();     // platform/install.cpp
#else
static const char* PlatformAppFolder() { return ""; }
#endif

static void Crashed(int sig, siginfo_t* info, void* context)
{
    void* at[40];
    fprintf(stderr, "native: signal %d, address %p\n", sig, info->si_addr);
#if defined(__APPLE__) && defined(__aarch64__)
    at[0] = (void*)((ucontext_t*)context)->uc_mcontext->__ss.__pc;   // the frame walk starts at the caller of a leaf
    backtrace_symbols_fd(at, 1, 2);
#else
    (void)context;
#endif
    backtrace_symbols_fd(at, backtrace(at, 40), 2);
    _exit(128 + sig);
}

int main(int argc, char** argv)
{
    static char none[1];
    setvbuf(stdout, 0, _IONBF, 0);
    struct sigaction sa = {};
    sa.sa_sigaction = Crashed;
    sa.sa_flags = SA_SIGINFO | SA_RESETHAND;
    const int sigs[] = { SIGSEGV, SIGBUS, SIGILL, SIGTRAP, SIGABRT, SIGFPE };
    for (int i = 0; i < 6; i++)
        sigaction(sigs[i], &sa, 0);
    static char app_line[] = "NOSTARTUP";
    char* line = argc > 2 ? argv[2] : argc < 2 ? app_line : none;
    const char* exe = argc < 2 ? PlatformAppFolder() : argv[1];   // no arguments: started as the Mac app
    if (!exe)
        return 0;
    if (LoadGuestImage(exe) != 0) {   // for ADDR() constants
        fprintf(stderr, "usage: aoe_native [AOE2.EXE [command line]]\n");
        return 2;
    }
    for (void (*init)() : g_constructors)
        init();
    SetupWorldTest();
    int r = sub_47AE20(0x400000, 0, line, 1);
    fprintf(stderr, "native: WinMain returned %d\n", r);
    return r;
}
