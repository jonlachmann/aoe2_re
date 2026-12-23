// An int that holds a pointer in the original. VC6 sees plain int, so matched code is
// unchanged; the native build gets an integer wide enough for a 64-bit pointer.
#pragma once
#ifdef MATCHED_NATIVE
typedef __PTRDIFF_TYPE__ PTRINT;   // long, or long long on Windows
typedef __SIZE_TYPE__ UPTRINT;
#else
typedef int PTRINT;
typedef unsigned int UPTRINT;
#endif

// A float local that VC6 kept on the x87 stack, where it has 53 bits: assigning to it does not
// round. Multiplayer compares checksums of such results, so the native build must not round
// either (docs/sdl3_port_plan.md, D4). Scripts/fp_compare.py finds the places that need it.
#ifdef MATCHED_NATIVE
typedef double FPREG;
#else
typedef float FPREG;
#endif
