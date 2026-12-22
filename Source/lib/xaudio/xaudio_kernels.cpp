// xaudio_kernels — the XAudio bodies left after the main pass (xaudio.cpp):
// Layer III scale factors / Huffman decode / requantisation, Layer I/II
// sample decode, and the x87 IMDCT / DCT-32 kernels.
// Prebuilt third-party lib built with VC5 (see xaudio.cpp); match.py compiles
// this directory with refs/vc5. Layouts are local views (same offsets as the
// XaL3/XaGr views in xaudio.cpp).
#include "Function.hpp"

#ifndef MATCHED_NATIVE
struct XkBits;
struct XkGr {                     // granule/channel side info (0x148 bytes)
    int len_0;                    // +0x00 part2_3_length
    int part2_4;                  // +0x04 scale-factor bits read
    int bigv_8;                   // +0x08 big_values
    int gain_c;                   // +0x0C global_gain
    unsigned sfc_10;              // +0x10 scalefac_compress
    int win_14;                   // +0x14 window_switching_flag
    int type_18;                  // +0x18 block type
    int mixed_1c;                 // +0x1C mixed block
    int tsel_20[3];               // +0x20 table_select
    int subgain_2c[3];            // +0x2C subblock_gain
    int r0_38;                    // +0x38 region0_count
    int r1_3c;                    // +0x3C region1_count
    int reg1_40;                  // +0x40 region1 start
    int reg2_44;                  // +0x44 region2 start
    int pre_48;                   // +0x48 preflag
    int sfs_4c;                   // +0x4C scalefac_scale
    int c1t_50;                   // +0x50 count1table_select
    int sfs_54[13][3];            // +0x54 short-block scale factors
    int sfl_f0[22];               // +0xF0 long-block scale factors
};
struct XkHdr {                    // frame header view (XaHeader in xaudio.cpp)
    int id_0;                     // +0x00
    int layer_4;                  // +0x04
    int f8;                       // +0x08
    int bitrate_c;                // +0x0C
    int rate_10;                  // +0x10 sample-rate index
    int f14[7];                   // +0x14
};
struct XkChan {                   // 0x1B04 bytes (XaChan in xaudio.cpp)
    float xr_0[576];              // +0x0000 dequantised spectrum
    float b_900[576];             // +0x0900
    float c_1200[576];            // +0x1200
    int count_1b00;               // +0x1B00
};
struct XkL3 {
    XkHdr hdr;                    // +0x000
    char f30[0x10];               // +0x030 main_data_begin, private bits
    int scfsi_40[2][4];           // +0x040
    XkGr gr[2][2];                // +0x060
    int f580;                     // +0x580 granules
    int ms_584;                   // +0x584
    int is_588;                   // +0x588 intensity stereo
    XkChan ch[2];                 // +0x58C
};
extern unsigned __cdecl sub_5F32C0(XkBits* b, int n);
extern unsigned char g_xa_l3_lsf_tab_637e08[][6];
extern unsigned char g_xa_l3_lsf_tab_is_638a08[][6];
extern int g_xa_l3_lsf_nr_637ce8[][4];
extern int g_xa_l3_lsf_nr_is_637d18[][4];
extern int g_xa_l3_slen_635d00[][2];

// 0x5F50C0 — Layer III scale factors, MPEG-1 (scfsi reuse from granule 0).
// Source shape is literal straight-line reads (VC5 never unrolls).
// Its last diff (ecx/edx swapped in 17*slen1 + 18*slen2, mixed blocks) went away when
// the XkHdr/XkChan view structs were added to this TU: per-TU state, not source shape.
MATCH_FUNC(0x5F50C0)
void __cdecl XaL3Scale_5F50C0(XkBits* b, XkL3* s, int gr, int ch)
{
    XkGr* g = &s->gr[gr][ch];
    int slen1 = g_xa_l3_slen_635d00[g->sfc_10][0];
    int slen2 = g_xa_l3_slen_635d00[g->sfc_10][1];
    if (g->win_14 != 0 && g->type_18 == 2) {
        if (g->mixed_1c != 0) {
            g->sfl_f0[0] = sub_5F32C0(b, slen1);
            g->sfl_f0[1] = sub_5F32C0(b, slen1);
            g->sfl_f0[2] = sub_5F32C0(b, slen1);
            g->sfl_f0[3] = sub_5F32C0(b, slen1);
            g->sfl_f0[4] = sub_5F32C0(b, slen1);
            g->sfl_f0[5] = sub_5F32C0(b, slen1);
            g->sfl_f0[6] = sub_5F32C0(b, slen1);
            g->sfl_f0[7] = sub_5F32C0(b, slen1);
            g->sfs_54[3][0] = sub_5F32C0(b, slen1);
            g->sfs_54[3][1] = sub_5F32C0(b, slen1);
            g->sfs_54[3][2] = sub_5F32C0(b, slen1);
            g->sfs_54[4][0] = sub_5F32C0(b, slen1);
            g->sfs_54[4][1] = sub_5F32C0(b, slen1);
            g->sfs_54[4][2] = sub_5F32C0(b, slen1);
            g->sfs_54[5][0] = sub_5F32C0(b, slen1);
            g->sfs_54[5][1] = sub_5F32C0(b, slen1);
            g->sfs_54[5][2] = sub_5F32C0(b, slen1);
            g->sfs_54[6][0] = sub_5F32C0(b, slen2);
            g->sfs_54[6][1] = sub_5F32C0(b, slen2);
            g->sfs_54[6][2] = sub_5F32C0(b, slen2);
            g->sfs_54[7][0] = sub_5F32C0(b, slen2);
            g->sfs_54[7][1] = sub_5F32C0(b, slen2);
            g->sfs_54[7][2] = sub_5F32C0(b, slen2);
            g->sfs_54[8][0] = sub_5F32C0(b, slen2);
            g->sfs_54[8][1] = sub_5F32C0(b, slen2);
            g->sfs_54[8][2] = sub_5F32C0(b, slen2);
            g->sfs_54[9][0] = sub_5F32C0(b, slen2);
            g->sfs_54[9][1] = sub_5F32C0(b, slen2);
            g->sfs_54[9][2] = sub_5F32C0(b, slen2);
            g->sfs_54[10][0] = sub_5F32C0(b, slen2);
            g->sfs_54[10][1] = sub_5F32C0(b, slen2);
            g->sfs_54[10][2] = sub_5F32C0(b, slen2);
            g->sfs_54[11][0] = sub_5F32C0(b, slen2);
            g->sfs_54[11][1] = sub_5F32C0(b, slen2);
            g->sfs_54[11][2] = sub_5F32C0(b, slen2);
            g->sfs_54[12][0] = g->sfs_54[12][1] = g->sfs_54[12][2] = 0;
            g->part2_4 = 17 * slen1 + 18 * slen2;
        } else {
            g->sfs_54[0][0] = sub_5F32C0(b, slen1);
            g->sfs_54[0][1] = sub_5F32C0(b, slen1);
            g->sfs_54[0][2] = sub_5F32C0(b, slen1);
            g->sfs_54[1][0] = sub_5F32C0(b, slen1);
            g->sfs_54[1][1] = sub_5F32C0(b, slen1);
            g->sfs_54[1][2] = sub_5F32C0(b, slen1);
            g->sfs_54[2][0] = sub_5F32C0(b, slen1);
            g->sfs_54[2][1] = sub_5F32C0(b, slen1);
            g->sfs_54[2][2] = sub_5F32C0(b, slen1);
            g->sfs_54[3][0] = sub_5F32C0(b, slen1);
            g->sfs_54[3][1] = sub_5F32C0(b, slen1);
            g->sfs_54[3][2] = sub_5F32C0(b, slen1);
            g->sfs_54[4][0] = sub_5F32C0(b, slen1);
            g->sfs_54[4][1] = sub_5F32C0(b, slen1);
            g->sfs_54[4][2] = sub_5F32C0(b, slen1);
            g->sfs_54[5][0] = sub_5F32C0(b, slen1);
            g->sfs_54[5][1] = sub_5F32C0(b, slen1);
            g->sfs_54[5][2] = sub_5F32C0(b, slen1);
            g->sfs_54[6][0] = sub_5F32C0(b, slen2);
            g->sfs_54[6][1] = sub_5F32C0(b, slen2);
            g->sfs_54[6][2] = sub_5F32C0(b, slen2);
            g->sfs_54[7][0] = sub_5F32C0(b, slen2);
            g->sfs_54[7][1] = sub_5F32C0(b, slen2);
            g->sfs_54[7][2] = sub_5F32C0(b, slen2);
            g->sfs_54[8][0] = sub_5F32C0(b, slen2);
            g->sfs_54[8][1] = sub_5F32C0(b, slen2);
            g->sfs_54[8][2] = sub_5F32C0(b, slen2);
            g->sfs_54[9][0] = sub_5F32C0(b, slen2);
            g->sfs_54[9][1] = sub_5F32C0(b, slen2);
            g->sfs_54[9][2] = sub_5F32C0(b, slen2);
            g->sfs_54[10][0] = sub_5F32C0(b, slen2);
            g->sfs_54[10][1] = sub_5F32C0(b, slen2);
            g->sfs_54[10][2] = sub_5F32C0(b, slen2);
            g->sfs_54[11][0] = sub_5F32C0(b, slen2);
            g->sfs_54[11][1] = sub_5F32C0(b, slen2);
            g->sfs_54[11][2] = sub_5F32C0(b, slen2);
            g->sfs_54[12][0] = g->sfs_54[12][1] = g->sfs_54[12][2] = 0;
            g->part2_4 = 18 * (slen1 + slen2);
        }
    } else if (gr == 0) {
        g->sfl_f0[0] = sub_5F32C0(b, slen1);
        g->sfl_f0[1] = sub_5F32C0(b, slen1);
        g->sfl_f0[2] = sub_5F32C0(b, slen1);
        g->sfl_f0[3] = sub_5F32C0(b, slen1);
        g->sfl_f0[4] = sub_5F32C0(b, slen1);
        g->sfl_f0[5] = sub_5F32C0(b, slen1);
        g->sfl_f0[6] = sub_5F32C0(b, slen1);
        g->sfl_f0[7] = sub_5F32C0(b, slen1);
        g->sfl_f0[8] = sub_5F32C0(b, slen1);
        g->sfl_f0[9] = sub_5F32C0(b, slen1);
        g->sfl_f0[10] = sub_5F32C0(b, slen1);
        g->sfl_f0[11] = sub_5F32C0(b, slen2);
        g->sfl_f0[12] = sub_5F32C0(b, slen2);
        g->sfl_f0[13] = sub_5F32C0(b, slen2);
        g->sfl_f0[14] = sub_5F32C0(b, slen2);
        g->sfl_f0[15] = sub_5F32C0(b, slen2);
        g->sfl_f0[16] = sub_5F32C0(b, slen2);
        g->sfl_f0[17] = sub_5F32C0(b, slen2);
        g->sfl_f0[18] = sub_5F32C0(b, slen2);
        g->sfl_f0[19] = sub_5F32C0(b, slen2);
        g->sfl_f0[20] = sub_5F32C0(b, slen2);
        g->sfl_f0[21] = 0;
        g->part2_4 = 11 * slen1 + 10 * slen2;
    } else {
        XkGr* g0 = &s->gr[0][ch];
        if (s->scfsi_40[ch][0] != 0) {
            g->sfl_f0[0] = g0->sfl_f0[0];
            g->sfl_f0[1] = g0->sfl_f0[1];
            g->sfl_f0[2] = g0->sfl_f0[2];
            g->sfl_f0[3] = g0->sfl_f0[3];
            g->sfl_f0[4] = g0->sfl_f0[4];
            g->sfl_f0[5] = g0->sfl_f0[5];
            g->part2_4 = 0;
        } else {
            g->sfl_f0[0] = sub_5F32C0(b, slen1);
            g->sfl_f0[1] = sub_5F32C0(b, slen1);
            g->sfl_f0[2] = sub_5F32C0(b, slen1);
            g->sfl_f0[3] = sub_5F32C0(b, slen1);
            g->sfl_f0[4] = sub_5F32C0(b, slen1);
            g->sfl_f0[5] = sub_5F32C0(b, slen1);
            g->part2_4 = 6 * slen1;
        }
        if (s->scfsi_40[ch][1] != 0) {
            g->sfl_f0[6] = g0->sfl_f0[6];
            g->sfl_f0[7] = g0->sfl_f0[7];
            g->sfl_f0[8] = g0->sfl_f0[8];
            g->sfl_f0[9] = g0->sfl_f0[9];
            g->sfl_f0[10] = g0->sfl_f0[10];
        } else {
            g->sfl_f0[6] = sub_5F32C0(b, slen1);
            g->sfl_f0[7] = sub_5F32C0(b, slen1);
            g->sfl_f0[8] = sub_5F32C0(b, slen1);
            g->sfl_f0[9] = sub_5F32C0(b, slen1);
            g->sfl_f0[10] = sub_5F32C0(b, slen1);
            g->part2_4 += 5 * slen1;
        }
        if (s->scfsi_40[ch][2] != 0) {
            g->sfl_f0[11] = g0->sfl_f0[11];
            g->sfl_f0[12] = g0->sfl_f0[12];
            g->sfl_f0[13] = g0->sfl_f0[13];
            g->sfl_f0[14] = g0->sfl_f0[14];
            g->sfl_f0[15] = g0->sfl_f0[15];
        } else {
            g->sfl_f0[11] = sub_5F32C0(b, slen2);
            g->sfl_f0[12] = sub_5F32C0(b, slen2);
            g->sfl_f0[13] = sub_5F32C0(b, slen2);
            g->sfl_f0[14] = sub_5F32C0(b, slen2);
            g->sfl_f0[15] = sub_5F32C0(b, slen2);
            g->part2_4 += 5 * slen2;
        }
        if (s->scfsi_40[ch][3] != 0) {
            g->sfl_f0[16] = g0->sfl_f0[16];
            g->sfl_f0[17] = g0->sfl_f0[17];
            g->sfl_f0[18] = g0->sfl_f0[18];
            g->sfl_f0[19] = g0->sfl_f0[19];
            g->sfl_f0[20] = g0->sfl_f0[20];
        } else {
            g->sfl_f0[16] = sub_5F32C0(b, slen2);
            g->sfl_f0[17] = sub_5F32C0(b, slen2);
            g->sfl_f0[18] = sub_5F32C0(b, slen2);
            g->sfl_f0[19] = sub_5F32C0(b, slen2);
            g->sfl_f0[20] = sub_5F32C0(b, slen2);
            g->part2_4 += 5 * slen2;
        }
        g->sfl_f0[21] = 0;
    }
}

// 0x5F5A20 — Layer III scale factors, MPEG-2 LSF (mpg123 III_get_scale_factors_2).
// Left: register/slot allocation. The original keeps tab
// in the dead ch slot and reloads it each outer iteration, the loop index in the dead s
// slot and the nr pointer in a frame slot; VC5 here caches tab in edi. Chained zero
// stores (a[0] = a[1] = a[2] = 0) are what give the reversed store order.
// WIP: 78 instructions differ (was 81; permute: split reassigned loop counters i/k into i_s1/k_s1, comm swap slen*num).
// W13: move k decl after i/j (73), swap is/tab decl (73); guided baseline no gain.
// 2026-12-22 wave 9 (73): undoing the permuter's i_s1/k_s1 splits and the slen*num swap: 73..76; g defined after
// the tab arms (so it can take s's dead home like the original's [esp+0x24]): 96.
WIP_FUNC(0x5F5A20)
void __cdecl XaL3ScaleLsf_5F5A20(XkBits* b, XkL3* s, int ch)
{
    int k = 0;
    XkGr* g = &s->gr[0][ch];
    int is;
    unsigned char* tab;
    int i, j;
    if (ch == 1 && s->is_588 != 0) {
        tab = g_xa_l3_lsf_tab_is_638a08[g->sfc_10 >> 1];
        is = 1;
    } else {
        is = 0;
        tab = g_xa_l3_lsf_tab_637e08[g->sfc_10];
    }
    g->part2_4 = 0;
    g->pre_48 = tab[4];
    if (g->type_18 == 2) {
        if (g->mixed_1c != 0)
            return;
        int* nr = g_xa_l3_lsf_nr_is_637d18[is * 9 + tab[5]];
        for (i = 0; i < 4; i++) {
            int slen = tab[i];
            int num = nr[i];
            if (slen != 0) {
                for (j = 0; j < num; j += 3) {
                    g->sfs_54[k][0] = sub_5F32C0(b, slen);
                    g->sfs_54[k][1] = sub_5F32C0(b, slen);
                    g->sfs_54[k][2] = sub_5F32C0(b, slen);
                    k++;
                }
                g->part2_4 += num * slen;
            } else {
                for (j = 0; j < num; j += 3) {
                    g->sfs_54[k][0] = g->sfs_54[k][1] = g->sfs_54[k][2] = 0;
                    k++;
                }
            }
        }
        g->sfs_54[12][0] = g->sfs_54[12][1] = g->sfs_54[12][2] = 0;
    } else {
        int* nr = g_xa_l3_lsf_nr_637ce8[is * 9 + tab[5]];
        int i_s1 = i;
        for (i_s1 = 0; i_s1 < 4; i_s1++) {
            int slen = tab[i_s1];
            int num = nr[i_s1];
            if (slen != 0) {
                int k_s1 = k;
                for (j = 0; j < num; j++)
                    g->sfl_f0[k_s1++] = sub_5F32C0(b, slen);
                k = k_s1;
                g->part2_4 += slen * num;
            } else {
                for (j = 0; j < num; j++)
                    g->sfl_f0[k++] = 0;
            }
        }
        i = i_s1;
        g->sfl_f0[21] = 0;
    }
}

struct XkBitsIn {                 // bitstream core (XaBits in xaudio.cpp)
    void* dec_0;                  // +0x00
    unsigned* buf_4;              // +0x04
    unsigned* rd_8;               // +0x08 current word
    unsigned* buf_c;              // +0x0C
    unsigned* f10;                // +0x10
    unsigned* f14;                // +0x14
    int f18;                      // +0x18
    int bits_1c;                  // +0x1C bits left in the current word
};
struct XkHuff {                   // Huffman table (8 bytes)
    int linbits_0;
    short* table_4;
};
struct XkSfb {                    // scale-factor band (12 bytes)
    int start_0;                  // < 0 terminates the short table
    int width_4;
    int xr_8;                     // first xr slot
};
extern void __cdecl sub_5F3290(XkBitsIn* b, int n);
extern unsigned __cdecl sub_5F32C0(XkBitsIn* b, int n);
extern float* g_xa_l3_gain_pow_639808;           // 2^(-x/4) table, indexed back from the global gain
extern float g_xa_pow43_639810[];          // x^(4/3)
extern XkHuff g_xa_l3_huff_big_642e78[];         // big-value tables
extern XkHuff g_xa_l3_huff_count1_642f78[];         // count1 tables
extern XkSfb g_xa_l3_long_bands_635d80[][23];      // long bands per sample rate
extern XkSfb g_xa_l3_short_bands_636738[][40];      // short bands (13 x 3 windows + end) per sample rate
extern int g_xa_l3_pretab_637818[];            // pretab
extern int g_xa_l3_no_pretab_637870[];            // zeros (no preflag)

// get1bit as a statement: "if (next bit) T else F". The original tests the bit
// in each of the two refill paths and runs its own copy of T/F there (the
// sign stores appear four times per pair); `if (?:)` on a get1bit expression
// gives one shared test instead.
#define XK_IFBIT(b, T, F) \
    if (--(b)->bits_1c) { if ((*(b)->rd_8 >> (b)->bits_1c) & 1) { T; } else { F; } } \
    else { (b)->bits_1c = 32; if (*(b)->rd_8++ & 1) { T; } else { F; } }

// 0x5F5C60 — Layer III Huffman decode + requantisation of one granule/channel
// into xr (mpg123 III_dequantize_sample shape; get1bit inlined as XK_IFBIT).
// Short/mixed blocks walk the band table (xr slot per band, window gain per
// band); long blocks run sequentially with pretab, then zero the tail and
// record the count of all-zero subbands. Leftover part2_3 bits are skipped
// (or pushed back with 0x5F3290).
// WIP: 1005 instructions differ (ours 4304 bytes vs 4337). Fixed: get1bit as a
// statement macro (1203 -> 1011), l[4] with l3 as l[3] (puts fg below l like the
// original frame). Left: VC5 region register allocation throughout (the
// original keeps 0 in ebp for mc/v/l[] and a second zero in edi, keeps the count
// pointer in a slot, hoists the `*scf << shift` loads above the isshort test in
// the count1 band switches but not in the big-values one), and the first
// big-values Huffman walk has its refill path moved to the function end.
// Reconstructed from the asm; not differentially tested.
// WIP: 1001 instructions differ (was 1005; permute: swapped m/scf assignments in mixed/short branches, paren remove *scf++ + *pretab++ << shift, split i into i_s1; rejected candidate 589 dropping XK_IFBIT in a&4/a&1 ternaries and swapping m/i across loops that mutate m/xrpnt; restored blocks, m before loops and i pointer diff after block; removed mc split, cleaned dead i_s1 init/restore; kept i_s1 split for gain). Left: register/scheduling differences.
// 2026-12-21 wave 6 (728 -> 715): the two block-scoped `int* scf` and `pretab` at function scope (block-scope
// hoist sweep, greedy).
WIP_FUNC(0x5F5C60)
void __cdecl XaL3Huffman_5F5C60(XkBitsIn* b, XkL3* s, int gr, int ch)
{
    int* pretab;
    int* scf;
    XkGr* g = &s->gr[gr][ch];
    int part2remain = g->len_0 - g->part2_4;
    float v = 0;
    int mc = 0;
    int shift = g->sfs_4c + 1;
    unsigned bv = g->bigv_8 * 2;
    float* fg[3];
    int l[4];
    float* xr = s->ch[ch].xr_0;
    float* xrpnt = xr;
    int* count;
    int i;
    if (bv > g->reg1_40) {
        l[0] = g->reg1_40;
        if (bv > g->reg2_44) {
            l[1] = g->reg2_44 - l[0];
            l[2] = bv - g->reg2_44;
        } else {
            l[2] = 0;
            l[1] = bv - l[0];
        }
    } else {
        l[0] = bv;
        l[1] = l[2] = 0;
    }
    l[3] = 576 - bv;
    count = &s->ch[ch].count_1b00;
    *count = 0;
    if (g->type_18 == 2) {
        float* gain = g_xa_l3_gain_pow_639808 - g->gain_c;
        int lwin = 0;
        int cb = 0;
        int lim, step, isshort;
        XkSfb* m;
        if (g->mixed_1c != 0) {
            lim = 8;
            step = 1;
            isshort = 0;
            m = g_xa_l3_long_bands_635d80[s->hdr.id_0 * 3 + s->hdr.rate_10];
            scf = g->sfl_f0;
        } else {
            lim = 0;
            step = 3;
            isshort = 1;
            scf = g->sfs_54[0];
            m = g_xa_l3_short_bands_636738[s->hdr.id_0 * 3 + s->hdr.rate_10];
        }
        if (s->ms_584 != 0)
            gain += 2;
        fg[0] = gain + (g->subgain_2c[0] << 3);
        fg[1] = gain + (g->subgain_2c[1] << 3);
        fg[2] = gain + (g->subgain_2c[2] << 3);
        for (i = 0; i < 2; i++) {
            XkHuff* h = &g_xa_l3_huff_big_642e78[g->tsel_20[i]];
            int lp;
            for (lp = (int)l[i] / 2; lp != 0; lp--) {
                int x, y;
                short t;
                short* val;
                if (mc-- == 0) {
                    if (!isshort && cb == lim) {
                        isshort = 1;
                        m = &g_xa_l3_short_bands_636738[s->hdr.id_0 * 3 + s->hdr.rate_10][9];
                        scf = g->sfs_54[3];
                    }
                    if (isshort) {
                        v = fg[lwin][*scf++ << shift];
                        if (++lwin == 3)
                            lwin = 0;
                    } else
                        v = gain[*scf++ << shift];
                    mc = m->width_4 / 2 - 1;
                    cb++;
                    xrpnt = xr + m->xr_8;
                    m++;
                }
                val = h->table_4;
                while ((t = *val++) < 0) {
                    XK_IFBIT(b, val -= t, ;)
                    part2remain--;
                }
                x = t >> 4;
                y = t & 0xf;
                if (x != 0) {
                    if (x == 15) {
                        x += sub_5F32C0(b, h->linbits_0);
                        part2remain -= h->linbits_0;
                    }
                    XK_IFBIT(b, *xrpnt = -(g_xa_pow43_639810[x] * v), *xrpnt = g_xa_pow43_639810[x] * v)
                    part2remain--;
                } else
                    *xrpnt = 0;
                xrpnt += step;
                if (y != 0) {
                    if (y == 15) {
                        y += sub_5F32C0(b, h->linbits_0);
                        part2remain -= h->linbits_0;
                    }
                    XK_IFBIT(b, *xrpnt = -(g_xa_pow43_639810[y] * v), *xrpnt = g_xa_pow43_639810[y] * v)
                    part2remain--;
                } else
                    *xrpnt = 0;
                xrpnt += step;
            }
        }
        {
            XkHuff* h = &g_xa_l3_huff_count1_642f78[g->c1t_50];
            for (i = l[3] / 4; i != 0 && part2remain > 0; i--) {
                int a;
                short* val = h->table_4;
                while ((a = *val++) < 0) {
                    XK_IFBIT(b, val -= a, ;)
                    part2remain--;
                }
                if (mc-- == 0) {
                    if (!isshort && cb == lim) {
                        isshort = 1;
                        scf = g->sfs_54[3];
                        m = &g_xa_l3_short_bands_636738[s->hdr.id_0 * 3 + s->hdr.rate_10][9];
                    }
                    if (isshort) {
                        v = fg[lwin][*scf++ << shift];
                        if (++lwin == 3)
                            lwin = 0;
                    } else
                        v = gain[*scf++ << shift];
                    mc = m->width_4 / 2 - 1;
                    cb++;
                    xrpnt = xr + m->xr_8;
                    m++;
                }
                if (a & 8) {
                    XK_IFBIT(b, *xrpnt = -v, *xrpnt = v)
                    part2remain--;
                } else
                    *xrpnt = 0;
                xrpnt += step;
                if (a & 4) {
                    XK_IFBIT(b, *xrpnt = -v, *xrpnt = v)
                    part2remain--;
                } else
                    *xrpnt = 0;
                xrpnt += step;
                if (mc-- == 0) {
                    if (!isshort && cb == lim) {
                        isshort = 1;
                        m = &g_xa_l3_short_bands_636738[s->hdr.id_0 * 3 + s->hdr.rate_10][9];
                        scf = g->sfs_54[3];
                    }
                    if (isshort) {
                        v = fg[lwin][*scf++ << shift];
                        if (++lwin == 3)
                            lwin = 0;
                    } else
                        v = gain[*scf++ << shift];
                    mc = m->width_4 / 2 - 1;
                    cb++;
                    xrpnt = xr + m->xr_8;
                    m++;
                }
                if (a & 2) {
                    XK_IFBIT(b, *xrpnt = -v, *xrpnt = v)
                    part2remain--;
                } else
                    *xrpnt = 0;
                xrpnt += step;
                if (a & 1) {
                    XK_IFBIT(b, *xrpnt = -v, *xrpnt = v)
                    part2remain--;
                } else
                    *xrpnt = 0;
                xrpnt += step;
            }
        }
        for (;;) {
            if (mc-- == 0) {
                if (!isshort && cb == lim) {
                    isshort = 1;
                    m = &g_xa_l3_short_bands_636738[s->hdr.id_0 * 3 + s->hdr.rate_10][9];
                }
                if (m->start_0 < 0)
                    break;
                mc = m->width_4 / 2 - 1;
                cb++;
                xrpnt = xr + m->xr_8;
                m++;
            }
            *xrpnt = 0;
            xrpnt += step;
            *xrpnt = 0;
            xrpnt += step;
        }
    } else {
        pretab = g->pre_48 != 0 ? g_xa_l3_pretab_637818 : g_xa_l3_no_pretab_637870;
        scf = g->sfl_f0;
        float* gain = g_xa_l3_gain_pow_639808 - g->gain_c;
        XkSfb* m;
        if (s->ms_584 != 0)
            gain += 2;
        m = g_xa_l3_long_bands_635d80[s->hdr.id_0 * 3 + s->hdr.rate_10];
        for (i = 0; i < 3; i++) {
            XkHuff* h = &g_xa_l3_huff_big_642e78[g->tsel_20[i]];
            int lp;
            for (lp = (int)l[i] / 2; lp != 0; lp--) {
                int x, y;
                short t;
                short* val;
                if (mc-- == 0) {
                    mc = m->width_4 / 2 - 1;
                    m++;
                    v = gain[(*scf++ + *pretab++) << shift];
                }
                val = h->table_4;
                while ((t = *val++) < 0) {
                    XK_IFBIT(b, val -= t, ;)
                    part2remain--;
                }
                x = t >> 4;
                y = t & 0xf;
                if (x != 0) {
                    if (x == 15) {
                        x += sub_5F32C0(b, h->linbits_0);
                        part2remain -= h->linbits_0;
                    }
                    XK_IFBIT(b, *xrpnt++ = -(g_xa_pow43_639810[x] * v), *xrpnt++ = g_xa_pow43_639810[x] * v)
                    part2remain--;
                } else
                    *xrpnt++ = 0;
                if (y != 0) {
                    if (y == 15) {
                        y += sub_5F32C0(b, h->linbits_0);
                        part2remain -= h->linbits_0;
                    }
                    XK_IFBIT(b, *xrpnt++ = -(g_xa_pow43_639810[y] * v), *xrpnt++ = g_xa_pow43_639810[y] * v)
                    part2remain--;
                } else
                    *xrpnt++ = 0;
            }
        }
        {
            XkHuff* h = &g_xa_l3_huff_count1_642f78[g->c1t_50];
            int i_s1;
            for (i_s1 = l[3] / 4; i_s1 != 0 && part2remain > 0; i_s1--) {
                int a;
                short* val = h->table_4;
                while ((a = *val++) < 0) {
                    XK_IFBIT(b, val -= a, ;)
                    part2remain--;
                }
                if (mc-- == 0) {
                    mc = m->width_4 / 2 - 1;
                    m++;
                    v = gain[(*scf++ + *pretab++) << shift];
                }
                if (a & 8) {
                    XK_IFBIT(b, *xrpnt++ = -v, *xrpnt++ = v)
                    part2remain--;
                } else
                    *xrpnt++ = 0;
                if (a & 4) {
                    XK_IFBIT(b, *xrpnt++ = -v, *xrpnt++ = v)
                    part2remain--;
                } else
                    *xrpnt++ = 0;
                if (mc-- == 0) {
                    mc = m->width_4 / 2 - 1;
                    m++;
                    v = gain[*scf++ + *pretab++ << shift];
                }
                if (a & 2) {
                    XK_IFBIT(b, *xrpnt++ = -v, *xrpnt++ = v)
                    part2remain--;
                } else
                    *xrpnt++ = 0;
                if (a & 1) {
                    XK_IFBIT(b, *xrpnt++ = -v, *xrpnt++ = v)
                    part2remain--;
                } else
                    *xrpnt++ = 0;
            }
        }
        i = &s->ch[ch].xr_0[576] - xrpnt;
        *count = i / 18;
        for (i /= 2; i > 0; i--) {
            *xrpnt++ = 0;
            *xrpnt++ = 0;
        }
    }
    if (part2remain > 0) {
        while (part2remain >= 32) {
            sub_5F32C0(b, 32);
            part2remain -= 32;
        }
        if (part2remain != 0)
            sub_5F32C0(b, part2remain);
    } else if (part2remain < 0) {
        while (part2remain <= -32) {
            sub_5F3290(b, 32);
            part2remain += 32;
        }
        if (part2remain != 0)
            sub_5F3290(b, -part2remain);
    }
}

struct XkQuant {                  // quantiser class (16 bytes)
    int nbits_0;                  // +0x00 code width
    float (*group_4)[3];          // +0x04 grouped-code table (3 samples per code) or 0
    float scale_8;                // +0x08
    int offset_c;                 // +0x0C
};
struct XkAlloc {                  // allocation table row set
    int nbits_0;                  // +0x00
    XkQuant q_4[16];              // +0x04 per allocation index
};
struct XkL2Sb {                   // per-subband (0x16C bytes)
    XkAlloc* alloc_0;             // +0x000 allocation table
    int bits_4[2];                // +0x004 allocation per channel
    XkQuant q_c[2];               // +0x00C quantiser per channel
    int scfsi_2c[2];              // +0x02C scale-factor select
    float sf_34[2][3];            // +0x034 scale factors
    float smp_4c[2][12][3];          // +0x04C dequantised samples
};
struct XkL2 {                     // Layer I/II state
    char hdr[0x1c];               // +0x000 header
    int mode_1c;                  // +0x01C
    char hdr_20[0x10];            // +0x020
    int jsbound_30;               // +0x030
    int sblimit_34;               // +0x034
    XkL2Sb sb[32];                // +0x038
    float out_2db8[2][32];        // +0x2DB8 synthesis input per channel
};
struct XkSynth {                  // polyphase synthesis state (XaSynth in xaudio.cpp)
    int f0;                       // +0x00
    int f4;                       // +0x04
    int f8;                       // +0x08
    float* in_c;                  // +0x0C
    float* b_10;                  // +0x10
    int shift_14;                 // +0x14 down-sampling shift
};
extern void __cdecl sub_5F1ED0(XkSynth* s);

extern float g_xa_scalefactors_631850[];

#define XK_SF(c) \
    switch (p->scfsi_2c[c]) { \
    case 0: \
        p->sf_34[c][0] = g_xa_scalefactors_631850[sub_5F32C0(b, 6)]; \
        p->sf_34[c][1] = g_xa_scalefactors_631850[sub_5F32C0(b, 6)]; \
        p->sf_34[c][2] = g_xa_scalefactors_631850[sub_5F32C0(b, 6)]; \
        break; \
    case 1: \
        p->sf_34[c][0] = p->sf_34[c][1] = g_xa_scalefactors_631850[sub_5F32C0(b, 6)]; \
        p->sf_34[c][2] = g_xa_scalefactors_631850[sub_5F32C0(b, 6)]; \
        break; \
    case 2: \
        p->sf_34[c][0] = p->sf_34[c][1] = p->sf_34[c][2] = g_xa_scalefactors_631850[sub_5F32C0(b, 6)]; \
        break; \
    case 3: \
        p->sf_34[c][0] = g_xa_scalefactors_631850[sub_5F32C0(b, 6)]; \
        p->sf_34[c][1] = p->sf_34[c][2] = g_xa_scalefactors_631850[sub_5F32C0(b, 6)]; \
        break; \
    }

// 0x5F74C0 — Layer II scale factors (per channel, by scfsi), and the
// quantiser class for each allocated subband. Matched: the macro per channel,
// chained float stores for the shared scale factors, and `sb++, p++` in the for header.
MATCH_FUNC(0x5F74C0)
void __cdecl XaL2Scale_5F74C0(XkBits* b, XkL2* l)
{
    XkL2Sb* p = l->sb;
    int sb;
    switch (l->mode_1c) {
    case 0:
    case 2:
        for (sb = 0; sb < l->sblimit_34; sb++, p++) {
            if (p->bits_4[0] != 0) {
                XK_SF(0)
                p->q_c[0] = p->alloc_0->q_4[p->bits_4[0]];
            }
            if (p->bits_4[1] != 0) {
                XK_SF(1)
                p->q_c[1] = p->alloc_0->q_4[p->bits_4[1]];
            }
        }
        break;
    case 1:
        for (sb = 0; sb < l->jsbound_30; sb++, p++) {
            if (p->bits_4[0] != 0) {
                XK_SF(0)
                p->q_c[0] = p->alloc_0->q_4[p->bits_4[0]];
            }
            if (p->bits_4[1] != 0) {
                XK_SF(1)
                p->q_c[1] = p->alloc_0->q_4[p->bits_4[1]];
            }
        }
        for (sb = l->jsbound_30; sb < l->sblimit_34; sb++, p++) {
            if (p->bits_4[0] != 0) {
                XK_SF(0)
                p->q_c[0] = p->alloc_0->q_4[p->bits_4[0]];
                XK_SF(1)
                p->q_c[1] = p->alloc_0->q_4[p->bits_4[0]];
            }
        }
        break;
    case 3:
        for (sb = 0; sb < l->sblimit_34; sb++, p++) {
            if (p->bits_4[0] != 0) {
                XK_SF(0)
                p->q_c[0] = p->alloc_0->q_4[p->bits_4[0]];
            }
        }
        break;
    }
}

#define XK_SMP(c) \
    if (p->bits_4[c] != 0) { \
        if (p->q_c[c].group_4 != 0) { \
            int tmp1 = sub_5F32C0(b, p->q_c[c].nbits_0); \
            code = tmp1; \
            float s = p->sf_34[c][k]; \
            p->smp_4c[c][gr][0] = p->q_c[c].group_4[code][0] * s; \
            p->smp_4c[c][gr][1] = p->q_c[c].group_4[code][1] * s; \
            p->smp_4c[c][gr][2] = p->q_c[c].group_4[code][2] * s; \
        } else { \
            float m = p->sf_34[c][k] * p->q_c[c].scale_8; \
            p->smp_4c[c][gr][0] = ((int)sub_5F32C0(b, p->q_c[c].nbits_0) - p->q_c[c].offset_c) * m; \
            p->smp_4c[c][gr][1] = ((int)sub_5F32C0(b, p->q_c[c].nbits_0) - p->q_c[c].offset_c) * m; \
            p->smp_4c[c][gr][2] = ((int)sub_5F32C0(b, p->q_c[c].nbits_0) - p->q_c[c].offset_c) * m; \
        } \
    } else \
        p->smp_4c[c][gr][0] = p->smp_4c[c][gr][1] = p->smp_4c[c][gr][2] = 0;

// 0x5F7CE0 — Layer II samples: 12 granules of 3 samples per subband,
// grouped codes or plain codes, scaled by the granule's scale factor
// (joint-stereo subbands share one code for both channels).
// WIP: 15 instructions differ (was 21; permute: named `tmp1` for the grouped code
// read kept for gain; break->return and extra parens were neutral). Left: SIB operand
// order of the grouped-table load ([eax+ecx] in every copy but the first; tried
// index[array], flat float table, shared code local) and one fxch in the joint-stereo
// grouped branch (pure x87 schedule).
// blk-near 2026-12-18: 2 tries + guided_search (no improvement), best blk 14 (baseline), no drop.
// Tried scoped float* row = group_4[code] and row[0..2] stores (31), scoped float (*g)[3] table local (33);
// guided_search 14 -> 14 (15 -> 15).
// 2026-12-21 wave 6 (14): a named `float (**gp)[3]` group pointer (before or after the code read), `code[group]`
// and symbol-order changes at the top (p first, k late, a mode local): 14; an XkQuant* local 495.
// 2026-12-22 (wave 7, 14 -> 5): the jstereo branch's `int tmp1` code local in XK_SMP too (the group load
// takes the original's [code*12+group] SIB order in every copy). Left: the first copy (case 0/2, c=0) has
// the plain order in the original; a plain first instance flips the second one instead (P/T/two-temp/
// local-code/unused-local per instance for the first two: all 5); the jstereo fxch.
WIP_FUNC(0x5F7CE0)
void __cdecl XaL2Samples_5F7CE0(XkBits* b, XkL2* l)
{
    int gr, sb;
    int k = 0;
    int code;
    XkL2Sb* p;
    switch (l->mode_1c) {
    case 0:
    case 2:
        for (gr = 0; gr < 12; gr++) {
            p = l->sb;
            for (sb = 0; sb < l->sblimit_34; sb++, p++) {
                XK_SMP(0)
                XK_SMP(1)
            }
            if ((gr & 3) == 3)
                k++;
        }
        break;
    case 1:
        for (gr = 0; gr < 12; gr++) {
            p = l->sb;
            for (sb = 0; sb < l->jsbound_30; sb++, p++) {
                XK_SMP(0)
                XK_SMP(1)
            }
            for (sb = l->jsbound_30; sb < l->sblimit_34; sb++, p++) {
                if (p->bits_4[0] != 0) {
                    if (p->q_c[0].group_4 != 0) {
                        int tmp1 = sub_5F32C0(b, p->q_c[0].nbits_0);
                        code = tmp1;
                        float s0 = p->sf_34[0][k];
                        float s1 = p->sf_34[1][k];
                        p->smp_4c[0][gr][0] = p->q_c[0].group_4[code][0] * s0;
                        p->smp_4c[1][gr][0] = p->q_c[0].group_4[code][0] * s1;
                        p->smp_4c[0][gr][1] = p->q_c[0].group_4[code][1] * s0;
                        p->smp_4c[1][gr][1] = p->q_c[0].group_4[code][1] * s1;
                        p->smp_4c[0][gr][2] = p->q_c[0].group_4[code][2] * s0;
                        p->smp_4c[1][gr][2] = p->q_c[0].group_4[code][2] * s1;
                    } else {
                        float m0 = p->sf_34[0][k] * p->q_c[0].scale_8;
                        float m1 = p->sf_34[1][k] * p->q_c[0].scale_8;
                        float x;
                        x = (float)((int)sub_5F32C0(b, p->q_c[0].nbits_0) - p->q_c[0].offset_c);
                        p->smp_4c[0][gr][0] = x * m0;
                        p->smp_4c[1][gr][0] = x * m1;
                        x = (float)((int)sub_5F32C0(b, p->q_c[0].nbits_0) - p->q_c[0].offset_c);
                        p->smp_4c[0][gr][1] = x * m0;
                        p->smp_4c[1][gr][1] = x * m1;
                        x = (float)((int)sub_5F32C0(b, p->q_c[0].nbits_0) - p->q_c[0].offset_c);
                        p->smp_4c[0][gr][2] = x * m0;
                        p->smp_4c[1][gr][2] = x * m1;
                    }
                } else
                    p->smp_4c[0][gr][0] = p->smp_4c[0][gr][1] = p->smp_4c[0][gr][2] =
                        p->smp_4c[1][gr][0] = p->smp_4c[1][gr][1] = p->smp_4c[1][gr][2] = 0;
            }
            if ((gr & 3) == 3)
                k++;
        }
        break;
    case 3:
        for (gr = 0; gr < 12; gr++) {
            p = l->sb;
            for (sb = 0; sb < l->sblimit_34; sb++, p++) {
                XK_SMP(0)
            }
            if ((gr & 3) == 3)
                k++;
        }
        break;
    }
}

// 0x5F8460 — Layer I/II: feed 36 sample slots per subband through the
// synthesis filter (mono mix when both outputs are the same synth).
// WIP: 27 instructions differ, left: the single-output tail. The original copies the
// chosen synth into the dead `left` slot in both arms and reloads it (a separate local
// homed there); a separate local here reshuffles left/right registers (106), so this
// keeps `left = right`. `sb++, p++` in the for header fixed the pointer bump order.
// blk-near 2026-12-18: 5 tries + cached guided_search (no improvement), best blk 12 (baseline), no drop.
// Tried tail inversion + arm swap (18), initialized scoped chosen local (58), default ch=0 then if left==0 (18),
// swap else order ch then left (14), ternary ch split (19), self-assign left=left full arms (12).
// 2026-12-21 (wave 4, 12): a separate chosen-synth local in if/else, ternary and default+override forms:
// 58..66.
WIP_FUNC(0x5F8460)
void __cdecl XaL2Synth_5F8460(XkL2* l, XkSynth* left, XkSynth* right)
{
    int shift;
    int i, j, sb, ch;
    if (left != 0)
        shift = left->shift_14;
    else
        shift = right->shift_14;
    if (shift != 0) {
        int lim = 32 >> shift;
        if (l->sblimit_34 > lim)
            l->sblimit_34 = lim;
    }
    if (left != 0 && right != 0) {
        left->in_c = l->out_2db8[0];
        if (left == right) {
            for (i = l->sblimit_34; i < 32; i++)
                left->in_c[i] = 0;
            for (i = 0; i < 12; i++) {
                for (j = 0; j < 3; j++) {
                    float* o = left->in_c;
                    XkL2Sb* p = l->sb;
                    for (sb = 0; sb < l->sblimit_34; sb++, p++) {
                        float v;
                        if (p->bits_4[0] != 0)
                            v = p->smp_4c[0][i][j];
                        else
                            v = 0.0f;
                        if (p->bits_4[1] != 0)
                            v += p->smp_4c[1][i][j];
                        *o++ = v * 0.5f;
                    }
                    sub_5F1ED0(left);
                }
            }
            return;
        }
        right->in_c = l->out_2db8[1];
        for (i = l->sblimit_34; i < 32; i++) {
            right->in_c[i] = 0;
            left->in_c[i] = 0;
        }
        for (i = 0; i < 12; i++) {
            for (j = 0; j < 3; j++) {
                float* o1 = right->in_c;
                float* o0 = left->in_c;
                XkL2Sb* p = l->sb;
                for (sb = 0; sb < l->sblimit_34; sb++) {
                    if (p->bits_4[0] != 0)
                        *o0++ = p->smp_4c[0][i][j];
                    else
                        *o0++ = 0;
                    if (p->bits_4[1] != 0)
                        *o1++ = p->smp_4c[1][i][j];
                    else
                        *o1++ = 0;
                    p++;
                }
                sub_5F1ED0(left);
                sub_5F1ED0(right);
            }
        }
        return;
    }
    if (left != 0) {
        ch = 0;
    } else {
        left = right;
        ch = 1;
    }
    left->in_c = l->out_2db8[0];
    for (i = l->sblimit_34; i < 32; i++)
        left->in_c[i] = 0;
    for (i = 0; i < 12; i++) {
        for (j = 0; j < 3; j++) {
            XkL2Sb* p = l->sb;
            float* o = left->in_c;
            for (sb = 0; sb < l->sblimit_34; sb++) {
                if (p->bits_4[ch] != 0)
                    *o++ = p->smp_4c[ch][i][j];
                else
                    *o++ = 0;
                p++;
            }
            sub_5F1ED0(left);
        }
    }
}
#endif
