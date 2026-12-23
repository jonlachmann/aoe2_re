// xaudio_imdct — XAudio's Layer III state (bit reservoir, hybrid buffers) and its IMDCTs (dct36, dct12). Prebuilt third-party
// lib built with VC5 SP3 (see xaudio.cpp); match.py compiles this directory with refs/vc5sp3.
//
// 0x5F0CB0-0x5F1D20 in address order, presumably one original object file: inferred from the contiguous range and from
// the match, not proven. VC5 orders the operands of a + b by symbol number, so what the file declares and compiles above
// an IMDCT decides its operand order: measure the whole file after an edit.
// The IMDCTs are mpg123's (dct36, dct12); the constant pool order of the original (0x62EC34..) is the order in which that
// source first uses each literal. The DCT-32 (0x5F1F20) is with the synthesis filter in xaudio_dsp.cpp.
#include "Function.hpp"

struct XiHybrid {
    float a[32][18];              // +0x0000 dequantised input per subband
    float b[18][32];              // +0x0900 output (time x subband)
    float c[32][18];              // +0x1200 overlap for the next granule
};
extern float* g_xa_imdct_windows_637cc8[4];        // IMDCT windows per block type (even subbands)
extern float* g_xa_imdct_windows_odd_637cd8[4];        // the same with odd-sample signs flipped

// Synthesis filter state (XaSynth in xaudio_dsp.cpp, 0x24 bytes): two 0x440-byte V buffers.
struct XaBitRes {
    int* a_0;                     // +0x00
    int* b_4;                     // +0x04
    int* cur_8;                   // +0x08
    float* fc;                    // +0x0C
    float* f10;                   // +0x10
    int f14;                      // +0x14
    int f18;                      // +0x18
    short* f1c;                   // +0x1C
    int f20;                      // +0x20
};

extern void* __cdecl sub_5F8F80(int size);
extern void __cdecl sub_5F90B0(void* p);

#define MUL(k, x) ((k) * (x))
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

struct XaMemBuf {                 // memory input, as in xaudio.cpp
    unsigned pos_0;               // +0x00
    unsigned size_4;              // +0x04
};
struct XaMemIn {
    void* f0;                     // +0x00
    void* f4;                     // +0x04
    int type_8;                   // +0x08
    XaMemBuf* p_c;                // +0x0C
};

MATCH_FUNC(0x5F0CB0)
bool Check_5F0CB0(XaMemIn* o)
{
    return o->type_8 == 0;
}

MATCH_FUNC(0x5F0CC0)
int Get_5F0CC0(XaMemIn* obj)
{
    if (obj->type_8 != 0)
        return 0;
    return obj->p_c->size_4;
}

// Under VC6 (matches under VC5): only the store's SIB order differs ([edx+eax-4] original vs ours [eax+edx-4]); tried a[i], *(i+a), byte-offset loops, do-while, cached pointer.
MATCH_FUNC(0x5F0CE0)
void __cdecl XaBitResClear_5F0CE0(XaBitRes* r)
{
    int i;
    if (r->a_0 != 0)
        for (i = 0; i < 0x110; i++)
            i[r->a_0] = 0;
    if (r->b_4 != 0)
        for (i = 0; i < 0x110; i++)
            i[r->b_4] = 0;
    r->f18 = 0;
    r->cur_8 = r->a_0;
}

MATCH_FUNC(0x5F0D30)
void __cdecl XaHybridClear_5F0D30(XiHybrid* h)
{
    for (int i = 0; i < 32; i++)
        for (int j = 0; j < 18; j++) {
            h->a[i][j] = 0;
            h->b[j][i] = 0;
            h->c[i][j] = 0;
        }
}

// Under VC6 (matches under VC5): the original pops after each of the two failure-path frees (add esp,4 twice); VC6 merges them into add esp,8.
MATCH_FUNC(0x5F0D70)
XaBitRes* __cdecl XaBitResNew_5F0D70()
{
    XaBitRes* r = (XaBitRes*)sub_5F8F80(sizeof(XaBitRes));
    if (r == 0)
        return 0;
    r->fc = 0;
    r->a_0 = (int*)sub_5F8F80(0x440);
    if (r->a_0 == 0) {
        sub_5F90B0(r);
        return 0;
    }
    r->b_4 = (int*)sub_5F8F80(0x440);
    if (r->b_4 == 0) {
        sub_5F90B0(r->a_0);
        sub_5F90B0(r);
        return 0;
    }
    r->f10 = 0;
    XaBitResClear_5F0CE0(r);
    return r;
}

MATCH_FUNC(0x5F0DF0)
void __cdecl XaBitResFree_5F0DF0(XaBitRes* r)
{
    if (r->a_0 != 0)
        sub_5F90B0(r->a_0);
    if (r->b_4 != 0)
        sub_5F90B0(r->b_4);
    sub_5F90B0(r);
}

// 0x5F0E20 — 36-point IMDCT of one long block, windowed and overlap-added in place: in-place pre-adds, two 9-point halves
// (even inputs into tmp0..8, odd ones into tmp9..17) written alike, then the 18 butterflies. The parentheses in the MUL
// arguments (and their absence in t4 of the first half) fix VC5's x87 schedule: each pair is a node in its scheduler.
MATCH_FUNC(0x5F0E20)
void __cdecl XaDct36_5F0E20(XiHybrid* h, int sb, int type)
{
    float* in = h->a[sb];
    float tmp0, tmp1, tmp2, tmp3, tmp4, tmp5, tmp6, tmp7, tmp8,
        tmp9, tmp10, tmp11, tmp12, tmp13, tmp14, tmp15, tmp16, tmp17;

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
        t1 = MUL(0.5f, in[12]);
        t2 = MUL(0.5f, (in[8] + in[16] - in[4]));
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
        t4 = MUL(-0.34202015f, in[10] - in[14]);
        t7 = MUL(0.8660254f, in[6]);
        t1 = t2 + t4 + t7;
        tmp0 = t0 + t1;
        tmp8 = t0 - t1;
        t1 = MUL(-0.64278764f, (in[2] + in[14]));
        t2 += t1 - t7;
        tmp3 = t3 + t2;
        t0 = MUL(0.8660254f, (in[10] + in[14] - in[2]));
        tmp5 = t3 - t2;
        t4 -= t1 + t7;
        tmp1 = t5 - t0;
        tmp7 = t5 + t0;
        tmp2 = t6 + t4;
        tmp6 = t6 - t4;
    }
    {
        float t0, t1, t2, t3, t4, t5, t6, t7;
        t1 = MUL(0.5f, in[13]);
        t2 = MUL(0.5f, (in[9] + in[17] - in[5]));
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
        tmp17 = MUL(0.5019099f, (t0 + t1));
        tmp9 = MUL(5.7368565f, (t0 - t1));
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
    {
        float* ot = h->c[sb];
        float* ts = &h->b[0][sb];
        float* w = (sb & 1) ? g_xa_imdct_windows_odd_637cd8[type] : g_xa_imdct_windows_637cc8[type];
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
// The parentheses fix VC5's schedule: each one is a node in its x87 scheduler.
#define DCT12(k, HI, LO) \
    { \
        float tmp0, tmp1, tmp2; \
        in0 = in[0 + (k)]; \
        in1 = in[3 + (k)] + in[0 + (k)]; \
        in2 = in[6 + (k)] + in[3 + (k)]; \
        in3 = in[9 + (k)] + in[6 + (k)]; \
        in4 = in[12 + (k)] + in[9 + (k)]; \
        in5 = in[15 + (k)] + in[12 + (k)]; \
        in5 += in3; \
        in3 += in1; \
        tmp1 = (in0 - in4); \
        in2 = (0.8660254f * in2); \
        in3 = (0.8660254f * in3); \
        tmp2 = (0.70710677f * ((in1 - in5))); \
        tmp0 = tmp1 + tmp2; \
        HI(10, tmp0) \
        tmp1 -= tmp2; \
        HI(7, tmp0) \
        LO(1, tmp1) \
        in0 = in0 + (0.5f * in4); \
        LO(4, tmp1) \
        in1 += (0.5f * in5); \
        in4 = (in0 + in2); \
        in0 = (in0 - in2); \
        in5 = (0.5176381f * (in1 + in3)); \
        in1 = 1.9318516f * ((in1 - in3)); \
        in3 = in4 + in5; \
        in4 -= in5; \
        in2 = in0 + in1; \
        in0 -= in1; \
        HI(11, in2) \
        HI(6, in2) \
        HI(8, in3) \
        HI(9, in3) \
        LO(0, in0) \
        LO(5, in0) \
        LO(2, in4) \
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
// like the original. Windows 1 and 2 share one set of in0..in5 (stack slots); ts is read first (argument slot order).
MATCH_FUNC(0x5F16A0)
void __cdecl XaDct12_5F16A0(XiHybrid* h, int sb)
{
    float* ts = &h->b[0][sb];
    float* in = h->a[sb];
    float* out1 = h->c[sb];
    float* wi = (sb & 1) ? g_xa_imdct_windows_odd_637cd8[2] : g_xa_imdct_windows_637cc8[2];
    ts[0 * 32] = out1[0];
    ts[1 * 32] = out1[1];
    ts[2 * 32] = out1[2];
    ts[3 * 32] = out1[3];
    ts[4 * 32] = out1[4];
    ts[5 * 32] = out1[5];
    {
        float in0, in1, in2, in3, in4, in5;
        DCT12(0, W0_OUT, W0_OUT)
    }
    {
        float in0, in1, in2, in3, in4, in5;
        DCT12(1, W1_HI, W1_LO)
        out1[12] = out1[13] = out1[14] = out1[15] = out1[16] = out1[17] = 0;
        DCT12(2, W2_HI, W2_LO)
    }
}

// 0x5F1D20 — hybrid filter for an all-zero subband: output the overlap
// from the previous granule and clear it.
MATCH_FUNC(0x5F1D20)
void __cdecl XaHybridZero_5F1D20(XiHybrid* h, int sb)
{
    h->b[0][sb] = h->c[sb][0];
    h->c[sb][0] = 0;
    h->b[1][sb] = h->c[sb][1];
    h->c[sb][1] = 0;
    h->b[2][sb] = h->c[sb][2];
    h->c[sb][2] = 0;
    h->b[3][sb] = h->c[sb][3];
    h->c[sb][3] = 0;
    h->b[4][sb] = h->c[sb][4];
    h->c[sb][4] = 0;
    h->b[5][sb] = h->c[sb][5];
    h->c[sb][5] = 0;
    h->b[6][sb] = h->c[sb][6];
    h->c[sb][6] = 0;
    h->b[7][sb] = h->c[sb][7];
    h->c[sb][7] = 0;
    h->b[8][sb] = h->c[sb][8];
    h->c[sb][8] = 0;
    h->b[9][sb] = h->c[sb][9];
    h->c[sb][9] = 0;
    h->b[10][sb] = h->c[sb][10];
    h->c[sb][10] = 0;
    h->b[11][sb] = h->c[sb][11];
    h->c[sb][11] = 0;
    h->b[12][sb] = h->c[sb][12];
    h->c[sb][12] = 0;
    h->b[13][sb] = h->c[sb][13];
    h->c[sb][13] = 0;
    h->b[14][sb] = h->c[sb][14];
    h->c[sb][14] = 0;
    h->b[15][sb] = h->c[sb][15];
    h->c[sb][15] = 0;
    h->b[16][sb] = h->c[sb][16];
    h->c[sb][16] = 0;
    h->b[17][sb] = h->c[sb][17];
    h->c[sb][17] = 0;
}
