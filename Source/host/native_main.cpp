// Entry point of the native game: the matched WinMain, called directly. No emulation layer:
// what is missing says so (`stub: NAME`, see Scripts/native_bind.py). Run it with
// Scripts/run_native.sh, which keeps the game's writes out of the user's install.
#include <execinfo.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include "host/matched_guest_image.h"

int sub_47AE20(int hInstance, int hPrevInstance, char* lpCmdLine, int nCmdShow);

static void Crashed(int sig, siginfo_t* info, void*)
{
    void* at[40];
    fprintf(stderr, "native: signal %d, address %p\n", sig, info->si_addr);
    backtrace_symbols_fd(at, backtrace(at, 40), 2);
    _exit(128 + sig);
}

int main(int argc, char** argv)
{
    static char none[1];
    setvbuf(stdout, 0, _IONBF, 0);
    struct sigaction sa = {};
    sa.sa_sigaction = Crashed;
    sa.sa_flags = SA_SIGINFO;
    const int sigs[] = { SIGSEGV, SIGBUS, SIGILL, SIGTRAP, SIGABRT, SIGFPE };
    for (int i = 0; i < 6; i++)
        sigaction(sigs[i], &sa, 0);
    if (argc < 2 || LoadGuestImage(argv[1]) != 0) {   // for ADDR() constants
        fprintf(stderr, "usage: aoe_native AOE2.EXE [command line]\n");
        return 2;
    }
    int r = sub_47AE20(0x400000, 0, argc > 2 ? argv[2] : none, 1);
    fprintf(stderr, "native: WinMain returned %d\n", r);
    return r;
}
