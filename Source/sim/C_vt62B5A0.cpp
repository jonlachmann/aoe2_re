#include "C_vt62B5A0.hpp"

MATCH_FUNC(0x5A12C0)
void C_vt62B5A0::M_5A12C0(int a, int b, int c, int d)
{
    (void)a; (void)b; (void)c; (void)d;
}


#ifndef MATCHED_NATIVE
extern "C" __declspec(dllimport) short __stdcall GetKeyState(int vk);

struct T5A2800Master {
    char pad_00[4];
    unsigned char type_04;        // +0x04
    char pad_05[0x10 - 5];
    short id_10;                  // +0x10
    char pad_12[0x16 - 0x12];
    short class_16;               // +0x16
    char pad_18[0x2A - 0x18];
    short hp_2A;                  // +0x2A
    char pad_2C[0x30 - 0x2C];
    unsigned char b_30;           // +0x30
};

struct T5A2800Player {
    char pad_00[0x9C];
    int id_9C;                    // +0x9C
};

struct T5A2800Attr {
    char pad_00[0x30];
    float amount_30;              // +0x30
    char pad_34[0x48 - 0x34];
    unsigned char b_48;           // +0x48
};

struct T5A2800Obj {
    char pad_00[8];
    T5A2800Master* master_08;     // +0x08
    T5A2800Player* player_0C;     // +0x0C
    char pad_10[0x30 - 0x10];
    float amount_30;              // +0x30
    char pad_34[0x48 - 0x34];
    unsigned char b_48;           // +0x48
    char pad_49[0x4E - 0x49];
    unsigned char kind_4E;        // +0x4E
    char pad_4F[0xA8 - 0x4F];
    T5A2800Attr* attr_A8;         // +0xA8
    char pad_AC[0xB0 - 0xAC];
    T5A2800Master* master_B0;     // +0xB0
    int owner_B4;                 // +0xB4
    char pad_B8[0x1C4 - 0xB8];
    T5A2800Obj* inner_1C4;        // +0x1C4
};

struct T5A2800Entry {             // 0x2C bytes
    int id_00;
    int s04, s08, s0C, s10, s14, s18, s1C, s20, s24, s28;
};

struct T5A2800Opts {
    char pad_00[0x8E0];
    short w_8E0;                  // +0x8E0
};

struct T5A2800App {
    char pad_00[0x24];
    T5A2800Opts* opts_24;         // +0x24
    char pad_28[0x1DC - 0x28];
    int mode_1DC;                 // +0x1DC
    char pad_1E0[0x11C0 - 0x1E0];
    T5A2800Entry* alt_11C0;       // +0x11C0
    int altCount_11C4;            // +0x11C4
    T5A2800Entry* list_11C8;      // +0x11C8
    int listCount_11CC;           // +0x11CC
    char pad_11D0[0x1C90 - 0x11D0];
    int f_1C90;                   // +0x1C90
};

extern T5A2800App* g_app5A2800_6645C4;
extern int g_75FC50;
extern int g_75FC54;

inline T5A2800Entry* FindEntry5A2800(T5A2800Entry* arr, int cnt, int id)
{
    if (id >= 0 && id < cnt && arr[id].id_00 == id)
        return &arr[id];
    for (int i = 0; i < cnt; i++)
        if (arr[i].id_00 == id)
            return &arr[i];
    return 0;
}

class T5A2800World {
public:
    char pad_00[0x48];
    short count_48;               // +0x48
    T5A2800Obj* Find_5EA420(int id);
};

struct T5A2800Res {
    char pad_00[0x6C];
    float f_6C;                   // +0x6C
    float f_70;                   // +0x70
};

class T5A2800Self {
public:
    virtual void V00(); virtual void V04(); virtual void V08(); virtual void V0C();
    virtual void V10(); virtual void V14(); virtual void V18(); virtual void V1C();
    virtual void V20(); virtual void V24(); virtual void V28(); virtual void V2C();
    virtual void V30(); virtual void V34(); virtual void V38(); virtual void V3C();
    virtual void V40(); virtual void V44(); virtual void V48(); virtual void V4C();
    virtual void V50(); virtual void V54(); virtual void V58(); virtual void V5C();
    virtual void V60(); virtual void V64(); virtual void V68(); virtual void V6C();
    virtual void V70(); virtual void V74(); virtual void V78(); virtual void V7C();
    virtual void V80(); virtual void V84(); virtual void V88(); virtual void V8C();
    virtual void V90(); virtual void V94(); virtual void V98(); virtual void V9C();
    virtual void VA0(); virtual void VA4(); virtual void VA8();
    virtual void Vac_AC();        // slot +0xAC

    char pad_04[0x8C - 4];
    T5A2800World* world_8C;       // +0x8C
    char pad_90[0x9C - 0x90];
    int player_9C;                // +0x9C
    char pad_A0[0xA8 - 0xA0];
    T5A2800Res* res_A8;           // +0xA8
    char pad_AC[0xD8 - 0xAC];
    int stance_D8[0x5C];          // +0xD8
    int flags_248;                // +0x248
    int alt_24C;                  // +0x24C
};

#endif

// Hover help for the object under the cursor: writes cursor id / help string id.
// Catalog size 703 is wrong: the body runs to 0x5A3308 (+ jump tables); the
// catalog "start" 0x5A2ABF is a chunk of this function.
// WIP: control flow and layout match; remaining diffs are register/slot choice
// (owner gets edi instead of a stack slot, this/base slots 0x14/0x18 swapped),
// case 0's shared "*help=h; *cursor=3" tail is not cross-jumped, and the
// class-0x14 hp check threads one jump further than the original.
WIP_FUNC(0x5A2800)
int C_vt62B5A0::GetHelp_5A2800(int a1, int a2, int a3, int a4, int a5, int* cursor, int* help)
{
#ifndef MATCHED_NATIVE
    T5A2800Self* self = (T5A2800Self*)this;
    int mode = g_app5A2800_6645C4->mode_1DC;
    int base = 0;
    if (g_app5A2800_6645C4->opts_24->w_8E0 != 1)
        base = 200;

    switch (mode) {
    case 105:
        *cursor = 15;
        *help = base + 0xE83;
        return 1;
    case 111:
        *cursor = 18;
        *help = base + 0xE88;
        return 1;
    case 136:
        *cursor = 10;
        *help = base + 0xE85;
        return 1;
    case 107:
        *cursor = 9;
        *help = base + 0xE86;
        return 1;
    case 106:
        *cursor = 11;
        *help = base + 0xE87;
        return 1;
    case 109:
        *cursor = 18;
        *help = base + 0xE89;
        return 1;
    case 113:
        *cursor = 14;
        *help = 0;
        return 1;
    case 100:
        *cursor = 8;
        *help = 0;
        return 1;
    case 7:
    case 104:
        *cursor = 7;
        *help = 0;
        return 1;
    default:
        break;
    }

    *cursor = 0;
    *help = 0;
    if (a1 == 0)
        return 0;
    T5A2800Obj* obj = self->world_8C->Find_5EA420(a2);
    *cursor = 0;
    *help = 0;
    if (obj == 0)
        return 0;
    if (obj->master_08->type_04 == 0x50 && obj->inner_1C4 != 0)
        obj = obj->inner_1C4;

    int owner;
    int cls;
    int id;
    int maxHp;
    float amount;
    unsigned char civ;
    unsigned char extra;
    if (obj->kind_4E == 0x19) {
        T5A2800Attr* at = obj->attr_A8;
        if (at == 0)
            return 0;
        T5A2800Master* m = obj->master_B0;
        if (m == 0)
            return 0;
        owner = obj->owner_B4;
        cls = m->class_16;
        id = m->id_10;
        maxHp = m->hp_2A;
        extra = m->b_30;
        civ = at->b_48;
        amount = at->amount_30;
    } else {
        owner = obj->player_0C->id_9C;
        T5A2800Master* m = obj->master_08;
        maxHp = m->hp_2A;
        cls = m->class_16;
        id = m->id_10;
        extra = m->b_30;
        amount = obj->amount_30;
        civ = obj->b_48;
    }
    if (owner < 0 || owner >= self->world_8C->count_48)
        return 0;
    self->Vac_AC();

    int useAlt;
    int bonus;
    int f;
    int kind;
    int str;
    for (;;) {
        if (id == 0x9E || id == 0xA3)
            bonus = 50;
        else
            bonus = 0;
        T5A2800Entry* arr;
        int cnt;
        if (self->alt_24C != 0 && self->flags_248 != 0) {
            useAlt = 1;
            arr = g_app5A2800_6645C4->alt_11C0;
            cnt = g_app5A2800_6645C4->altCount_11C4;
        } else {
            useAlt = 0;
            arr = g_app5A2800_6645C4->list_11C8;
            cnt = g_app5A2800_6645C4->listCount_11CC;
        }
        T5A2800Entry* e = 0;
        if (cls >= 0 && cls < cnt && arr[cls].id_00 == cls)
            e = &arr[cls];
        if (e == 0) {
            for (int i = 0; i < cnt; i++) {
                if (arr[i].id_00 == cls) {
                    e = &arr[i];
                    break;
                }
            }
        }
        if (e == 0)
            return 0;

        switch (self->stance_D8[owner]) {
        case 0: kind = e->s0C; str = e->s10; break;
        case 1: kind = e->s04; str = e->s08; break;
        case 2: kind = e->s14; str = e->s18; break;
        case 3: kind = e->s1C; str = e->s20; break;
        case 4: kind = e->s24; str = e->s28; break;
        default: kind = -1; str = -1; break;
        }

        if (obj != 0) {
            int fl = self->flags_248;
            if (fl & 0x20) {
                T5A2800Master* m = obj->master_08;
                if ((float)m->hp_2A > obj->amount_30) {
                    short c = m->class_16;
                    if (c == 2) {
                        *cursor = 3;
                        *help = base + 0xE95;
                        return 1;
                    }
                    if (c == 0x14 && !(fl & 2)) {
                        *cursor = 3;
                        *help = base + 0xE95;
                        return 1;
                    }
                    if (c == 0x15 || c == 0x16 || c == 0xD || c == 0x33 || c == 0x36 || c == 0x37) {
                        *cursor = 3;
                        *help = base + 0xE95;
                        return 1;
                    }
                }
            }
        }
        if (kind == -1)
            return 0;

    again:
        switch (kind) {
        case 0:
            if (owner == self->player_9C) {
                int fl = self->flags_248;
                if (fl != 0) {
                    if (id == 0x165) {
                        if ((fl & 0x40) && (fl & 1)) {
                            *help = base + 0xE92;
                            *cursor = 3;
                            break;
                        }
                    } else if (id == 0x116) {
                        if ((fl & 0x40) && !(fl & 1)) {
                            *help = base + 0xE93;
                            *cursor = 3;
                            break;
                        }
                    }
                }
                if (id == 0x165) {
                    *help = 0xEF6;
                    *cursor = 0;
                } else if (id == 0x116) {
                    *help = 0xEF7;
                    *cursor = 0;
                } else {
                    *cursor = 0;
                    *help = str + bonus;
                    if (id == 0xC7)
                        *help = str + bonus + 1;
                }
            } else {
                *cursor = 0;
                *help = str + bonus;
            }
            break;
        case 1:
        case 8:
            if ((self->flags_248 & 1) && civ <= 2) {
                *cursor = 4;
                *help = str + bonus;
                break;
            }
            if (kind == 8) {
                bonus = 50;
                kind = 7;
                goto again;
            }
            break;
        case 2:
            if (self->flags_248 & 2) {
                *cursor = 16;
                *help = str + bonus;
            }
            break;
        case 3:
            if (self->flags_248 & 4) {
                *cursor = 5;
                *help = str + bonus;
            }
            break;
        case 4:
            if (self->flags_248 & 0x10) {
                if (g_75FC54 == 1 && a2 == g_75FC50)
                    break;
                int n = (int)amount;
                if (n > 0 && n < maxHp) {
                    *cursor = 5;
                    *help = str + bonus;
                }
            }
            break;
        case 5:
            if (self->flags_248 & 0x20) {
                if (civ == 0)
                    bonus = 50;
                int n = (int)amount;
                if (n > 0 && n < maxHp) {
                    *cursor = 3;
                    *help = str + bonus;
                }
            }
            break;
        case 6:
        case 9:
            if (self->flags_248 & 0x40) {
                if (self->flags_248 & 1) {
                    if (id == 0x32) {
                        if (civ == 0) {
                            *cursor = 3;
                            *help = base + 0xEAB;
                            break;
                        }
                    } else if (id == 0xC7) {
                        break;
                    }
                    if (cls == 5 || cls == 0x1F)
                        break;
                    *cursor = 3;
                    *help = str + bonus;
                } else {
                    if (id == 0xC7) {
                        *cursor = 3;
                        if (civ == 0)
                            *help = base + 0xE8C;
                        else
                            *help = base + 0xE90;
                        break;
                    }
                    if (cls == 5 || cls == 0x1F || cls == 0x21) {
                        *cursor = 3;
                        *help = str + bonus;
                    }
                }
                break;
            }
            if (kind == 9) {
                bonus = 50;
                kind = 1;
                goto again;
            }
            break;
        case 7:
            if (self->flags_248 & 0x80) {
                if ((cls == 0x12 || cls == 0x2B) && self->res_A8->f_6C == 0.0f)
                    break;
                if (cls == 3) {
                    if (self->res_A8->f_70 == 0.0f)
                        break;
                    if (id == 0x6D || id == 0x114)
                        break;
                }
                *cursor = 5;
                *help = str + bonus;
            }
            break;
        case 10:
            if ((self->flags_248 & 0x100) && civ == 2) {
                *cursor = 14;
                *help = str + bonus;
            }
            break;
        case 11: {
            f = g_app5A2800_6645C4->f_1C90;
            for (int pass = 1; pass < 3; pass++) {
                if ((pass == 1 && f == 0) || (pass == 2 && f != 0)) {
                    if (civ == 2) {
                        int fl = self->flags_248;
                        if (((fl & 0x800) && (id == 0x6D || id == 0x44)) ||
                            ((fl & 0x1000) && (id == 0x6D || id == 0x232)) ||
                            ((fl & 0x2000) && (id == 0x6D || id == 0x248)) ||
                            ((fl & 0x4000) && id == 0x2D)) {
                            *cursor = 3;
                            *help = base + 0xE8B;
                            return 1;
                        }
                        if ((fl & 0x8000) && id == 0x68) {
                            *cursor = 3;
                            *help = base + 0xE94;
                            return 1;
                        }
                    }
                    if (self->flags_248 & 0x20) {
                        if (civ == 0 && id != 0xC7) {
                            *cursor = 3;
                            *help = base + 0xEAB;
                            return 1;
                        }
                        int n = (int)amount;
                        if (n > 0 && n < maxHp) {
                            *cursor = 3;
                            *help = base + 0xE79;
                            return 1;
                        }
                    }
                }
                if ((pass == 2 && f == 0) || (pass == 1 && f != 0)) {
                    if (civ == 2) {
                        if (id == 0x6D || cls == 0x34) {
                            if (extra > 0 && (self->flags_248 & 0x100))
                                goto garrison;
                        } else if (extra > 0 && id == 0x52 && (self->flags_248 & 0x500)) {
                            goto garrison;
                        }
                    }
                }
            }
            break;
        }
        default:
            *cursor = 0;
            *help = 0;
            break;
        }

        if (useAlt != 1 || *cursor != 0 || *help != 0)
            return 1;
        self->flags_248 = 0;
    }

garrison:
    if (f != 0) {
        *cursor = 14;
        *help = base + 0xE96;
        return 1;
    }
    if (GetKeyState(0x12) < 0)
        *cursor = 14;
    *help = str + bonus;
    return 1;
#else
    return 0;
#endif
}
