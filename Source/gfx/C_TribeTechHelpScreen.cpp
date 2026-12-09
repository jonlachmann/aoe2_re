#include "C_TribeTechHelpScreen.hpp"
#include "sim/C_cluster_456360.hpp"
#include <stdlib.h>
#include "ui/C_vt621F6C.hpp"
#ifdef _MSC_VER
#pragma intrinsic(abs)
#endif

extern void __cdecl sub_5F90B0(void* p);
extern "C" void* __cdecl sub_5F8FF0(unsigned int n, unsigned int size);

class Td4511a0 {
public:
    void Other_4511a0();
};
MATCH_FUNC(0x451180)
C_TribeTechHelpScreen* C_TribeTechHelpScreen::D_451180(int flags)
{
    ((Td4511a0*)this)->Other_4511a0();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

// 0x451DC0 — forward (a1, a5, a6, a7) to the panel_ez 0x4B9B60 setup.
MATCH_FUNC(0x451DC0)
int C_TribeTechHelpScreen::M_451DC0(int a1, int a2, int a3, int a4, int a5, int a6, int a7)
{
    return M_4B9B60(a1, a5, a6, a7);
}

// 0x451DE0 — select civ civ_818 (1..13): load its civ text string, show it,
// select it in the civ list, note the player's age when the player is that
// civ, then rebuild the tree.
MATCH_FUNC(0x451DE0)
int C_TribeTechHelpScreen::M_451DE0()
{
    if (tech_80c == 0)
        return 0;
    if (civ_818 < 0)
        return 0;
    M_4521E0();
    switch (civ_818) {
    case 7:
        M_4A2140(0x4ebc, text_143c, 0x800);
        stringId_ee0 = 0x4ebc;
        break;
    case 6:
        M_4A2140(0x4ebb, text_143c, 0x800);
        stringId_ee0 = 0x4ebb;
        break;
    case 3:
        M_4A2140(0x4eb8, text_143c, 0x800);
        stringId_ee0 = 0x4eb8;
        break;
    case 5:
        M_4A2140(0x4eba, text_143c, 0x800);
        stringId_ee0 = 0x4eba;
        break;
    case 8:
        M_4A2140(0x4ebd, text_143c, 0x800);
        stringId_ee0 = 0x4ebd;
        break;
    case 9:
        M_4A2140(0x4ebe, text_143c, 0x800);
        stringId_ee0 = 0x4ebe;
        break;
    case 4:
        M_4A2140(0x4eb9, text_143c, 0x800);
        stringId_ee0 = 0x4eb9;
        break;
    case 10:
        M_4A2140(0x4ebf, text_143c, 0x800);
        stringId_ee0 = 0x4ebf;
        break;
    case 12:
        M_4A2140(0x4ec1, text_143c, 0x800);
        stringId_ee0 = 0x4ec1;
        break;
    case 13:
        M_4A2140(0x4ec2, text_143c, 0x800);
        stringId_ee0 = 0x4ec2;
        break;
    case 11:
        M_4A2140(0x4ec0, text_143c, 0x800);
        stringId_ee0 = 0x4ec0;
        break;
    case 2:
        M_4A2140(0x4eb7, text_143c, 0x800);
        stringId_ee0 = 0x4eb7;
        break;
    case 1:
        M_4A2140(0x4eb6, text_143c, 0x800);
        stringId_ee0 = 0x4eb6;
        break;
    default:
        M_4A2140(0x4eb6, text_143c, 0x800);
        stringId_ee0 = 0x4eb6;
        break;
    }
    text_1c78->SetText_108(text_143c, 0, 0);
    civs_1cd4->M_4B28B0(civ_818);
    if (player_814 != 0 && player_814->civ_155 == civ_818)
        f1c3c = (int)player_814->attrs_a8[6];
    else
        f1c3c = -1;
    if (M_4520E0() == 0)
        return 0;
    M_459E20(1);
    fddc = 0;
    ((C_vt621F6C*)this)->slot_08(2);
    return 1;
}

// 0x4520E0 — rebuild the tree: run the three layout passes, place columns,
// compute the content extent, draw, then free both node lists.
MATCH_FUNC(0x4520E0)
int C_TribeTechHelpScreen::M_4520E0()
{
    if (tech_80c == 0)
        return 0;
    if (M_4522D0() <= 0)
        return 0;
    if (M_452CE0() <= 0)
        return 0;
    if (M_453FC0() == 0)
        return 0;
    M_455590();
    M_4556E0();
    M_455930();
    fdd4 = feec[tech_80c->count_0];
    fdd0 = (fe4c + 3) * colCount_7f8 + ff0c + ff08 + ff04 + 3;
    M_455D00();
    TTechNodeA* a = headA_81c;
    while (a != 0) {
        TTechNodeA* p = a;
        a = a->next;
        sub_5F90B0(p);
    }
    headA_81c = 0;
    TTechNodeB* b = headB_824;
    while (b != 0) {
        TTechNodeB* p = b;
        b = b->next;
        sub_5F90B0(p);
    }
    headB_824 = 0;
    return 1;
}

// 0x4521E0 — reset: clear the id tables, free the column/row tables and both
// node lists.
MATCH_FUNC(0x4521E0)
int C_TribeTechHelpScreen::M_4521E0()
{
    int i;
    for (i = 0; i < 50; i++)
        vals_840[i] = 0;
    for (i = 0; i < 150; i++)
        arr_908[i] = 0;
    for (i = 0; i < 150; i++)
        arr_b60[i] = 0;
    for (i = 0; i < 6; i++)
        feec[i] = 0;
    fdd0 = 0;
    fdd4 = 0;
    f838 = 0;
    f83c = 0;
    fe04 = 0;
    fe00 = 0;
    if (cols_7fc != 0) {
        sub_5F90B0(cols_7fc);
        cols_7fc = 0;
    }
    if (rows_804 != 0) {
        sub_5F90B0(rows_804);
        rows_804 = 0;
    }
    TTechNodeA* a = headA_81c;
    while (a != 0) {
        TTechNodeA* p = a;
        a = a->next;
        sub_5F90B0(p);
    }
    headA_81c = 0;
    tailA_820 = 0;
    TTechNodeB* b = headB_824;
    while (b != 0) {
        TTechNodeB* p = b;
        b = b->next;
        sub_5F90B0(p);
    }
    headB_824 = 0;
    tailB_828 = 0;
    return 1;
}

// 0x455590 — mark rows whose 25 cells are all done (+0x18), then flag the
// columns of each id run (+0x2BC) that follow a fully-done row.
WIP_FUNC(0x455590) // 10 diff lines: register allocation matches only with the flag!=0 arm first, which flips the block order (permute.py plateau)
void C_TribeTechHelpScreen::M_455590()
{
    int r, g, k;
    for (r = 0; r < rowCount_800; r++) {
        int all = 1;
        for (g = 0; g < 5; g++)
            for (k = 0; k < 5; k++)
                if (rows_804[r].cell[g][k].f244 == 0 && rows_804[r].cell[g][k].f0 >= 0)
                    all = 0;
        if (all == 1)
            rows_804[r].f18 = all;
    }
    int id = cols_7fc[0].id_4;
    int start = 0;
    int flag = 1;
    for (int c = 0; c < colCount_7f8; c++) {
        if (id != cols_7fc[c].id_4) {
            if (flag != 0) {
                while (id == cols_7fc[start].id_4) {
                    cols_7fc[start].f2bc = 1;
                    start = c;
                }
                id = cols_7fc[start].id_4;
            } else {
                start = c;
                id = cols_7fc[c].id_4;
            }
            flag = 1;
        }
        if (rows_804[c].f18 == 0)
            flag = 0;
    }
}

// 0x4556E0 — split every "line1\nline2" label of the columns (+0x9C) and of
// the row cells (+0x84) into its two line buffers.
WIP_FUNC(0x4556E0) // ~109 diff lines: logic/layout right; orig keeps this in ebx and the cell offset in ebp with extra induction vars (permute.py: no gain)
void C_TribeTechHelpScreen::M_4556E0()
{
    int i;
    for (i = 0; i < colCount_7f8; i++) {
        if (cols_7fc[i].f214 == 1) {
            char* p = strchr(cols_7fc[i].name_9c, '\n');
            if (p == 0) {
                strcpy(cols_7fc[i].line1_114, cols_7fc[i].name_9c);
            } else {
                strncpy(cols_7fc[i].line1_114, cols_7fc[i].name_9c, p - cols_7fc[i].name_9c);
                strcpy(cols_7fc[i].line2_18c, p + 1);
            }
        }
    }
    for (i = 0; i < rowCount_800; i++) {
        for (int g = 0; g < 5; g++) {
            for (int k = 0; k < 5; k++) {
                if (rows_804[i].cell[g][k].f1fc != 0) {
                    char* p = strchr(rows_804[i].cell[g][k].name_84, '\n');
                    if (p == 0) {
                        strcpy(rows_804[i].cell[g][k].line1_fc, rows_804[i].cell[g][k].name_84);
                    } else {
                        strncpy(rows_804[i].cell[g][k].line1_fc, rows_804[i].cell[g][k].name_84, p - rows_804[i].cell[g][k].name_84);
                        strcpy(rows_804[i].cell[g][k].line2_174, p + 1);
                    }
                }
            }
        }
    }
}

// 0x456310 — sum 0x456360 over a prerequisite list.
MATCH_FUNC(0x456310)
int C_TribeTechHelpScreen::M_456310(TTechReqList* list)
{
    int sum = 0;
    if (list == 0)
        return 0;
    for (int i = 0; i < list->count_c; i++) {
        int id = list->ids_10[i];
        sum += M_456360(id);
    }
    return sum;
}

// 0x456360 — boxes a tech needs: its column span (0x594E10) over the per-box
// width (0x5532F0), rounded up, at least 1; 0 when the record is missing.
// WIP: register roles only (orig this in edi, width in esi; ours swapped);
// permute.py no gain.
WIP_FUNC(0x456360)
int C_TribeTechHelpScreen::M_456360(int id)
{
    int per = C_cluster_456360::Get_5532F0();
    S5953D0Rec* rec = tech_80c->Find_5953D0(id);
    if (rec == 0)
        return 0;
    int n = tech_80c->M_594E10(rec);
    int q = n % per > 0 ? n / per + 1 : n / per;
    if (q <= 0)
        q = 1;
    return q;
}

// 0x4563C0 — insert a node-A after prev (or at the head).
MATCH_FUNC(0x4563C0)
void C_TribeTechHelpScreen::M_4563C0(TTechNodeA* prev, TTechNodeA* node)
{
    if (node == 0)
        return;
    if (prev == 0) {
        if (headA_81c == 0) {
            headA_81c = node;
            tailA_820 = node;
            return;
        }
        node->next = headA_81c;
        headA_81c = node;
        return;
    }
    node->next = prev->next;
    prev->next = node;
    if (node->next == 0)
        tailA_820 = node;
}

// 0x456410 — insert a node-B after prev (or at the head).
MATCH_FUNC(0x456410)
void C_TribeTechHelpScreen::M_456410(TTechNodeB* prev, TTechNodeB* node)
{
    if (node == 0)
        return;
    if (prev == 0) {
        if (headB_824 == 0) {
            headB_824 = node;
            tailB_828 = node;
            return;
        }
        node->next = headB_824;
        headB_824 = node;
        return;
    }
    node->next = prev->next;
    prev->next = node;
    if (node->next == 0)
        tailB_828 = node;
}

// 0x456470 — build the 0x456360(rec) node-A boxes for one record after prev;
// the middle one gets kind 1, the rest kind 2. Returns the last node.
WIP_FUNC(0x456470) // ~69 diff lines: orig pushes ebp/edi before the 0x456360 call and keeps the count in edi first; if/else duplicated so the calls cross-jump like the original (a plain if/else merges into one call)
TTechNodeA* C_TribeTechHelpScreen::M_456470(int a1, int* a2, TTechNodeA* prev, S5953D0Rec* rec, int a5)
{
    TTechNodeA* node = 0;
    if (rec == 0)
        return 0;
    int n = M_456360(rec->field_0);
    int half = n - n / 2;
    if (half <= 0)
        half = 1;
    for (int i = 0; i < n;) {
        i++;
        if (i == half) {
            node = M_456540(a1, *a2, rec, 1, a5);
            (*a2)++;
            M_4563C0(prev, node);
            prev = node;
        } else {
            node = M_456540(a1, *a2, rec, 2, a5);
            (*a2)++;
            M_4563C0(prev, node);
            prev = node;
        }
    }
    return node;
}

// 0x456540 — allocate and fill a node-A for record rec.
MATCH_FUNC(0x456540)
TTechNodeA* C_TribeTechHelpScreen::M_456540(int a1, int a2, S5953D0Rec* rec, int kind, int a5)
{
    TTechNodeA* n = (TTechNodeA*)sub_5F8FF0(1, 0x60);
    n->f0 = a2;
    n->f4 = rec->field_0;
    n->f18 = rec->f8;
    n->f1c = rec->fc;
    if (rec->count_10 <= 0)
        n->f20 = 0;
    else
        n->f20 = 1;
    int i;
    for (i = 0; i < 5; i++)
        n->prereq[i] = -1;
    for (i = 0; i < 5; i++) {
        if (i >= rec->count_10)
            break;
        n->prereq[i] = rec->list_14[i];
    }
    int idx = tech_80c->M_595580(rec);
    if (idx >= 0) {
        n->f38 = 1;
        n->f40 = idx;
        S5953D0Rec* r = tech_80c->Find_5953D0(idx);
        if (r != 0)
            n->f3c = tech_80c->M_595500(r);
        else
            n->f3c = -1;
    } else {
        n->f38 = 0;
        n->f40 = -1;
        n->f3c = -1;
    }
    n->childCount = 0;
    n->f44 = a1;
    n->f10 = rec->b7c;
    n->f14 = kind;
    n->f8 = tech_80c->M_595500(rec);
    for (i = 0; i < 5; i++)
        n->child[i] = 0;
    n->next = 0;
    return n;
}

// 0x456650 — allocate and fill a node-B under parent.
MATCH_FUNC(0x456650)
TTechNodeB* C_TribeTechHelpScreen::M_456650(int a1, S5953D0Rec* rec, TTechNodeA* parent, int a4)
{
    TTechNodeB* n = (TTechNodeB*)sub_5F8FF0(1, 0x538);
    n->f0 = a1;
    n->f4 = parent->f0;
    n->fc = rec->field_0;
    n->f52c = a4;
    n->parent = parent;
    n->f10 = tech_80c->M_595500(rec);
    n->f14 = rec->b7c;
    n->f8 = -1;
    M_456820(parent, n);
    parent->childCount++;
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            n->t7c[i][j] = 1;
            n->te0[i][j] = 0;
            n->t144[i][j] = -1;
            n->t1a8[i][j] = -1;
            n->t18[i][j] = -1;
            n->t20c[i][j] = 0;
            n->t270[i][j] = 0;
            n->t2d4[i][j] = -1;
            n->t338[i][j] = -1;
            n->t39c[i][j] = -1;
            n->t400[i][j] = 0;
            n->t464[i][j] = -1;
            n->t4c8[i][j] = -1;
        }
    }
    n->next = 0;
    return n;
}

// 0x456730 — is v in the +0x908 table?
MATCH_FUNC(0x456730)
int C_TribeTechHelpScreen::M_456730(int v)
{
    int r = 0;
    for (int i = 0; i < 150; i++)
        if (arr_908[i] == v) {
            r = 1;
            break;
        }
    return r;
}

// 0x456760 — is v in the +0xB60 table?
MATCH_FUNC(0x456760)
int C_TribeTechHelpScreen::M_456760(int v)
{
    int r = 0;
    for (int i = 0; i < 150; i++)
        if (arr_b60[i] == v) {
            r = 1;
            break;
        }
    return r;
}

// 0x456790 / 0x4567C0 — put v in the first free (<= 0) slot of the +0xB60 /
// +0x908 table.
MATCH_FUNC(0x456790)
void C_TribeTechHelpScreen::M_456790(int v)
{
    for (int i = 0; i < 0x96; i++)
        if (arr_b60[i] <= 0) {
            arr_b60[i] = v;
            return;
        }
}

MATCH_FUNC(0x4567C0)
void C_TribeTechHelpScreen::M_4567C0(int v)
{
    for (int i = 0; i < 0x96; i++)
        if (arr_908[i] <= 0) {
            arr_908[i] = v;
            return;
        }
}

// 0x4567F0 — put v in the first free (<= 0) slot of the +0x840 table;
// returns that index (50 when full).
MATCH_FUNC(0x4567F0)
int C_TribeTechHelpScreen::Add_4567F0(int v)
{
    int i;
    for (i = 0; i < 50; i++) {
        if (this->vals_840[i] <= 0) {
            this->vals_840[i] = v;
            break;
        }
    }
    return i;
}

// 0x456820 — store child in node->child[node->childCount] (bounds 0..4).
MATCH_FUNC(0x456820)
void C_TribeTechHelpScreen::M_456820(TTechNodeA* node, TTechNodeB* child)
{
    if (node != 0 && node->childCount >= 0 && node->childCount < 5)
        node->child[node->childCount] = child;
}

// 0x456980 — height of a row box: base part when the row matches *a1, plus
// one line per cell of the matching column whose kind is 3, 4 or 5.
MATCH_FUNC(0x456980)
short C_TribeTechHelpScreen::M_456980(int* a1, TTechRow* row)
{
    int h = 0;
    int cnt = 0;
    if (row->f10 == *a1)
        h = (fe48 + 8) * row->f14;
    int col = M_456B10(a1);
    if (col < 0)
        return h;
    for (int i = 0; i < 5; i++) {
        int k = row->cell[col][i].f1fc;
        if (k == 4 || k == 3 || k == 5)
            cnt++;
    }
    return (fe50 + 8) * cnt + h;
}

// 0x456A10 — scroll x by d, clamped to [content-extent, 0]; returns |moved|.
MATCH_FUNC(0x456A10)
int C_TribeTechHelpScreen::M_456A10(int d)
{
    int old = fee4;
    fee4 += d;
    if (fdd0 - fdb8 < -fee4)
        fee4 = fdb8 - fdd0;
    if (fee4 > 0)
        fee4 = 0;
    return abs(old - fee4);
}

// 0x456A70 — set the x scroll, clamped to [content-extent, 0].
MATCH_FUNC(0x456A70)
int C_TribeTechHelpScreen::M_456A70(int v)
{
    fee4 = v;
    if (fdd0 - fdb8 < -v)
        fee4 = fdb8 - fdd0;
    if (fee4 > 0)
        fee4 = 0;
    return fee4;
}

// 0x456AC0 — set the y scroll, clamped to [content-extent, 0].
MATCH_FUNC(0x456AC0)
int C_TribeTechHelpScreen::M_456AC0(int v)
{
    fee8 = v;
    if (fdd4 - fdbc < -v)
        fee8 = fdbc - fdd4;
    if (fee8 > 0)
        fee8 = 0;
    return fee8;
}

// 0x456B60 — place tech a10 in cell (col of a9, row a4) of node a7 (or of the
// first free node from a5 up to a6), then recurse over its children.
MATCH_FUNC(0x456B60)
int C_TribeTechHelpScreen::M_456B60(int a1, int a2, int a3, int a4, TTechNodeB* a5, TTechNodeB* a6,
                                    TTechNodeB* a7, int* a8, int* a9, S595420* a10)
{
    int result = 0;
    if (a5 == 0 || a8 == 0 || a9 == 0 || a10 == 0)
        return 0;
    if (a4 < 0 || a4 >= 5)
        return 0;
    int col = M_456B10(a9);
    if (col < 0)
        return 0;
    if (a5->fc != *a8)
        return 0;
    if (M_456730(a10->field_0) == 1)
        return 0;
    TTechNodeB* nb = a7;
    if (nb != 0) {
        if (nb->t18[col][a4] <= 0) {
            if (nb->f52c == 0)
                nb->f52c = 3;
            else if (nb->f52c != 3)
                nb->f52c = 5;
            nb->t18[col][a4] = a10->field_0;
            nb->t7c[col][a4] = a10->f8;
            nb->t20c[col][a4] = a10->fc;
            nb->te0[col][a4] = 3;
            nb->t1a8[col][a4] = a10->f14;
            nb->t270[col][a4] = 1;
            nb->t2d4[col][a4] = a3;
            nb->t338[col][a4] = a1;
            nb->t39c[col][a4] = a2;
            M_4567C0(a10->field_0);
            result = 1;
            if (a10->field_0 == 0x53)
                nb->t20c[col][a4] = 2;
            for (int k = a1 + 1; k < col; k++)
                for (int m = 0; m < 5; m++)
                    nb->te0[k][m] = 6;
        }
    } else {
        for (nb = a5; nb != 0; nb = nb->next) {
            if (nb->t18[col][a4] <= 0 && nb->te0[col][a4] == 0)
                goto found;
            if (nb == a6)
                break;
        }
        goto tail;
found:
        if (nb->f52c == 0)
            nb->f52c = 3;
        else if (nb->f52c != 3)
            nb->f52c = 5;
        nb->t18[col][a4] = a10->field_0;
        nb->t7c[col][a4] = a10->f8;
        nb->t20c[col][a4] = a10->fc;
        nb->te0[col][a4] = 3;
        nb->t1a8[col][a4] = a10->f14;
        nb->t270[col][a4] = 0;
        nb->t2d4[col][a4] = -1;
        nb->t338[col][a4] = -1;
        nb->t39c[col][a4] = -1;
        M_4567C0(a10->field_0);
        result = 1;
        if (a10->field_0 == 0x53)
            nb->t20c[col][a4] = 2;
    }
tail:
    if (a10->count_18 < 1)
        return result;
    if (nb == 0)
        return result;
    int first = 0;
    for (int i = 0; i < a10->count_18; i++) {
        int id = a10->list_1c[i];
        S595420* ch = tech_80c->Find_595420(id);
        if (ch == 0)
            continue;
        S5953D0Rec* r = tech_80c->Find_5953D0(tech_80c->M_595540(ch));
        if (r == 0)
            continue;
        if (r->field_0 != *a8)
            continue;
        if (first == 0) {
            nb->t270[col][a4] = 1;
            int v = tech_80c->M_5954C0(ch);
            if (*a9 == v) {
                result = M_456B60(M_456B10(a9), a4, a10->field_0, a4 + 1, a5, a6, nb, a8, a9, ch);
            } else {
                S595380Rec* r2 = tech_80c->Find_595380(v);
                if (r2 != 0)
                    result = M_456B60(M_456B10(a9), 0, a10->field_0, 0, a5, a6, nb, a8, (int*)r2, ch);
            }
            first = 1;
        } else {
            if (a5 == a6 || a6 == 0)
                continue;
            int v = tech_80c->M_5954C0(ch);
            if (*a9 == v) {
                result = M_456B60(M_456B10(a9), a4, a10->field_0, a4 + 1, a5->next, a6, 0, a8, a9, ch);
            } else {
                S595380Rec* r2 = tech_80c->Find_595380(v);
                if (r2 != 0)
                    result = M_456B60(M_456B10(a9), 0, a10->field_0, 0, a5->next, a6, 0, a8, (int*)r2, ch);
            }
        }
    }
    return result;
}
