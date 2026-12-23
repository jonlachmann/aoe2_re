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

// 0x5F1F20 — DCT-32 of the subband samples into the two V buffers at the
// ring offset. This is maplay's SynthesisFilter::compute_new_v (Lee fast DCT:
// p/pp butterflies with cos1_32.., then the odd half with cos1_64..; V[16]=0,
// other V[32] = -V[0]) writing new_v straight into out0/out1[16*k]. A
// maplay-shaped rewrite matched on random inputs but VC5 never finished
// compiling it (the odd-half output chains; even half + odd butterflies alone
// compile in 1 s), and its odd outputs associate differently from the
// original's (p15+p11 shared by new_v[9]/[11]), so the body stays generated.
// Generated: out0 = current buffer + bo, out1 = the other buffer + bo.
// Constants (cos1_32.. cos1_4, then cos1_64..cos31_64) follow maplay's compute_new_v order; one statement per
// store, stack spills as t<slot>_<version> temps (Scripts/x87_to_c.py).
// WIP: 1531 instructions differ (was 1683; permute: moved tm_* declarations before assignments (candidate 999 compile-fail had assignments before declarations), paren removes tm10/tm7c sums, paren adds out1[224]/out1[112] kept for gain, pad1 kept for gain, comm swap restored; cleaned tmp1 (removal 1532->1531)). Left: register/scheduling differences.
// logic-check 2026-12-17: +0xc0/+0x140/+0x1c0/+0x240/+0x2c0/+0x340/+0x3c0
// field flags are false positives from the original-size cutoff: the same
// stores appear in ours at 0xdad..0xe68, past the original 3423-byte cutoff
// (0xd5f) because our body is longer.
// WIP: 1474 instructions differ (was 1531; permute: paren additions in[3]/in[22]/negative outputs/expressions kept for gain; cleaned neutral pad2, tmp1, comm swap out1[48]). Left: register/scheduling differences.
// 2026-12-22 wave 8 (1474 -> 1311): pad1 removed (no change), then the same greedy pass (4 rounds,
// mostly swaps/moves of independent temps); bit-exact on random inputs, same constants.
// 2026-12-23 wave 12: VC5 SP3 is the compiler; this RTM-tuned body is 1536 under it (1311 under RTM).
WIP_FUNC(0x5F1F20)
void __cdecl XaDct64_5F1F20(XaSynth* s)
{
    float* out0 = (float*)s->f8 + s->f18;
    float* out1 = (float*)(s->f8 == s->f0 ? s->f4 : s->f0) + s->f18;
    float* in = s->a_c;
    float tm68_1, tm4c_1, tm58_1, tm54_1, tm6c_1, tm5c_1, tm78_1, tmc_1,
        tm64_1, tm10_1, tm70_1, tm74_1, tm7c_1, tm60_1, tm50_1, tm14_1,
        tm18_1, tm48_1, tm44_1, tm3c_1, tm40_1, tm34_1, tm38_1, tm1c_1,
        tm20_1, tm28_1, tm2c_1, tm30_1, tm8_1, tm4_1, tm50_2, tm68_2,
        tm24_1, tm4c_2, tm58_2, tm54_2, tm6c_2, tm5c_2, tm78_2, tm64_2,
        tm10_2, tm70_2, tm74_2, tm7c_2, tm60_2, tm50_3, tm14_2, tm18_2,
        tm48_2, tm44_2, tm3c_2, tm40_2, tm34_2, tm38_2, tm1c_2, tm20_2,
        tm28_2, tm64_3, tm2c_2, tm30_2, tm70_3, tm74_3, tm50_4, tm58_3,
        tm6c_3, tm78_3, tm7c_3, tm4c_3, tm4c_4, tm4c_5, tm4c_6, tm68_3,
        tm24_2, tm4c_7, tm54_3, tm6c_4, tm5c_3, tm78_4, tmc_2, tm64_4,
        tm10_3, tm70_4, tm74_4, tm7c_4, tm60_3, tm14_3, tm18_3, tm48_3,
        tm44_3, tm3c_3, tm40_3, tm34_3, tm38_3, tm1c_3, tm20_3, tm28_3,
        tm2c_3, tm30_3, tm8_2, tm4_2, tm50_5, tm68_4, tm24_3, tm4c_8,
        tm58_4, tm54_4, tm6c_5, tm5c_4, tm78_5, tmc_3, tm64_5, tm70_5,
        tm74_5, tm7c_5, tm60_4, tm50_6, tm14_4, tm18_4, tm48_4, tm44_4,
        tm3c_4, tm40_4, tm34_4, tm38_4, tm1c_4, tm20_4, tm28_4, tm2c_4,
        tm30_4, tm8_3, tm4_3, tm50_7, tm24_4, tm4c_9, tm58_5, tm54_5,
        tm6c_6, tm5c_5, tm78_6, tm64_6, tm70_6, tm74_6, tm50_8, tm7c_6,
        tm68_5, tm60_5, tm4_4, tm68_6, tm68_7, tm68_8, tm4_5, tm8_4,
        tm68_9, tm68_10;
    tm58_1 = ((in[3]) + in[28]);
    tm68_1 = (in[31] + in[0]);
    tm4c_1 = (in[2] + in[29]);
    tm54_1 = (in[4] + in[27]);
    tm6c_1 = (in[5] + in[26]);
    tm5c_1 = (in[6] + in[25]);
    tmc_1 = (in[8] + in[23]);
    tm78_1 = in[7] + in[24];
    tm64_1 = (in[9] + in[22]);
    tm74_1 = (in[12] + in[19]);
    tm10_1 = in[10] + in[21];
    tm70_1 = ((in[11]) + in[20]);
    tm60_1 = (in[14] + in[17]);
    tm7c_1 = (in[13] + in[18]);
    tm50_1 = (in[15] + in[16]);
    tm14_1 = (tm50_1 + tm68_1);
    tm18_1 = (tm60_1 + (in[1] + in[30]));
    tm48_1 = (tm7c_1 + tm4c_1);
    tm44_1 = (tm74_1 + tm58_1);
    tm3c_1 = (tm70_1 + tm54_1);
    tm40_1 = (tm10_1 + tm6c_1);
    tm34_1 = tm64_1 + tm5c_1;
    tm38_1 = tmc_1 + tm78_1;
    tm1c_1 = ((tm68_1 - tm50_1) * 0.5024193f);
    tm20_1 = (((in[1] + in[30]) - tm60_1) * 0.5224986f);
    tm28_1 = ((tm4c_1 - tm7c_1) * 0.56694406f);
    tm2c_1 = ((tm58_1 - tm74_1) * 0.6468218f);
    tm30_1 = ((tm54_1 - tm70_1) * 0.7881546f);
    tm4_1 = ((tm5c_1 - tm64_1) * 1.7224472f);
    tm8_1 = ((tm6c_1 - tm10_1) * 1.0606776f);
    tm50_2 = ((tm78_1 - tmc_1) * 5.1011486f);
    tm68_2 = (tm38_1 + tm14_1);
    tm24_1 = (tm34_1 + tm18_1);
    tm4c_2 = (tm40_1 + tm48_1);
    tm58_2 = (tm3c_1 + tm44_1);
    tm54_2 = ((tm14_1 - tm38_1) * 0.5097956f);
    tm6c_2 = ((tm18_1 - tm34_1) * 0.6013449f);
    tm5c_2 = ((tm48_1 - tm40_1) * 0.8999762f);
    tm78_2 = ((tm44_1 - tm3c_1) * 2.5629156f);
    tm64_2 = (tm4_1 + tm20_1);
    tm10_2 = (tm8_1 + tm28_1);
    tm70_2 = (tm30_1 + tm2c_1);
    tm74_2 = ((tm1c_1 - tm50_2) * 0.5097956f);
    tm7c_2 = ((tm20_1 - tm4_1) * 0.6013449f);
    tm60_2 = ((tm28_1 - tm8_1) * 0.8999762f);
    tm50_3 = ((tm2c_1 - tm30_1) * 2.5629156f);
    tm14_2 = (tm58_2 + tm68_2);
    tm18_2 = (tm4c_2 + tm24_1);
    tm48_2 = ((tm68_2 - tm58_2) * 0.5411961f);
    tm44_2 = ((tm24_1 - tm4c_2) * 1.306563f);
    tm34_2 = ((tm54_2 - tm78_2) * 0.5411961f);
    tm3c_2 = (tm78_2 + tm54_2);
    tm38_2 = ((tm6c_2 - tm5c_2) * 1.306563f);
    tm40_2 = tm5c_2 + tm6c_2;
    tm1c_2 = (tm70_2 + (tm50_2 + tm1c_1));
    tm20_2 = (tm10_2 + tm64_2);
    tm28_2 = (((tm50_2 + tm1c_1) - tm70_2) * 0.5411961f);
    tm64_3 = ((tm1c_2 - tm20_2) * 0.70710677f);
    tm2c_2 = ((tm64_2 - tm10_2) * 1.306563f);
    tm30_2 = (tm50_3 + tm74_2);
    tm70_3 = ((tm28_2 - tm2c_2) * 0.70710677f);
    tm74_3 = ((tm60_2 + tm7c_2) + tm30_2);
    tm50_4 = ((tm7c_2 - tm60_2) * 1.306563f);
    tm58_3 = ((tm48_2 - tm44_2) * 0.70710677f);
    tm6c_3 = ((tm3c_2 - tm40_2) * 0.70710677f);
    tm78_3 = ((tm34_2 - tm38_2) * 0.70710677f);
    tm7c_3 = ((tm30_2 - (tm60_2 + tm7c_2)) * 0.70710677f);
    tm4c_3 = ((tm38_2 + tm34_2) + tm78_3);
    tm4c_4 = (((((tm74_2 - tm50_3) * 0.5411961f) - tm50_4) * 0.70710677f) + tm70_3);
    out1[64] = -(tm4c_3 + tm6c_3);
    out1[192] = -((tm40_2 + tm3c_2) + tm4c_3);
    out0[160] = tm4c_4;
    out0[96] = (tm4c_4 + tm7c_3);
    tm4c_5 = ((tm50_4 + ((tm74_2 - tm50_3) * 0.5411961f)) + ((((tm74_2 - tm50_3) * 0.5411961f) - tm50_4) * 0.70710677f));
    tm4c_6 = (((tm2c_2 + tm28_2) + tm4c_5) + tm70_3);
    out1[224] = (-(((tm20_2 + tm1c_2) + tm4c_5) + tm74_3));
    out1[32] = -((tm4c_5 + tm7c_3) + tm64_3);
    out0[32] = ((((((tm74_2 - tm50_3) * 0.5411961f) - tm50_4) * 0.70710677f) + tm7c_3) + tm64_3);
    out1[96] = -(tm4c_6 + tm7c_3);
    out1[160] = -(tm4c_6 + tm74_3);
    out0[64] = (tm78_3 + tm6c_3);
    out1[256] = -(tm18_2 + tm14_2);
    out0[0] = ((tm14_2 - tm18_2) * 0.70710677f);
    out0[192] = tm78_3;
    out0[224] = ((((tm74_2 - tm50_3) * 0.5411961f) - tm50_4) * 0.70710677f);
    out0[128] = tm58_3;
    tm68_3 = ((in[0] - in[31]) * 0.500603f);
    out1[128] = -((tm44_2 + tm48_2) + tm58_3);
    tm24_2 = ((in[1] - in[30]) * 0.50547093f);
    tm4c_7 = ((in[2] - in[29]) * 0.5154473f);
    tm54_3 = ((in[4] - in[27]) * 0.5531039f);
    tm6c_4 = ((in[5] - in[26]) * 0.582935f);
    tm5c_3 = ((in[6] - in[25]) * 0.6225041f);
    tm78_4 = ((in[7] - in[24]) * 0.6748083f);
    tm64_4 = ((in[9] - (in[22])) * 0.8393496f);
    tmc_2 = ((in[8] - in[23]) * 0.7445363f);
    tm10_3 = ((in[10] - in[21]) * 0.9725682f);
    tm70_4 = ((in[11] - in[20]) * 1.1694399f);
    tm74_4 = ((in[12] - in[19]) * 1.4841646f);
    tm7c_4 = ((in[13] - in[18]) * 2.057781f);
    tm60_3 = ((in[14] - in[17]) * 3.4076085f);
    tm14_3 = ((in[15] - in[16]) * 10.190008f) + tm68_3;
    tm18_3 = (tm60_3 + tm24_2);
    tm48_3 = (tm7c_4 + tm4c_7);
    tm44_3 = (tm74_4 + (((in[3]) - in[28]) * 0.5310426f));
    tm3c_3 = (tm70_4 + tm54_3);
    tm34_3 = (tm64_4 + tm5c_3);
    tm40_3 = (tm10_3 + tm6c_4);
    tm38_3 = (tmc_2 + tm78_4);
    tm1c_3 = ((tm68_3 - ((in[15] - in[16]) * 10.190008f)) * 0.5024193f);
    tm2c_3 = ((((in[3] - in[28]) * 0.5310426f) - tm74_4) * 0.6468218f);
    tm20_3 = ((tm24_2 - tm60_3) * 0.5224986f);
    tm28_3 = ((tm4c_7 - tm7c_4) * 0.56694406f);
    tm30_3 = ((tm54_3 - tm70_4) * 0.7881546f);
    tm8_2 = ((tm6c_4 - tm10_3) * 1.0606776f);
    tm4_2 = ((tm5c_3 - tm64_4) * 1.7224472f);
    tm50_5 = ((tm78_4 - tmc_2) * 5.1011486f);
    tm4c_8 = (tm40_3 + tm48_3);
    tm68_4 = (tm38_3 + tm14_3);
    tm24_3 = (tm34_3 + tm18_3);
    tm58_4 = (tm3c_3 + tm44_3);
    tm6c_5 = ((tm18_3 - tm34_3) * 0.6013449f);
    tm54_4 = ((tm14_3 - tm38_3) * 0.5097956f);
    tm5c_4 = ((tm48_3 - tm40_3) * 0.8999762f);
    tm78_5 = ((tm44_3 - tm3c_3) * 2.5629156f);
    tmc_3 = (tm50_5 + tm1c_3);
    tm64_5 = (tm4_2 + tm20_3);
    tm70_5 = (tm30_3 + tm2c_3);
    tm74_5 = ((tm1c_3 - tm50_5) * 0.5097956f);
    tm7c_5 = ((tm20_3 - tm4_2) * 0.6013449f);
    tm60_4 = ((tm28_3 - tm8_2) * 0.8999762f);
    tm50_6 = ((tm2c_3 - tm30_3) * 2.5629156f);
    tm18_4 = (tm4c_8 + tm24_3);
    tm14_4 = (tm58_4 + tm68_4);
    tm48_4 = ((tm68_4 - tm58_4) * 0.5411961f);
    tm44_4 = ((tm24_3 - tm4c_8) * 1.306563f);
    tm40_4 = (tm5c_4 + tm6c_5);
    tm3c_4 = (tm78_5 + tm54_4);
    tm34_4 = ((tm54_4 - tm78_5) * 0.5411961f);
    tm38_4 = ((tm6c_5 - tm5c_4) * 1.306563f);
    tm1c_4 = (tm70_5 + tmc_3);
    tm28_4 = ((tmc_3 - tm70_5) * 0.5411961f);
    tm20_4 = ((tm8_2 + tm28_3) + tm64_5);
    tm2c_4 = ((tm64_5 - (tm8_2 + tm28_3)) * 1.306563f);
    tm8_3 = (tm60_4 + tm7c_5);
    tm30_4 = (tm50_6 + tm74_5);
    tm4_3 = ((tm74_5 - tm50_6) * 0.5411961f);
    tm24_4 = ((tm14_4 - tm18_4) * 0.70710677f);
    tm50_7 = ((tm7c_5 - tm60_4) * 1.306563f);
    tm4c_9 = (tm44_4 + tm48_4);
    tm58_5 = ((tm48_4 - tm44_4) * 0.70710677f);
    tm54_5 = (tm40_4 + tm3c_4);
    tm6c_6 = ((tm3c_4 - tm40_4) * 0.70710677f);
    tm5c_5 = (tm38_4 + tm34_4);
    tm78_6 = ((tm34_4 - tm38_4) * 0.70710677f);
    tm64_6 = ((tm1c_4 - tm20_4) * 0.70710677f);
    tm70_6 = ((tm28_4 - tm2c_4) * 0.70710677f);
    tm74_6 = (tm8_3 + tm30_4);
    tm50_8 = ((tm4_3 - tm50_7) * 0.70710677f);
    tm7c_6 = ((tm30_4 - tm8_3) * 0.70710677f);
    tm68_5 = (tm50_8 + tm7c_6);
    tm60_5 = (tm50_7 + tm4_3);
    tm68_6 = (tm68_5 + tm64_6);
    tm4_4 = (tm68_5 + tm64_6);
    tm68_7 = ((tm68_6 + tm78_6) + tm6c_6);
    tm68_8 = ((((tm2c_4 + tm28_4) + (tm50_8 + tm60_5)) + tm7c_6 + tm74_6) + tm70_6);
    out0[16] = (tm4_4 + tm24_4);
    out0[80] = (((tm68_5 + tm70_6) + tm78_6) + tm6c_6);
    tm4_5 = ((tm68_8 + tm78_6) + tm5c_5);
    tm8_4 = (tm68_8 + tm58_5) + tm4c_9;
    out1[16] = -((tm68_6 + tm60_5) + tm24_4);
    out0[48] = tm68_7;
    out1[48] = -((tm68_7 + tm60_5) + tm5c_5);
    out1[112] = (-(tm8_4 - tm74_6));
    out1[176] = (-((tm4_5 + tm54_5) - tm7c_6));
    tm68_9 = (tm50_8 + tm70_6);
    out1[80] = -((tm4_5 + tm6c_6) - tm74_6);
    out1[144] = -(tm8_4 - tm7c_6);
    tm68_10 = (tm68_9 + tm58_5);
    out1[240] = -((tm18_4 + tm14_4) + (((tm50_8 + tm60_5) + (tm20_4 + tm1c_4)) + tm74_6));
    out1[208] = (-((((((tm50_8 + tm60_5) + (tm20_4 + tm1c_4)) + tm74_6) + tm78_6) + tm5c_5) + tm54_5));
    out0[176] = (tm68_9 + tm78_6);
    out0[144] = tm68_10;
    out0[112] = (tm68_10 + tm7c_6);
    out0[256] = 0;
    out0[208] = (tm50_8 + tm78_6);
    out0[240] = tm50_8;
    out1[0] = -out0[0];
}
#endif
