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

// Tables of pointers that the original reads and writes as 4-byte values. A saved value only
// says whether the entry is there; natively each entry is widened on the way in and written
// as a 4-byte flag on the way out.
#ifdef MATCHED_NATIVE
template <class Read, class P>
inline void ReadPtrs(Read read, PTRINT fd, P* p, int n)
{
    for (int i = 0; i < n; i++) {
        int v = 0;
        read(fd, (char*)&v, 4);
        p[i] = (P)(PTRINT)v;
    }
}
template <class Write, class P>
inline void WritePtrs(Write write, PTRINT fd, P* p, int n)
{
    for (int i = 0; i < n; i++) {
        int v = p[i] != 0;
        write(fd, (char*)&v, 4);
    }
}
// Structs that hold pointers, in files that are the 32-bit memory image. `f` is the layout: s short, i int, p pointer,
// a number before a letter repeats it, | starts a member struct with a pointer in it (8-aligned natively).
template <class Op>
inline void EachRec(Op op, PTRINT fd, void* recs, int n, const char* f, bool load)
{
    char* q = (char*)recs;
    for (; n > 0; n--) {
        for (const char* c = f; *c; c++) {
            int k = 0;
            while (*c >= '0' && *c <= '9')
                k = k * 10 + *c++ - '0';
            if (*c == '|' || *c == 'p')
                q = (char*)(((PTRINT)q + 7) & ~(PTRINT)7);
            if (*c == '|')
                continue;
            for (k = k ? k : 1; k > 0; k--) {
                int v = 0, size = *c == 's' ? 2 : 4;
                if (*c != 'p') {
                    op(fd, q, size);
                    q += size;
                    continue;
                }
                if (!load)
                    v = *(void**)q != 0;
                op(fd, (char*)&v, 4);
                if (load)
                    *(void**)q = 0;                  // the code sets it itself
                q += 8;
            }
        }
        q = (char*)(((PTRINT)q + 7) & ~(PTRINT)7);
    }
}
#define READ_RECS(fn, fd, p, n, size, f) EachRec(fn, fd, p, n, f, true)
#define WRITE_RECS(fn, fd, p, n, size, f) EachRec(fn, fd, p, n, f, false)
#define READ_PTRS(fn, fd, p, n) ReadPtrs(fn, fd, p, n)
#define WRITE_PTRS(fn, fd, p, n) WritePtrs(fn, fd, p, n)
// READ_INT: a 32-bit number of a file into a pointer-sized variable (an object id until the object is looked up)
#define READ_INT(fn, fd, v) do { int n_; fn(fd, &n_, 4); (v) = n_; } while (0)
#else
#define READ_RECS(fn, fd, p, n, size, f) fn(fd, p, (n) * (size))
#define WRITE_RECS(fn, fd, p, n, size, f) fn(fd, p, (n) * (size))
#define READ_PTRS(fn, fd, p, n) fn(fd, p, (n) * 4)
#define WRITE_PTRS(fn, fd, p, n) fn(fd, p, (n) * 4)
#define READ_INT(fn, fd, v) fn(fd, &(v), 4)
#endif

// The debug-build checks that the original kept: `__asm int 3`; and its one `nop` statement.
#ifdef MATCHED_NATIVE
#define INT3 __builtin_debugtrap();
#define NOP ;
#else
#define INT3 __asm int 3
#define NOP __asm nop
#endif

// PAD: the hidden fields of a partial class view, in bytes for VC6 and in a 64-bit build. The second
// number is computed from the real class: Scripts/view_pads.py.
#ifdef MATCHED_NATIVE
#define PAD(vc6, native) native
// The offset 0x.. of an object of class CLS, for code that computes addresses itself (Scripts/view_pads.py keeps
// the native number right).
#define OFF(cls, vc6, native) native
#define NPAD(at, native) char npad_##at[native];   // hidden pointers right before a field: no room in VC6
#else
#define PAD(vc6, native) vc6
#define OFF(cls, vc6, native) vc6
#define NPAD(at, native)
#endif

// EACH_FILE: a definition that several files repeat; VC6 links them apart, clang needs one kept.
#ifdef MATCHED_NATIVE
#define EACH_FILE __attribute__((weak))
#else
#define EACH_FILE
#endif

// A float local or cast the original kept in an x87 register, so with the digits of a double: VC6 only rounds to float when it
// stores to memory. Where the original's code never does that, the native build must not round either, or positions drift from
// the 1999 game's. Scripts/regfloat.py finds these functions; a local the original did store stays `float`.
#ifdef MATCHED_NATIVE
#define REGFLOAT double
#else
#define REGFLOAT float   // not a typedef: one more name in every file, and two functions stop matching
#endif
