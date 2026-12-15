#include "C_cluster_591BC0.hpp"
#include "C_cluster_5942E0.hpp"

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

extern void* __cdecl sub_5FCE01(char* name, char* mode);    // fopen
extern int __cdecl sub_5FCD00(void* f);                     // fclose
extern int __cdecl fscanf_5FE1FC(void* f, const char* fmt, ...);

// 0x592110 — text load: clear, then read the four record arrays and their
// id lists / requirement pairs from a whitespace-separated text file; every
// record read gets 2 at +4/+8. Then lays the tree out (0x594060).
MATCH_FUNC(0x592110)
C_cluster_591BC0* C_cluster_591BC0::LoadText_592110(char* name)
{
    void* f;
    int ok;
    int i;
    int k;
    r0_04 = 0;
    r1_0c = 0;
    r2_14 = 0;
    r3_1c = 0;
    n_00 = 0;
    n_08 = 0;
    n_10 = 0;
    n_18 = 0;
    f_28 = 0;
    f_20 = 0;
    ok = 1;
    f_24 = -1;
    f = sub_5FCE01(name, "r");
    if (f) {
        if (fscanf_5FE1FC(f, "%d %d %d %d", &n_00, &n_08, &n_10, &n_18) != -1) {
            r0_04 = (T591BC0Rec0*)calloc_5F8FF0(n_00, 0x90);
            r1_0c = (T591BC0Rec1*)calloc_5F8FF0(n_08, 0x88);
            r2_14 = (T591BC0Rec2*)calloc_5F8FF0(n_10, 0x7c);
            r3_1c = (T591BC0Rec3*)calloc_5F8FF0(n_18, 0x84);
            for (i = 0; i < n_00; i++) {
                if (fscanf_5FE1FC(f, "%d %d %d %d", &r0_04[i].f_00, &r0_04[i].n_0c,
                                  &r0_04[i].n_14, &r0_04[i].n_1c) == -1) {
                    ok = 0;
                    break;
                }
                if (r0_04[i].n_0c > 0) {
                    r0_04[i].p_10 = (int*)calloc_5F8FF0(r0_04[i].n_0c, 4);
                    for (k = 0; k < r0_04[i].n_0c; k++)
                        if (fscanf_5FE1FC(f, "%d", &r0_04[i].p_10[k]) == -1) {
                            ok = 0;
                            break;
                        }
                }
                if (!ok)
                    break;
                if (r0_04[i].n_14 > 0) {
                    r0_04[i].p_18 = (int*)calloc_5F8FF0(r0_04[i].n_14, 4);
                    for (k = 0; k < r0_04[i].n_14; k++)
                        if (fscanf_5FE1FC(f, "%d", &r0_04[i].p_18[k]) == -1) {
                            ok = 0;
                            break;
                        }
                }
                if (!ok)
                    break;
                if (r0_04[i].n_1c > 0) {
                    r0_04[i].p_20 = (int*)calloc_5F8FF0(r0_04[i].n_1c, 4);
                    for (k = 0; k < r0_04[i].n_1c; k++)
                        if (fscanf_5FE1FC(f, "%d", &r0_04[i].p_20[k]) == -1) {
                            ok = 0;
                            break;
                        }
                }
                if (!ok)
                    break;
                if (fscanf_5FE1FC(f, "%d", &r0_04[i].n_24) == -1) {
                    ok = 0;
                    break;
                }
                for (k = 0; k < r0_04[i].n_24; k++)
                    if (fscanf_5FE1FC(f, "%d %d", &r0_04[i].a_28[k], &r0_04[i].a_50[k]) == -1) {
                        ok = 0;
                        break;
                    }
                r0_04[i].i_04 = 2;
            }
            for (i = 0; i < n_08 && ok == 1; i++) {
                if (fscanf_5FE1FC(f, "%d %d %d %d %d", &r1_0c[i].f_00, &r1_0c[i].f_04,
                                  &r1_0c[i].n_10, &r1_0c[i].n_18, &r1_0c[i].n_20) == -1) {
                    ok = 0;
                    break;
                }
                if (r1_0c[i].n_10 > 0) {
                    r1_0c[i].p_14 = (int*)calloc_5F8FF0(r1_0c[i].n_10, 4);
                    for (k = 0; k < r1_0c[i].n_10; k++)
                        if (fscanf_5FE1FC(f, "%d", &r1_0c[i].p_14[k]) == -1) {
                            ok = 0;
                            break;
                        }
                }
                if (!ok)
                    break;
                if (r1_0c[i].n_18 > 0) {
                    r1_0c[i].p_1c = (int*)calloc_5F8FF0(r1_0c[i].n_18, 4);
                    for (k = 0; k < r1_0c[i].n_18; k++)
                        if (fscanf_5FE1FC(f, "%d", &r1_0c[i].p_1c[k]) == -1) {
                            ok = 0;
                            break;
                        }
                }
                if (!ok)
                    break;
                if (r1_0c[i].n_20 > 0) {
                    r1_0c[i].p_24 = (int*)calloc_5F8FF0(r1_0c[i].n_20, 4);
                    for (k = 0; k < r1_0c[i].n_20; k++)
                        if (fscanf_5FE1FC(f, "%d", &r1_0c[i].p_24[k]) == -1) {
                            ok = 0;
                            break;
                        }
                }
                if (!ok)
                    break;
                if (fscanf_5FE1FC(f, "%d", &r1_0c[i].n_28) == -1) {
                    ok = 0;
                    break;
                }
                for (k = 0; k < r1_0c[i].n_28; k++)
                    if (fscanf_5FE1FC(f, "%d %d", &r1_0c[i].a_2c[k], &r1_0c[i].a_54[k]) == -1) {
                        ok = 0;
                        break;
                    }
                r1_0c[i].i_08 = 2;
            }
            for (i = 0; i < n_10 && ok == 1; i++) {
                if (fscanf_5FE1FC(f, "%d %d %d %d %d", &r2_14[i].f_00, &r2_14[i].f_04,
                                  &r2_14[i].f_10, &r2_14[i].f_14, &r2_14[i].n_18) == -1) {
                    ok = 0;
                    break;
                }
                if (r2_14[i].n_18 > 0) {
                    r2_14[i].p_1c = (int*)calloc_5F8FF0(r2_14[i].n_18, 4);
                    for (k = 0; k < r2_14[i].n_18; k++)
                        if (fscanf_5FE1FC(f, "%d", &r2_14[i].p_1c[k]) == -1) {
                            ok = 0;
                            break;
                        }
                }
                if (!ok)
                    break;
                if (fscanf_5FE1FC(f, "%d", &r2_14[i].n_20) == -1) {
                    ok = 0;
                    break;
                }
                for (k = 0; k < r2_14[i].n_20; k++)
                    if (fscanf_5FE1FC(f, "%d %d", &r2_14[i].a_24[k], &r2_14[i].a_4c[k]) == -1) {
                        ok = 0;
                        break;
                    }
                r2_14[i].i_08 = 2;
            }
            for (i = 0; i < n_18 && ok == 1; i++) {
                if (fscanf_5FE1FC(f, "%d %d %d %d %d", &r3_1c[i].f_00, &r3_1c[i].f_0c,
                                  &r3_1c[i].n_10, &r3_1c[i].n_18, &r3_1c[i].n_20) == -1) {
                    ok = 0;
                    break;
                }
                if (r3_1c[i].n_10 > 0) {
                    r3_1c[i].p_14 = (int*)calloc_5F8FF0(r3_1c[i].n_10, 4);
                    for (k = 0; k < r3_1c[i].n_10; k++)
                        if (fscanf_5FE1FC(f, "%d", &r3_1c[i].p_14[k]) == -1) {
                            ok = 0;
                            break;
                        }
                }
                if (!ok)
                    break;
                if (r3_1c[i].n_18 > 0) {
                    r3_1c[i].p_1c = (int*)calloc_5F8FF0(r3_1c[i].n_18, 4);
                    for (k = 0; k < r3_1c[i].n_18; k++)
                        if (fscanf_5FE1FC(f, "%d", &r3_1c[i].p_1c[k]) == -1) {
                            ok = 0;
                            break;
                        }
                }
                if (!ok)
                    break;
                if (r3_1c[i].n_20 > 0) {
                    r3_1c[i].p_24 = (int*)calloc_5F8FF0(r3_1c[i].n_20, 4);
                    for (k = 0; k < r3_1c[i].n_20; k++)
                        if (fscanf_5FE1FC(f, "%d", &r3_1c[i].p_24[k]) == -1) {
                            ok = 0;
                            break;
                        }
                }
                if (!ok)
                    break;
                if (fscanf_5FE1FC(f, "%d", &r3_1c[i].n_28) == -1) {
                    ok = 0;
                    break;
                }
                for (k = 0; k < r3_1c[i].n_28; k++)
                    if (fscanf_5FE1FC(f, "%d %d", &r3_1c[i].a_2c[k], &r3_1c[i].a_54[k]) == -1) {
                        ok = 0;
                        break;
                    }
                r3_1c[i].i_04 = 2;
            }
        }
        sub_5FCD00(f);
    }
    ((C_cluster_5942E0*)this)->Layout_594060();
    return this;
}

extern float g_6611fc;                                      // data file version
void __cdecl sub_4BE980(int fd, void* p, int n);           // read

// 0x592AF0 — read the four record arrays from fd (versioned): before 10.84
// every record's three int lists have a fixed length, later each is counted.
MATCH_FUNC(0x592AF0)
void C_cluster_591BC0::Load_592AF0(int fd)
{
    int i;
    int sz;
    int cnt;
    sub_4BE980(fd, &n_00, 1);
    sub_4BE980(fd, &n_08, 1);
    sub_4BE980(fd, &n_10, 1);
    sub_4BE980(fd, &n_18, 1);
    if (g_6611fc >= 9.39f)
        sub_4BE980(fd, &f_28, 4);
    sz = 0;
    cnt = 10;
    if (g_6611fc < 10.38f) {
        sz = 0x28;
        cnt = 3;
    } else if (g_6611fc < 10.84f) {
        sz = 0x64;
    }
    r0_04 = (T591BC0Rec0*)calloc_5F8FF0(n_00, 0x90);
    for (i = 0; i < n_00; i++) {
        sub_4BE980(fd, &r0_04[i].f_00, 4);
        sub_4BE980(fd, &r0_04[i].c_04, 1);
        if (g_6611fc >= 10.84f) {
            sub_4BE980(fd, &r0_04[i].n_0c, 1);
            if (r0_04[i].n_0c > 0) {
                r0_04[i].p_10 = (int*)calloc_5F8FF0(r0_04[i].n_0c, 4);
                sub_4BE980(fd, r0_04[i].p_10, r0_04[i].n_0c * 4);
            }
            sub_4BE980(fd, &r0_04[i].n_14, 1);
            if (r0_04[i].n_14 > 0) {
                r0_04[i].p_18 = (int*)calloc_5F8FF0(r0_04[i].n_14, 4);
                sub_4BE980(fd, r0_04[i].p_18, r0_04[i].n_14 * 4);
            }
            sub_4BE980(fd, &r0_04[i].n_1c, 1);
            if (r0_04[i].n_1c > 0) {
                r0_04[i].p_20 = (int*)calloc_5F8FF0(r0_04[i].n_1c, 4);
                sub_4BE980(fd, r0_04[i].p_20, r0_04[i].n_1c * 4);
            }
        } else {
            r0_04[i].p_10 = (int*)calloc_5F8FF0(sz, 4);
            r0_04[i].p_18 = (int*)calloc_5F8FF0(sz, 4);
            r0_04[i].p_20 = (int*)calloc_5F8FF0(sz, 4);
            sub_4BE980(fd, &r0_04[i].n_0c, 1);
            sub_4BE980(fd, r0_04[i].p_10, sz * 4);
            sub_4BE980(fd, &r0_04[i].n_14, 1);
            sub_4BE980(fd, r0_04[i].p_18, sz * 4);
            sub_4BE980(fd, &r0_04[i].n_1c, 1);
            sub_4BE980(fd, r0_04[i].p_20, sz * 4);
        }
        sub_4BE980(fd, r0_04[i].blk_24, 0x54);
        if (g_6611fc >= 9.39f) {
            sub_4BE980(fd, &r0_04[i].c_78, 1);
            sub_4BE980(fd, r0_04[i].a_79, cnt);
            sub_4BE980(fd, r0_04[i].a_83, cnt);
            sub_4BE980(fd, &r0_04[i].c_8d, 1);
        }
        if (g_6611fc >= 9.51f)
            sub_4BE980(fd, &r0_04[i].f_08, 4);
    }
    r1_0c = (T591BC0Rec1*)calloc_5F8FF0(n_08, 0x88);
    for (i = 0; i < n_08; i++) {
        sub_4BE980(fd, &r1_0c[i].f_00, 4);
        sub_4BE980(fd, &r1_0c[i].c_08, 1);
        if (g_6611fc >= 10.84f) {
            sub_4BE980(fd, &r1_0c[i].n_10, 1);
            if (r1_0c[i].n_10 > 0) {
                r1_0c[i].p_14 = (int*)calloc_5F8FF0(r1_0c[i].n_10, 4);
                sub_4BE980(fd, r1_0c[i].p_14, r1_0c[i].n_10 * 4);
            }
            sub_4BE980(fd, &r1_0c[i].n_18, 1);
            if (r1_0c[i].n_18 > 0) {
                r1_0c[i].p_1c = (int*)calloc_5F8FF0(r1_0c[i].n_18, 4);
                sub_4BE980(fd, r1_0c[i].p_1c, r1_0c[i].n_18 * 4);
            }
            sub_4BE980(fd, &r1_0c[i].n_20, 1);
            if (r1_0c[i].n_20 > 0) {
                r1_0c[i].p_24 = (int*)calloc_5F8FF0(r1_0c[i].n_20, 4);
                sub_4BE980(fd, r1_0c[i].p_24, r1_0c[i].n_20 * 4);
            }
        } else {
            r1_0c[i].p_14 = (int*)calloc_5F8FF0(sz, 4);
            r1_0c[i].p_1c = (int*)calloc_5F8FF0(sz, 4);
            r1_0c[i].p_24 = (int*)calloc_5F8FF0(sz, 4);
            sub_4BE980(fd, &r1_0c[i].n_10, 1);
            sub_4BE980(fd, r1_0c[i].p_14, sz * 4);
            sub_4BE980(fd, &r1_0c[i].n_18, 1);
            sub_4BE980(fd, r1_0c[i].p_1c, sz * 4);
            sub_4BE980(fd, &r1_0c[i].n_20, 1);
            sub_4BE980(fd, r1_0c[i].p_24, sz * 4);
        }
        sub_4BE980(fd, r1_0c[i].blk_28, 0x54);
        if (g_6611fc >= 9.39f) {
            sub_4BE980(fd, &r1_0c[i].c_7c, 1);
            sub_4BE980(fd, r1_0c[i].a_7d, 5);
        }
        if (g_6611fc >= 9.42f)
            sub_4BE980(fd, r1_0c[i].a_82, 5);
        if (g_6611fc >= 9.51f)
            sub_4BE980(fd, &r1_0c[i].f_0c, 4);
        if (g_6611fc >= 9.91f)
            sub_4BE980(fd, &r1_0c[i].f_04, 4);
    }
    r2_14 = (T591BC0Rec2*)calloc_5F8FF0(n_10, 0x7c);
    for (i = 0; i < n_10; i++) {
        sub_4BE980(fd, &r2_14[i].f_00, 4);
        sub_4BE980(fd, &r2_14[i].c_08, 1);
        sub_4BE980(fd, &r2_14[i].f_10, 4);
        sub_4BE980(fd, r2_14[i].blk_20, 0x54);
        if (g_6611fc >= 9.39f) {
            sub_4BE980(fd, &r2_14[i].f_74, 4);
            if (g_6611fc >= 10.84f) {
                sub_4BE980(fd, &r2_14[i].n_18, 1);
                if (r2_14[i].n_18 > 0) {
                    r2_14[i].p_1c = (int*)calloc_5F8FF0(r2_14[i].n_18, 4);
                    sub_4BE980(fd, r2_14[i].p_1c, r2_14[i].n_18 * 4);
                }
            } else {
                r2_14[i].p_1c = (int*)calloc_5F8FF0(sz, 4);
                sub_4BE980(fd, &r2_14[i].n_18, 1);
                sub_4BE980(fd, r2_14[i].p_1c, sz * 4);
            }
        }
        if (g_6611fc >= 9.46f)
            sub_4BE980(fd, &r2_14[i].f_78, 4);
        if (g_6611fc >= 9.5f)
            sub_4BE980(fd, &r2_14[i].f_14, 4);
        if (g_6611fc >= 9.51f)
            sub_4BE980(fd, &r2_14[i].f_0c, 4);
        if (g_6611fc >= 9.91f)
            sub_4BE980(fd, &r2_14[i].f_04, 4);
    }
    r3_1c = (T591BC0Rec3*)calloc_5F8FF0(n_18, 0x84);
    for (i = 0; i < n_18; i++) {
        sub_4BE980(fd, &r3_1c[i].f_00, 4);
        sub_4BE980(fd, &r3_1c[i].c_04, 1);
        sub_4BE980(fd, &r3_1c[i].f_0c, 4);
        if (g_6611fc >= 10.84f) {
            sub_4BE980(fd, &r3_1c[i].n_10, 1);
            if (r3_1c[i].n_10 > 0) {
                r3_1c[i].p_14 = (int*)calloc_5F8FF0(r3_1c[i].n_10, 4);
                sub_4BE980(fd, r3_1c[i].p_14, r3_1c[i].n_10 * 4);
            }
            sub_4BE980(fd, &r3_1c[i].n_18, 1);
            if (r3_1c[i].n_18 > 0) {
                r3_1c[i].p_1c = (int*)calloc_5F8FF0(r3_1c[i].n_18, 4);
                sub_4BE980(fd, r3_1c[i].p_1c, r3_1c[i].n_18 * 4);
            }
            sub_4BE980(fd, &r3_1c[i].n_20, 1);
            if (r3_1c[i].n_20 > 0) {
                r3_1c[i].p_24 = (int*)calloc_5F8FF0(r3_1c[i].n_20, 4);
                sub_4BE980(fd, r3_1c[i].p_24, r3_1c[i].n_20 * 4);
            }
        } else {
            r3_1c[i].p_14 = (int*)calloc_5F8FF0(sz, 4);
            r3_1c[i].p_1c = (int*)calloc_5F8FF0(sz, 4);
            r3_1c[i].p_24 = (int*)calloc_5F8FF0(sz, 4);
            sub_4BE980(fd, &r3_1c[i].n_10, 1);
            sub_4BE980(fd, r3_1c[i].p_14, sz * 4);
            sub_4BE980(fd, &r3_1c[i].n_18, 1);
            sub_4BE980(fd, r3_1c[i].p_1c, sz * 4);
            sub_4BE980(fd, &r3_1c[i].n_20, 1);
            sub_4BE980(fd, r3_1c[i].p_24, sz * 4);
        }
        sub_4BE980(fd, r3_1c[i].blk_28, 0x54);
        if (g_6611fc >= 9.39f)
            sub_4BE980(fd, &r3_1c[i].f_7c, 4);
        if (g_6611fc >= 9.46f)
            sub_4BE980(fd, &r3_1c[i].f_80, 4);
        if (g_6611fc >= 9.51f)
            sub_4BE980(fd, &r3_1c[i].f_08, 4);
    }
}

void __cdecl sub_4BEBD0(int fd, void* p, int n);           // write

// 0x593590 — write the four record arrays (the counted-list layout of
// 0x592AF0's >= 10.84 path); the version-gated fields follow g_6611fc.
MATCH_FUNC(0x593590)
void C_cluster_591BC0::Save_593590(int fd)
{
    int i;
    sub_4BEBD0(fd, &n_00, 1);
    sub_4BEBD0(fd, &n_08, 1);
    sub_4BEBD0(fd, &n_10, 1);
    sub_4BEBD0(fd, &n_18, 1);
    sub_4BEBD0(fd, &f_28, 4);
    for (i = 0; i < n_00; i++) {
        sub_4BEBD0(fd, &r0_04[i].f_00, 4);
        sub_4BEBD0(fd, &r0_04[i].c_04, 1);
        sub_4BEBD0(fd, &r0_04[i].n_0c, 1);
        if (r0_04[i].n_0c > 0)
            sub_4BEBD0(fd, r0_04[i].p_10, r0_04[i].n_0c * 4);
        sub_4BEBD0(fd, &r0_04[i].n_14, 1);
        if (r0_04[i].n_14 > 0)
            sub_4BEBD0(fd, r0_04[i].p_18, r0_04[i].n_14 * 4);
        sub_4BEBD0(fd, &r0_04[i].n_1c, 1);
        if (r0_04[i].n_1c > 0)
            sub_4BEBD0(fd, r0_04[i].p_20, r0_04[i].n_1c * 4);
        sub_4BEBD0(fd, r0_04[i].blk_24, 0x54);
        if (g_6611fc >= 9.39f) {
            sub_4BEBD0(fd, &r0_04[i].c_78, 1);
            sub_4BEBD0(fd, r0_04[i].a_79, 10);
            sub_4BEBD0(fd, r0_04[i].a_83, 10);
            sub_4BEBD0(fd, &r0_04[i].c_8d, 1);
        }
        if (g_6611fc >= 9.51f)
            sub_4BEBD0(fd, &r0_04[i].f_08, 4);
    }
    for (i = 0; i < n_08; i++) {
        sub_4BEBD0(fd, &r1_0c[i].f_00, 4);
        sub_4BEBD0(fd, &r1_0c[i].c_08, 1);
        sub_4BEBD0(fd, &r1_0c[i].n_10, 1);
        if (r1_0c[i].n_10 > 0)
            sub_4BEBD0(fd, r1_0c[i].p_14, r1_0c[i].n_10 * 4);
        sub_4BEBD0(fd, &r1_0c[i].n_18, 1);
        if (r1_0c[i].n_18 > 0)
            sub_4BEBD0(fd, r1_0c[i].p_1c, r1_0c[i].n_18 * 4);
        sub_4BEBD0(fd, &r1_0c[i].n_20, 1);
        if (r1_0c[i].n_20 > 0)
            sub_4BEBD0(fd, r1_0c[i].p_24, r1_0c[i].n_20 * 4);
        sub_4BEBD0(fd, r1_0c[i].blk_28, 0x54);
        if (g_6611fc >= 9.39f) {
            sub_4BEBD0(fd, &r1_0c[i].c_7c, 1);
            sub_4BEBD0(fd, r1_0c[i].a_7d, 5);
        }
        if (g_6611fc >= 9.42f)
            sub_4BEBD0(fd, r1_0c[i].a_82, 5);
        if (g_6611fc >= 9.51f)
            sub_4BEBD0(fd, &r1_0c[i].f_0c, 4);
        if (g_6611fc >= 9.91f)
            sub_4BEBD0(fd, &r1_0c[i].f_04, 4);
    }
    for (i = 0; i < n_10; i++) {
        sub_4BEBD0(fd, &r2_14[i].f_00, 4);
        sub_4BEBD0(fd, &r2_14[i].c_08, 1);
        sub_4BEBD0(fd, &r2_14[i].f_10, 4);
        sub_4BEBD0(fd, r2_14[i].blk_20, 0x54);
        if (g_6611fc >= 9.39f) {
            sub_4BEBD0(fd, &r2_14[i].f_74, 4);
            sub_4BEBD0(fd, &r2_14[i].n_18, 1);
            if (r2_14[i].n_18 > 0)
                sub_4BEBD0(fd, r2_14[i].p_1c, r2_14[i].n_18 * 4);
        }
        if (g_6611fc >= 9.46f)
            sub_4BEBD0(fd, &r2_14[i].f_78, 4);
        if (g_6611fc >= 9.5f)
            sub_4BEBD0(fd, &r2_14[i].f_14, 4);
        if (g_6611fc >= 9.51f)
            sub_4BEBD0(fd, &r2_14[i].f_0c, 4);
        if (g_6611fc >= 9.91f)
            sub_4BEBD0(fd, &r2_14[i].f_04, 4);
    }
    for (i = 0; i < n_18; i++) {
        sub_4BEBD0(fd, &r3_1c[i].f_00, 4);
        sub_4BEBD0(fd, &r3_1c[i].c_04, 1);
        sub_4BEBD0(fd, &r3_1c[i].f_0c, 4);
        sub_4BEBD0(fd, &r3_1c[i].n_10, 1);
        if (r3_1c[i].n_10 > 0)
            sub_4BEBD0(fd, r3_1c[i].p_14, r3_1c[i].n_10 * 4);
        sub_4BEBD0(fd, &r3_1c[i].n_18, 1);
        if (r3_1c[i].n_18 > 0)
            sub_4BEBD0(fd, r3_1c[i].p_1c, r3_1c[i].n_18 * 4);
        sub_4BEBD0(fd, &r3_1c[i].n_20, 1);
        if (r3_1c[i].n_20 > 0)
            sub_4BEBD0(fd, r3_1c[i].p_24, r3_1c[i].n_20 * 4);
        sub_4BEBD0(fd, r3_1c[i].blk_28, 0x54);
        if (g_6611fc >= 9.39f)
            sub_4BEBD0(fd, &r3_1c[i].f_7c, 4);
        if (g_6611fc >= 9.46f)
            sub_4BEBD0(fd, &r3_1c[i].f_80, 4);
        if (g_6611fc >= 9.51f)
            sub_4BEBD0(fd, &r3_1c[i].f_08, 4);
    }
}
