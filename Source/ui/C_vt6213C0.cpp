#include "C_vt6213C0.hpp"


// 0x47F770 — report two fields of a member object when present.
class S47F770 {
public:
    char pad_00[9150*4];
    int* field_9150;              // self[9150]

    char Get_47F770(int* a2, int* a3);
};

// 0x49ADC0 — pass the dword at +0 to the CRT-backed helper.
extern int __cdecl sub_5F90B0(int a1);

class Td47bc70 {
public:
    void Other_47bc70();
};
class Sd47B820 {
public:
    Sd47B820* D_47B820(int flags);
};
MATCH_FUNC(0x47B820)
Sd47B820* Sd47B820::D_47B820(int flags)
{
    ((Td47bc70*)this)->Other_47bc70();
    if (flags & 1)
        sub_5F90B0((int)this);
    return this;
}

MATCH_FUNC(0x47F770)
char S47F770::Get_47F770(int* a2, int* a3)
{
    int* v3 = this->field_9150;
    if (v3) {
        *a2 = *(int*)((char*)v3 + 4);
        *a3 = *(int*)(this->field_9150 + 2);
        return 1;
    }
    return 0;
}

MATCH_FUNC(0x47EED0)
bool C_vt6213C0::M_47EED0(int a, int b, int c, int d)
{
    (void)a; (void)b; (void)c; (void)d;
    return false;
}

extern int g_74079c;
extern int g_772210;
extern int g_77220c;

// 0x482080 — set/clear tile bit0 (+0xB) when a neighbour's terrain (after the
// +0x98 alias) is higher; lower neighbours get their own bit0 set.
MATCH_FUNC(0x482080)
void C_vt6213C0::Edge_482080(int x, int y)
{
    if (x < 0 || x >= width || y < 0 || y >= height) return;
    M6213Tile* t = &rows[y][x];
    int tt = t->terrain;
    if (terr[tt].alias != -1) tt = terr[tt].alias;
    char higher = 0;
    int h = terr[tt].height;
    if (t->f10) Touch_483470(t);
    for (int yy = y - 1; yy <= y + 1; yy++) {
        if (higher) break;
        for (int xx = x - 1; xx <= x + 1; xx++) {
            if (yy >= 0 && xx >= 0 && yy < height && xx < width) {
                M6213Tile* n = &rows[yy][xx];
                int nt = n->terrain;
                if (terr[nt].alias != -1) nt = terr[nt].alias;
                if (n->f10) Touch_483470(t);    // passes the centre tile (original)
                if (nt != tt) {
                    int nh = terr[nt].height;
                    if (h < nh) { higher = 1; break; }
                    if (h > nh) n->flags |= 1;
                }
            }
        }
    }
    if (higher) t->flags |= 1;
    else t->flags &= ~1;
}

// 0x482BB0 — draw one tile's object list (this unused). mode 15 = plain,
// 0 = with highlight surface prep, 0x80 = also draw fogged objects.
MATCH_FUNC(0x482BB0)
void C_vt6213C0::DrawList_482BB0(M6213List* list, int a2, int a3, int a4, M6213Surf* surf, unsigned char mode)
{
    int saved = 0;
    for (int i = 0; i < list->count; i++) {
        M6213Unit* u = list->items[i];
        if (!u) continue;
        char lit = 0;
        char fog = 0;
        char shade = 0;
        if (mode != 15 && u->type->cls >= 0x32 && u->f160) {
            if (u->mask & g_772210) {
                lit = 1;
                shade = 1;
            } else if (g_77220c & u->mask) {
                fog = 1;
                shade = 1;
            }
        }
        if (u->type->id == 0x22) {
            lit = 1;
            shade = 1;
        }
        M6213Player* p = u->owner;
        int kind = u->type->kind;
        if (shade && mode == 0)
            surf->Prep_5DC550(0, 0x28);
        if ((mode == 15 || lit) && kind != 3) {
            if (mode != 15) {
                saved = g_74079c;
                g_74079c = 0;
            }
            u->Draw(a2, a3, a4, p->f158);
            if (mode != 15)
                g_74079c = saved;
        } else {
            if (mode == 0x80 || fog) {
                if (kind == 3) {
                    if (((int*)(p->info->arr[p->info->idx] + 0xfc))[p->f9c])
                        u->Draw(a2, a3, a4, u->fac);
                } else if (kind) {
                    u->Draw(a2, a3, a4, p->f158);
                } else if (u->f36) {
                    u->DrawShadow_527AE0(a2, a3, a4);
                }
            }
            if (shade && mode == 0)   // skipped on the lit path (original)
                surf->Prep_5DC550(0, 5);
        }
    }
}
