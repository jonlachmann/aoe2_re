// Type-70 (0x46, creatable) master record copy/load pair (C_vt62B198, formerly
// the view S7CE0), moved out of sim/free_sim.cpp by the structure pass.
// Address order.
#include "Function.hpp"
#include "sim/C_vt62B198.hpp"

void __cdecl sub_4BE980(int fd, char* buf, int n);
extern float g_6611fc;

// 0x597BB0 — copy the type-70 (creatable) record from src after the base copy
// 0x474F00.
MATCH_FUNC(0x597BB0)
int C_vt62B198::Copy_597BB0(C_vt62B198* src)
{
#ifndef MATCHED_NATIVE
    Copy_474F00(src);
    type_04 = 0x46;
    for (int i = 0; i < 3; i++)
        ent_16c[i] = src->ent_16c[i];
    f17e = src->f17e;
    f180 = src->f180;
    f182 = src->f182;
    f184 = src->f184;
    f188 = src->f188;
    f18c = src->f18c;
    f190 = src->f190;
    f194 = src->f194;
    f198 = src->f198;
    f19c = src->f19c;
    f1a0 = src->f1a0;
    f1a4 = src->f1a4;
    f1a8 = src->f1a8;
    f1ac = src->f1ac;
    f1b0 = src->f1b0;
    f1b1 = src->f1b1;
    f1b4 = src->f1b4;
#endif
    return 1;
}

// 0x597CE0 — load the type-70 (0x46, creatable) object-type record from fd,
// after the base loader 0x4750D0. Called by the load ctor 0x597A40 (class
// built by 0x59B8A0 for type 0x46). Fields gated on the data version float
// g_6611fc; before 7.01 the +0x184 / +0x15C shorts come from the attribute
// list (types 3 / 4).
// 0x597CE0 — load the type-70 (0x46, creatable) object-type record from fd,
// after the base loader 0x4750D0. Called by the load ctor 0x597A40 (class
// built by 0x59B8A0 for type 0x46). Fields gated on the data version float
// g_6611fc; before 7.01 the +0x184 / +0x15C shorts come from the attribute
// list (types 3 / 4).
void __cdecl sub_4BE980(int fd, char* buf, int n);
extern float g_6611fc;

MATCH_FUNC(0x597CE0)
int C_vt62B198::Load_597CE0(int fd, C_cluster_525610** tbl2, C_cluster_51FB60** tbl3)
{
#ifdef MATCHED_NATIVE
    return 1;
#else
    int idx;
    Load_4750D0(fd, tbl2, tbl3);
    type_04 = 0x46;
    for (int i = 0; i < 3; i++)
        sub_4BE980(fd, (char*)&ent_16c[i], 6);
    sub_4BE980(fd, (char*)&f17e, 2);
    sub_4BE980(fd, (char*)&f180, 2);
    sub_4BE980(fd, (char*)&f182, 1);
    sub_4BE980(fd, (char*)&f188, 4);
    sub_4BE980(fd, (char*)&f18c, 4);
    sub_4BE980(fd, (char*)&f190, 1);
    if (g_6611fc >= 10.49f)
        sub_4BE980(fd, (char*)&f1b1, 1);
    else
        f1b1 = 0;
    if (g_6611fc >= 10.73f)
        sub_4BE980(fd, (char*)&idx, 4);
    else
        idx = -1;
    f1b4 = idx >= 0 ? (char*)tbl2[idx] : 0;
    if (g_6611fc >= 9.07f) {
        sub_4BE980(fd, (char*)&f194, 4);
        sub_4BE980(fd, (char*)&f198, 1);
        sub_4BE980(fd, (char*)&f19c, 4);
        sub_4BE980(fd, (char*)&f1a0, 4);
        sub_4BE980(fd, (char*)&f1a4, 4);
    } else {
        f194 = 1.0f;
        f198 = 10;
        f19c = 2.0f;
        f1a0 = 0.5f;
        f1a4 = 1.0f;
    }
    if (g_6611fc >= 9.08f)
        sub_4BE980(fd, (char*)&f1a8, 4);
    else
        f1a8 = -1;
    if (g_6611fc >= 9.2f) {
        sub_4BE980(fd, (char*)&f1ac, 4);
        sub_4BE980(fd, (char*)&f1b0, 1);
    } else {
        f1ac = -1;
        f1b0 = 0;
    }
    if (g_6611fc >= 7.01f) {
        sub_4BE980(fd, (char*)&f184, 2);
        return 1;
    }
    f184 = -1;
    if (armors_124) {
        for (int j = 0; j < armor_count_122; j++) {
            if (armors_124[j].cls == 3 && armors_124[j].amount > f184)
                f184 = armors_124[j].amount;
        }
    }
    if (f184 == -1)
        f184 = base_armor_120;
    displayed_armor_15c = 0;
    if (armors_124) {
        for (int j = 0; j < armor_count_122; j++) {
            if (armors_124[j].cls == 4 && armors_124[j].amount > displayed_armor_15c)
                displayed_armor_15c = armors_124[j].amount;
        }
    }
    return 1;
#endif
}
