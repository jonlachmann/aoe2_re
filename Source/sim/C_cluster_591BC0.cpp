#include "C_cluster_591BC0.hpp"

extern "C" void* __cdecl calloc_5F8FF0(unsigned int n, unsigned int size);

// 0x591BC0 — load constructor body: clear, then read from fd (0x592AF0)
// when it is valid.
MATCH_FUNC(0x591BC0)
C_cluster_591BC0::C_cluster_591BC0(int fd, int a2)
{
    r0_04 = 0;
    r1_0c = 0;
    r2_14 = 0;
    r3_1c = 0;
    n_00 = 0;
    n_08 = 0;
    n_10 = 0;
    n_18 = 0;
    f_24 = -1;
    f_28 = 0;
    f_20 = a2;
    if (fd >= 0)
        Load_592AF0(fd);
}

// 0x591C10 — copy constructor body: clear, then deep-copy src's four record
// arrays and every per-record int list (calloc + memcpy each).
MATCH_FUNC(0x591C10)
C_cluster_591BC0* C_cluster_591BC0::Copy_591C10(C_cluster_591BC0* src, int a2)
{
    int i;
    r0_04 = 0;
    r1_0c = 0;
    r2_14 = 0;
    r3_1c = 0;
    n_00 = 0;
    n_08 = 0;
    n_10 = 0;
    n_18 = 0;
    f_24 = -1;
    f_28 = 0;
    f_20 = a2;
    if (src) {
        n_00 = src->n_00;
        n_08 = src->n_08;
        n_10 = src->n_10;
        n_18 = src->n_18;
        f_24 = src->f_24;
        f_28 = src->f_28;
        r0_04 = (T591BC0Rec0*)calloc_5F8FF0(n_00, 0x90);
        r1_0c = (T591BC0Rec1*)calloc_5F8FF0(n_08, 0x88);
        r2_14 = (T591BC0Rec2*)calloc_5F8FF0(n_10, 0x7c);
        r3_1c = (T591BC0Rec3*)calloc_5F8FF0(n_18, 0x84);
        memcpy(r0_04, src->r0_04, n_00 * sizeof(T591BC0Rec0));
        for (i = 0; i < n_00; i++) {
            if (r0_04[i].n_0c > 0) {
                r0_04[i].p_10 = (int*)calloc_5F8FF0(r0_04[i].n_0c, 4);
                memcpy(r0_04[i].p_10, src->r0_04[i].p_10, r0_04[i].n_0c * 4);
            }
            if (r0_04[i].n_14 > 0) {
                r0_04[i].p_18 = (int*)calloc_5F8FF0(r0_04[i].n_14, 4);
                memcpy(r0_04[i].p_18, src->r0_04[i].p_18, r0_04[i].n_14 * 4);
            }
            if (r0_04[i].n_1c > 0) {
                r0_04[i].p_20 = (int*)calloc_5F8FF0(r0_04[i].n_1c, 4);
                memcpy(r0_04[i].p_20, src->r0_04[i].p_20, r0_04[i].n_1c * 4);
            }
        }
        memcpy(r1_0c, src->r1_0c, n_08 * sizeof(T591BC0Rec1));
        for (i = 0; i < n_08; i++) {
            if (r1_0c[i].n_10 > 0) {
                r1_0c[i].p_14 = (int*)calloc_5F8FF0(r1_0c[i].n_10, 4);
                memcpy(r1_0c[i].p_14, src->r1_0c[i].p_14, r1_0c[i].n_10 * 4);
            }
            if (r1_0c[i].n_18 > 0) {
                r1_0c[i].p_1c = (int*)calloc_5F8FF0(r1_0c[i].n_18, 4);
                memcpy(r1_0c[i].p_1c, src->r1_0c[i].p_1c, r1_0c[i].n_18 * 4);
            }
            if (r1_0c[i].n_20 > 0) {
                r1_0c[i].p_24 = (int*)calloc_5F8FF0(r1_0c[i].n_20, 4);
                memcpy(r1_0c[i].p_24, src->r1_0c[i].p_24, r1_0c[i].n_20 * 4);
            }
        }
        memcpy(r2_14, src->r2_14, n_10 * sizeof(T591BC0Rec2));
        for (i = 0; i < n_10; i++) {
            if (r2_14[i].n_18 > 0) {
                r2_14[i].p_1c = (int*)calloc_5F8FF0(r2_14[i].n_18, 4);
                memcpy(r2_14[i].p_1c, src->r2_14[i].p_1c, r2_14[i].n_18 * 4);
            }
        }
        memcpy(r3_1c, src->r3_1c, n_18 * sizeof(T591BC0Rec3));
        for (i = 0; i < n_18; i++) {
            if (r3_1c[i].n_10 > 0) {
                r3_1c[i].p_14 = (int*)calloc_5F8FF0(r3_1c[i].n_10, 4);
                memcpy(r3_1c[i].p_14, src->r3_1c[i].p_14, r3_1c[i].n_10 * 4);
            }
            if (r3_1c[i].n_18 > 0) {
                r3_1c[i].p_1c = (int*)calloc_5F8FF0(r3_1c[i].n_18, 4);
                memcpy(r3_1c[i].p_1c, src->r3_1c[i].p_1c, r3_1c[i].n_18 * 4);
            }
            if (r3_1c[i].n_20 > 0) {
                r3_1c[i].p_24 = (int*)calloc_5F8FF0(r3_1c[i].n_20, 4);
                memcpy(r3_1c[i].p_24, src->r3_1c[i].p_24, r3_1c[i].n_20 * 4);
            }
        }
    }
    return this;
}
