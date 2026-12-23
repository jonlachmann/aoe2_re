// An int that holds a pointer in the original. VC6 sees plain int, so matched code is
// unchanged; the native build gets an integer wide enough for a 64-bit pointer.
#pragma once
#ifdef MATCHED_NATIVE
typedef long PTRINT;
#else
typedef int PTRINT;
#endif
