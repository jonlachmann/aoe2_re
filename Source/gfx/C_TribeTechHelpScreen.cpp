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

// 0x451860 — mouse press: over a tree item (0x4598F0) arm the hover popup
// for it, show the popup panel and redraw; then the panel_ez handler.
MATCH_FUNC(0x451860)
int C_TribeTechHelpScreen::Mouse_451860(int a1, int x, int y, int a4, int a5)
{
    if (M_4598F0(x, y) == 1) {
        fe20 = 1;
        fe40 = 1;
        fe44 = fe18;
        fe28 = 0;
        popup_1c7c->slot_05(1);
        fddc = 0;
        slot_08(1);
    }
    return M_4A3370(a1, x, y, a4, a5);
}

// 0x4518E0 — mouse move: leaving the armed item (0x4596A0) drops the hover
// state and hides the popup; then the panel_ez handler 0x4A6570.
MATCH_FUNC(0x4518E0)
int C_TribeTechHelpScreen::Move_4518E0(int x, int y, int a3, int a4)
{
    fe28 = 0;
    if (fe20 == 1 && M_4596A0(x, y) != fe18) {
        fe40 = 0;
        fe44 = 0;
        fe18 = 0;
        fe20 = 0;
        fe28 = 0;
        fe34 = 0;
        fe38 = 0;
        popup_1c7c->slot_05(0);
        fddc = 0;
        slot_08(1);
    }
    return M_4A6570(x, y, a3, a4);
}

// 0x451970 — key: the tech-tree hotkey (0x2B) or Esc closes the screen back
// to the +0x808 panel (unpausing first).
#include "sim/C_vt62C1E0.hpp"
#include "game/C_global_6645C4.hpp"
#include "ui/C_cluster_49F630.hpp"
#include "ui/C_vt621F6C_views.hpp"
MATCH_FUNC(0x451970)
int C_TribeTechHelpScreen::Key_451970(int key, int a2, int alt, int ctrl, int shift)
{
    int cmd = ((C_global_6645C4*)g_6645c4->Get_5BC9B0())->Find_472FB0(1, key, ctrl, alt, shift);
    if (cmd == 0x2b) {
        if (g_6645c4->Get9A9_4217B0() == 1 && !g_6645c4->field_B3C)
            g_6645c4->Hook_41F730(0, 0);
        g_66EA48.M_49F770((char*)((S4A2060*)f808)->Get_4A2060(), 0);
        g_66EA48.M_49F960("One Button Tech Tree Screen");
    }
    if (key == 0x1b && cmd != 0x2b) {
        if (g_6645c4->Get9A9_4217B0() == 1 && !g_6645c4->field_B3C)
            g_6645c4->Hook_41F730(0, 0);
        g_66EA48.M_49F770((char*)((S4A2060*)f808)->Get_4A2060(), 0);
        g_66EA48.M_49F960("One Button Tech Tree Screen");
    }
    return 0;
}

#ifndef MATCHED_NATIVE
// 0x451A60 — idle tick: refresh (0x459400), arrow-key scroll (0x451BA0),
// then the hover timer: a cursor resting 500 ms on a tree item opens its
// popup; finally the panel base tick and the +0x808 panel's slot 19.
// local view kept: the app's +0x24 config object is kept as an int.
#include <string.h>
struct T451A60Point { int x, y; };
struct T451A60Cfg { char pad_00[0x8c8]; int left_8c8; };
extern "C" __declspec(dllimport) int __stdcall GetCursorPos(T451A60Point* pt);
extern "C" __declspec(dllimport) unsigned long __stdcall timeGetTime();
extern "C" __declspec(dllimport) void* __stdcall GetForegroundWindow();
extern "C" __declspec(dllimport) int __stdcall GetKeyboardState(unsigned char* keys);
extern "C" int __cdecl sub_5FCA14();
MATCH_FUNC(0x451A60)
int C_TribeTechHelpScreen::Idle_451A60()
{
    T451A60Point pt;
    M_459400();
    Scroll_451BA0();
    GetCursorPos(&pt);
    int x = pt.x - ((T451A60Cfg*)g_6645c4->field_24)->left_8c8;
    int y = pt.y;
    if (fe28 == 0) {
        if (fe34 == x && fe38 == y) {
            if (fe20 != 1 && M_4596A0(x, y)) {
                fe24 = timeGetTime();
                fe28 = 1;
            }
        } else {
            fe34 = x;
            fe38 = y;
        }
    } else if (fe28 == 1 && timeGetTime() - fe24 >= 500) {
        M_4598F0(x, y);
        fe20 = 1;
        fe40 = 1;
        fe44 = fe18;
        fe28 = 0;
        fe34 = x;
        fe38 = y;
        popup_1c7c->slot_05(1);
        fddc = 0;
        slot_08(1);
    }
    int r = M_4A1160();
    if (f808)
        ((C_vt621F6C*)f808)->slot_19();
    return r;
}

// 0x451BA0 — arrow-key scrolling while this window is in front (and the
// close-program dialog is not up): left/right held scroll by elapsed time
// (capped at 128) through 0x456A10; a scroll drops the hover popup and
// re-lays the view (0x45A1D0).
// WIP: ~56 diff lines: the original pushes ebp only around the timed block and keeps
// fde4 in edi / now in ebp (ours swaps them); an inline helper for the block did not help.
WIP_FUNC(0x451BA0)
int C_TribeTechHelpScreen::Scroll_451BA0()
{
    unsigned char keys[256];
    short dir;
    int moved;
    if (GetForegroundWindow() != field_20->hwnd_4 || !field_78) {
        fde4 = 0;
        return 0;
    }
    if (field_3c && ((S4A2060*)field_3c)->Get_4A2060()
        && !strcmp((char*)((S4A2060*)field_3c)->Get_4A2060(), "CloseProgramDialog")) {
        fde4 = 0;
        return 0;
    }
    GetKeyboardState(keys);
    moved = 0;
    if (keys[0x25] > 1)
        dir = -1;
    else if (keys[0x27] > 1)
        dir = 1;
    else {
        fde4 = 0;
        goto done;
    }
    {
        unsigned long now = timeGetTime();
        unsigned long el = now - fde8;
        if (!fde4 || el >= 0x1b) {
            int step = (int)((float)el / fdfc * fdf8);
            if (step > 0x80)
                step = 0x80;
            if (!fde4)
                fde4 = 1;
            fe04 = 0;
            fe00 = 0;
            if (dir == -1) {
                fe04 = M_456A10(step);
                fe08 = 1;
                fde8 = now;
                moved = 1;
            } else {
                if (dir == 1) {
                    fe04 = M_456A10(-step);
                    fe08 = 2;
                }
                fde8 = now;
                moved = 1;
            }
        }
    }
    if (!dir)
        fde4 = 0;
done:
    if (moved && fe04 > 0) {
        fe28 = 0;
        fe18 = 0;
        fe40 = 0;
        fe44 = 0;
        fe34 = 0;
        fe38 = 0;
        if (fe20 == 1) {
            popup_1c7c->slot_05(0);
            fddc = 0;
            fe20 = 0;
        } else {
            fddc = 1;
        }
        fe1c = 0;
        M_45A1D0();
        slot_08(1);
    }
    return moved;
}
#endif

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

// 0x456B10 — column (0..4) of the tech-data 0x90-row whose id is *id, or -1.
MATCH_FUNC(0x456B10)
int C_TribeTechHelpScreen::M_456B10(int* id)
{
    int r = -1;
    if (!id)
        return -1;
    int i;
    for (i = 0; i < 5; i++) {
        if (tech_80c->arr_4[i].field_0 == *id) {
            r = i;
            break;
        }
    }
    if (r >= 5)
        r = -1;
    return r;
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

// 0x457460 — can the unit chain of rec be placed from cell (col of colRec,
// row) of node (prevRow/id: the caller's cell, unused): 1 when that cell is free, else recurse into the first child
// whose parent is *parent (same column: next row; other column: row 0).
// WIP: ~30 diff lines: the zero-trip loop exit picks a later return block and the
// recursive call loads row late (ours early); goto/break/return shapes all compile alike.
WIP_FUNC(0x457460)
int C_TribeTechHelpScreen::M_457460(int col, int prevRow, int id, int row, TTechNodeB* node,
                                   int* parent, int* colRec, S595470Rec* rec)
{
    int result = 0;
    if (!node || !parent || !colRec || !rec || row < 0 || row >= 5)
        return 0;
    int c = M_456B10(colRec);
    if (c < 0)
        return 0;
    if (node->fc != *parent)
        return 0;
    if (!node->te0[c][row])
        result = 1;
    if (rec->count_20 < 1)
        return result;
    S595470Rec* ch;
    for (int i = 0; i < rec->count_20; i++) {
        ch = tech_80c->Find_595470(rec->list_24[i]);
        if (ch) {
            S5953D0Rec* q = tech_80c->Find_5953D0(tech_80c->M_595560(ch));
            if (q && q->field_0 == *parent)
                goto found;
        }
    }
    return result;
found:
    int v = tech_80c->M_595500((S5953D0Rec*)ch);
    if (*colRec == v) {
        result = M_457460(M_456B10(colRec), row, rec->field_0, row + 1, node, parent, colRec, ch);
    } else {
        S595380Rec* r2 = tech_80c->Find_595380(v);
        if (r2)
            result = M_457460(M_456B10(colRec), 0, rec->field_0, 0, node, parent, (int*)r2, ch);
    }
    return result;
}

// 0x4575E0 — can the tech chain of rec be placed from cell (col of colRec,
// row) of node (prevRow/id: the caller's cell, unused): 1 when that cell is free, else recurse into the first child
// whose parent is *parent (same column: next row; other column: row 0).
// WIP: ~30 diff lines: the zero-trip loop exit picks a later return block and the
// recursive call loads row late (ours early); goto/break/return shapes all compile alike.
WIP_FUNC(0x4575E0)
int C_TribeTechHelpScreen::M_4575E0(int col, int prevRow, int id, int row, TTechNodeB* node,
                                   int* parent, int* colRec, S595420* rec)
{
    int result = 0;
    if (!node || !parent || !colRec || !rec || row < 0 || row >= 5)
        return 0;
    int c = M_456B10(colRec);
    if (c < 0)
        return 0;
    if (node->fc != *parent)
        return 0;
    if (!node->te0[c][row])
        result = 1;
    if (rec->count_18 < 1)
        return result;
    S595420* ch;
    for (int i = 0; i < rec->count_18; i++) {
        ch = tech_80c->Find_595420(rec->list_1c[i]);
        if (ch) {
            S5953D0Rec* q = tech_80c->Find_5953D0(tech_80c->M_595540(ch));
            if (q && q->field_0 == *parent)
                goto found;
        }
    }
    return result;
found:
    int v = tech_80c->M_5954C0(ch);
    if (*colRec == v) {
        result = M_4575E0(M_456B10(colRec), row, rec->field_0, row + 1, node, parent, colRec, ch);
    } else {
        S595380Rec* r2 = tech_80c->Find_595380(v);
        if (r2)
            result = M_4575E0(M_456B10(colRec), 0, rec->field_0, 0, node, parent, (int*)r2, ch);
    }
    return result;
}

// 0x45B540 — slot +0x64 (WM_USER): message 0x17D2 closes the screen back to
// the +0x808 panel; the message goes to that panel first, else to the
// screen base handler.
MATCH_FUNC(0x45B540)
int C_TribeTechHelpScreen::User_45B540(unsigned msg, int a2)
{
    if (msg == 0x17d2) {
        g_66EA48.M_49F770((char*)((S4A2060*)f808)->Get_4A2060(), 0);
        g_66EA48.M_49F960("One Button Tech Tree Screen");
    }
    if (f808) {
        int r = ((C_vt621F6C*)f808)->slot_25(msg, a2);
        if (r)
            return r;
    }
    return M_4364F0(msg, a2);
}

// 0x45B5A0 — slot +0x48 input: WM_CLOSE (0x10) during a game opens the
// "CloseProgramDialog" quit box once; else the panel base dispatcher.
MATCH_FUNC(0x45B5A0)
int C_TribeTechHelpScreen::Input_45B5A0(int a1, unsigned msg, unsigned a3, int a4)
{
    if (msg == 0x10 && player_814 && fde0 != 1) {
        fde0 = 1;
        M_4A5E50(0xc1d, "CloseProgramDialog", 0x1c2, 0x64);
        return 1;
    }
    return C_vt621F6C::M_4A0CD0(a1, msg, a3, a4);
}
