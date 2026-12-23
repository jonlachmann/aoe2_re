// xaudio_imdct — XAudio's Layer III IMDCTs (dct36, dct12). Prebuilt third-party lib built with VC5 SP3 (see xaudio.cpp);
// match.py compiles this directory with refs/vc5sp3.
//
// These bodies are compiler output (MSVC-style frames, dead argument slots
// reused as spill slots, pops scheduled into the x87 code), not hand-written
// asm. The structure is mpg123's (dct36 with NEW_DCT9, dct12 with
// DCT12_PART1/2): the constant pool order of the original (0x62EC34..) is the
// order in which that source first uses each literal. VC5 codegen of each body
// depends on the bodies above it in this TU, so measure the TU.
// The DCT-32 (0x5F1F20) is with the synthesis filter in xaudio_dsp.cpp.
#include "Function.hpp"

#ifndef MATCHED_NATIVE
struct XiHybrid {
    float a[32][18];              // +0x0000 dequantised input per subband
    float b[18][32];              // +0x0900 output (time x subband)
    float c[32][18];              // +0x1200 overlap for the next granule
};
extern float* g_xa_imdct_windows_637cc8[4];        // IMDCT windows per block type (even subbands)
extern float* g_xa_imdct_windows_odd_637cd8[4];        // the same with odd-sample signs flipped

// Constant times expression, rounded to float. Sums are parenthesised at the use; a plain subscript is not
// (`(in[12])` changes the whole x87 schedule).
#define MUL(k, x) ((float)((k) * x))
#define DCT36_OUT(v, m, lo, hi) \
    { \
        float d = tmp##v - tmp##m; \
        ts[32 * (lo)] = ot[lo] + ((d) * (w[lo])); \
        ts[32 * (hi)] = ot[hi] + ((d) * (w[hi])); \
        { \
            float s = tmp##m + tmp##v; \
            ot[lo] = ((s) * (w[18 + (lo)])); \
            ot[hi] = ((s) * (w[18 + (hi)])); \
        } \
    }

// 0x5F0E20 — 36-point IMDCT of one long block, windowed and overlap-added in place: in-place pre-adds, two 9-point
// halves into tmp0..17 (scalars, the original frame is 0x44), then the 18 butterflies. The overlap buffer is read
// (ts stores) before the new half is written.
// 2026-12-23 wave 12: clean rewrite for VC5 SP3 (644 under RTM -> 279 -> 184 under SP3). Every stored value has the
// same operation tree as the original (checked with a symbolic x87 run). Many small variants of this body make SP3's
// c2 loop forever, so compile changes with a timeout. Left: x87 scheduling. The original loads in[0] before the first
// pre-add and keeps it on the stack. 4,900 variants (statement order, operand order, casts, product style) stop at 184.
WIP_FUNC(0x5F0E20)
void __cdecl XaDct36_5F0E20(XiHybrid* h, int sb, int type)
{
    float tmp0, tmp1, tmp2, tmp3, tmp4, tmp5, tmp6, tmp7, tmp8,
        tmp9, tmp10, tmp11, tmp12, tmp13, tmp14, tmp15, tmp16, tmp17;

    {
        float* in = h->a[sb];
        in[17] += in[16];
        in[16] += in[15];
        in[15] += in[14];
        in[14] += in[13];
        in[13] += in[12];
        in[12] += in[11];
        in[11] += in[10];
        in[10] += in[9];
        in[9] += in[8];
        in[8] += in[7];
        in[7] += in[6];
        in[6] += in[5];
        in[5] += in[4];
        in[4] += in[3];
        in[3] += in[2];
        in[2] += in[1];
        in[1] += in[0];
        in[17] += in[15];
        in[15] += in[13];
        in[13] += in[11];
        in[11] += in[9];
        in[9] += in[7];
        in[7] += in[5];
        in[5] += in[3];
        in[3] += in[1];
        {
            float t0, t1, t2, t3, t4, t5, t6, t7;
            t2 = MUL(0.5f, (in[8] + in[16] - in[4]));
            t1 = MUL(0.5f, in[12]);
            t3 = in[0] + t1;
            t4 = in[0] - t1 - t1;
            t5 = t4 - t2;
            t0 = MUL(0.9396926f, (in[4] + in[8]));
            t1 = MUL(-0.17364818f, (in[8] - in[16]));
            tmp4 = t4 + t2 + t2;
            t2 = MUL(-0.76604444f, (in[4] + in[16]));
            t6 = t3 - t0 - t2;
            t0 += t3 + t1;
            t3 += t2 - t1;
            t2 = MUL(0.9848077f, (in[2] + in[10]));
            t4 = MUL(-0.34202015f, (in[10] - in[14]));
            t7 = MUL(0.8660254f, in[6]);
            t1 = t2 + t4 + t7;
            tmp0 = (float)(t0 + t1);
            tmp8 = (float)(t0 - t1);
            t1 = MUL(-0.64278764f, (in[2] + in[14]));
            t2 += t1 - t7;
            tmp3 = t3 + t2;
            tmp5 = t3 - t2;
            t0 = MUL(0.8660254f, (in[10] + in[14] - in[2]));
            t4 -= t1 + t7;
            tmp1 = t5 - t0;
            tmp7 = t5 + t0;
            tmp2 = t6 + t4;
            tmp6 = t6 - t4;
        }
        {
            float t0, t1, t2, t3, t4, t5, t6, t7;
            t2 = MUL(0.5f, (in[9] + in[17] - in[5]));
            t1 = MUL(0.5f, in[13]);
            t3 = in[1] + t1;
            t4 = in[1] - t1 - t1;
            t5 = t4 - t2;
            t0 = MUL(0.9396926f, (in[5] + in[9]));
            t1 = MUL(-0.17364818f, (in[9] - in[17]));
            tmp13 = MUL(0.70710677f, (t4 + t2 + t2));
            t2 = MUL(-0.76604444f, (in[5] + in[17]));
            t6 = t3 - t0 - t2;
            t0 += t3 + t1;
            t3 += t2 - t1;
            t2 = MUL(0.9848077f, (in[3] + in[11]));
            t4 = MUL(-0.34202015f, (in[11] - in[15]));
            t7 = MUL(0.8660254f, in[7]);
            t1 = t2 + t4 + t7;
            tmp17 = MUL(0.5019099f, ((float)(t0 + t1)));
            tmp9 = MUL(5.7368565f, (float)(t0 - t1));
            t1 = MUL(-0.64278764f, (in[3] + in[15]));
            t2 += t1 - t7;
            tmp14 = MUL(0.61038727f, (t3 + t2));
            tmp12 = MUL(0.8717234f, (t3 - t2));
            t0 = MUL(0.8660254f, (in[11] + in[15] - in[3]));
            t4 -= t1 + t7;
            tmp16 = MUL(0.5176381f, (t5 - t0));
            tmp10 = MUL(1.9318516f, (t5 + t0));
            tmp15 = MUL(0.55168897f, (t6 + t4));
            tmp11 = MUL(1.1831008f, (t6 - t4));
        }
    }
    {
        float* ot = h->c[sb];
        float* ts = &h->b[0][sb];
        float* w;
        w = (sb & 1) ? g_xa_imdct_windows_odd_637cd8[type]
            : g_xa_imdct_windows_637cc8[type];
        DCT36_OUT(0, 17, 8, 9)
        DCT36_OUT(1, 16, 7, 10)
        DCT36_OUT(2, 15, 6, 11)
        DCT36_OUT(3, 14, 5, 12)
        DCT36_OUT(4, 13, 4, 13)
        DCT36_OUT(5, 12, 3, 14)
        DCT36_OUT(6, 11, 2, 15)
        DCT36_OUT(7, 10, 1, 16)
        DCT36_OUT(8, 9, 0, 17)
    }
}

// One 6-point IMDCT of the short block's window k. HI/LO store window slot i (6..11 / 0..5) times value v.
#define DCT12(k, HI, LO) \
    { \
        float in0, in1, in2, in3, in4, in5; \
        float tmp0, tmp1, tmp2; \
        in0 = in[0 + (k)]; \
        in1 = in[3 + (k)] + in[0 + (k)]; \
        in2 = in[6 + (k)] + in[3 + (k)]; \
        in4 = in[12 + (k)] + in[9 + (k)]; \
        in3 = in[9 + (k)] + in[6 + (k)]; \
        in5 = (in[15 + (k)] + in[12 + (k)]); \
        in5 = in5 + in3; \
        in3 = in3 + in1; \
        tmp1 = (in0 - in4); \
        in2 = MUL(0.8660254f, in2); \
        in3 = MUL(0.8660254f, in3); \
        tmp2 = MUL(0.70710677f, (in1 - in5)); \
        tmp0 = tmp1 + tmp2; \
        HI(10, tmp0) \
        tmp1 = tmp1 - tmp2; \
        HI(7, tmp0) \
        LO(1, tmp1) \
        in0 = in0 + ((0.5f) * in4); \
        LO(4, tmp1) \
        in1 += (float)((0.5f) * in5); \
        in4 = in0 + in2; \
        in0 = (in0 - in2); \
        in5 = ((0.5176381f) * (in1 + in3)); \
        in1 = MUL(1.9318516f, (in1 - in3)); \
        in3 = in4 + in5; \
        in4 -= in5; \
        in2 = in0 + in1; \
        in0 = in0 - in1; \
        HI(11, in2) \
        HI(6, in2) \
        HI(8, in3) \
        LO(0, in0) \
        LO(5, in0) \
        LO(2, in4) \
        HI(9, in3) \
        LO(3, in4) \
    }
#define WIN(i, v) ((wi[i]) * (v))
#define W0_OUT(i, v) ts[((i) + 6) * 32] = out1[(i) + 6] + WIN(i, v);
#define W1_HI(i, v) out1[(i) - 6] = WIN(i, v);
#define W1_LO(i, v) ts[((i) + 12) * 32] += WIN(i, v);
#define W2_HI(i, v) out1[i] = WIN(i, v);
#define W2_LO(i, v) out1[i] += WIN(i, v);

// 0x5F16A0 — the three 6-point IMDCTs of a short block, windowed and overlap-added in place. in = h->a[sb] (stride 3
// per window), out1 = h->c[sb] is both the previous overlap and the new one, ts = column sb of h->b. The pointers must
// come from the struct fields: VC5 then knows ts/out1 stores can't touch in[] and keeps in0 = in[0] on the FPU stack
// like the original.
// 2026-12-23 wave 12: rewritten from the assembly with one macro for the three windows (488 under SP3 -> 135). Every
// stored value has the same operation tree as the original (symbolic x87 run, even and odd subband). Left: spill slots
// of in3/in4/tmp1 and the place of the last four stores; two searches from different starts both stop there.
WIP_FUNC(0x5F16A0)
void __cdecl XaDct12_5F16A0(XiHybrid* h, int sb)
{
    float* in = h->a[sb];
    float* out1 = h->c[sb];
    float* ts = &h->b[0][sb];
    float* wi = (sb & 1) ? g_xa_imdct_windows_odd_637cd8[2] : g_xa_imdct_windows_637cc8[2];
    ts[0 * 32] = out1[0];
    ts[1 * 32] = out1[1];
    ts[2 * 32] = out1[2];
    ts[3 * 32] = out1[3];
    ts[4 * 32] = out1[4];
    ts[5 * 32] = out1[5];
    DCT12(0, W0_OUT, W0_OUT)
    DCT12(1, W1_HI, W1_LO)
    out1[12] = out1[13] = out1[14] = out1[15] = out1[16] = out1[17] = 0;
    DCT12(2, W2_HI, W2_LO)
}

#endif
