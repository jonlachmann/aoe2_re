// xaudio_kernels — Layer II scale factors, sample decode and synthesis feed
// (0x5F74C0, 0x5F7CE0, 0x5F8460); the rest of Layer II is in xaudio.cpp.
// Prebuilt third-party lib built with VC5 SP3 (see xaudio.cpp); match.py compiles
// this directory with refs/vc5sp3. Layouts are local views.
#include "Function.hpp"

struct XkBits;
extern unsigned __cdecl sub_5F32C0(XkBits* b, int n);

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
    float* f0;                    // +0x00
    float* f4;                    // +0x04
    float* f8;                    // +0x08
    float* in_c;                  // +0x0C
    float* b_10;                  // +0x10
    int shift_14;                 // +0x14 down-sampling shift
};
extern void __cdecl sub_5F1ED0(XkSynth* s);

extern float g_xa_scalefactors_631850[];

#ifdef MATCHED_NATIVE
// The tables that only other tables point at, named so that the native data gives them the host layout.
extern float g_xa_l2_group3_6319d0[32][3], g_xa_l2_group5_631b50[128][3], g_xa_l2_group9_632150[1024][3];
extern XkAlloc g_xa_l2_alloc_635180, g_xa_l2_alloc_635288, g_xa_l2_alloc_635390, g_xa_l2_alloc_635498,
    g_xa_l2_alloc_6355a0, g_xa_l2_alloc_6356a8, g_xa_l2_alloc_6357b0, g_xa_l2_alloc_6358b8, g_xa_l2_alloc_6359c0;
extern XkAlloc *g_xa_l2_set_635ac8[27], *g_xa_l2_set_635b38[30], *g_xa_l2_set_635bb0[8], *g_xa_l2_set_635bd0[12];
void* g_xa_l2_tables[] = {
    g_xa_l2_group3_6319d0, g_xa_l2_group5_631b50, g_xa_l2_group9_632150,
    &g_xa_l2_alloc_635180, &g_xa_l2_alloc_635288, &g_xa_l2_alloc_635390, &g_xa_l2_alloc_635498,
    &g_xa_l2_alloc_6355a0, &g_xa_l2_alloc_6356a8, &g_xa_l2_alloc_6357b0, &g_xa_l2_alloc_6358b8, &g_xa_l2_alloc_6359c0,
    g_xa_l2_set_635ac8, g_xa_l2_set_635b38, g_xa_l2_set_635bb0, g_xa_l2_set_635bd0,
};
#endif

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

#define XK_CODE(c) sub_5F32C0(b, p->q_c[c].nbits_0)
#define XK_SMP(c) XK_SMP_(c, int tmp1 = XK_CODE(c); code = tmp1;)
#define XK_SMP_(c, READ_CODE) \
    if (p->bits_4[c] != 0) { \
        if (p->q_c[c].group_4 != 0) { \
            READ_CODE \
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
// The code read through its own local sets the group load's SIB order (docs/matching.md "SIB base/index order").
// 2026-12-23 wave 11 (5 -> 0): the first copy is plain and the second then needs a block-scoped `code` behind a second
// local; the parentheses around the first joint-stereo product give the fxch.
MATCH_FUNC(0x5F7CE0)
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
                XK_SMP_(0, int code = XK_CODE(0);)
                XK_SMP_(1, int t1 = XK_CODE(1); int code = t1;)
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
                        p->smp_4c[0][gr][0] = (p->q_c[0].group_4[code][0] * s0);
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
// `sb++, p++` in the for header fixes the pointer bump order. 2026-12-23 wave 11: three changes together (12 -> 58 with
// the first alone): the chosen synth in its own local, `left->in_c` set inside each arm of `left == right`, o0 before o1.
MATCH_FUNC(0x5F8460)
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
        if (left == right) {
            left->in_c = l->out_2db8[0];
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
        left->in_c = l->out_2db8[0];
        right->in_c = l->out_2db8[1];
        for (i = l->sblimit_34; i < 32; i++) {
            right->in_c[i] = 0;
            left->in_c[i] = 0;
        }
        for (i = 0; i < 12; i++) {
            for (j = 0; j < 3; j++) {
                float* o0 = left->in_c;
                float* o1 = right->in_c;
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
    XkSynth* s;
    if (left != 0) {
        s = left;
        ch = 0;
    } else {
        s = right;
        ch = 1;
    }
    s->in_c = l->out_2db8[0];
    for (i = l->sblimit_34; i < 32; i++)
        s->in_c[i] = 0;
    for (i = 0; i < 12; i++) {
        for (j = 0; j < 3; j++) {
            XkL2Sb* p = l->sb;
            float* o = s->in_c;
            for (sb = 0; sb < l->sblimit_34; sb++) {
                if (p->bits_4[ch] != 0)
                    *o++ = p->smp_4c[ch][i][j];
                else
                    *o++ = 0;
                p++;
            }
            sub_5F1ED0(s);
        }
    }
}
