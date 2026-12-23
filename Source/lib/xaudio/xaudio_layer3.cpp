// xaudio_layer3 — the XAudio MPEG Layer III decoder (0x5F46A0-0x5F7120): side info, scale factors, Huffman decode,
// mid/side, alias reduction and the feed into the hybrid filter.
// One object file of the prebuilt library: these 17 functions are contiguous and call only each other and the shared
// bit reader / filter / error helpers; Layer II starts at 0x5F7120, the helpers before 0x5F46A0 serve all layers.
// VC5 breaks scheduling and operand-order ties by what else the file declares and compiles before a function. With one
// set of types and tables for the whole layer, in address order, 0x5F5A20 and 0x5F6DB0 match from plain source.
// Prebuilt third-party lib built with VC5 SP3 (see xaudio.cpp); match.py compiles this directory with refs/vc5sp3.
#include "Function.hpp"

#ifndef MATCHED_NATIVE
struct XaHeader {                 // frame header
    int id_0;                     // +0x00
    int layer_4;                  // +0x04
    int f8;                       // +0x08
    int bitrate_c;                // +0x0C
    int rate_10;                  // +0x10
    int f14;                      // +0x14
    int f18;                      // +0x18
    int mode_1c;                  // +0x1C
    int ext_20;                   // +0x20
    int f24;                      // +0x24 copyright
    int f28;                      // +0x28 original
    int f2c;                      // +0x2C emphasis
};
struct XaBits {                   // bit reader
    void* dec_0;                  // +0x00
    unsigned* buf_4;              // +0x04
    unsigned* rd_8;               // +0x08 current word
    unsigned* buf_c;              // +0x0C
    unsigned* f10;                // +0x10
    unsigned* f14;                // +0x14
    int f18;                      // +0x18
    int bits_1c;                  // +0x1C bits left in the current word
};
struct XaSynth {                  // polyphase synthesis state
    int f0;                       // +0x00
    int f4;                       // +0x04
    int f8;                       // +0x08
    float* a_c;                   // +0x0C
    float* b_10;                  // +0x10
    int f14;                      // +0x14 down-sampling shift
    int f18;                      // +0x18
    short* out_1c;                // +0x1C
    int stride_20;                // +0x20
};
struct XaHybrid {                 // hybrid filter state
    float a[32][18];              // +0x0000 spectrum
    float b[18][32];              // +0x0900 output
    float c[32][18];              // +0x1200 overlap
};
struct XaChan {                   // 0x1B04 bytes
    XaHybrid h;                   // +0x0000
    int count_1b00;               // +0x1B00 last non-zero subband
};
struct XaGr {                     // granule/channel side info (0x148 bytes)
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
struct XaL3 {                     // Layer III state
    XaHeader hdr;                 // +0x000
    int f30;                      // +0x030
    int f34;                      // +0x034 main_data_begin
    int f38;                      // +0x038 sum of part2_3_length
    int f3c;                      // +0x03C private bits
    int scfsi_40[2][4];           // +0x040
    XaGr gr[2][2];                // +0x060
    int f580;                     // +0x580 granules
    int ms_584;                   // +0x584
    int is_588;                   // +0x588 intensity stereo
    XaChan ch[2];                 // +0x58C
    int f3b94;                    // +0x3B94 down-sampling shift
    void* dec_3b98;               // +0x3B98
};
struct XaHuff {                   // Huffman table (8 bytes)
    int linbits_0;
    short* table_4;
};
struct XaSfb {                    // scale-factor band (12 bytes)
    int start_0;                  // < 0 terminates the short table
    int width_4;
    int xr_8;                     // first xr slot
};
extern int g_xa_samplerate_table_630fa0[][4];
extern int g_xa_bitrate_table_630e20[][16];
extern float g_xa_l3_antialias_cs_6378c8[8];
extern float g_xa_l3_antialias_ca_6378e8[8];
extern unsigned char g_xa_l3_lsf_tab_637e08[][6];
extern unsigned char g_xa_l3_lsf_tab_is_638a08[][6];
extern int g_xa_l3_lsf_nr_637ce8[][4];
extern int g_xa_l3_lsf_nr_is_637d18[][4];
struct XaSlen { int slen1; int slen2; };
extern XaSlen g_xa_l3_slen_635d00[];
extern float* g_xa_l3_gain_pow_639808;       // 2^(-x/4) table, indexed back from the global gain
extern float g_xa_pow43_639810[];            // x^(4/3)
extern XaHuff g_xa_l3_huff_big_642e78[];     // big-value tables
extern XaHuff g_xa_l3_huff_count1_642f78[];  // count1 tables
extern XaSfb g_xa_l3_long_bands_635d80[][23];    // long bands per sample rate
extern XaSfb g_xa_l3_short_bands_636738[][40];   // short bands (13 x 3 windows + end) per sample rate
extern int g_xa_l3_pretab_637818[];
extern int g_xa_l3_no_pretab_637870[];       // zeros (no preflag)

extern void __cdecl sub_5EDA00(void* d);
extern void __cdecl sub_5F0D30(XaHybrid* h);
extern void __cdecl sub_5F0E20(XaHybrid* h, int sb, int type);
extern void __cdecl sub_5F16A0(XaHybrid* h, int sb);
extern void __cdecl sub_5F1D20(XaHybrid* h, int sb);
extern void __cdecl sub_5F1E90(XaSynth* s);
extern void __cdecl sub_5F1ED0(XaSynth* s);
extern void __cdecl sub_5F3290(XaBits* b, int n);
extern unsigned __cdecl sub_5F32C0(XaBits* b, int n);
extern int __cdecl sub_5F3740(XaBits* b, int begin, int nbits);

void __cdecl XaL3Clear_5F46A0(XaL3* s);
void __cdecl XaL3Mode_5F47D0(XaL3* s);
void __cdecl XaL3SideInfo_5F4820(XaBits* b, XaL3* s);
void __cdecl XaL3SideInfo1_5F4850(XaBits* b, XaL3* s);
void __cdecl XaL3SideInfo2_5F4B20(XaBits* b, XaL3* s);
void __cdecl XaL3Body_5F4D70(XaBits* b, XaL3* s, XaSynth* l, XaSynth* r);
void __cdecl XaL3Scale_5F5080(XaBits* b, XaL3* s, int gr, int ch);
void __cdecl XaL3Scale1_5F50C0(XaBits* b, XaL3* s, int gr, int ch);
void __cdecl XaL3ScaleLsf_5F5A20(XaBits* b, XaL3* s, int ch);
void __cdecl XaL3Huffman_5F5C60(XaBits* b, XaL3* s, int gr, int ch);
void __cdecl XaL3MidSide_5F6D60(XaL3* s, int gr);
void __cdecl XaL3Antialias_5F6DB0(XaL3* s, int gr, int ch);
void __cdecl XaL3Hybrid_5F7010(XaL3* s, int gr, int ch);
void __cdecl XaL3Silence_5F70C0(XaL3* s, XaSynth* l, XaSynth* r);


MATCH_FUNC(0x5F46A0)
void __cdecl XaL3Clear_5F46A0(XaL3* s)
{
    sub_5F0D30(&s->ch[0].h);
    sub_5F0D30(&s->ch[1].h);
}

// 0x5F46D0 — Layer III frame size in bytes.
MATCH_FUNC(0x5F46D0)
int __cdecl XaL3FrameSize_5F46D0(XaHeader* h)
{
    int n = g_xa_bitrate_table_630e20[h->id_0 * 3 - h->layer_4][h->bitrate_c] * 144000
            / g_xa_samplerate_table_630fa0[h->id_0][h->rate_10];
    if (h->id_0 == 0 || h->id_0 == 2)
        n /= 2;
    if (h->rate_10 == 0 && h->f14 != 0)
        n++;
    return n;
}

MATCH_FUNC(0x5F4730)
int __cdecl XaSideInfoSize_5F4730(XaHeader* h)
{
    if (h->id_0 == 1)
        return h->mode_1c == 3 ? 17 : 32;
    return h->mode_1c == 3 ? 9 : 17;
}

// 0x5F4760 — decode a Layer III frame.
MATCH_FUNC(0x5F4760)
void __cdecl XaL3Decode_5F4760(XaBits* b, XaL3* s, XaSynth* l, XaSynth* r)
{
    XaL3Mode_5F47D0(s);
    XaL3SideInfo_5F4820(b, s);
    if (sub_5F3740(b, s->f34, s->f38) == 0) {
        XaL3Silence_5F70C0(s, l, r);
        XaL3Clear_5F46A0(s);
    } else
        XaL3Body_5F4D70(b, s, l, r);
}

MATCH_FUNC(0x5F47D0)
void __cdecl XaL3Mode_5F47D0(XaL3* s)
{
    if (s->hdr.id_0 == 1)
        s->f580 = 2;
    else
        s->f580 = 1;
    if (s->hdr.mode_1c == 1) {
        s->is_588 = s->hdr.ext_20 & 1;
        s->ms_584 = s->hdr.ext_20 & 2;
    } else {
        s->ms_584 = 0;
        s->is_588 = 0;
    }
}

MATCH_FUNC(0x5F4820)
void __cdecl XaL3SideInfo_5F4820(XaBits* b, XaL3* s)
{
    if (s->hdr.id_0 == 1)
        XaL3SideInfo1_5F4850(b, s);
    else
        XaL3SideInfo2_5F4B20(b, s);
}

// 0x5F4850 — Layer III side info, MPEG-1.
MATCH_FUNC(0x5F4850)
void __cdecl XaL3SideInfo1_5F4850(XaBits* b, XaL3* s)
{
    int nch;
    int ch, gr;
    s->f38 = 0;
    s->f34 = sub_5F32C0(b, 9);
    switch (s->hdr.mode_1c) {
    case 0:
    case 1:
    case 2:
        s->f3c = sub_5F32C0(b, 3);
        nch = 2;
        break;
    case 3:
        s->f3c = sub_5F32C0(b, 5);
        nch = 1;
        break;
    default:
        nch = 0;
        break;
    }
    for (ch = 0; ch < nch; ch++) {
        s->scfsi_40[ch][0] = sub_5F32C0(b, 1);
        s->scfsi_40[ch][1] = sub_5F32C0(b, 1);
        s->scfsi_40[ch][2] = sub_5F32C0(b, 1);
        s->scfsi_40[ch][3] = sub_5F32C0(b, 1);
    }
    for (gr = 0; gr < s->f580; gr++) {
        for (ch = 0; ch < nch; ch++) {
            XaGr* g = &s->gr[gr][ch];
            g->len_0 = sub_5F32C0(b, 12);
            s->f38 += g->len_0;
            g->bigv_8 = sub_5F32C0(b, 9);
            if ((unsigned)g->bigv_8 > 288)
                sub_5EDA00(s->dec_3b98);
            g->gain_c = sub_5F32C0(b, 8);
            g->sfc_10 = sub_5F32C0(b, 4);
            g->win_14 = sub_5F32C0(b, 1);
            if (g->win_14) {
                g->type_18 = sub_5F32C0(b, 2);
                if (g->type_18 == 0)
                    sub_5EDA00(s->dec_3b98);
                g->mixed_1c = sub_5F32C0(b, 1);
                g->tsel_20[0] = sub_5F32C0(b, 5);
                g->tsel_20[1] = sub_5F32C0(b, 5);
                g->tsel_20[2] = 0;
                g->subgain_2c[0] = sub_5F32C0(b, 3);
                g->subgain_2c[1] = sub_5F32C0(b, 3);
                g->subgain_2c[2] = sub_5F32C0(b, 3);
                g->reg1_40 = 36;
                g->reg2_44 = 576;
            } else {
                g->type_18 = 0;
                g->tsel_20[0] = sub_5F32C0(b, 5);
                g->tsel_20[1] = sub_5F32C0(b, 5);
                g->tsel_20[2] = sub_5F32C0(b, 5);
                g->r0_38 = sub_5F32C0(b, 4);
                g->reg1_40 = g_xa_l3_long_bands_635d80[3 + s->hdr.rate_10][g->r0_38 + 1].start_0;
                g->r1_3c = sub_5F32C0(b, 3);
                g->reg2_44 = g_xa_l3_long_bands_635d80[3 + s->hdr.rate_10][g->r0_38 + g->r1_3c + 2].start_0;
            }
            g->pre_48 = sub_5F32C0(b, 1);
            g->sfs_4c = sub_5F32C0(b, 1);
            g->c1t_50 = sub_5F32C0(b, 1);
        }
    }
}

// 0x5F4B20 — Layer III side info, MPEG-2/2.5 (one granule).
MATCH_FUNC(0x5F4B20)
void __cdecl XaL3SideInfo2_5F4B20(XaBits* b, XaL3* s)
{
    int nch;
    int ch;
    s->f38 = 0;
    s->f34 = sub_5F32C0(b, 8);
    switch (s->hdr.mode_1c) {
    case 0:
    case 1:
    case 2:
        s->f3c = sub_5F32C0(b, 2);
        nch = 2;
        break;
    case 3:
        s->f3c = sub_5F32C0(b, 1);
        nch = 1;
        break;
    default:
        nch = 0;
        break;
    }
    for (ch = 0; ch < nch; ch++) {
        XaGr* g = &s->gr[0][ch];
        g->len_0 = sub_5F32C0(b, 12);
        s->f38 += g->len_0;
        g->bigv_8 = sub_5F32C0(b, 9);
        if ((unsigned)g->bigv_8 > 288)
            sub_5EDA00(s->dec_3b98);
        g->gain_c = sub_5F32C0(b, 8);
        g->sfc_10 = sub_5F32C0(b, 9);
        g->win_14 = sub_5F32C0(b, 1);
        if (g->win_14) {
            g->type_18 = sub_5F32C0(b, 2);
            if (g->type_18 == 0)
                sub_5EDA00(s->dec_3b98);
            g->mixed_1c = sub_5F32C0(b, 1);
            g->tsel_20[0] = sub_5F32C0(b, 5);
            g->tsel_20[1] = sub_5F32C0(b, 5);
            g->tsel_20[2] = 0;
            g->subgain_2c[0] = sub_5F32C0(b, 3);
            g->subgain_2c[1] = sub_5F32C0(b, 3);
            g->subgain_2c[2] = sub_5F32C0(b, 3);
            if (g->type_18 == 2) {
                g->reg1_40 = 36;
                g->reg2_44 = 576;
            } else {
                g->reg1_40 = 54;
                g->reg2_44 = 576;
            }
        } else {
            g->type_18 = 0;
            g->tsel_20[0] = sub_5F32C0(b, 5);
            g->tsel_20[1] = sub_5F32C0(b, 5);
            g->tsel_20[2] = sub_5F32C0(b, 5);
            g->r0_38 = sub_5F32C0(b, 4);
            g->reg1_40 = g_xa_l3_long_bands_635d80[s->hdr.id_0 * 3 + s->hdr.rate_10][g->r0_38 + 1].start_0;
            g->r1_3c = sub_5F32C0(b, 3);
            g->reg2_44 = g_xa_l3_long_bands_635d80[s->hdr.id_0 * 3 + s->hdr.rate_10][g->r0_38 + g->r1_3c + 2].start_0;
        }
        g->sfs_4c = sub_5F32C0(b, 1);
        g->c1t_50 = sub_5F32C0(b, 1);
    }
}

// 0x5F4D70 — Layer III: decode the granules and run the synthesis.
// MATCH: blk-near local mono synth + guided swap (73 -> 10), then two sequential
// `if (l && r)` / `if (l)` arms reproduce the original's repeated l test (10 -> 0).
MATCH_FUNC(0x5F4D70)
void __cdecl XaL3Body_5F4D70(XaBits* b, XaL3* s, XaSynth* l, XaSynth* r)
{
    int gr, k, i;
    float* p;
    s->f3b94 = l ? l->f14 : r->f14;
    if (s->hdr.mode_1c == 3) {
        XaSynth* mono = l ? l : r;
        for (gr = 0; gr < s->f580; gr++) {
            XaL3Scale_5F5080(b, s, gr, 0);
            XaL3Huffman_5F5C60(b, s, gr, 0);
            XaL3Antialias_5F6DB0(s, gr, 0);
            XaL3Hybrid_5F7010(s, gr, 0);
            p = (float*)s->ch[0].h.b;
            for (k = 0; k < 18; k++) {
                mono->a_c = p;
                sub_5F1ED0(mono);
                p += 32;
            }
        }
        return;
    }
    if (l == r) {
        for (gr = 0; gr < s->f580; gr++) {
            XaL3Scale_5F5080(b, s, gr, 0);
            XaL3Huffman_5F5C60(b, s, gr, 0);
            XaL3Scale_5F5080(b, s, gr, 1);
            XaL3Huffman_5F5C60(b, s, gr, 1);
            if (s->ms_584)
                XaL3MidSide_5F6D60(s, gr);
            XaL3Antialias_5F6DB0(s, gr, 0);
            XaL3Antialias_5F6DB0(s, gr, 1);
            XaL3Hybrid_5F7010(s, gr, 0);
            XaL3Hybrid_5F7010(s, gr, 1);
            float* row = (float*)s->ch[0].h.b;
            for (k = 0; k < 18; k++) {
                p = row;
                for (i = 0; i < 32; i++, p++)
                    *p = (p[0x1b04 / 4] + *p) * 0.5f;
                l->a_c = row;
                sub_5F1ED0(l);
                row = p;
            }
        }
        return;
    }
    for (gr = 0; gr < s->f580; gr++) {
        XaL3Scale_5F5080(b, s, gr, 0);
        XaL3Huffman_5F5C60(b, s, gr, 0);
        XaL3Scale_5F5080(b, s, gr, 1);
        XaL3Huffman_5F5C60(b, s, gr, 1);
        if (s->ms_584)
            XaL3MidSide_5F6D60(s, gr);
        XaL3Antialias_5F6DB0(s, gr, 0);
        XaL3Antialias_5F6DB0(s, gr, 1);
        if (l && r) {
            XaL3Hybrid_5F7010(s, gr, 0);
            XaL3Hybrid_5F7010(s, gr, 1);
            p = (float*)s->ch[1].h.b;
            for (k = 0; k < 18; k++) {
                l->a_c = p - 0x1b04 / 4;
                sub_5F1ED0(l);
                r->a_c = p;
                sub_5F1ED0(r);
                p += 32;
            }
            continue;
        }
        if (l) {
            XaL3Hybrid_5F7010(s, gr, 0);
            p = (float*)s->ch[0].h.b;
            for (k = 0; k < 18; k++) {
                l->a_c = p;
                sub_5F1ED0(l);
                p += 32;
            }
            continue;
        }
        XaL3Hybrid_5F7010(s, gr, 1);
        p = (float*)s->ch[1].h.b;
        for (k = 0; k < 18; k++) {
            r->a_c = p;
            sub_5F1ED0(r);
            p += 32;
        }
    }
}

MATCH_FUNC(0x5F5080)
void __cdecl XaL3Scale_5F5080(XaBits* b, XaL3* s, int gr, int ch)
{
    if (s->hdr.id_0 == 1)
        XaL3Scale1_5F50C0(b, s, gr, ch);
    else
        XaL3ScaleLsf_5F5A20(b, s, ch);
}

// 0x5F50C0 — Layer III scale factors, MPEG-1 (scfsi reuse from granule 0).
// Source shape is literal straight-line reads (VC5 never unrolls). ecx/edx in 17*slen1 + 18*slen2 depend on the
// declarations of the file.
MATCH_FUNC(0x5F50C0)
void __cdecl XaL3Scale1_5F50C0(XaBits* b, XaL3* s, int gr, int ch)
{
    XaGr* g = &s->gr[gr][ch];
    int slen1 = g_xa_l3_slen_635d00[g->sfc_10].slen1;
    int slen2 = g_xa_l3_slen_635d00[g->sfc_10].slen2;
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
        XaGr* g0 = &s->gr[0][ch];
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

// 0x5F5A20 — Layer III scale factors, MPEG-2 LSF.
// 2026-12-23 wave 12 MATCH (40 -> 0): nr[i] indexed, in this file.
MATCH_FUNC(0x5F5A20)
void __cdecl XaL3ScaleLsf_5F5A20(XaBits* b, XaL3* s, int ch)
{
    XaGr* g = &s->gr[0][ch];
    int k = 0;
    unsigned char* tab;
    int is;
    int i, j;
    int* nr;
    if (ch == 1 && s->is_588 != 0) {
        tab = g_xa_l3_lsf_tab_is_638a08[g->sfc_10 >> 1];
        is = 1;
    } else {
        tab = g_xa_l3_lsf_tab_637e08[g->sfc_10];
        is = 0;
    }
    g->part2_4 = 0;
    g->pre_48 = tab[4];
    if (g->type_18 == 2) {
        if (g->mixed_1c == 0) {
            nr = g_xa_l3_lsf_nr_is_637d18[is * 9 + tab[5]];
            for (i = 0; i < 4; i++) {
                unsigned int slen = tab[i];
                int num = nr[i];
                if (slen != 0) {
                    for (j = 0; j < num; j += 3, k++) {
                        g->sfs_54[k][0] = sub_5F32C0(b, slen);
                        g->sfs_54[k][1] = sub_5F32C0(b, slen);
                        g->sfs_54[k][2] = sub_5F32C0(b, slen);
                    }
                    g->part2_4 += num * slen;
                } else {
                    for (j = 0; j < num; j += 3, k++)
                        g->sfs_54[k][0] = g->sfs_54[k][1] = g->sfs_54[k][2] = 0;
                }
            }
            g->sfs_54[12][0] = g->sfs_54[12][1] = g->sfs_54[12][2] = 0;
        }
    } else {
        nr = g_xa_l3_lsf_nr_637ce8[is * 9 + tab[5]];
        for (i = 0; i < 4; i++) {
            unsigned int slen = tab[i];
            int num = nr[i];
            if (slen != 0) {
                for (j = 0; j < num; j++)
                    g->sfl_f0[k++] = sub_5F32C0(b, slen);
                g->part2_4 += num * slen;
            } else {
                for (j = 0; j < num; j++)
                    g->sfl_f0[k++] = 0;
            }
        }
        g->sfl_f0[21] = 0;
    }
}

// get1bit as a statement: "if (next bit) T else F". The original tests the bit
// in each of the two refill paths and runs its own copy of T/F there (the
// sign stores appear four times per pair); `if (?:)` on a get1bit expression
// gives one shared test instead.
#define XA_IFBIT(b, T, F) \
    if (--(b)->bits_1c) { if ((*(b)->rd_8 >> (b)->bits_1c) & 1) { T; } else { F; } } \
    else { (b)->bits_1c = 32; if (*(b)->rd_8++ & 1) { T; } else { F; } }

// 0x5F5C60 — Layer III Huffman decode + requantisation of one granule/channel into the spectrum (get1bit inlined
// as XA_IFBIT). Short/mixed blocks walk the band table (slot per band, window gain per band); long blocks run
// sequentially with pretab, then zero the tail and record the count of non-zero subbands. Leftover part2_3 bits are
// skipped (or pushed back with 0x5F3290).
// 2026-12-23 wave 12 (549 -> 322): rewritten from the assembly. xr belongs to the short branch only (the original sets
// its slot after lwin/cb), the long branch sets pretab and scf before gain, the region halves are signed `/ 2`.
// Differentially tested: 300 random granules (side info, tables, bit positions) give the same state and bit reader.
// Wave 12, second look (comments only, blk 322 unchanged). Structure found, not used here because it scores worse (376):
// - there is no count pointer: s->ch[ch].count_1b00 is written directly, = 0 after l[3] and = i / 18 at the end;
// - the three channel addresses share only `ch * size`, as in the original, when the file declares more in front of the
//   function (about 220-470 symbols; <stdio.h> alone does it and keeps the other 16 functions matched). What the
//   original file included is not known.
// With both, 103 of 1434 instructions have no counterpart (registers and slot numbers ignored). Left: the original
// spills xrpnt around the first prefix walk, ours keeps it in ebx; the refill block of the other prefix walk goes to the
// end of the function; six slots (0x34, 0x3c, 0x40, 0x44, 0x48, 0x4c) are shared differently.
WIP_FUNC(0x5F5C60)
void __cdecl XaL3Huffman_5F5C60(XaBits* b, XaL3* s, int gr, int ch)
{
    XaGr* g = &s->gr[gr][ch];
    int part2remain = g->len_0 - g->part2_4;
    int shift = g->sfs_4c + 1;
    unsigned bv = g->bigv_8 * 2;
    float* xrpnt = s->ch[ch].h.a[0];
    int mc = 0;
    float v = 0;
    int l[4];
    float* fg[3];
    int i;
    int* count = &s->ch[ch].count_1b00;
    *count = 0;
    if (bv > g->reg1_40) {
        l[0] = g->reg1_40;
        if (bv > g->reg2_44) {
            l[1] = g->reg2_44 - l[0];
            l[2] = bv - g->reg2_44;
        } else {
            l[1] = bv - l[0];
            l[2] = 0;
        }
    } else {
        l[0] = bv;
        l[1] = l[2] = 0;
    }
    l[3] = 576 - bv;
    if (g->type_18 == 2) {
        int* scf;
        float* gain = g_xa_l3_gain_pow_639808 - g->gain_c;
        int lwin = 0;
        int cb = 0;
        float* xr = xrpnt;
        int lim, step, isshort;
        XaSfb* m;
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
            m = g_xa_l3_short_bands_636738[s->hdr.id_0 * 3 + s->hdr.rate_10];
            scf = g->sfs_54[0];
        }
        if (s->ms_584 != 0)
            gain += 2;
        fg[0] = gain + (g->subgain_2c[0] << 3);
        fg[1] = gain + (g->subgain_2c[1] << 3);
        fg[2] = gain + (g->subgain_2c[2] << 3);
        for (i = 0; i < 2; i++) {
            XaHuff* h = &g_xa_l3_huff_big_642e78[g->tsel_20[i]];
            int lp;
            for (lp = l[i] / 2; lp != 0; lp--) {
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
                    XA_IFBIT(b, val -= t, ;)
                    part2remain--;
                }
                x = t >> 4;
                y = t & 0xf;
                if (x != 0) {
                    if (x == 15) {
                        x += sub_5F32C0(b, h->linbits_0);
                        part2remain -= h->linbits_0;
                    }
                    XA_IFBIT(b, *xrpnt = -(g_xa_pow43_639810[x] * v), *xrpnt = g_xa_pow43_639810[x] * v)
                    part2remain--;
                } else
                    *xrpnt = 0;
                xrpnt += step;
                if (y != 0) {
                    if (y == 15) {
                        y += sub_5F32C0(b, h->linbits_0);
                        part2remain -= h->linbits_0;
                    }
                    XA_IFBIT(b, *xrpnt = -(g_xa_pow43_639810[y] * v), *xrpnt = g_xa_pow43_639810[y] * v)
                    part2remain--;
                } else
                    *xrpnt = 0;
                xrpnt += step;
            }
        }
        {
            XaHuff* h = &g_xa_l3_huff_count1_642f78[g->c1t_50];
            for (i = l[3] / 4; i != 0 && part2remain > 0; i--) {
                short* val = h->table_4;
                int a;
                while ((a = *val++) < 0) {
                    XA_IFBIT(b, val -= a, ;)
                    part2remain--;
                }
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
                if (a & 8) {
                    XA_IFBIT(b, *xrpnt = -v, *xrpnt = v)
                    part2remain--;
                } else
                    *xrpnt = 0;
                xrpnt += step;
                if (a & 4) {
                    XA_IFBIT(b, *xrpnt = -v, *xrpnt = v)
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
                    XA_IFBIT(b, *xrpnt = -v, *xrpnt = v)
                    part2remain--;
                } else
                    *xrpnt = 0;
                xrpnt += step;
                if (a & 1) {
                    XA_IFBIT(b, *xrpnt = -v, *xrpnt = v)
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
        int* scf;
        int* pretab;
        float* gain;
        XaSfb* m;
        pretab = g->pre_48 != 0 ? g_xa_l3_pretab_637818 : g_xa_l3_no_pretab_637870;
        scf = g->sfl_f0;
        gain = g_xa_l3_gain_pow_639808 - g->gain_c;
        if (s->ms_584 != 0)
            gain += 2;
        m = g_xa_l3_long_bands_635d80[s->hdr.id_0 * 3 + s->hdr.rate_10];
        for (i = 0; i < 3; i++) {
            XaHuff* h = &g_xa_l3_huff_big_642e78[g->tsel_20[i]];
            int lp;
            for (lp = l[i] / 2; lp != 0; lp--) {
                int x, y;
                short t;
                short* val;
                if (mc-- == 0) {
                    mc = m->width_4 / 2 - 1;
                    m++;
                    {
                        int k = *scf++ + *pretab++;
                        v = gain[k << shift];
                    }
                }
                val = h->table_4;
                while ((t = *val++) < 0) {
                    XA_IFBIT(b, val -= t, ;)
                    part2remain--;
                }
                x = t >> 4;
                y = t & 0xf;
                if (x != 0) {
                    if (x == 15) {
                        x += sub_5F32C0(b, h->linbits_0);
                        part2remain -= h->linbits_0;
                    }
                    XA_IFBIT(b, *xrpnt = -(g_xa_pow43_639810[x] * v), *xrpnt = g_xa_pow43_639810[x] * v)
                    xrpnt++;
                    part2remain--;
                } else
                    *xrpnt++ = 0;
                if (y != 0) {
                    if (y == 15) {
                        y += sub_5F32C0(b, h->linbits_0);
                        part2remain -= h->linbits_0;
                    }
                    XA_IFBIT(b, *xrpnt = -(g_xa_pow43_639810[y] * v), *xrpnt = g_xa_pow43_639810[y] * v)
                    xrpnt++;
                    part2remain--;
                } else
                    *xrpnt++ = 0;
            }
        }
        {
            XaHuff* h = &g_xa_l3_huff_count1_642f78[g->c1t_50];
            for (i = l[3] / 4; i != 0 && part2remain > 0; i--) {
                short* val = h->table_4;
                int a;
                while ((a = *val++) < 0) {
                    XA_IFBIT(b, val -= a, ;)
                    part2remain--;
                }
                if (mc-- == 0) {
                    mc = m->width_4 / 2 - 1;
                    m++;
                    {
                        int k = *scf++ + *pretab++;
                        v = gain[k << shift];
                    }
                }
                if (a & 8) {
                    XA_IFBIT(b, *xrpnt++ = -v, *xrpnt++ = v)
                    part2remain--;
                } else
                    *xrpnt++ = 0;
                if (a & 4) {
                    XA_IFBIT(b, *xrpnt++ = -v, *xrpnt++ = v)
                    part2remain--;
                } else
                    *xrpnt++ = 0;
                if (mc-- == 0) {
                    mc = m->width_4 / 2 - 1;
                    m++;
                    {
                        int k = *scf++ + *pretab++;
                        v = gain[k << shift];
                    }
                }
                if (a & 2) {
                    XA_IFBIT(b, *xrpnt++ = -v, *xrpnt++ = v)
                    part2remain--;
                } else
                    *xrpnt++ = 0;
                if (a & 1) {
                    XA_IFBIT(b, *xrpnt++ = -v, *xrpnt++ = v)
                    part2remain--;
                } else
                    *xrpnt++ = 0;
            }
        }
        i = &s->ch[ch].h.a[32][0] - xrpnt;
        *count = i / 18;
        for (i /= 2; i > 0; i--) {
            *xrpnt++ = 0;
            *xrpnt++ = 0;
        }
    }
    if (part2remain != 0) {
        if (part2remain > 0) {
            while (part2remain >= 32) {
                sub_5F32C0(b, 32);
                part2remain -= 32;
            }
            if (part2remain != 0)
                sub_5F32C0(b, part2remain);
        } else {
            while (part2remain <= -32) {
                sub_5F3290(b, 32);
                part2remain += 32;
            }
            if (part2remain != 0)
                sub_5F3290(b, -part2remain);
        }
    }
}

// 0x5F6D60 — Layer III mid/side: a = l + r, b = l - r over the 576 lines.
// Two walked pointers: `a++` between the two stores keeps VC5 from turning b
// into a difference index (a++/b++ both at the end does).
MATCH_FUNC(0x5F6D60)
void __cdecl XaL3MidSide_5F6D60(XaL3* s, int gr)
{
    float* a = s->ch[0].h.a[0];
    float* b = s->ch[1].h.a[0];
    for (int i = 0; i < 576; i++) {
        float t = *a;
        *a += *b;
        a++;
        *b = t - *b;
        b++;
    }
    if (s->ch[0].count_1b00 < s->ch[1].count_1b00)
        s->ch[1].count_1b00 = s->ch[0].count_1b00;
    else
        s->ch[0].count_1b00 = s->ch[1].count_1b00;
}

#define MUL(a, b) ((a) * (b))
// One alias-reduction butterfly across the band edge at x[18]. Products are a macro with parenthesised operands and
// result; the locals keep both old values, the products re-read x (that is what the original's loads show).
#define XA_BFLY(k) \
    { \
        float bu = x[17 - (k)]; \
        float bd = x[18 + (k)]; \
        x[17 - (k)] = MUL(x[17 - (k)], g_xa_l3_antialias_cs_6378c8[k]) - MUL(bd, g_xa_l3_antialias_ca_6378e8[k]); \
        x[18 + (k)] = MUL(x[18 + (k)], g_xa_l3_antialias_cs_6378c8[k]) + MUL(bu, g_xa_l3_antialias_ca_6378e8[k]); \
    }

// 0x5F6DB0 — Layer III alias reduction (8 butterflies per band edge; short blocks only in the first band).
// 2026-12-23 wave 12 MATCH (185 -> 0): indices from the start of the band (x[17 - k], x[18 + k]), `x += 18` last.
MATCH_FUNC(0x5F6DB0)
void __cdecl XaL3Antialias_5F6DB0(XaL3* s, int gr, int ch)
{
    XaGr* g = &s->gr[gr][ch];
    float* x = (float*)s->ch[ch].h.a;
    int n, i;
    if (g->type_18 == 2) {
        if (g->mixed_1c == 0)
            return;
        n = 2;
    } else
        n = 32;
    for (i = n - 1; i != 0; i--) {
        XA_BFLY(0)
        XA_BFLY(1)
        XA_BFLY(2)
        XA_BFLY(3)
        XA_BFLY(4)
        XA_BFLY(5)
        XA_BFLY(6)
        XA_BFLY(7)
        x += 18;
    }
}

// 0x5F7010 — hybrid synthesis for one granule/channel; zero the subbands
// above the last non-zero one.
MATCH_FUNC(0x5F7010)
void __cdecl XaL3Hybrid_5F7010(XaL3* s, int gr, int ch)
{
    XaGr* g = &s->gr[gr][ch];
    XaChan* c = &s->ch[ch];
    int n = 32 - c->count_1b00;
    if (n != 32)
        n++;
    if (s->f3b94 != 0) {
        int lim = 32 >> s->f3b94;
        if (n > lim)
            n = lim;
    }
    int i;
    if (g->type_18 == 2) {
        for (i = 0; i < 32; i++)
            sub_5F16A0(&c->h, i);
    } else {
        for (i = 0; i < n; i++)
            sub_5F0E20(&c->h, i, g->type_18);
    }
    for (; n < 32; n++)
        sub_5F1D20(&c->h, n);
}

// 0x5F70C0 — emit silence (18 slots per granule) to both synth channels.
MATCH_FUNC(0x5F70C0)
void __cdecl XaL3Silence_5F70C0(XaL3* s, XaSynth* l, XaSynth* r)
{
    for (int g = 0; g < s->f580; g++) {
        int k;
        if (l)
            for (k = 18; k != 0; k--)
                sub_5F1E90(l);
        if (r)
            for (k = 18; k != 0; k--)
                sub_5F1E90(r);
    }
}
#endif
