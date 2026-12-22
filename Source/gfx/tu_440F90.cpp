// tu_440F90.cpp: TU062 of the original link order (0x440F90-0x443970), low confidence; name: placeholder.
// Classes: nv:0x4412B0 nv:0x441B40 nv:0x441120 nv:0x442F00
// Assembled by Scripts/tu_move.py from Source/gfx/C_cluster_4412B0.cpp, Source/gfx/C_cluster_441B40.cpp; functions in address order (docs/source_layout.md).

// ---- from Source/gfx/C_cluster_4412B0.cpp
#include "C_cluster_4412B0.hpp"
#include "C_cluster_441B40.hpp"

extern "C" int F_441330(int a, int b);
extern int g_comp_bitcount_6696f0;

// Compressor module callees (free cdecl functions in the original).
int sub_441120();
int sub_441690(int flush);
int sub_441940();
void sub_441B40();
void sub_441C40(int n, int* lens);
void sub_441CE0(int n, int* lens, int maxbits, int* codes);
void sub_441E00();
void sub_441FD0(int n, int* freq, int* lens);
void sub_442100(int* heap, int* freq, int n, int k);
void sub_442190(int maxbits);
void sub_442260();
int sub_442600();
int sub_442790();
int sub_4429B0();
int sub_4429E0();
void sub_442D70(unsigned int pos);
int sub_442F00();
int sub_442F60();
int sub_443290();
int sub_4436D0();
void sub_4424D0(int* dest, int* src, int count);
int* sub_4424F0(int* p, int val, int count);
int* sub_442560(int* p, int count);
int sub_442630();
void sub_4437C0(void* dst, int c, unsigned int n);
int sub_4436B0();
int sub_441600();
int sub_4412B0();
void sub_4414D0(unsigned int pos);
void sub_441520(int pos, int n);
int sub_442960(int pos);
void sub_441250(unsigned char* dst, unsigned char* src, int n);

#ifndef MATCHED_NATIVE

// 0x4412B0 — hand the pending output (+0x38164, length up to +0x38168) to
// the +0x3816C writer; on success rewind the output cursor.
typedef int(__cdecl* CompWriteFn)(int buf, int n);
#endif

#ifndef MATCHED_NATIVE
// 0x441330 — append an n-bit code to the bit buffer, flushing whole bytes
// (or a 16-bit word when there is room) to the output; while counting only
// (g_comp_flush_failed_66A47C) just add n to the +0x3811C bit total. 1 when a flush fails.
// WIP: orig keeps the new bit buffer in eax for the byte/word stores (reloads
// only after a flush) and the constant 2 in ecx; ours registers 2 in eax and
// reloads the buffer; the shared `return 1` also lands mid-function in orig.
// W8: the orig's eax is the or'ed g_comp_bitbuf_66A484 kept on no-flush paths and reloaded
// after a flush (PRE-like); an int macro temp / direct (unsigned short) store:
// no change; a `buf` local goes to ebx.
// W9 (123): the orig's eax stays live only if the constant 2 is not put in eax:
// an if/else PUTBYTE (`if (--n < 0) { do {..} while (--n < 0); store } else
// store`) gets edx/ecx for the 2 like the orig, but the do-loop entry becomes
// `mov edx,ecx; inc edx` instead of `inc [mem]` (141); an inline Put(char)
// helper keeps eax (word store uses ax) but puts the byte in ebx (106).
#define PUTBYTE_441330(c) \
    while (--g_comp_out_room_66A480 < 0) { \
        g_comp_out_room_66A480++; \
        if (sub_4412B0()) \
            return 1; \
    } \
    { unsigned char ch_ = (unsigned char)(c); *(unsigned char*)g_comp_outptr_66A488 = ch_; } \
    g_comp_outptr_66A488++;
#undef PUTBYTE_441330

#endif

// 0x4424D0 — dword copy loop.
// 0x442260 — build the bit-length tree: trim the literal/distance length
// counts, RLE-code both length lists into +0x37C04 (runs of 3..6 repeats via
// 0x4424F0, zero runs up to 138 via 0x442560), then size and code the 19
// bit-length symbols (max 7 bits).
// The RLE pass is an up-counting `for (i < total)` loop (VC6 reverses it into
// a spilled compiler counter); a named `do .. while (--total)` took ebp.

#ifndef MATCHED_NATIVE

// 0x442600 — flush a stored block (0x441330(2, 2)), else 0x442630.
int sub_442630();

// 0x442790 — stored block: 2 zero header bits, byte-align (0x441300), then
// LEN, ~LEN (little-endian) and the +0x3671C window bytes from +0x36714.
#define PUTBYTE_442790(c) \
    while (--g_comp_out_room_66A480 < 0) { \
        g_comp_out_room_66A480++; \
        if (sub_4412B0()) \
            return 1; \
    } \
    *(unsigned char*)g_comp_outptr_66A488 = (unsigned char)(c); \
    g_comp_outptr_66A488++;
#undef PUTBYTE_442790

#define LIT_BODY \
    g_comp_state_66A478->outp++; \
    g_comp_state_66A478->f_38120++; \
    g_comp_state_66A478->f_38124--; \
    g_comp_state_66A478->f_3671C++;

#define BIT0 \
    *g_comp_state_66A478->bitp <<= 1; \
    g_comp_state_66A478->bitcnt--; \
    if (g_comp_state_66A478->bitcnt == 0) { \
        if (sub_442F00()) \
            return 1; \
    }

#define LIT_ALL \
    *g_comp_state_66A478->outp = g_comp_window_66A48C[g_comp_state_66A478->f_38120]; \
    LIT_BODY \
    BIT0

// 0x443810 — compressor init: publish the state block, clamp the level to
// 1..1500, store the parameters, reset the tables (0x4438E0) and stamp it.
void sub_4438E0();

#endif

#undef PUTBYTE_441330
#undef PUTBYTE_442790
#undef LIT_BODY
#undef BIT0
#undef LIT_ALL

// ---- from Source/gfx/C_cluster_441B40.cpp
#include "C_cluster_441B40.hpp"

// ---- functions defined below that earlier ones call
#ifndef MATCHED_NATIVE
int sub_441120();
#endif
#ifndef MATCHED_NATIVE
void sub_441250(unsigned char* dst, unsigned char* src, int n);
#endif
#ifndef MATCHED_NATIVE
int sub_4412B0();
#endif
#ifndef MATCHED_NATIVE
void sub_4414D0(unsigned int pos);
#endif
#ifndef MATCHED_NATIVE
void sub_441520(unsigned int pos, unsigned int n);
#endif
#ifndef MATCHED_NATIVE
int sub_441600();
#endif
#ifndef MATCHED_NATIVE
int sub_441690(int flush);
#endif
#ifndef MATCHED_NATIVE
int sub_441940();
#endif
#ifndef MATCHED_NATIVE
void sub_441B40();
#endif
#ifndef MATCHED_NATIVE
void sub_441C40(int n, int* lens);
#endif
#ifndef MATCHED_NATIVE
void sub_441CE0(int n, int* lens, int maxbits, int* codes);
#endif
#ifndef MATCHED_NATIVE
void sub_441E00();
#endif
#ifndef MATCHED_NATIVE
void sub_441FD0(int n, int* freq, int* lens);
#endif
#ifndef MATCHED_NATIVE
void sub_442100(int* heap, int* freq, int n, int k);
#endif
#ifndef MATCHED_NATIVE
void sub_442190(int maxbits);
#endif
#ifndef MATCHED_NATIVE
void sub_442260();
#endif
void sub_4424D0(int* dest, int* src, int count);
#ifndef MATCHED_NATIVE
int* sub_4424F0(int* p, int val, int count);
#endif
#ifndef MATCHED_NATIVE
int* sub_442560(int* p, int count);
#endif
#ifndef MATCHED_NATIVE
int sub_442600();
#endif
#ifndef MATCHED_NATIVE
int sub_442630();
#endif
#ifndef MATCHED_NATIVE
int sub_442790();
#endif
#ifndef MATCHED_NATIVE
int sub_442960(int pos);
#endif
#ifndef MATCHED_NATIVE
int sub_4429B0();
#endif
#ifndef MATCHED_NATIVE
int sub_4429E0();
#endif
#ifndef MATCHED_NATIVE
void sub_442D70(unsigned int pos);
#endif
#ifndef MATCHED_NATIVE
int sub_442F00();
#endif
#ifndef MATCHED_NATIVE
int sub_442F60();
#endif
#ifndef MATCHED_NATIVE
int sub_443290();
#endif
#ifndef MATCHED_NATIVE
int __cdecl sub_4436B0();
#endif
#ifndef MATCHED_NATIVE
int sub_4436D0();
#endif
#ifndef MATCHED_NATIVE
void sub_4437C0(void* dst, int c, unsigned int n);
#endif
#ifndef MATCHED_NATIVE
void sub_4438E0();
#endif

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x440F90)
int sub_440F90(CompState* s, int a, int b, int c)
{
    g_comp_state_66A478 = s;
    if (s == 0 || s->magic != 0x12345678)
        return 2;
    g_comp_state_66A478->f_3815C = a;
    g_comp_state_66A478->f_38160 = b;
    g_comp_state_66A478->f_38154 = g_comp_state_66A478->f_3815C;
    g_comp_state_66A478->f_38158 = g_comp_state_66A478->f_38160;
    g_comp_state_66A478->f_38140 = c;
    g_comp_window_66A48C = g_comp_state_66A478->window;
    g_comp_head_66A99C = g_comp_state_66A478->head;
    g_comp_prev_6696EC = g_comp_state_66A478->prev;
    g_comp_link_6696E8 = g_comp_state_66A478->link;
    g_comp_max_chain_669660 = g_comp_state_66A478->f_38134;
    g_comp_match_len_66A514 = g_comp_state_66A478->f_3812C;
    g_comp_match_dist_66A9A0 = g_comp_state_66A478->f_38130;
    g_comp_bitbuf_66A484 = g_comp_state_66A478->f_38110;
    g_comp_bitcount_6696f0 = g_comp_state_66A478->f_38114;
    g_comp_flush_failed_66A47C = g_comp_state_66A478->f_38118;
    g_comp_outptr_66A488 = g_comp_state_66A478->f_38170;
    g_comp_out_room_66A480 = g_comp_state_66A478->f_38174;
    int r = sub_441120();
    g_comp_state_66A478->f_3812C = g_comp_match_len_66A514;
    g_comp_state_66A478->f_38130 = g_comp_match_dist_66A9A0;
    g_comp_state_66A478->f_38110 = g_comp_bitbuf_66A484;
    g_comp_state_66A478->f_38114 = g_comp_bitcount_6696f0;
    g_comp_state_66A478->f_38118 = g_comp_flush_failed_66A47C;
    g_comp_state_66A478->f_38170 = g_comp_outptr_66A488;
    g_comp_state_66A478->f_38174 = g_comp_out_room_66A480;
    return r;
}
#endif

#ifndef MATCHED_NATIVE
// 0x441120 — compress loop: fill the window (0x4436D0), slide the hash
// chains, insert and emit each 0x1000-byte block (0x442960) until the input
// is done, then flush (0x4436B0 / 0x441600 / 0x441300 / 0x4412B0) and mark
// the state finished. Returns 0 while waiting for input, 1 otherwise.
MATCH_FUNC(0x441120)
int sub_441120()
{
    for (;;) {
        if (sub_4436D0() && g_comp_state_66A478->f_38140 == 0)
            return 0;
        if (g_comp_state_66A478->f_38144)
            sub_4414D0(g_comp_state_66A478->f_38148);
        sub_441520(g_comp_state_66A478->f_38148, g_comp_state_66A478->f_38124);
        if (g_comp_state_66A478->f_38148 == 0)
            sub_441250(g_comp_state_66A478->window + 0x8000, g_comp_state_66A478->window, 0x1102);
        if (sub_442960(g_comp_state_66A478->f_38148))
            return 1;
        g_comp_state_66A478->f_38148 += 0x1000;
        if (g_comp_state_66A478->f_38148 == 0x8000) {
            g_comp_state_66A478->f_38148 = 0;
            g_comp_state_66A478->f_38144 = 1;
        }
        if (g_comp_state_66A478->f_38140 != 0 && g_comp_state_66A478->f_38158 == 0)
            break;
        g_comp_state_66A478->f_38124 = 0;
    }
    if (!sub_4436B0() && !sub_441600() && !C_cluster_4412B0::Init_441300() && !sub_4412B0())
        g_comp_state_66A478->magic = 0xabcd1234;
    return 1;
}
#endif

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x441250)
void sub_441250(unsigned char* dst, unsigned char* src, int n)
{
    if (n >= 16) {
        unsigned int k = (unsigned int)n >> 4;
        n -= k * 16;
        do {
            ((int*)dst)[0] = ((int*)src)[0];
            ((int*)dst)[1] = ((int*)src)[1];
            ((int*)dst)[2] = ((int*)src)[2];
            ((int*)dst)[3] = ((int*)src)[3];
            src += 16;
            dst += 16;
        } while (--k);
    }
    while (n) {
        *dst++ = *src++;
        n--;
    }
}
#endif

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x4412B0)
int sub_4412B0()
{
    if (((CompWriteFn)g_comp_state_66A478->f_3816C)(g_comp_state_66A478->f_38164, g_comp_state_66A478->f_38168 - g_comp_out_room_66A480))
        return 1;
    g_comp_outptr_66A488 = g_comp_state_66A478->f_38164;
    g_comp_out_room_66A480 = g_comp_state_66A478->f_38168;
    return 0;
}
#endif

MATCH_FUNC(0x441300)
int C_cluster_4412B0::Init_441300()
{
    if (F_441330(0, 7) != 0)
        return 1;
    g_comp_bitcount_6696f0 = 0;
    return 0;
}

#ifndef MATCHED_NATIVE
#define PUTBYTE_441330(c) \
    while (--g_comp_out_room_66A480 < 0) { \
        g_comp_out_room_66A480++; \
        if (sub_4412B0()) \
            return 1; \
    } \
    { unsigned char ch_ = (unsigned char)(c); *(unsigned char*)g_comp_outptr_66A488 = ch_; } \
    g_comp_outptr_66A488++;
#endif
#ifndef MATCHED_NATIVE
// guided search 2026-12-17: blk 48 -> 42 via arm 1 of the if at L186: copy 1 tail stmt(s) (L195) + goto
// 2026-12-21 wave 6 (42): `& 0xff` / `& 0xffff` arguments, an inline Buf() accessor, an int/char macro temp
// and a direct byte store are byte-identical: the miss is the original's register forward of the or-result
// (`mov [ecx],al`, `mov [edx],ax` without reloading +0x66A484), lost once #2 takes eax.
// wave 7 2026-12-22 (42 -> 40, G7 sinkinc.py): the 8-bit path stores the buffer before the count, as the
// binary does (+0x66A488, +0x66A484, +0x6696F0).
WIP_FUNC(0x441330)
extern "C" int F_441330(int code, int n)
{
    if (g_comp_flush_failed_66A47C) {
        g_comp_state_66A478->f_3811C += n;
        return 0;
    }
    g_comp_bitbuf_66A484 |= code << g_comp_bitcount_6696f0;
    g_comp_bitcount_6696f0 += n;
    if (g_comp_bitcount_6696f0 >= 8) {
        if (g_comp_bitcount_6696f0 >= 16) {
            g_comp_out_room_66A480 -= 2;
            if (g_comp_out_room_66A480 < 0) {
                g_comp_out_room_66A480 += 2;
                PUTBYTE_441330(g_comp_bitbuf_66A484);
                PUTBYTE_441330((unsigned int)g_comp_bitbuf_66A484 >> 8);
                g_comp_bitcount_6696f0 -= 16;
                goto gs_j156;
            } else {
                unsigned short w = (unsigned short)g_comp_bitbuf_66A484;
                *(unsigned short*)g_comp_outptr_66A488 = w;
                g_comp_outptr_66A488 += 2;
            }
            g_comp_bitcount_6696f0 -= 16;
            gs_j156: ;
            g_comp_bitbuf_66A484 = (unsigned int)g_comp_bitbuf_66A484 >> 16;
            return 0;
        }
        PUTBYTE_441330(g_comp_bitbuf_66A484);
        g_comp_bitbuf_66A484 = (unsigned int)g_comp_bitbuf_66A484 >> 8;
        g_comp_bitcount_6696f0 -= 8;
    }
    return 0;
}
#endif

#ifndef MATCHED_NATIVE
// 0x4414D0 — unlink the 0x1000 positions from pos on from the hash chains.
MATCH_FUNC(0x4414D0)
void sub_4414D0(unsigned int pos)
{
    for (unsigned int i = pos; i < pos + 0x1000; i++) {
        unsigned int h = g_comp_link_6696E8[i];
        if (h & 0x8000) {
            if (h != 0xffff)
                g_comp_head_66A99C[h & 0x7fff] = 0xffff;
        } else {
            g_comp_prev_6696EC[h] = 0xffff;
        }
    }
}
#endif

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x441520)
void sub_441520(unsigned int pos, unsigned int n)
{
    int i0 = n - 2;
    unsigned int i = i0 < 0 ? 0 : i0;
    for (; i < n; i++) {
        g_comp_link_6696E8[pos + i] = 0xffff;
        g_comp_prev_6696EC[pos + i] = 0xffff;
    }
    if ((int)n > 2) {
        unsigned int h = g_comp_window_66A48C[pos];
        h = ((h & 0xff) << 5) ^ g_comp_window_66A48C[pos + 1];
        unsigned int end = pos + n - 2;
        for (; pos < end; pos++) {
            h = ((h & 0xff) << 5) ^ g_comp_window_66A48C[pos + 2];
            g_comp_link_6696E8[pos] = (unsigned short)(h | 0x8000);
            g_comp_prev_6696EC[pos] = g_comp_head_66A99C[h];
            if (g_comp_prev_6696EC[pos] != 0xffff)
                g_comp_link_6696E8[g_comp_prev_6696EC[pos]] = (unsigned short)pos;
            g_comp_head_66A99C[h] = (unsigned short)pos;
        }
    }
}
#endif

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x441600)
int sub_441600()
{
    if (g_comp_state_66A478->bitcnt != 32) {
        g_comp_state_66A478->nsym += 32 - g_comp_state_66A478->bitcnt;
        while (g_comp_state_66A478->bitcnt != 0) {
            *g_comp_state_66A478->bitp <<= 1;
            g_comp_state_66A478->bitcnt--;
        }
        g_comp_state_66A478->bitp++;
        g_comp_state_66A478->bitcnt = 32;
    }
    return sub_441690(1);
}
#endif

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x441690)
int sub_441690(int flush)
{
    g_comp_state_66A478->f_36718 = g_comp_state_66A478->f_38120;
    if (g_comp_state_66A478->nsym != 0) {
        if (F_441330(0, 1))
            return 1;
        if (g_comp_state_66A478->f_38138 == 0) {
            sub_441B40();
            if (C_cluster_4412B0::Check_441DE0())
                return 1;
            if (sub_441940())
                return 1;
        } else if (g_comp_state_66A478->f_38138 == 1) {
            sub_441E00();
            if (sub_442600())
                return 1;
            if (sub_441940())
                return 1;
        } else if (g_comp_state_66A478->nsym < 0x80) {
            g_comp_flush_failed_66A47C = 1;
            g_comp_state_66A478->f_3811C = 0;
            sub_441B40();
            if (C_cluster_4412B0::Check_441DE0())
                return 1;
            if (sub_441940())
                return 1;
            unsigned int fixed = g_comp_state_66A478->f_3811C;
            g_comp_state_66A478->f_3811C = 0;
            sub_441E00();
            if (sub_442600())
                return 1;
            if (sub_441940())
                return 1;
            unsigned int dyn = g_comp_state_66A478->f_3811C;
            g_comp_flush_failed_66A47C = 0;
            unsigned int stored = g_comp_state_66A478->f_3671C * 8 + 0x22;
            int pad = (g_comp_bitcount_6696f0 + 2) & 7;
            if (pad)
                stored += 8 - pad;
            if (stored < fixed && stored < dyn) {
                if (sub_442790())
                    return 1;
            } else if (fixed < dyn) {
                sub_441B40();
                if (C_cluster_4412B0::Check_441DE0())
                    return 1;
                if (sub_441940())
                    return 1;
            } else {
                if (sub_442600())
                    return 1;
                if (sub_441940())
                    return 1;
            }
        } else if (g_comp_state_66A478->f_3671C >= 0x3999) {
            sub_441E00();
            if (sub_442600())
                return 1;
            if (sub_441940())
                return 1;
        } else {
            g_comp_flush_failed_66A47C = 1;
            g_comp_state_66A478->f_3811C = 0;
            sub_441E00();
            if (sub_442600())
                return 1;
            if (sub_441940())
                return 1;
            unsigned int dyn = g_comp_state_66A478->f_3811C;
            g_comp_flush_failed_66A47C = 0;
            unsigned int stored = g_comp_state_66A478->f_3671C * 8 + 0x22;
            int pad = (g_comp_bitcount_6696f0 + 2) & 7;
            if (pad)
                stored += 8 - pad;
            if (stored < dyn) {
                if (sub_442790())
                    return 1;
            } else {
                if (sub_442600())
                    return 1;
                if (sub_441940())
                    return 1;
            }
        }
    }
    g_comp_state_66A478->bitp = g_comp_state_66A478->bits;
    g_comp_state_66A478->bitcnt = 0x20;
    g_comp_state_66A478->outp = g_comp_state_66A478->out;
    g_comp_state_66A478->nsym = 0;
    g_comp_state_66A478->f_3671C = 0;
    g_comp_state_66A478->f_36714 = g_comp_state_66A478->f_36718;
    if (flush) {
        if (F_441330(1, 1))
            return 1;
        sub_441B40();
        if (C_cluster_4412B0::Check_441DE0())
            return 1;
        if (sub_441940())
            return 1;
    }
    return 0;
}
#endif

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x441940)
int sub_441940()
{
    unsigned int* bp;
    unsigned char* p;
    p = g_comp_state_66A478->out;
    int n;
    int cnt;
    cnt = 0;
    unsigned int bits = 0;
    bp = g_comp_state_66A478->bits;
    n = g_comp_state_66A478->nsym;
    for (; n > 0; n--) {
        if (cnt == 0) {
            cnt = 32;
            bits = *bp++;
        }
        if (bits & 0x80000000) {
            unsigned int len = p[0];
            unsigned int dist = *(unsigned short*)(p + 1) - 1;
            int c = g_length_code_651520[len];
            if (F_441330(g_comp_state_66A478->lcode[c], g_comp_state_66A478->llen[c]))
                return 1;
            if (F_441330(g_length_extra_mask_651820[len] & len, g_length_extra_bits_651720[len]))
                return 1;
            if (dist < 0x200) {
                int dc = g_dist_code_651920[dist];
                if (F_441330(g_comp_state_66A478->dcode[dc], g_comp_state_66A478->dlen[dc]))
                    return 1;
                if (F_441330(g_dist_extra_mask_651D20[dist] & dist, g_dist_extra_bits_651B20[dist]))
                    return 1;
            } else {
                unsigned int d8 = dist >> 8;
                int dc = g_dist_code_hi_651F20[d8];
                if (F_441330(g_comp_state_66A478->dcode[dc], g_comp_state_66A478->dlen[dc]))
                    return 1;
                if (F_441330(g_dist_hi_extra_mask_652020[d8] & dist, g_dist_hi_extra_bits_651FA0[d8]))
                    return 1;
            }
            p += 3;
        } else {
            unsigned char c = *p++;
            if (F_441330(g_comp_state_66A478->lcode[c], g_comp_state_66A478->llen[c]))
                return 1;
        }
        bits <<= 1;
        cnt--;
    }
    return F_441330(g_comp_state_66A478->lcode[256], g_comp_state_66A478->llen[256]) != 0;
}
#endif

#ifndef MATCHED_NATIVE
// 0x441B40 — the fixed Huffman code: literal lengths 8/9/7/8, distance
// lengths 5, sorted and coded through 0x441C40 / 0x441CE0.
MATCH_FUNC(0x441B40)
void sub_441B40()
{
    C_cluster_441B40::Fill_441C20(g_comp_state_66A478->llen, 8, 0x90);
    C_cluster_441B40::Fill_441C20(g_comp_state_66A478->llen + 0x90, 9, 0x70);
    C_cluster_441B40::Fill_441C20(g_comp_state_66A478->llen + 0x100, 7, 0x18);
    C_cluster_441B40::Fill_441C20(g_comp_state_66A478->llen + 0x118, 8, 8);
    sub_441C40(0x120, g_comp_state_66A478->llen);
    sub_441CE0(0x120, g_comp_state_66A478->llen, 0xf, g_comp_state_66A478->lcode);
    C_cluster_441B40::Fill_441C20(g_comp_state_66A478->dlen, 5, 0x20);
    sub_441C40(0x20, g_comp_state_66A478->dlen);
    sub_441CE0(0x20, g_comp_state_66A478->dlen, 0xf, g_comp_state_66A478->dcode);
}
#endif

MATCH_FUNC(0x441C20)
void C_cluster_441B40::Fill_441C20(int* dest, int value, unsigned int count)
{
    if (count != 0) {
        for (; count != 0; --count)
            *dest++ = value;
    }
}

#ifndef MATCHED_NATIVE
// 0x441C40 — count the code lengths, turn the counts into start offsets and
// sort the used symbols by length into g_comp_sorted_syms_669B74 (g_comp_used_count_669FF4 = used count).
MATCH_FUNC(0x441C40)
void sub_441C40(int n, int* lens)
{
    int i;
    g_comp_used_count_669FF4 = 0;
    C_cluster_441B40::Fill_441C20(g_comp_bl_count_66A490, 0, 0x21);
    for (i = 0; i < n; i++)
        g_comp_bl_count_66A490[lens[i]]++;
    int sum = 0;
    for (i = 1; i <= 0x20; i++) {
        g_comp_next_code_669664[i] = sum;
        sum += g_comp_bl_count_66A490[i];
    }
    for (i = 0; i < n; i++) {
        int l = lens[i];
        if (l != 0) {
            g_comp_sorted_syms_669B74[g_comp_next_code_669664[l]] = i;
            g_comp_next_code_669664[l]++;
            g_comp_used_count_669FF4++;
        }
    }
}
#endif

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x441CE0)
void sub_441CE0(int n, int* lens, int maxbits, int* codes)
{
    int i;
    int k;
    if (g_comp_used_count_669FF4 == 0)
        return;
    for (i = 0; i < n; i++)
        codes[i] = 0;
    k = 0;
    for (i = 1; i <= maxbits; i++) {
        int c = g_comp_bl_count_66A490[i];
        for (int j = 0; j < c; j++)
            g_comp_sorted_lens_6696F4[k + j] = i;
        if (c > 0)
            k += c;
    }
    int code = 0;
    g_comp_next_code_669664[1] = 0;
    for (i = 2; i <= maxbits; i++) {
        code = (code + g_comp_bl_count_66A490[i - 1]) << 1;
        g_comp_next_code_669664[i] = code;
    }
    for (i = 0; i < g_comp_used_count_669FF4; i++)
        lens[g_comp_sorted_syms_669B74[i]] = g_comp_sorted_lens_6696F4[i];
    for (i = 0; i < n; i++) {
        if (lens[i] != 0) {
            unsigned int v = g_comp_next_code_669664[lens[i]]++;
            int r = 0;
            for (int b = lens[i]; b > 0; b--) {
                r = r + r | (v & 1);
                v >>= 1;
            }
            codes[i] = r;
        }
    }
}
#endif

MATCH_FUNC(0x441DE0)
int C_cluster_4412B0::Check_441DE0()
{
    return F_441330(1, 2) != 0;
}

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x441E00)
void sub_441E00()
{
    unsigned char* p;
    int cnt;
    unsigned int* bp;
    unsigned int bits;
    p = g_comp_state_66A478->out;
    cnt = 0;
    bits = 0;
    bp = g_comp_state_66A478->bits;
    C_cluster_441B40::Fill_441C20(g_comp_state_66A478->lfreq, 0, 0x120);
    C_cluster_441B40::Fill_441C20(g_comp_state_66A478->dfreq, 0, 0x20);
    for (int n = g_comp_state_66A478->nsym; n > 0; n--) {
        if (cnt == 0) {
            cnt = 32;
            bits = *bp++;
        }
        if (bits & 0x80000000) {
            unsigned int dist = *(unsigned short*)(p + 1) - 1;
            g_comp_state_66A478->lfreq[g_length_code_651520[p[0]]]++;
            if (dist < 0x200)
                g_comp_state_66A478->dfreq[g_dist_code_651920[dist]]++;
            else
                g_comp_state_66A478->dfreq[g_dist_code_hi_651F20[dist >> 8]]++;
            p += 3;
        } else {
            g_comp_state_66A478->lfreq[*p++]++;
        }
        bits <<= 1;
        cnt--;
    }
    g_comp_state_66A478->lfreq[256]++;
    sub_441FD0(0x120, g_comp_state_66A478->lfreq, g_comp_state_66A478->llen);
    sub_441C40(0x120, g_comp_state_66A478->llen);
    sub_442190(15);
    sub_441CE0(0x120, g_comp_state_66A478->llen, 15, g_comp_state_66A478->lcode);
    sub_441FD0(0x20, g_comp_state_66A478->dfreq, g_comp_state_66A478->dlen);
    sub_441C40(0x20, g_comp_state_66A478->dlen);
    sub_442190(15);
    sub_441CE0(0x20, g_comp_state_66A478->dlen, 15, g_comp_state_66A478->dcode);
    sub_442260();
}
#endif

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x441FD0)
void sub_441FD0(int n, int* freq, int* lens)
{
    int i;
    for (i = 0; i < n; i++)
        g_comp_tree_link_669FF8[i] = -1;
    for (i = 0; i < n; i++)
        lens[i] = 0;
    int len = 1;
    for (i = 0; i < n; i++) {
        if (freq[i] != 0)
            g_comp_heap_66A518[len++] = i;
    }
    len--;
    if (len <= 1) {
        if (len != 0)
            lens[g_comp_heap_66A518[1]] = 1;
        return;
    }
    i = len >> 1;
    while (i)
        sub_442100(g_comp_heap_66A518, freq, len, i--);
    do {
        int top = g_comp_heap_66A518[1];
        g_comp_heap_66A518[1] = g_comp_heap_66A518[len--];
        sub_442100(g_comp_heap_66A518, freq, len, 1);
        int s = g_comp_heap_66A518[1];
        int last;
        freq[g_comp_heap_66A518[1]] += freq[top];
        sub_442100(g_comp_heap_66A518, freq, len, 1);
        do {
            last = s;
            lens[s]++;
            s = g_comp_tree_link_669FF8[s];
        } while (s != -1);
        g_comp_tree_link_669FF8[last] = top;
        do {
            lens[top]++;
            top = g_comp_tree_link_669FF8[top];
        } while (top != -1);
    } while (len != 1);
}
#endif

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x442100)
void sub_442100(int* heap, int* freq, int n, int k)
{
    int v = heap[k];
    int j = k * 2;
    while (j <= n) {
        if (j < n) {
            int a = heap[j + 1];
            int b = heap[j];
            if (freq[b] > freq[a] || (freq[b] == freq[a] && b < a))
                j++;
        }
        if (freq[v] < freq[heap[j]])
            break;
        if (freq[v] == freq[heap[j]] && v > heap[j])
            break;
        heap[k] = heap[j];
        k = j;
        j *= 2;
    }
    heap[k] = v;
}
#endif

#ifndef MATCHED_NATIVE
// WIP: one line off: the inner `for (i = top; ...)` loop indexes/tests the
// hoisted maxbits-1 copy (edi) where the original uses i (eax). Without the
// `top` local the hoisted lea lands after `sub esi,eax`. Tried in-place total,
// int/unsigned over, while/goto/split-search forms, j counter, permute.py.
// W8: `i >= 1`/`0 < i`, i = top in the do body, an inline Borrow(top/maxbits-1)
// helper, do-while with guard, search-then-update: with top the test still
// uses edi; without it the sub lands before the lea (no form gets both).
// 2026-12-21: sched.sh on the no-top form: the preheader window holds only `sub esi,eax` and the
// hoisted `lea edi,[edx-1]`, both priority 4 (height 2), so IL order decides and the hoisted lea is
// appended after the `over` statement. With top, C2 copy-propagates top into the test whatever its
// type (unsigned/long top, top + 0, split assignment, top = maxbits / i = top - 1): all blk 2.
// 2026-12-21 MATCH: no `over` count at all: `for (; total != 1 << maxbits; total--)`. The original's
// `cmp esi,eax; je` is that loop's guard and `sub esi,eax` its count-to-zero (LFTR) preheader, which C2
// places after the hoisted `maxbits - 1` lea.
MATCH_FUNC(0x442190)
void sub_442190(int maxbits)
{
    int i;
    if (g_comp_used_count_669FF4 <= 1)
        return;
    for (i = maxbits + 1; i <= 32; i++)
        g_comp_bl_count_66A490[maxbits] += g_comp_bl_count_66A490[i];
    unsigned int total = 0;
    for (i = maxbits; i > 0; i--)
        total += (unsigned int)g_comp_bl_count_66A490[i] << (maxbits - i);
    for (; total != 1 << maxbits; total--) {
        g_comp_bl_count_66A490[maxbits]--;
        for (i = maxbits - 1; i > 0; i--) {
            if (g_comp_bl_count_66A490[i] != 0) {
                g_comp_bl_count_66A490[i]--;
                g_comp_bl_count_66A490[i + 1] += 2;
                break;
            }
        }
    }
}
#endif

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x442260)
void sub_442260()
{
    int prev = 0xff;
    int zrun = 0;
    int run = 0;
    C_cluster_441B40::Fill_441C20(g_comp_state_66A478->bfreq, 0, 0x13);
    g_comp_state_66A478->f_38108 = 0x11d;
    while (g_comp_state_66A478->f_38108 >= 0 && g_comp_state_66A478->llen[g_comp_state_66A478->f_38108] == 0)
        g_comp_state_66A478->f_38108--;
    int v = g_comp_state_66A478->f_38108 + 1;
    if (v < 0x101)
        v = 0x101;
    g_comp_state_66A478->f_38108 = v;
    g_comp_state_66A478->f_3810C = 0x1d;
    while (g_comp_state_66A478->f_3810C >= 0 && g_comp_state_66A478->dlen[g_comp_state_66A478->f_3810C] == 0)
        g_comp_state_66A478->f_3810C--;
    v = g_comp_state_66A478->f_3810C + 1;
    if (v < 1)
        v = 1;
    g_comp_state_66A478->f_3810C = v;
    sub_4424D0(g_comp_state_66A478->cl_37704, g_comp_state_66A478->llen, g_comp_state_66A478->f_38108);
    sub_4424D0(g_comp_state_66A478->cl_37704 + g_comp_state_66A478->f_38108, g_comp_state_66A478->dlen, g_comp_state_66A478->f_3810C);
    int* src = g_comp_state_66A478->cl_37704;
    int* p = g_comp_state_66A478->rle_37C04;
    int total = g_comp_state_66A478->f_3810C + g_comp_state_66A478->f_38108;
    if (total > 0) {
        int c;
        for (int i = 0; i < total; i++) {
            c = *src++;
            if (c == 0) {
                if (run) {
                    p = sub_4424F0(p, prev, run);
                    run = 0;
                }
                zrun++;
                if (zrun == 0x8a) {
                    p = sub_442560(p, zrun);
                    zrun = 0;
                }
            } else {
                if (zrun) {
                    p = sub_442560(p, zrun);
                    zrun = 0;
                }
                if (c != prev) {
                    if (run) {
                        p = sub_4424F0(p, prev, run);
                        run = 0;
                    }
                    g_comp_state_66A478->bfreq[c]++;
                    *p++ = c;
                } else {
                    run++;
                    if (run == 6) {
                        p = sub_4424F0(p, prev, run);
                        run = 0;
                    }
                }
            }
            prev = c;
        }
        if (run)
            p = sub_4424F0(p, c, run);
        else if (zrun)
            p = sub_442560(p, zrun);
    }
    g_comp_state_66A478->f_38104 = (int)p;
    sub_441FD0(0x13, g_comp_state_66A478->bfreq, g_comp_state_66A478->blen);
    sub_441C40(0x13, g_comp_state_66A478->blen);
    sub_442190(7);
    sub_441CE0(0x13, g_comp_state_66A478->blen, 7, g_comp_state_66A478->bcode);
}
#endif

MATCH_FUNC(0x4424D0)
void sub_4424D0(int* dest, int* src, int count)
{
    while (count != 0)
    {
        *dest++ = *src++;
        count--;
    }
}

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x4424F0)
int* sub_4424F0(int* p, int val, int count)
{
    if (count < 3) {
        g_comp_state_66A478->bfreq[val] += count;
        while (count--)
            *p++ = val;
    } else {
        g_comp_state_66A478->bfreq[16]++;
        *p++ = 16;
        *p++ = count - 3;
    }
    return p;
}
#endif

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x442560)
int* sub_442560(int* p, int count)
{
    if (count < 3) {
        g_comp_state_66A478->bfreq[0] += count;
        while (count--)
            *p++ = 0;
    } else if (count <= 10) {
        g_comp_state_66A478->bfreq[17]++;
        *p++ = 17;
        *p++ = count - 3;
    } else {
        g_comp_state_66A478->bfreq[18]++;
        *p++ = 18;
        *p++ = count - 11;
    }
    return p;
}
#endif

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x442600)
int sub_442600()
{
    if (F_441330(2, 2))
        return 1;
    return sub_442630() != 0;
}
#endif

#ifndef MATCHED_NATIVE
// 0x442630 — dynamic block header: HLIT/HDIST, the used bit-length code
// lengths in the g_bl_order_65150C order (at least 4), then the RLE-coded literal and
// distance lengths (16/17/18 carry 2/3/7 extra bits).
MATCH_FUNC(0x442630)
int sub_442630()
{
    if (F_441330(g_comp_state_66A478->f_38108 - 0x101, 5))
        return 1;
    if (F_441330(g_comp_state_66A478->f_3810C - 1, 5))
        return 1;
    int i;
    for (i = 0x12; i >= 0; i--) {
        if (g_comp_state_66A478->blen[g_bl_order_65150C[i]])
            break;
    }
    int n = i + 1;
    if (n < 4)
        n = 4;
    if (F_441330(n - 4, 4))
        return 1;
    for (i = 0; i < n; i++) {
        if (F_441330(g_comp_state_66A478->blen[g_bl_order_65150C[i]], 3))
            return 1;
    }
    for (int* p = g_comp_state_66A478->rle_37C04; p < (int*)g_comp_state_66A478->f_38104; ) {
        int c = *p++;
        if (F_441330(g_comp_state_66A478->bcode[c], g_comp_state_66A478->blen[c]))
            return 1;
        if (c == 16) {
            if (F_441330(*p++, 2))
                return 1;
        } else if (c == 17) {
            if (F_441330(*p++, 3))
                return 1;
        } else if (c == 18) {
            if (F_441330(*p++, 7))
                return 1;
        }
    }
    return 0;
}
#endif

#ifndef MATCHED_NATIVE
#define PUTBYTE_442790(c) \
    while (--g_comp_out_room_66A480 < 0) { \
        g_comp_out_room_66A480++; \
        if (sub_4412B0()) \
            return 1; \
    } \
    *(unsigned char*)g_comp_outptr_66A488 = (unsigned char)(c); \
    g_comp_outptr_66A488++;
#endif
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x442790)
int sub_442790()
{
    if (F_441330(0, 2))
        return 1;
    if (C_cluster_4412B0::Init_441300())
        return 1;
    PUTBYTE_442790(g_comp_state_66A478->f_3671C);
    PUTBYTE_442790(g_comp_state_66A478->f_3671C >> 8);
    PUTBYTE_442790(~g_comp_state_66A478->f_3671C);
    PUTBYTE_442790(~g_comp_state_66A478->f_3671C >> 8);
    int n = g_comp_state_66A478->f_3671C;
    int pos = g_comp_state_66A478->f_36714;
    for (; n > 0; n--) {
        PUTBYTE_442790(g_comp_window_66A48C[pos]);
        pos = (pos + 1) & 0x7fff;
    }
    return 0;
}
#endif

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x442960)
int sub_442960(int pos)
{
    pos = (pos - g_comp_state_66A478->f_38120) & 0x7fff;
    g_comp_state_66A478->f_38124 += pos;
    g_comp_state_66A478->f_38128 = g_comp_state_66A478->f_38120 + pos + 0xefd;
    return sub_4429B0();
}
#endif

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x4429B0)
int sub_4429B0()
{
    if (g_comp_state_66A478->f_3813C != 0) {
        if (g_comp_max_chain_669660 < 4)
            return sub_443290();
        return sub_442F60();
    }
    return sub_4429E0();
}
#endif

#ifndef MATCHED_NATIVE
#define BIT0 \
    *g_comp_state_66A478->bitp <<= 1; \
    g_comp_state_66A478->bitcnt--; \
    if (g_comp_state_66A478->bitcnt == 0) { \
        if (sub_442F00()) \
            return 1; \
    }
#endif
#ifndef MATCHED_NATIVE
#define LIT_ALL \
    *g_comp_state_66A478->outp = g_comp_window_66A48C[g_comp_state_66A478->f_38120]; \
    LIT_BODY \
    BIT0
#endif
#ifndef MATCHED_NATIVE
#define LIT_BODY \
    g_comp_state_66A478->outp++; \
    g_comp_state_66A478->f_38120++; \
    g_comp_state_66A478->f_38124--; \
    g_comp_state_66A478->f_3671C++;
#endif
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x4429E0)
int sub_4429E0()
{
    while (g_comp_state_66A478->f_38124 != 0) {
        if (g_comp_state_66A478->f_38120 >= g_comp_state_66A478->f_38128)
            break;
        if (g_comp_prev_6696EC[g_comp_state_66A478->f_38120 & 0x7fff] == 0xffff) {
            LIT_ALL
            continue;
        }
        g_comp_match_len_66A514 = 2;
        sub_442D70(g_comp_state_66A478->f_38120);
        int len = g_comp_match_len_66A514;
        if (len == 2) {
            LIT_ALL
            continue;
        }
        unsigned int dist = g_comp_match_dist_66A9A0;
        while (len < 0x80) {
            unsigned int next = g_comp_state_66A478->f_38120 + 1;
            if (g_comp_prev_6696EC[next & 0x7fff] == 0xffff)
                break;
            sub_442D70(next);
            if (g_comp_match_len_66A514 > g_comp_state_66A478->f_38124 - 1)
                g_comp_match_len_66A514 = g_comp_state_66A478->f_38124 - 1;
            if (g_comp_match_len_66A514 <= len)
                break;
            dist = g_comp_match_dist_66A9A0;
            len = g_comp_match_len_66A514;
            LIT_ALL
        }
        if (len > g_comp_state_66A478->f_38124) {
            len = g_comp_state_66A478->f_38124;
            if (len <= 2) {
                LIT_ALL
                continue;
            }
        }
        int d = (g_comp_state_66A478->f_38120 - dist) & 0x7fff;
        if (len == 3 && d >= 0x4000) {
            LIT_ALL
            continue;
        }
        *g_comp_state_66A478->outp = (unsigned char)(len - 3);
        g_comp_state_66A478->outp++;
        *(unsigned short*)g_comp_state_66A478->outp = (unsigned short)d;
        g_comp_state_66A478->outp += 2;
        g_comp_state_66A478->f_38120 += len;
        g_comp_state_66A478->f_38124 -= len;
        g_comp_state_66A478->f_3671C += len;
        *g_comp_state_66A478->bitp = (*g_comp_state_66A478->bitp << 1) | 1;
        g_comp_state_66A478->bitcnt--;
        if (g_comp_state_66A478->bitcnt == 0) {
            if (sub_442F00())
                return 1;
        }
    }
    g_comp_state_66A478->f_38120 &= 0x7fff;
    return 0;
}
#endif

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x442D70)
void sub_442D70(unsigned int pos)
{
    unsigned int cur;
    unsigned char* scan;
    unsigned char* mend;
    int chain;
    unsigned short scan_end;
    unsigned short scan_start;
    cur = pos & 0x7fff;
    scan = g_comp_window_66A48C + pos;
    chain = g_comp_max_chain_669660;
    scan_end = *(unsigned short*)(g_comp_window_66A48C + g_comp_match_len_66A514 - 1 + pos);
    scan_start = *(unsigned short*)(g_comp_window_66A48C + pos);
    mend = g_comp_window_66A48C + g_comp_match_len_66A514 - 1;
    for (;;) {
        for (;;) {
            if (chain <= 0)
                return;
            chain--;
            cur = g_comp_prev_6696EC[cur];
            if (cur == 0xffff)
                return;
            if (*(unsigned short*)(mend + cur) == scan_end)
                break;
            chain--;
            cur = g_comp_prev_6696EC[cur];
            if (cur == 0xffff)
                return;
            if (*(unsigned short*)(mend + cur) == scan_end)
                break;
            chain--;
            cur = g_comp_prev_6696EC[cur];
            if (cur == 0xffff)
                return;
            if (*(unsigned short*)(mend + cur) == scan_end)
                break;
            chain--;
            cur = g_comp_prev_6696EC[cur];
            if (cur == 0xffff)
                return;
            if (*(unsigned short*)(mend + cur) == scan_end)
                break;
        }
        unsigned short* mp = (unsigned short*)(g_comp_window_66A48C + cur);
        if (*mp != scan_start)
            continue;
        unsigned short* sp = (unsigned short*)scan;
        int n;
        for (n = 32; n > 0; n--) {
            if (*++sp != *++mp) break;
            if (*++sp != *++mp) break;
            if (*++sp != *++mp) break;
            if (*++sp != *++mp) break;
        }
        if (n == 0) {
            g_comp_match_dist_66A9A0 = cur;
            g_comp_match_len_66A514 = 0x102;
            return;
        }
        int len = (sp - (unsigned short*)scan) * 2 + (*(unsigned char*)sp == *(unsigned char*)mp);
        if (len > g_comp_match_len_66A514) {
            g_comp_match_dist_66A9A0 = cur;
            g_comp_match_len_66A514 = len;
            scan_end = *(unsigned short*)(g_comp_window_66A48C + g_comp_match_len_66A514 - 1 + pos);
            mend = g_comp_window_66A48C + g_comp_match_len_66A514 - 1;
        }
    }
}
#endif

#ifndef MATCHED_NATIVE
// 0x442F00 — advance to the next 32-bit output word; flush (0x441690(0))
// once 0x3000 bits are pending.
MATCH_FUNC(0x442F00)
int sub_442F00()
{
    g_comp_state_66A478->bitp++;
    g_comp_state_66A478->bitcnt = 32;
    g_comp_state_66A478->nsym += 32;
    if (g_comp_state_66A478->nsym == 0x3000)
        return sub_441690(0);
    return 0;
}
#endif

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x442F60)
int sub_442F60()
{
    while (g_comp_state_66A478->f_38124 != 0) {
        if (g_comp_state_66A478->f_38120 >= g_comp_state_66A478->f_38128)
            break;
        if (g_comp_prev_6696EC[g_comp_state_66A478->f_38120 & 0x7fff] == 0xffff) {
            *g_comp_state_66A478->outp = g_comp_window_66A48C[g_comp_state_66A478->f_38120];
            LIT_BODY
            BIT0
            continue;
        }
        g_comp_match_len_66A514 = 2;
        sub_442D70(g_comp_state_66A478->f_38120);
        if (g_comp_match_len_66A514 == 2) {
            *g_comp_state_66A478->outp = g_comp_window_66A48C[g_comp_state_66A478->f_38120];
            LIT_BODY
            BIT0
            continue;
        }
        if (g_comp_match_len_66A514 > g_comp_state_66A478->f_38124) {
            g_comp_match_len_66A514 = g_comp_state_66A478->f_38124;
            if (g_comp_match_len_66A514 <= 2) {
                *g_comp_state_66A478->outp = g_comp_window_66A48C[g_comp_state_66A478->f_38120];
                LIT_BODY
                BIT0
                continue;
            }
        }
        int dist = (g_comp_state_66A478->f_38120 - g_comp_match_dist_66A9A0) & 0x7fff;
        if (g_comp_match_len_66A514 == 3 && dist >= 0x4000) {
            *g_comp_state_66A478->outp = g_comp_window_66A48C[g_comp_state_66A478->f_38120];
            LIT_BODY
            BIT0
            continue;
        }
        *g_comp_state_66A478->outp = (unsigned char)(g_comp_match_len_66A514 - 3);
        g_comp_state_66A478->outp++;
        *(unsigned short*)g_comp_state_66A478->outp = (unsigned short)dist;
        g_comp_state_66A478->outp += 2;
        g_comp_state_66A478->f_38120 += g_comp_match_len_66A514;
        g_comp_state_66A478->f_38124 -= g_comp_match_len_66A514;
        g_comp_state_66A478->f_3671C += g_comp_match_len_66A514;
        *g_comp_state_66A478->bitp = (*g_comp_state_66A478->bitp << 1) | 1;
        g_comp_state_66A478->bitcnt--;
        if (g_comp_state_66A478->bitcnt == 0) {
            if (sub_442F00())
                return 1;
        }
    }
    g_comp_state_66A478->f_38120 &= 0x7fff;
    return 0;
}
#endif

#ifndef MATCHED_NATIVE
// 0x443290 — the lazy-free variant of 0x442F60 for short chain limits
// (g_comp_max_chain_669660 < 4): only the hash head is tried (0x442D70's word compare
// inlined), up to 0x102 bytes.
MATCH_FUNC(0x443290)
int sub_443290()
{
    while (g_comp_state_66A478->f_38124 != 0) {
        if (g_comp_state_66A478->f_38120 >= g_comp_state_66A478->f_38128)
            break;
        g_comp_match_dist_66A9A0 = g_comp_prev_6696EC[g_comp_state_66A478->f_38120 & 0x7fff];
        if (g_comp_match_dist_66A9A0 == 0xffff) {
            LIT_ALL
            continue;
        }
        unsigned short* mp = (unsigned short*)(g_comp_window_66A48C + g_comp_match_dist_66A9A0);
        unsigned short* sp = (unsigned short*)(g_comp_window_66A48C + g_comp_state_66A478->f_38120);
        if (*mp != *sp) {
            LIT_ALL
            continue;
        }
        for (g_comp_match_len_66A514 = 32; g_comp_match_len_66A514 > 0; g_comp_match_len_66A514--) {
            if (*++mp != *++sp) break;
            if (*++mp != *++sp) break;
            if (*++mp != *++sp) break;
            if (*++mp != *++sp) break;
        }
        if (g_comp_match_len_66A514 == 0)
            g_comp_match_len_66A514 = 0x102;
        else
            g_comp_match_len_66A514 = (mp - (unsigned short*)(g_comp_window_66A48C + g_comp_match_dist_66A9A0)) * 2
                       + (*(unsigned char*)mp == *(unsigned char*)sp);
        if (g_comp_match_len_66A514 > g_comp_state_66A478->f_38124) {
            g_comp_match_len_66A514 = g_comp_state_66A478->f_38124;
            if (g_comp_match_len_66A514 <= 2) {
                LIT_ALL
                continue;
            }
        }
        int dist = (g_comp_state_66A478->f_38120 - g_comp_match_dist_66A9A0) & 0x7fff;
        if (g_comp_match_len_66A514 == 3 && dist >= 0x4000) {
            LIT_ALL
            continue;
        }
        *g_comp_state_66A478->outp = (unsigned char)(g_comp_match_len_66A514 - 3);
        g_comp_state_66A478->outp++;
        *(unsigned short*)g_comp_state_66A478->outp = (unsigned short)dist;
        g_comp_state_66A478->outp += 2;
        g_comp_state_66A478->f_38120 += g_comp_match_len_66A514;
        g_comp_state_66A478->f_38124 -= g_comp_match_len_66A514;
        g_comp_state_66A478->f_3671C += g_comp_match_len_66A514;
        *g_comp_state_66A478->bitp = (*g_comp_state_66A478->bitp << 1) | 1;
        g_comp_state_66A478->bitcnt--;
        if (g_comp_state_66A478->bitcnt == 0) {
            if (sub_442F00())
                return 1;
        }
    }
    g_comp_state_66A478->f_38120 &= 0x7fff;
    return 0;
}
#endif

#ifndef MATCHED_NATIVE
// 0x4436B0 — set the +0x38128 limit to 0xFFFF and run 0x4429B0.
MATCH_FUNC(0x4436B0)
int __cdecl sub_4436B0()
{
    g_comp_state_66A478->f_38128 = 0xffff;
    return sub_4429B0();
}
#endif

#ifndef MATCHED_NATIVE
// 0x4436D0 — copy the next input chunk (up to the free block space) into the
// window; 1 when the block is still incomplete (zero-padding it at the end of
// input), 0 when full (the free count resets to 0x1000).
MATCH_FUNC(0x4436D0)
int sub_4436D0()
{
    int n = g_comp_state_66A478->f_38158 < g_comp_state_66A478->f_38150 ? g_comp_state_66A478->f_38158 : g_comp_state_66A478->f_38150;
    sub_441250(g_comp_window_66A48C + g_comp_state_66A478->f_3814C, (unsigned char*)g_comp_state_66A478->f_38154, n);
    g_comp_state_66A478->f_38154 += n;
    g_comp_state_66A478->f_38158 -= n;
    g_comp_state_66A478->f_3814C = (g_comp_state_66A478->f_3814C + n) & 0x7fff;
    g_comp_state_66A478->f_38150 -= n;
    g_comp_state_66A478->f_38124 += n;
    if (g_comp_state_66A478->f_38150 != 0) {
        if (g_comp_state_66A478->f_38140)
            sub_4437C0(g_comp_window_66A48C + g_comp_state_66A478->f_3814C, 0, g_comp_state_66A478->f_38150);
        return 1;
    }
    g_comp_state_66A478->f_38150 = 0x1000;
    return 0;
}
#endif

#ifndef MATCHED_NATIVE
// 0x4437C0 — fill n bytes at dst with c (inline memset).
#pragma intrinsic(memset)
MATCH_FUNC(0x4437C0)
void sub_4437C0(void* dst, int c, unsigned int n)
{
    if (n)
        memset(dst, c, n);
}
#pragma function(memset)
#endif

#ifndef MATCHED_NATIVE
// 0x4437F0 — publish state block v (g_comp_state_66A478) and stamp its +0x38178 magic.
MATCH_FUNC(0x4437F0)
void sub_4437F0(int v)
{
    g_comp_state_66A478 = (CompState*)v;
    *(int*)(v + 0x38178) = 0xABCD1234;
}
#endif

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x443810)
int sub_443810(int v, int level, int a3, int a4, int a5, int a6, int a7)
{
    g_comp_state_66A478 = (CompState*)v;
    if (level >= 1)
    {
        if (level > 0x5dc)
            level = 0x5dc;
    }
    else
        level = 1;
    g_comp_state_66A478->f_38134 = level;
    g_comp_state_66A478->f_38138 = a3;
    g_comp_state_66A478->f_3813C = a4;
    g_comp_state_66A478->f_38164 = a5;
    g_comp_state_66A478->f_38168 = a6;
    g_comp_state_66A478->f_38170 = g_comp_state_66A478->f_38164;
    g_comp_state_66A478->f_38174 = g_comp_state_66A478->f_38168;
    g_comp_state_66A478->f_3816C = a7;
    g_comp_state_66A478->f_38150 = 0x1000;
    sub_4438E0();
    g_comp_state_66A478->magic = 0x12345678;
    return 0;
}
#endif

#ifndef MATCHED_NATIVE
// 0x4438E0 — reset the hash chains (prev/link, then head) to 0xFFFF and the
// bit/output cursors.
MATCH_FUNC(0x4438E0)
void sub_4438E0()
{
    int i;
    for (i = 0; i < 0x8000; i++)
    {
        g_comp_state_66A478->link[i] = 0xffff;
        g_comp_state_66A478->prev[i] = 0xffff;
    }
    for (i = 0; i < 0x2000; i++)
        g_comp_state_66A478->head[i] = 0xffff;
    g_comp_state_66A478->bitp = g_comp_state_66A478->bits;
    g_comp_state_66A478->bitcnt = 0x20;
    g_comp_state_66A478->outp = g_comp_state_66A478->out;
}
#endif

// 0x443960 — size of the compressor state block (sizeof(CompState)).
MATCH_FUNC(0x443960)
int M_443960()
{
    return 0x3817c;
}
