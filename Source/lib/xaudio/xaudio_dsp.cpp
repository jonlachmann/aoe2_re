// xaudio_dsp — XAudio's polyphase synthesis filter (0x5F1E90-0x5F3160): the per-row step, the DCT-32, the
// down-sampled window/output and the input window. Five contiguous functions on one state struct; the full-rate
// output (0x5F4280) is far away and stays in xaudio.cpp.
// Function order: the DCT-32 is last although it is third in the original. Its body is still generated code, and what
// compiles before 0x5F2C80 decides that function's operand order; all matched ones match in this order.
// Prebuilt third-party lib built with VC5 SP3 (see xaudio.cpp); match.py compiles this directory with refs/vc5sp3.
#include "Function.hpp"

#ifndef MATCHED_NATIVE
struct XaSynth {                  // polyphase synthesis state
    int f0;                       // +0x00 V buffer 0
    int f4;                       // +0x04 V buffer 1
    int f8;                       // +0x08 current V buffer (float*)
    float* a_c;                   // +0x0C 32 subband samples
    float* b_10;                  // +0x10 input window or 0
    int f14;                      // +0x14 down-sampling shift
    int f18;                      // +0x18 ring offset
    short* out_1c;                // +0x1C
    int stride_20;                // +0x20
};

extern float g_xa_synth_window_630fd0[];

void __cdecl XaWinMul_5F3130(XaSynth* s);
void __cdecl XaDct64_5F1F20(XaSynth* s);
void __cdecl XaSynthOutSub_5F2C80(XaSynth* s);
extern void __cdecl sub_5F4280(XaSynth* s);

// 0x5F1E90 — write silence for the sub-sampled-away output slots.
MATCH_FUNC(0x5F1E90)
void __cdecl XaSynthSkip_5F1E90(XaSynth* s)
{
    if (s == 0)
        return;
    int mask = 0;
    if (s->f14)
        mask = (1 << s->f14) - 1;
    for (int i = 0; i < 32; i++) {
        if ((mask & i) == 0) {
            *s->out_1c = 0;
            s->out_1c += s->stride_20;
        }
    }
}

// 0x5F1ED0 — one synthesis step: window, DCT, output, advance the ring.
MATCH_FUNC(0x5F1ED0)
void __cdecl XaSynthStep_5F1ED0(XaSynth* s)
{
    if (s->b_10)
        XaWinMul_5F3130(s);
    XaDct64_5F1F20(s);
    if (s->f14)
        XaSynthOutSub_5F2C80(s);
    else
        sub_5F4280(s);
    s->f18 = (s->f18 - 1) & 15;
    s->f8 = (s->f8 == s->f0) ? s->f4 : s->f0;
}

// 0x5F2C80 — polyphase window + output for the down-sampled path (skips the
// output slots masked out by the shift).
// 2026-12-23 wave 12 MATCH (285 -> 0): needs VC5 SP3 (refs/vc5sp3); the products are a macro with parenthesised
// operands and result (plain `w[i] * b[i]` lets VC5 fold the second load into fmul), terms in order.
#define MUL(a, b) ((a) * (b))
#define XA_CLIP(x, out) \
    if (x < -32768) \
        *out = -32768; \
    else if (x > 32767) \
        *out = 32767; \
    else \
        *out = x

MATCH_FUNC(0x5F2C80)
void __cdecl XaSynthOutSub_5F2C80(XaSynth* s)
{
    float* b = (float*)s->f8;
    float* w = &g_xa_synth_window_630fd0[16 - s->f18];
    short* out = s->out_1c;
    int mask = (1 << s->f14) - 1;
    int x;
    int j;
    for (j = 0; j < 16; j++, w += 32, b += 16) {
        if ((mask & j) == 0) {
            x = (int)(MUL(w[0], b[0]) + MUL(w[1], b[1]) + MUL(w[2], b[2]) + MUL(w[3], b[3])
                + MUL(w[4], b[4]) + MUL(w[5], b[5]) + MUL(w[6], b[6]) + MUL(w[7], b[7])
                + MUL(w[8], b[8]) + MUL(w[9], b[9]) + MUL(w[10], b[10]) + MUL(w[11], b[11])
                + MUL(w[12], b[12]) + MUL(w[13], b[13]) + MUL(w[14], b[14]) + MUL(w[15], b[15]));
            XA_CLIP(x, out);
            out += s->stride_20;
        }
    }
    if (s->f8 == s->f0) {
        x = (int)(MUL(w[1], b[1]) + MUL(w[3], b[3]) + MUL(w[5], b[5]) + MUL(w[7], b[7])
            + MUL(w[9], b[9]) + MUL(w[11], b[11]) + MUL(w[13], b[13]) + MUL(w[15], b[15]));
        XA_CLIP(x, out);
        out += s->stride_20;
        b -= 16;
        w += s->f18 * 2 - 48;
        for (j = 1; j < 16; j++, w -= 32, b -= 16) {
            if ((mask & j) == 0) {
                x = (int)(MUL(w[15], b[0]) - MUL(w[14], b[1]) + MUL(w[13], b[2]) - MUL(w[12], b[3])
                    + MUL(w[11], b[4]) - MUL(w[10], b[5]) + MUL(w[9], b[6]) - MUL(w[8], b[7])
                    + MUL(w[7], b[8]) - MUL(w[6], b[9]) + MUL(w[5], b[10]) - MUL(w[4], b[11])
                    + MUL(w[3], b[12]) - MUL(w[2], b[13]) + MUL(w[1], b[14]) - MUL(w[0], b[15]));
                XA_CLIP(x, out);
                out += s->stride_20;
            }
        }
    } else {
        x = (int)(MUL(w[0], b[0]) + MUL(w[2], b[2]) + MUL(w[4], b[4]) + MUL(w[6], b[6])
            + MUL(w[8], b[8]) + MUL(w[10], b[10]) + MUL(w[12], b[12]) + MUL(w[14], b[14]));
        XA_CLIP(x, out);
        out += s->stride_20;
        b -= 16;
        w += s->f18 * 2 - 48;
        for (j = 1; j < 16; j++, w -= 32, b -= 16) {
            if ((mask & j) == 0) {
                x = (int)(MUL(w[0], b[15]) - MUL(w[1], b[14]) + MUL(w[2], b[13]) - MUL(w[3], b[12])
                    + MUL(w[4], b[11]) - MUL(w[5], b[10]) + MUL(w[6], b[9]) - MUL(w[7], b[8])
                    + MUL(w[8], b[7]) - MUL(w[9], b[6]) + MUL(w[10], b[5]) - MUL(w[11], b[4])
                    + MUL(w[12], b[3]) - MUL(w[13], b[2]) + MUL(w[14], b[1]) - MUL(w[15], b[0]));
                XA_CLIP(x, out);
                out += s->stride_20;
            }
        }
    }
    s->out_1c = out;
}

MATCH_FUNC(0x5F3130)
void __cdecl XaWinMul_5F3130(XaSynth* w)
{
    for (int i = 0; i < 32; i++)
        w->a_c[i] = w->b_10[i] * w->a_c[i];
}

// 0x5F1F20 — DCT-32 of the subband samples into the two V buffers at the ring offset (Lee fast DCT): five butterfly
// stages on the sums in[i] + in[31 - i] for the even outputs, the same five on the scaled differences for the odd
// ones. out0 = current buffer + offset, out1 = the other buffer + offset, 16 floats per output.
// 2026-12-23 wave 12 (1536 -> 637): rewritten from the assembly; the generated body with stack-slot temps is gone.
// Every stored value has the same operation tree as the original, signs of zero included (symbolic x87 run, both
// buffer states), and 150 random inputs agree bit for bit in single-precision x87 mode; in wider modes the spill
// slots still round differently, as they did in the generated body. Keep the parentheses in the output sums: VC5
// reassociates `a + b + c`. The input is read through s->a_c because the original reloads the pointer for the
// second half; the product macro of the last stage has no cast. Left: from the last even stage on, statement order
// and temps were found by search, not derived; before that mostly stack slots differ.
#define DCT_MUL(k, x) ((float)((x) * (k)))
#define DCT_HALF(x) ((x) * (0.70710677f))
WIP_FUNC(0x5F1F20)
void __cdecl XaDct64_5F1F20(XaSynth* s)
{
    float p0, p1, p2, p3, p4, p5, p6, p7, p8, p9, p10, p11, p12, p13, p14, p15;
    float pp0, pp1, pp2, pp3, pp4, pp5, pp6, pp7, pp8, pp9, pp10, pp11, pp12, pp13, pp14, pp15;
    float tmp1, tmp2, tmp3, tmp5;
    float* out0 = (float*)s->f8 + s->f18;
    float* out1 = (float*)(s->f8 == s->f0 ? s->f4 : s->f0) + s->f18;
    p0 = s->a_c[0] + s->a_c[31];
    p1 = s->a_c[1] + s->a_c[30];
    p2 = s->a_c[2] + s->a_c[29];
    p3 = s->a_c[3] + s->a_c[28];
    p4 = s->a_c[4] + s->a_c[27];
    p5 = s->a_c[5] + s->a_c[26];
    p6 = s->a_c[6] + s->a_c[25];
    p7 = s->a_c[7] + s->a_c[24];
    p8 = s->a_c[8] + s->a_c[23];
    p9 = s->a_c[9] + s->a_c[22];
    p10 = s->a_c[10] + s->a_c[21];
    p11 = s->a_c[11] + s->a_c[20];
    p12 = s->a_c[12] + s->a_c[19];
    p13 = s->a_c[13] + s->a_c[18];
    p14 = s->a_c[14] + s->a_c[17];
    p15 = s->a_c[15] + s->a_c[16];
    pp0 = p0 + p15;
    pp1 = p1 + p14;
    pp2 = p2 + p13;
    pp3 = p3 + p12;
    pp4 = p4 + p11;
    pp5 = p5 + p10;
    pp6 = p6 + p9;
    pp7 = p7 + p8;
    pp8 = DCT_MUL(0.5024193f, p0 - p15);
    pp9 = DCT_MUL(0.5224986f, p1 - p14);
    pp10 = DCT_MUL(0.56694406f, p2 - p13);
    pp11 = DCT_MUL(0.6468218f, p3 - p12);
    pp12 = DCT_MUL(0.7881546f, p4 - p11);
    pp13 = DCT_MUL(1.0606776f, p5 - p10);
    pp14 = DCT_MUL(1.7224472f, p6 - p9);
    pp15 = DCT_MUL(5.1011486f, p7 - p8);
    p0 = pp0 + pp7;
    p1 = pp1 + pp6;
    p2 = pp2 + pp5;
    p3 = pp3 + pp4;
    p4 = DCT_MUL(0.5097956f, pp0 - pp7);
    p5 = DCT_MUL(0.6013449f, pp1 - pp6);
    p6 = DCT_MUL(0.8999762f, pp2 - pp5);
    p7 = DCT_MUL(2.5629156f, pp3 - pp4);
    p8 = pp8 + pp15;
    p9 = pp9 + pp14;
    p10 = pp10 + pp13;
    p11 = pp11 + pp12;
    p12 = DCT_MUL(0.5097956f, pp8 - pp15);
    p13 = DCT_MUL(0.6013449f, pp9 - pp14);
    p14 = DCT_MUL(0.8999762f, pp10 - pp13);
    p15 = DCT_MUL(2.5629156f, pp11 - pp12);
    pp0 = p0 + p3;
    pp1 = p1 + p2;
    pp2 = DCT_MUL(0.5411961f, p0 - p3);
    pp3 = DCT_MUL(1.306563f, p1 - p2);
    pp4 = p4 + p7;
    pp5 = p5 + p6;
    pp6 = DCT_MUL(0.5411961f, p4 - p7);
    pp7 = DCT_MUL(1.306563f, p5 - p6);
    pp8 = p8 + p11;
    pp9 = p9 + p10;
    pp10 = DCT_MUL(0.5411961f, p8 - p11);
    pp11 = DCT_MUL(1.306563f, p9 - p10);
    pp12 = p12 + p15;
    pp13 = p13 + p14;
    pp14 = DCT_MUL(0.5411961f, p12 - p15);
    pp15 = DCT_MUL(1.306563f, p13 - p14);
    p0 = pp0 + pp1;
    p3 = DCT_HALF(pp2 - pp3);
    p2 = pp3 + pp2;
    p5 = DCT_HALF(pp4 - pp5);
    p7 = DCT_HALF(pp6 - pp7);
    p4 = pp5 + pp4;
    p10 = pp11 + pp10;
    p6 = pp7 + pp6;
    p9 = DCT_HALF(pp8 - pp9);
    p12 = pp13 + pp12;
    p13 = DCT_HALF(pp12 - pp13);
    p11 = DCT_HALF(pp10 - pp11);
    p15 = DCT_HALF(pp14 - pp15);
    tmp2 = p11 + p15;
    out0[160] = tmp2;
    tmp3 = (pp15 + pp14) + p15;
    tmp1 = p7 + p6;
    out1[64] = -(tmp1 + p5);
    out1[192] = -(p4 + tmp1);
    out0[96] = p13 + tmp2;
    out1[160] = -(p12 + (p11 + (p10 + tmp3)));
    out1[32] = -(p9 + (p13 + tmp3));
    out1[224] = -(p12 + (tmp3 + (pp9 + pp8)));
    tmp1 = p11 + (p10 + tmp3);
    out1[96] = -(p13 + tmp1);
    out0[32] = p9 + (p15 + p13);
    out1[256] = -p0;
    out0[64] = p7 + p5;
    out0[0] = DCT_HALF(pp0 - pp1);
    out0[128] = p3;
    out0[192] = p7;
    out0[224] = p15;
    out1[128] = -(p2 + p3);
    p0 = DCT_MUL(0.500603f, s->a_c[0] - s->a_c[31]);
    p1 = DCT_MUL(0.50547093f, s->a_c[1] - s->a_c[30]);
    p2 = DCT_MUL(0.5154473f, s->a_c[2] - s->a_c[29]);
    p3 = DCT_MUL(0.5310426f, s->a_c[3] - s->a_c[28]);
    p4 = DCT_MUL(0.5531039f, s->a_c[4] - s->a_c[27]);
    p5 = DCT_MUL(0.582935f, s->a_c[5] - s->a_c[26]);
    p6 = DCT_MUL(0.6225041f, s->a_c[6] - s->a_c[25]);
    p7 = DCT_MUL(0.6748083f, s->a_c[7] - s->a_c[24]);
    p8 = DCT_MUL(0.7445363f, s->a_c[8] - s->a_c[23]);
    p9 = DCT_MUL(0.8393496f, s->a_c[9] - s->a_c[22]);
    p10 = DCT_MUL(0.9725682f, s->a_c[10] - s->a_c[21]);
    p11 = DCT_MUL(1.1694399f, s->a_c[11] - s->a_c[20]);
    p12 = DCT_MUL(1.4841646f, s->a_c[12] - s->a_c[19]);
    p13 = DCT_MUL(2.057781f, s->a_c[13] - s->a_c[18]);
    p14 = DCT_MUL(3.4076085f, s->a_c[14] - s->a_c[17]);
    p15 = DCT_MUL(10.190008f, s->a_c[15] - s->a_c[16]);
    pp0 = p0 + p15;
    pp1 = p1 + p14;
    pp2 = p2 + p13;
    pp3 = p3 + p12;
    pp4 = p4 + p11;
    pp5 = p5 + p10;
    pp6 = p6 + p9;
    pp7 = p7 + p8;
    pp8 = DCT_MUL(0.5024193f, p0 - p15);
    pp9 = DCT_MUL(0.5224986f, p1 - p14);
    pp10 = DCT_MUL(0.56694406f, p2 - p13);
    pp11 = DCT_MUL(0.6468218f, p3 - p12);
    pp12 = DCT_MUL(0.7881546f, p4 - p11);
    pp13 = DCT_MUL(1.0606776f, p5 - p10);
    pp14 = DCT_MUL(1.7224472f, p6 - p9);
    pp15 = DCT_MUL(5.1011486f, p7 - p8);
    p0 = pp0 + pp7;
    p1 = pp1 + pp6;
    p2 = pp2 + pp5;
    p3 = pp3 + pp4;
    p4 = DCT_MUL(0.5097956f, pp0 - pp7);
    p5 = DCT_MUL(0.6013449f, pp1 - pp6);
    p6 = DCT_MUL(0.8999762f, pp2 - pp5);
    p7 = DCT_MUL(2.5629156f, pp3 - pp4);
    p8 = pp8 + pp15;
    p9 = pp9 + pp14;
    p10 = pp10 + pp13;
    p11 = pp11 + pp12;
    p12 = DCT_MUL(0.5097956f, pp8 - pp15);
    p13 = DCT_MUL(0.6013449f, pp9 - pp14);
    p14 = DCT_MUL(0.8999762f, pp10 - pp13);
    p15 = DCT_MUL(2.5629156f, pp11 - pp12);
    pp0 = p0 + p3;
    pp1 = p1 + p2;
    pp2 = DCT_MUL(0.5411961f, p0 - p3);
    pp3 = DCT_MUL(1.306563f, p1 - p2);
    pp4 = p4 + p7;
    pp5 = p5 + p6;
    pp6 = DCT_MUL(0.5411961f, p4 - p7);
    pp7 = DCT_MUL(1.306563f, p5 - p6);
    pp8 = p8 + p11;
    pp9 = p9 + p10;
    pp10 = DCT_MUL(0.5411961f, p8 - p11);
    pp11 = DCT_MUL(1.306563f, p9 - p10);
    pp12 = p12 + p15;
    pp13 = p13 + p14;
    pp14 = DCT_MUL(0.5411961f, p12 - p15);
    pp15 = DCT_MUL(1.306563f, p13 - p14);
    p0 = pp1 + pp0;
    p1 = DCT_HALF(pp0 - pp1);
    p2 = pp3 + pp2;
    p5 = DCT_HALF(pp4 - pp5);
    p6 = pp7 + pp6;
    p4 = pp5 + pp4;
    p3 = DCT_HALF(pp2 - pp3);
    p7 = DCT_HALF(pp6 - pp7);
    p9 = DCT_HALF(pp8 - pp9);
    p13 = DCT_HALF(pp12 - pp13);
    p8 = pp9 + pp8;
    p14 = pp15 + pp14;
    p15 = DCT_HALF(pp14 - pp15);
    p11 = DCT_HALF(pp10 - pp11);
    p12 = pp13 + pp12;
    tmp5 = p15 + p14;
    tmp1 = p11 + (p12 + ((tmp5 + (pp10 + pp11)) + p13));
    tmp3 = (p7 + tmp1) + p6;
    out1[176] = -((p4 + tmp3) - p13);
    out1[80] = -((p5 + tmp3) - p12);
    tmp1 = p2 + (p3 + tmp1);
    tmp2 = p12 + (tmp5 + p8);
    out1[112] = -(tmp1 - p12);
    tmp5 = p13 + p15;
    out1[144] = -(tmp1 - p13);
    out1[208] = -(p4 + (p6 + (p7 + tmp2)));
    tmp1 = tmp5 + p9;
    out0[16] = p1 + tmp1;
    out1[240] = -(p0 + tmp2);
    out1[16] = -((tmp1 + p14) + p1);
    tmp3 = p5 + (tmp1 + p7);
    out0[48] = tmp3;
    out1[48] = -(p6 + (p14 + tmp3));
    out0[80] = (p7 + (p11 + tmp5)) + p5;
    tmp1 = p15 + p11;
    out0[176] = p7 + tmp1;
    tmp1 = p3 + tmp1;
    out0[144] = tmp1;
    out0[112] = p13 + tmp1;
    out0[208] = p15 + p7;
    out0[240] = p15;
    out1[0] = -out0[0];
    out0[256] = 0;
}
#endif
