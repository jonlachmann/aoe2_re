#include "C_scr_game.hpp"
#include "C_pnl_lst.hpp"

extern "C" __declspec(dllimport) unsigned long __stdcall timeGetTime(void);

extern "C" __declspec(dllimport) int __stdcall IsIconic(void* hwnd);
extern "C" __declspec(dllimport) short __stdcall GetKeyState(int vk);
extern int g_74067C;          // close-request latch (WM_CLOSE seen once)

// 0x4B28B0 — validate the requested row against the +0x100 owner's chain, then
// (when the +0xF8 child exists) dispatch owner slot +0x11C with the +0x104 row
// word and hand the pointer plus 0 to the child's +0xFC slot.
MATCH_FUNC(0x4B28B0)
int SGPnl::M_4B28B0(int a)
{
    if (((C_pnl_lst*)field_100)->M_4B6840(a))
    {
        if (field_f8 != 0)
            ((C_pnl_lst*)field_f8)->slot_63(
                (int)((C_pnl_lst*)field_100)->slot_71(
                    ((C_pnl_lst*)field_100)->M_4BCE60()), 0);
        return 1;
    }
    return 0;
}

// 0x4DA4B0 — a panel's rect changed: when the focused panel of the 0x66EA48
// panel system overlaps it (either rect has an edge inside or spanning the
// other on both axes), forward to the focused panel's slot +0x20.
struct SGOvRect_4DA4B0 { int left, top, right, bottom; };
class SGOvPanel_4DA4B0 {
public:
    virtual void s00(); virtual void s04(); virtual void s08(); virtual void s0c();
    virtual void s10(); virtual void s14(); virtual void s18(); virtual void s1c();
    virtual void Redraw_20(int a);
    char pad_04[0x24 - 4];
    SGOvRect_4DA4B0 rect_24;      // +0x24
};


// 0x49ADC0 — pass the dword at +0 to the CRT-backed helper.
extern void __cdecl sub_5F90B0(void* p);

// 0x4DA4A0 — thiscall forwarder to 0x4A08C0.
class T4A08C0 {
public:
    void Other_4A08C0(int a1);
};
class S4DA4A0 {
public:
    void M_4DA4A0(int a1);
};

// 0x4DC7B0 — thiscall forwarder to 0x4364F0 with two stacked arguments.
class T4364F0 {
public:
    void Other_4364F0(int a1, int a2);
};
class S4DC7B0 {
public:
    void M_4DC7B0(int a1, int a2);
};

class Td4d9b10 {
public:
    void Other_4d9b10();
};
class Sd4D9AF0 {
public:
    Sd4D9AF0* D_4D9AF0(int flags);
};
MATCH_FUNC(0x4D9AF0)
Sd4D9AF0* Sd4D9AF0::D_4D9AF0(int flags)
{
    ((Td4d9b10*)this)->Other_4d9b10();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}
MATCH_FUNC(0x4DA4A0)
void S4DA4A0::M_4DA4A0(int a1)
{
    ((T4A08C0*)this)->Other_4A08C0(a1);
}
MATCH_FUNC(0x4DC7B0)
void S4DC7B0::M_4DC7B0(int a1, int a2)
{
    ((T4364F0*)this)->Other_4364F0(a1, a2);
}

MATCH_FUNC(0x4DA4B0)
void C_scr_game::Overlap_4DA4B0(SGOvPanel_4DA4B0* p, int unused, int arg)
{
    SGOvPanel_4DA4B0* cur = (SGOvPanel_4DA4B0*)g_66EA48.Get_47DA00();
    (void)unused;
    if (cur != 0) {
        SGOvRect_4DA4B0 a = p->rect_24;
        SGOvRect_4DA4B0 b = cur->rect_24;
        if ((((b.left >= a.left && b.left <= a.right)
              || (b.right >= a.left && b.right <= a.right)
              || (b.left < a.left && b.right > a.right))
             && ((b.top >= a.top && b.top <= a.bottom)
                 || (b.bottom >= a.top && b.bottom <= a.bottom)
                 || (b.top < a.top && b.bottom > a.bottom)))
            || (((a.left >= b.left && a.left <= b.right)
                 || (a.right >= b.left && a.right <= b.right)
                 || (a.left < b.left && a.right > b.right))
                && ((a.top >= b.top && a.top <= b.bottom)
                    || (a.bottom >= b.top && a.bottom <= b.bottom)
                    || (a.top < b.top && a.bottom > b.bottom))))
            cur->Redraw_20(arg);
    }
}

// 0x4DB5A0 - game-screen draw: on a pending redraw (+0x38) re-flag the
// children (all of them only when a full redraw is due: +0x38 == 2, the view
// has 0x40B630 set, or the quick-message / help dialog has focus), then draw
// every child (or just the focused one) and report the non-view/map draw time
// to the app timing slot 0x15.
MATCH_FUNC(0x4DB5A0)
int C_scr_game::Draw_4DB5A0()
{
#ifndef MATCHED_NATIVE
    if (win_20 == 0 || visible_70 == 0 || active_6c == 0 || g_6645c4->field_30 == 0
        || IsIconic(win_20->hwnd_4))
        return 0;
    unsigned start = timeGetTime();
    int all;
    if (redraw_38 == 2 || view_1064->M_40B630()
        || f3c == g_66EA48.M_49F630("Send Quick Message Dialog")
        || f3c == g_66EA48.M_49F630("Help Dialog"))
        all = 1;
    else
        all = 0;
    if (redraw_38) {
        if (all) {
            for (SGDrawNode* n = children_58; n; n = n->next)
                n->obj->V_20(redraw_38);
            if (parent_40 && parent_40->f7c)
                parent_40->V_24(this, this, redraw_38);
            ((SGDrawPnl*)this)->V_30();
        }
        redraw_38 = 0;
        drawing_84 = 1;
    }
    unsigned total = timeGetTime() - start;
    for (SGDrawNode* n = children_58; n; n = n->next) {
        unsigned t0 = timeGetTime();
        SGDrawPnl* p = n->obj;
        if (all || (int)p == f3c)
            p->V_54();
        unsigned dt = timeGetTime() - t0;
        if (p != (SGDrawPnl*)view_1064 && p != (SGDrawPnl*)map_1068)
            total += dt;
    }
    g_6645c4->Add_41C800(0x15, total);
    drawing_84 = 0;
    return 0;
#else
    return 0;
#endif
}

// 0x4DB730 - game-screen slot 19 (+0x4C) idle update: run the app's 0x421EC0
// hook when app+0x200 is clear, terrain music + tooltip in game modes 4/6,
// 0x4E6430 when +0x17B8 is set, the button flash, then the panel-base tick.
MATCH_FUNC(0x4DB730)
int C_scr_game::Update_4DB730()
{
#ifndef MATCHED_NATIVE
    if (g_6645c4->field_200 == 0)
        g_6645c4->Hook_421EC0();
    if (g_6645c4->field_1D8 == 4 || g_6645c4->field_1D8 == 6) {
        TerrainMusic_4E1E10();
        UpdateTip_4E1FD0();
    }
    if (f17b8)
        M_4E6430();
    Flash_4E6480();
    return ((C_vt621F6C*)this)->M_4A1160();
#else
    return 0;
#endif
}

// 0x4DB890 - per-frame game-screen tick (called from the app idle tick
// 0x5BB2D0 via app+0x149C). Rate-limited by +0x1204/+0x1208; runs the world
// update once (twice when g_6542C4 is set, the 0x42D470-indexed value is in
// 0x43..0x7D and the 0x41C880/0x41C8E0 : 0x41C8A0 ratio is <= 2), handles the game-over
// transition (won/lost screen, won.wav/lost.wav), then redraws the view/map
// panels on their own intervals when this screen is on top.
// Structure and length match (2369 bytes); the remaining diff is a pure
// register-rotation phase: from +0x1B2 on the original picks eax where we pick
// edx (first temp after the +0xD0 virtual call), and the vptr/temp registers
// of every later virtual call / time compare alternate the other way round.
// The third `new` uses g_6543C4 (the same "lost.wav") so VC6 does not
// cross-jump it into the first one; the original keeps the three apart.
// Also tried (identical output): nested `if (won||st==4) { if (52c) }`,
// unsigned char st, dropping the `now` block, an SGRpt* local for field_90.
WIP_FUNC(0x4DB890)
void C_scr_game::Tick_4DB890()
{
#ifndef MATCHED_NATIVE
    unsigned total = 0;
    if (timeGetTime() - last_1208 < interval_1204)
        return;
    int mode = g_6645c4->field_1D8;
    if ((char)mode != 6) {
        int count;
        if (g_6645c4->Get9AA_4217C0()) {
            unsigned a = g_6645c4->M_41C8A0(3);
            a += g_6645c4->M_41C8A0(2);
            unsigned b;
            if (!g_6645c4->Get_41C8E0() || (b = g_6645c4->M_41C880(1) / g_6645c4->Get_41C8E0()) == 0)
                b = 1;
            unsigned v = g_664520->field_15f8->arr_1bc[g_664520->M_42D470()];
            if (g_6542C4 != 0 && v >= 0x43 && v <= 0x7d && (float)b / (float)a <= 2.0f)
                count = 2;
            else
                count = 1;
            g_6645c4->M_41C860(2, 0);
            g_6645c4->M_41C860(3, 0);
        } else {
            count = 1;
        }
        for (int i = 0; i < count; i++) {
            unsigned t0 = timeGetTime();
            char st;
            if (g_740684) {
                st = 0;
                g_6645c4->slot03_41BC00(6);
            } else if (over_17a4 == 0) {
                st = game_1200->V_D0();
                if ((won_17a8 || st == 4) && g_664520->field_1610->field_52c)
                    g_664520->M_428460(0x17cb);
                if (won_17a8)
                    st = 4;
                if (g_6645B4)
                    return;
                if (st == 1 || st == 4) {
                    over_17a4 = 1;
                    if (st == 4)
                        won_17a8 = 1;
                    view_1064->V_104();
                    view_1064->M_5D40F0(-1, -1, -1, -1);
                    g_6645c4->slot_004(0, 0);
                    M_4E4080();
                    if (g_6645c4->Get9AA_4217C0())
                        game_1200->M_5CD6B0();
                }
            } else {
                st = won_17a8 ? 4 : 1;
                if (g_6645c4->field_90)
                    ((SGRpt*)g_6645c4->field_90)->M_520F10();
            }
            if (g_6645B4)
                return;
            {
            unsigned now = timeGetTime();
            last_1208 = now;
            if (game_1200->f18 > 0) {
                g_6645c4->Add_41C800(1, now - t0);
                g_6645c4->Inc_41C840();
            }
            }
            if (f1794) {
                M_4E0110();
                f1794 = 0;
            }
            if (f17a0)
                M_4E40D0();
            if (player_1214 != ((SGPlayer*)g_6645c4->M_41F840())->id_1a4
                || val_1218 != ((SGPlayer*)g_6645c4->M_41F840())->val_24c) {
                pnl_1070->M_5A78A0(((SGPlayer*)g_6645c4->M_41F840())->id_1a4);
                M_4DF6B0();
            }
            if (g_740684 == 0) {
                if (st == 1 || st == 4
                    || (!M_4E85F0() && game_1200->objs_4c[game_1200->cur_94]->state_a2 == 2)
                    || f1730 == 1) {
                    if (g_6645c4->field_90)
                        ((SGRpt*)g_6645c4->field_90)->M_520F10();
                    if ((char)mode != 5) {
                        M_4E2C00();
                        M_4E4080();
                        pnl_1128->M_4B70F0();
                        for (int k = 0; k < 3; k++)
                            pnl_11f4[k]->M_4B70F0();
                        pnl_1164->M_4B70F0();
                        pnl_1168->M_4B70F0();
                        pnl_116c->M_4B70F0();
                        pnl_1170->M_4B70F0();
                        pnl_1174->M_4B70F0();
                        pnl_1178->M_4B70F0();
                        g_6645c4->slot03_41BC00(5);
                        if (g_66EA48.Get_48F970())
                            ((SGPnl*)g_66EA48.Get_48F970())->M_4A1CD0();
                        g_66EA48.M_49F770("Game Screen", 0);
                        M_4A1DD0(view_1064);
                        g_6645c4->M_5B1560(0);
                        pnl_11a8->V_14(1);
                        if (st == 4) {
                            pnl_11a8->V_F8(0x2338);
                            view_1064->V_20(1);
                        } else {
                            if (g_6645c4->Get9AA_4217C0() && f1818 == 0)
                                pnl_11a8->V_F8(0x2339);
                            else if (((SGPlayer*)g_6645c4->M_41F840())->type_a2 == 1)
                                pnl_11a8->V_F8(0x232c);
                            else
                                pnl_11a8->V_F8(0x232d);
                            view_1064->V_20(1);
                            if (((SGOpts*)g_6645c4->field_24)->f8a8 && g_6645c4->field_80) {
                                if (sound_17ac)
                                    delete sound_17ac;
                                if (g_6645c4->Get9AA_4217C0() && f1818 == 0)
                                    sound_17ac = new SGSound((int)g_6645c4->field_80, "lost.wav", 0xc491);
                                else if (((SGPlayer*)g_6645c4->M_41F840())->type_a2 == 1)
                                    sound_17ac = new SGSound((int)g_6645c4->field_80, "won.wav", 0xc490);
                                else
                                    sound_17ac = new SGSound((int)g_6645c4->field_80, g_6543C4, 0xc491);
                                if (sound_17ac) {
                                    sound_17ac->Play_5207B0(0, -1, 0);
                                    sound_17ac->Set_520A80(1);
                                }
                            }
                        }
                        time_1714 = timeGetTime();
                        pending_1718 = 1;
                    } else {
                        if (pending_1718 && timeGetTime() - time_1714 > 5000) {
                            pending_1718 = 0;
                            if (!f1818 || (!g_6645c4->Get9AA_4217C0() && !won_17a8)) {
                                view_1064->V_104();
                                view_1064->M_5D40F0(-1, -1, -1, -1);
                                g_6645c4->slot_004(0, 0);
                                M_4E4080();
                                g_6645c4->M_5B8800();
                                return;
                            }
                            if (!g_6645c4->Hook_41F660(0))
                                pnl_11a8->V_14(0);
                            if (st == 1 || st == 4) {
                                g_6645c4->M_421C70(1);
                                g_6645c4->M_421C90(0);
                                view_1064->V_20(2);
                                map_1068->V_20(2);
                            }
                            pnl_1134->V_F8(0x232e);
                            pnl_1134->V_14(1);
                            if (won_17a8 && pnl_10ec) {
                                g_664520->field_1610->field_528 = 0;
                                pnl_10ec->V_F4(0);
                                pnl_10ec->M_4AF980(1);
                            }
                            won_17a8 = 0;
                        }
                    }
                }
            }
            total += game_1200->f18;
        }
    }
    if (g_66EA48.Get_49F620() != (int)this)
        return;
    unsigned now = timeGetTime();
    if (total > 0) {
        if ((int)((SGPlayer*)g_6645c4->M_41F840())->attr_a8->f18 != f1708)
            M_4DF830();
        if (f11e8 && now - last_179c >= interval_1798) {
            M_4E1800();
            last_179c = timeGetTime();
        }
    }
    if (!view_1064->M_40B630()) {
        if (f3c != g_66EA48.M_49F630("Send Quick Message Dialog")
            && f3c != g_66EA48.M_49F630("Help Dialog"))
            return;
    }
    if (total > 0 || now - last_1724 >= interval_1720) {
        view_1064->V_20(1);
        last_1724 = now;
    }
    if ((total > 0 || g_6645c4->Hook_41F660(1)) && now - last_1210 >= interval_120c) {
        map_1068->V_20(1);
        last_1210 = now;
    }
    if (view_1064->f38)
        g_6645c4->M_41F8A0();
#endif
}

// 0x4DC1E0 - game-screen input hook in front of the shared dispatcher
// 0x4A0CD0: F10 (WM_SYSKEYDOWN) opens the menu, Pause key-up (no modifiers)
// toggles pause, and the first WM_CLOSE in-game opens the close-program
// dialog instead of quitting.
MATCH_FUNC(0x4DC1E0)
int C_scr_game::HandleInput_4DC1E0(int hwnd, unsigned msg, unsigned wp, int lp)
{
#ifndef MATCHED_NATIVE
    if (msg == 0x104) {
        if (wp == 0x79 && f78 && f3c == (int)view_1064) {
            M_4E36B0();
            return 1;
        }
    } else if (msg == 0x101) {
        if (f78 && view_1064->M_40B630() && wp == 0x13) {
            int alt = GetKeyState(0x12) < 0;
            int ctrl = GetKeyState(0x11) < 0;
            int shift = GetKeyState(0x10) < 0;
            if (!alt && !ctrl && !shift)
                M_4E3850();
        }
    } else if (msg == 0x10 && !g_74067C) {
        g_74067C = 1;
        int mode = g_6645c4->field_1D8;
        if ((mode == 5 || mode == 4 || mode == 6 || mode == 7) && !IsIconic(win_20->hwnd_4)) {
            M_4A5E50(0xc1d, "CloseProgramDialog", 0x1c2, 100);
            return 1;
        }
    }
    return M_4A0CD0(hwnd, msg, wp, lp);
#else
    return 0;
#endif
}

// 0x4DF830 — cache the current player's attribute +0x18 (the age, as int) in
// +0x1708 and set the +0x11A4 label to string 0x1069 + age (0..3).
MATCH_FUNC(0x4DF830)
void C_scr_game::M_4DF830()
{
#ifndef MATCHED_NATIVE
    f1708 = (int)((SGPlayer*)g_6645c4->M_41F840())->attr_a8->f18;
    switch (f1708) {
    case 0:
        pnl_11a4->V_F8(0x1069);
        break;
    case 1:
        pnl_11a4->V_F8(0x106a);
        break;
    case 2:
        pnl_11a4->V_F8(0x106b);
        break;
    case 3:
        pnl_11a4->V_F8(0x106c);
        break;
    }
    pnl_11a4->V_20(1);
#endif
}

// 0x4E6A90 — kind-5 arm: set the dispatch word to 5, reset the command buttons,
// then configure buttons 0..4 plus 0xE through M_4DFF50 (the +0x101C option word
// is re-read before each push) and show them.
MATCH_FUNC(0x4E6A90)
void C_scr_game::M_4E6A90()
{
    f17c4 = 5;
    ResetButtons_4DF9A0();
    M_4DFF50(f101c, 0, 0x2c, 0x53, 0, 0xa03b, -1, 0, 0, 0, 0, 0);
    M_4DFF50(f101c, 1, 0x2b, 0x54, 0, 0xa03c, -1, 0, 0, 0, 0, 0);
    M_4DFF50(f101c, 2, 0x28, 0x55, 0, 0xa03d, -1, 0, 0, 0, 0, 0);
    M_4DFF50(f101c, 3, 0x3f, 0x56, 0, 0xa03e, -1, 0, 0, 0, 0, 0);
    M_4DFF50(f101c, 4, 0x3e, 0x57, 0, 0xa03f, -1, 0, 0, 0, 0, 0);
    M_4DFF50(f101c, 0xe, 0, 0x89, 0, 0x132f, -1, 0, 0, 0, 0, 0);
    ShowButtons_4DFA20();
}

// 0x4E6BA0 — set the current dispatch word to 0x11, reset the command buttons,
// then configure buttons 0 and 0xE through M_4DFF50 with the +0x101C option
// word and show them. Arguments are pushed reversed in the original.
MATCH_FUNC(0x4E6BA0)
void C_scr_game::M_4E6BA0()
{
    f17c4 = 0x11;
    ResetButtons_4DF9A0();
    M_4DFF50(f101c, 0, 0x3b, 0xa7, 0, 0x1342, -1, 0, 0, 0, 0, 0);
    M_4DFF50(f101c, 0xe, 0, 0x89, 0, 0x132f, -1, 0, 0, 0, 0, 0);
    ShowButtons_4DFA20();
}

// 0x4E6C10 — kind-0 arm: reset the command buttons then show them.
MATCH_FUNC(0x4E6C10)
void C_scr_game::M_4E6C10()
{
    ResetButtons_4DF9A0();
    ShowButtons_4DFA20();
}

// 0x4E7C60 — mode 0 clears the +0x830 250-dword table and +0xC18; mode 1
// clears the +0xC1C table and +0x1004. The original expands memset to the
// `rep stosd` intrinsic, so a local intrinsic pair is required (mode 0 reuses
// the already-zero eax, mode 1 zeroes it explicitly).
#pragma intrinsic(memset)
MATCH_FUNC(0x4E7C60)
void C_scr_game::M_4E7C60(int mode)
{
    if (mode == 0)
    {
        memset(arr_830, 0, 250 * 4);
        field_c18 = 0;
    }
    else if (mode == 1)
    {
        memset(arr_c1c, 0, 250 * 4);
        field_1004 = 0;
    }
}
#pragma function(memset)

// 0x4E8180 — tie the current player id into +0x1214, clear +0x17C4 when it is
// zero, then dispatch on that current-id word. Byte table 0x4E821C maps kinds
// 3/4/5/17/10/0; the other kinds fall to the shared default. Case bodies must
// be in body-address order (3,4,5,17,10,0) and each ends with its own ret.
MATCH_FUNC(0x4E8180)
void C_scr_game::M_4E8180()
{
    int v = ((SGPlayer*)g_6645c4->M_41F840())->id_1a4;
    player_1214 = v;
    if (!v)
        f17c4 = v;
    switch (f17c4)
    {
    case 3: M_4E6680(); return;
    case 4: M_4E68A0(); return;
    case 5: M_4E6A90(); return;
    case 17: M_4E6BA0(); return;
    case 10: M_4E6C30(); return;
    case 0: M_4E6C10(); return;
    default: M_4E4CE0(); return;
    }
}

// 0x4E85F0 — true when the help panel pointer exists and its +0x6C active
// flag is set.
MATCH_FUNC(0x4E85F0)
int C_scr_game::M_4E85F0()
{
    if (pnl_10e8 != 0 && pnl_10e8->field_6c != 0)
        return 1;
    return 0;
}

// 0x4E8570 — propagate the current interface-set value (g_6645c4+0x1C8C) into
// +0x1814 and the five interface button panels (btn_1074[26],[19],[22],[23],
// [24], each V slot +0x14 = panel V_14), then refresh the dispatch. The
// original keeps the value in memory and re-reads +0x1814 before every push
// (no callee-saved temp).
MATCH_FUNC(0x4E8570)
void C_scr_game::M_4E8570()
{
    f1814 = g_6645c4->field_1C8C;
    ((SGPnl*)btn_1074[26])->V_14(f1814);
    ((SGPnl*)btn_1074[19])->V_14(f1814);
    ((SGPnl*)btn_1074[22])->V_14(f1814);
    ((SGPnl*)btn_1074[23])->V_14(f1814);
    ((SGPnl*)btn_1074[24])->V_14(f1814);
    M_4E8180();
}

extern "C" __declspec(dllimport) void* __stdcall GetForegroundWindow(void);
extern "C" int __cdecl sub_5FCE14(char* dst, const char* fmt, ...);   // sprintf
extern "C" int __cdecl abs(int);
extern unsigned g_740674;     // last tooltip show time
extern int g_740678;          // force-tooltip flag (one shot)
typedef int (__cdecl* Sprintf3_4E1FD0)(char*, const char*, const char*);
typedef int (__cdecl* Sprintf3_4E1E10)(char*, const char*, char*);
extern int g_75FF18;

// 0x4E1AC0 - game-screen draw (slot 12, +0x30). With g_6645D8 set: pre-draw,
// fill the +0x106C panel's +0x90 rect (colour 0x74) and grow the clip top to
// its bottom, draw the +0x1008 shape, post-draw, restore the clip. Otherwise:
// draw the +0x1008 shape (+ the +0x1050 overlay, x 0x56, y 10 at 1280 wide
// else 4) when it is loaded, else fill the interface frame (0x89 bars around
// the view, 0x84 boxes behind two panels, five black slots on the top bar).
// WIP: 844/844 bytes, one diff at +0x149: the draw3 shape_1008->Draw call
// loads the area into eax and the shape into ecx before the pushes (original)
// where we load the area into ecx and the shape after them. Tried: TDrawArea
// overload via win_20, shape/area locals, ternary for the +0x1050 y (worse).
extern unsigned char g_6645D8;
class C_cluster_47DA00 { public: int Get_47DA00(); };
class S5C05A0 { public: int Get_5C05A0(); };
#include "ui/S5C07A0.hpp"
#define PX_(p) ((C_cluster_47DA00*)(p))->Get_47DA00()
#define PY_(p) ((C_cluster_49F630*)(p))->Get_49F620()
#define PW_(p) ((S5C07A0*)(p))->Get_5C07A0()
#define PH_(p) ((S5C05A0*)(p))->Get_5C05A0()
WIP_FUNC(0x4E1AC0)
void C_scr_game::Draw_4E1AC0()
{
#ifndef MATCHED_NATIVE
    C_vt621F6C* self = (C_vt621F6C*)this;
    if (g_6645D8) {
        TPanelRect saved = *(TPanelRect*)self->field_24;
        self->slot_10(0);
        if (pnl_106c && self->field_20->Lock_45FD90("scr_game::draw", 1)) {
            TPanelRect r = *(TPanelRect*)((char*)pnl_106c + 0x90);
            self->field_20->FillRect_461490(r.left, r.top, r.right, r.bottom, 0x74);
            self->field_20->Unlock_45FE10("scr_game::draw");
            if (self->field_24[1] < r.bottom)
                self->field_24[1] = r.bottom;
            self->field_20->Hook_460660((int)self->field_24);
        }
        if (shape_1008 && self->field_20->Lock_45FD90("scr_game::draw2", 1)) {
            shape_1008->Draw_51EFF0(self->field_20, 0, 0, 0, 0);
            self->field_20->Unlock_45FE10("scr_game::draw2");
        }
        self->slot_11();
        *(TPanelRect*)self->field_24 = saved;
        self->field_20->Hook_460660((int)self->field_24);
        return;
    }
    self->slot_10(self->field_38 == 2);
    if (shape_1008 && shape_1008->valid_14) {
        if (self->field_20->Lock_45FD90("scr_game::draw3", 1)) {
            shape_1008->Draw_51EFF0(self->field_20, 0, 0, 0, 0);
            if (shape_1050) {
                if (w_14 == 0x500)
                    shape_1050->Draw_51EFF0(self->field_20, 0x56, 10, 0, 0);
                else
                    shape_1050->Draw_51EFF0(self->field_20, 0x56, 4, 0, 0);
            }
            self->field_20->Unlock_45FE10("scr_game::draw3");
        }
    } else if (self->field_20->Lock_45FD90("scr_game::draw4", 1)) {
        self->field_20->FillRect_461490(0, 0, w_14 - 1, PY_(view_1064) - 1, 0x89);
        self->field_20->FillRect_461490(0, PH_(view_1064) + PY_(view_1064), w_14 - 1, h_18 - 1, 0x89);
        self->field_20->FillRect_461490(PX_(pnl_1070) - 3, PY_(pnl_1070) - 3,
            PW_(pnl_1070) + PX_(pnl_1070) + 2, PH_(pnl_1070) + PY_(pnl_1070) + 2, 0x84);
        self->field_20->FillRect_461490(PX_(btn_1074[0]) - 3, PY_(btn_1074[0]) - 3,
            PX_(btn_1074[14]) + 0x2a, PY_(btn_1074[14]) + 0x2a, 0x84);
#undef PX_
#undef PY_
#undef PW_
#undef PH_
        self->field_20->FillRect_461490(7, 8, 0x4c, 0x14, 0);
        self->field_20->FillRect_461490(0x55, 8, 0x9a, 0x14, 0);
        self->field_20->FillRect_461490(0xa4, 8, 0xe9, 0x14, 0);
        self->field_20->FillRect_461490(0xf3, 8, 0x138, 0x14, 0);
        self->field_20->FillRect_461490(0x142, 8, 0x187, 0x14, 0);
        self->field_20->Unlock_45FE10("scr_game::draw4");
    }
    self->slot_11();
#endif
}

// 0x4E1E10 - terrain music: every +0x12C8 ms pick the active player record
// with the highest terrain byte (+0xD9) and start "terrain\<civ name>" on the
// music system (app+0x90); once playing, stop it after 6 s (checked each 1 s).
MATCH_FUNC(0x4E1E10)
void C_scr_game::TerrainMusic_4E1E10()
{
#ifndef MATCHED_NATIVE
    if (((SGOpts*)g_6645c4->field_24)->f8a8 == 0 || g_6645c4->field_80 == 0 || g_75FF18 != 0)
        return;
    unsigned now = timeGetTime();
    if (playing_12d0) {
        if (now - last_12cc < 1000)
            return;
        last_12cc = now;
        if (now - start_12d4 < 6000)
            return;
        SGRpt* m = (SGRpt*)g_6645c4->field_90;
        if (m) {
            m->M_521720(track_1804);
            m->M_521470(track_1804);
        }
        playing_12d0 = 0;
        return;
    }
    if (now - last_12cc < interval_12c8)
        return;
    last_12cc = now;
    short best = 0;
    short idx = -1;
    SGGameData* d = game_1200->data_34;
    short n = d->count_8ea8;
    SGPlyRec* ply = (SGPlyRec*)d;
    for (short i = 0; i < n; i++) {
        if (ply[i].active_8c && (short)ply[i].terr_d9 > best && ply[i].civ_b0) {
            idx = i;
            best = ply[i].terr_d9;
        }
    }
    if (idx == -1)
        return;
    char* name = ply[idx].civ_b0->Name_520030();
    if (!name || !*name)
        return;
    timeGetTime();
    SGRpt* m = (SGRpt*)g_6645c4->field_90;
    if (m) {
        char buf[32];
        ((Sprintf3_4E1E10)sub_5FCE14)(buf, "terrain\\%s", name);
        track_1804 = m->M_521090(buf, 0, 0, 6);
        m->M_5215F0(track_1804);
    }
    playing_12d0 = 1;
    start_12d4 = timeGetTime();
#endif
}

// 0x4E1FD0 - rollover help / tooltip update for the game screen.
// Matching notes: the lone `nop` at the start of the panel branch is an
// `__asm nop` (it also forces the ebp frame). The `inpanel` flag with the
// `!inpanel && changed / else if (inpanel) / else` chain is what gives the
// original block order (unchanged-target block after the text lookup); every
// plain if/else-if/goto spelling puts that block straight after its test.
// The two `->V_14(1)` calls are per-branch (cross-jumped), not via a pointer.
MATCH_FUNC(0x4E1FD0)
void C_scr_game::UpdateTip_4E1FD0()
{
#ifndef MATCHED_NATIVE
    int force = g_740678;
    g_740678 = 0;
    void* hwnd = g_6645c4->field_28;
    if (GetForegroundWindow() != hwnd)
        return;
    if (!view_1064->M_40B630())
        return;
    if (g_66EA48.Get_47DA00())
        return;
    SGPoint pt;
    g_6645c4->M_41F7F0((TMousePt41F780*)&pt);
    void* old_obj = help_obj_12e8;
    int old_ec = help_12ec;
    int old_f0 = help_12f0;
    GetHelpInfo_4E2370(pt.x, pt.y);
    if (help_obj_12e8 == 0) {
        pnl_1128->M_4B70F0();
        pnl_1130->V_14(0);
        return;
    }
    unsigned now = timeGetTime();
    int inpanel = help_obj_12e8 == pnl_10e8 || help_obj_12e8 == pnl_10ec || help_obj_12e8 == pnl_10f0 ||
        help_obj_12e8 == pnl_10f4 || help_obj_12e8 == pnl_10f8 || help_obj_12e8 == pnl_10fc ||
        help_obj_12e8 == pnl_1100 || help_obj_12e8 == pnl_1104;
    if (!inpanel && (help_obj_12e8 != old_obj || help_12ec != old_ec || help_12f0 != old_f0)) {
        pnl_1128->M_4B70F0();
        pnl_1130->V_14(0);
        if (!force && (old_obj == 0 || old_obj == view_1064 || old_obj == map_1068 || !tip_shown_12e4) &&
            now - g_740674 > 0x7d) {
            tip_time_12e0 = now;
            tip_x_12d8 = pt.x;
            tip_y_12dc = pt.y;
            tip_shown_12e4 = 0;
            return;
        }
    } else if (inpanel) {
        __asm nop
        tip_time_12e0 = now;
        tip_x_12d8 = pt.x;
        tip_y_12dc = pt.y;
    } else {
        if (!force) {
            if (tip_shown_12e4)
                return;
            if (abs(pt.x - tip_x_12d8) >= 20 || abs(pt.y - tip_y_12dc) >= 20) {
                tip_x_12d8 = pt.x;
                tip_y_12dc = pt.y;
                tip_time_12e0 = now;
                return;
            }
            if (now - tip_time_12e0 < 0x7d)
                return;
        }
    }
    if (help_page_1300 != -1) {
        if (help_1304 != -1) {
            char fmt[100];
            GetString_4A2140(help_1304, fmt, 100);
            if (fmt[0])
                ((Sprintf3_4E1FD0)sub_5FCE14)(help_text_1308, GetString_4A2180(help_page_1300), fmt);
            else
                GetString_4A2140(help_page_1300, help_text_1308, 0x400);
        } else {
            GetString_4A2140(help_page_1300, help_text_1308, 0x400);
        }
    }
    if (help_text_1308[0] == 0) {
        pnl_1128->V_14(0);
        pnl_1130->V_14(0);
        return;
    }
    g_740674 = timeGetTime();
    if (help_mode_12f4) {
        pnl_1128->V_14(0);
        pnl_1130->V_108(help_text_1308, help_id_12f8, help_12fc);
        pnl_1130->V_14(1);
    } else {
        pnl_1130->V_14(0);
        pnl_1128->M_4B6C60(0, help_text_1308, 0xff, 0, 0, 0, 0, -1, 0, -1);
        pnl_1128->V_14(1);
    }
    tip_shown_12e4 = 1;
#endif
}

#pragma intrinsic(strcpy)
typedef int (__cdecl* Sprintf3_4E2370)(char*, const char*, const char*);
typedef int (__cdecl* Sprintf4_4E2370)(char*, const char*, const char*, const char*);
extern char g_64e428[];                                               // "%s%s"-style join format

// 0x4E2370 - help/rollover lookup for screen point (x, y): clears the help
// state (+0x12E8..+0x1308), then asks in order the map view (+0x1068), the
// panels +0x1064/+0x1070/+0x106C, the +0x1124 panel, the 29 command buttons
// (+0x1074) and the eight panels +0x10E8..+0x1104 which object is under the
// cursor, and fills the help page id / mode / text for it.
// Matching notes: the 0x11 and "no extra text" exits must be two separate
// strcpy statements (one shared strcpy flips the frame slots of the cached
// &help_mode/&help_text temporaries and rotates registers around 0x4DFCC0);
// the fail paths are written out twice, not goto-shared, so VC6 cross-jumps
// them the way the original does.
MATCH_FUNC(0x4E2370)
void C_scr_game::GetHelpInfo_4E2370(int x, int y)
{
    char* s;
    C_tpnl_btn* p;
    int id;
    int i;
    short col, row;
    int tile;
    char extra[256];
    char fmt[256];
    char tmp[512];

    help_mode_12f4 = 0;
    help_obj_12e8 = 0;
    help_12ec = 0;
    help_12f0 = 0;
    help_id_12f8 = 0;
    help_12fc = 0;
    help_page_1300 = -1;
    help_text_1308[0] = 0;
    if (x < 0 || x >= w_14 || y < 0 || y > h_18)
        return;

    if (((SGHelpMap*)map_1068)->Hit_445560(x, y, &col, &row, &tile)) {
        help_obj_12e8 = map_1068;
        if (g_6645c4->field_B48) {
            help_page_1300 = 0xa7f8;
            help_mode_12f4 = 1;
        } else {
            help_page_1300 = 0xa410;
            help_mode_12f4 = 0;
        }
        return;
    }
    if (((C_tpnl_btn*)view_1064)->HelpAt_F0(x, y, &help_12ec, &help_12f0, &help_mode_12f4, &help_page_1300, help_text_1308, 0x400)) {
        help_obj_12e8 = view_1064;
        return;
    }
    if (((C_tpnl_btn*)pnl_1070)->HelpAt_F4(x, y, &help_12ec, &help_12f0, &help_mode_12f4, &help_page_1300, &help_1304, help_text_1308, 0x400)) {
        help_obj_12e8 = pnl_1070;
        return;
    }
    if (((C_tpnl_btn*)pnl_106c)->HelpAt_F0(x, y, &help_12ec, &help_12f0, &help_mode_12f4, &help_page_1300, help_text_1308, 0x400)) {
        help_obj_12e8 = pnl_106c;
        return;
    }
    if (pnl_1124 && pnl_1124->field_6c && pnl_1124->HitTest_CC(x, y)) {
        help_obj_12e8 = pnl_1124;
        if (g_6645c4->field_B48) {
            help_page_1300 = 0x15ffc;
            help_mode_12f4 = 1;
        } else {
            help_page_1300 = 0x15f98;
            help_mode_12f4 = 0;
        }
        return;
    }

    int found = -1;
    for (i = 0; i < 29; i++) {
        if (btn_1074[i]->field_6c && btn_1074[i]->Type_4AFA00() != -1 &&
            btn_1074[i]->HitTest_F8(x, y)) {
            found = i;
            break;
        }
    }

    if (found != -1) {
        help_obj_12e8 = btn_1074[found];
        help_mode_12f4 = g_6645c4->field_B48;
        if (help_mode_12f4 == 0) {
            strcpy(help_text_1308, btn_1074[found]->text_2f4);
            return;
        }
        id = btn_1074[found]->HelpId_4A21A0();
        if (id == -1) {
            help_mode_12f4 = 0;
            strcpy(help_text_1308, btn_1074[found]->text_2f4);
            return;
        }
        s = btn_1074[found]->name_3fc;
        if (s == 0 || *s == 0) {
            s = GetString_4A2180(id);
            if (s == 0 || *s == 0) {
                help_mode_12f4 = 0;
                strcpy(help_text_1308, btn_1074[found]->text_2f4);
                return;
            }
        }
        switch (btn_1074[found]->Type_4AFA00()) {
        case 0x12:
        case 0x13:
            help_id_12f8 = btn_1074[found]->Id_4AFA10();
            break;
        case 0x11:
            help_id_12f8 = btn_1074[found]->Id_4AFA10();
            help_12fc = 1;
            break;
        }
        if (btn_1074[found]->Type_4AFA00() == 0x11) {
            strcpy(help_text_1308, s);
            return;
        }
        if (btn_1074[found]->Type_4AFA00() == 0x12) {
            TypeName_4DFCC0(btn_1074[found]->field_614, 0x12, extra);
        } else if (btn_1074[found]->Type_4AFA00() == 0x13) {
            TypeName_4DFCC0(btn_1074[found]->field_614, 0x13, extra);
        } else {
            p = btn_1074[found];
            id = p->field_2a8;
            TypeName_4DFCC0(id, p->Type_4AFA00(), extra);
        }
        if (extra[0] == 0) {
            strcpy(help_text_1308, s);
            return;
        }
        GetString_4A2140(0x4d14, fmt, 256);
        ((Sprintf3_4E2370)sub_5FCE14)(tmp, fmt, extra);
        ((Sprintf4_4E2370)sub_5FCE14)(help_text_1308, g_64e428, s, tmp);
        return;
    }
    help_mode_12f4 = g_6645c4->field_B48;
    if (pnl_10e8->HitTest_F8(x, y) && pnl_10e8->field_6c) help_obj_12e8 = pnl_10e8;
    else if (((C_tpnl_btn*)pnl_10ec)->HitTest_F8(x, y) && ((C_tpnl_btn*)pnl_10ec)->field_6c) help_obj_12e8 = pnl_10ec;
    else if (pnl_10f0->HitTest_F8(x, y) && pnl_10f0->field_6c) help_obj_12e8 = pnl_10f0;
    else if (pnl_10f4->HitTest_F8(x, y) && pnl_10f4->field_6c) help_obj_12e8 = pnl_10f4;
    else if (pnl_10f8->HitTest_F8(x, y) && pnl_10f8->field_6c) help_obj_12e8 = pnl_10f8;
    else if (pnl_10fc->HitTest_F8(x, y) && pnl_10fc->field_6c) help_obj_12e8 = pnl_10fc;
    else if (pnl_1100->HitTest_F8(x, y) && pnl_1100->field_6c) help_obj_12e8 = pnl_1100;
    else if (pnl_1104->HitTest_F8(x, y) && pnl_1104->field_6c) help_obj_12e8 = pnl_1104;
    else return;
    if (help_mode_12f4 == 0) {
        strcpy(help_text_1308, ((C_tpnl_btn*)help_obj_12e8)->text_2f4);
        return;
    }
    id = ((C_tpnl_btn*)help_obj_12e8)->HelpId_4A21A0();
    if (id == -1) {
        help_mode_12f4 = 0;
        strcpy(help_text_1308, ((C_tpnl_btn*)help_obj_12e8)->text_2f4);
        return;
    }
    s = ((C_tpnl_btn*)help_obj_12e8)->name_3fc;
    if (s != 0 && *s != 0)
        return;
    s = GetString_4A2180(id);
    if (s == 0 || *s == 0) {
        help_mode_12f4 = 0;
        strcpy(help_text_1308, ((C_tpnl_btn*)help_obj_12e8)->text_2f4);
        return;
    }
    strcpy(help_text_1308, s);
}

MATCH_FUNC(0x4E45B0)
void C_scr_game::M_4E45B0()
{
    ((T4A22A0*)this)->Init_4A22A0();
}

// 0x4E45C0 - show/hide the game-screen side panels and lay them out for the
// screen width (1280 / 1024 / other), then refresh their state from the
// current player (+0x1610 of the world) and the game object (+0x1200).
MATCH_FUNC(0x4E45C0)
void C_scr_game::Layout_4E45C0(int show, int width, int height)
{
#ifndef MATCHED_NATIVE
    pnl_1118->V_14(show);
    pnl_111c->V_14(show);
    pnl_1120->V_14(show);
    ((SGPnl*)pnl_1124)->V_14(show);
    pnl_10ec->V_14(show);
    ((SGPnl*)pnl_10f0)->V_14(show);
    ((SGPnl*)pnl_10f4)->V_14(show);
    ((SGPnl*)pnl_10f8)->V_14(show);
    ((SGPnl*)pnl_10e8)->V_14(show);
    ((SGPnl*)pnl_10fc)->V_14(show);
    ((SGPnl*)pnl_1100)->V_14(show);
    ((SGPnl*)pnl_1104)->V_14(show);
    if (!show)
        return;
    pnl_1118->M_4A1E50(1, 0);
    pnl_111c->M_4A1E50(1, 0);
    pnl_1120->M_4A1E50(1, 0);
    ((SGPnl*)pnl_1124)->M_4A1E50(1, 0);
    pnl_10ec->M_4A1E50(1, 0);
    ((SGPnl*)pnl_10f0)->M_4A1E50(1, 0);
    ((SGPnl*)pnl_10f4)->M_4A1E50(1, 0);
    ((SGPnl*)pnl_10f8)->M_4A1E50(1, 0);
    ((SGPnl*)pnl_10e8)->M_4A1E50(1, 0);
    ((SGPnl*)pnl_10fc)->M_4A1E50(1, 0);
    ((SGPnl*)pnl_1100)->M_4A1E50(1, 0);
    ((SGPnl*)pnl_1104)->M_4A1E50(1, 0);
    if (width == 0x500) {
        ((SGPnl*)pnl_1124)->V_1C(0x53, 0x354, 0xb7, 0x14);
        pnl_1118->V_1C(0x74, 0x375, 0x64, 0x14);
        pnl_111c->V_1C(0x74, 0x389, 0x64, 0x14);
        pnl_1120->V_1C(0x74, 0x39d, 0x64, 0x14);
        pnl_10ec->V_1C(0x53, 0x375, 0x19, 0x14);
        ((SGPnl*)pnl_10f0)->V_1C(0x53, 0x389, 0x19, 0x14);
        ((SGPnl*)pnl_10f4)->V_1C(0x53, 0x39d, 0x19, 0x14);
        ((SGPnl*)pnl_10e8)->V_1C(0x53, 0x3c4, 0x1e, 0x1e);
        ((SGPnl*)pnl_10f8)->V_1C(0x7f, 0x3c4, 0x1e, 0x1e);
        ((SGPnl*)pnl_1100)->V_1C(0xae, 0x3c4, 0x1e, 0x1e);
        ((SGPnl*)pnl_1104)->V_1C(0xcd, 0x3c4, 0x1e, 0x1e);
        ((SGPnl*)pnl_10fc)->V_1C(0xec, 0x3c4, 0x1e, 0x1e);
    } else if (width == 0x400) {
        ((SGPnl*)pnl_1124)->V_1C(0x2f, 0x270, 0xb7, 0x14);
        pnl_1118->V_1C(0x53, 0x28a, 0x64, 0x14);
        pnl_111c->V_1C(0x53, 0x29e, 0x64, 0x14);
        pnl_1120->V_1C(0x53, 0x2b2, 0x64, 0x14);
        pnl_10ec->V_1C(0x2f, 0x28a, 0x19, 0x14);
        ((SGPnl*)pnl_10f0)->V_1C(0x2f, 0x29e, 0x19, 0x14);
        ((SGPnl*)pnl_10f4)->V_1C(0x2f, 0x2b2, 0x19, 0x14);
        ((SGPnl*)pnl_10e8)->V_1C(0x2f, 0x2ca, 0x1e, 0x1e);
        ((SGPnl*)pnl_10f8)->V_1C(0x5b, 0x2ca, 0x1e, 0x1e);
        ((SGPnl*)pnl_1100)->V_1C(0x8a, 0x2ca, 0x1e, 0x1e);
        ((SGPnl*)pnl_1104)->V_1C(0xa9, 0x2ca, 0x1e, 0x1e);
        ((SGPnl*)pnl_10fc)->V_1C(0xc8, 0x2ca, 0x1e, 0x1e);
    } else {
        ((SGPnl*)pnl_1124)->V_1C(0xf, 0x1d2, 0xb7, 0x14);
        pnl_1118->V_1C(0x32, 0x1ea, 0x64, 0x14);
        pnl_111c->V_1C(0x32, 0x1fe, 0x64, 0x14);
        pnl_1120->V_1C(0x32, 0x212, 0x64, 0x14);
        pnl_10ec->V_1C(0xf, 0x1ea, 0x19, 0x14);
        ((SGPnl*)pnl_10f0)->V_1C(0xf, 0x1fe, 0x19, 0x14);
        ((SGPnl*)pnl_10f4)->V_1C(0xf, 0x212, 0x19, 0x14);
        ((SGPnl*)pnl_10e8)->V_1C(0xf, 0x22c, 0x1e, 0x1e);
        ((SGPnl*)pnl_10f8)->V_1C(0x3b, 0x22c, 0x1e, 0x1e);
        ((SGPnl*)pnl_1100)->V_1C(0x6a, 0x22c, 0x1e, 0x1e);
        ((SGPnl*)pnl_1104)->V_1C(0x89, 0x22c, 0x1e, 0x1e);
        ((SGPnl*)pnl_10fc)->V_1C(0xa8, 0x22c, 0x1e, 0x1e);
    }
    ((SGPnl*)pnl_10f0)->V_F4(g_664520->field_1610->field_530);
    int a = 0;
    int b = 0;
    if (((SGPnl*)pnl_10f0)->M_4AF9F0() == 0) {
        if (game_1200 && game_1200->data_34) {
            a = 0;
            b = 1;
        }
    } else if (game_1200 && game_1200->data_34) {
        if (g_664520->field_1610->field_540 == 0) { a = 1; b = 0; }
        if (g_664520->field_1610->field_540 == 1) { a = 0; b = 0; }
        if (g_664520->field_1610->field_540 == 2) { a = 1; b = 1; }
        if (g_664520->field_1610->field_540 == 3) { a = 0; b = 1; }
    }
    int x = game_1200->data_34->b8ece;
    int y = game_1200->data_34->b8ecd;
    int f1 = 0;
    int f2 = 0;
    if (x != a) {
        f1 = 1;
        M_4E3020();
    }
    if (game_1200->data_34->b8ecd != b) {
        f2 = 1;
        M_4E4140();
    }
    if ((f1 && x == game_1200->data_34->b8ece) || (f2 && y == game_1200->data_34->b8ecd)) {
        ((SGPnl*)pnl_10f0)->V_F4(((SGPnl*)pnl_10f0)->M_4AF9F0() == 0);
    } else {
        C_cluster_423AC0* p = g_664520->field_1610;
        int v = ((SGPnl*)pnl_10f0)->M_4AF9F0();
        if (v) {
            if (p->field_540 != 3)
                p->field_530 = v;
        } else
            p->field_530 = 0;
    }
    ((SGPnl*)pnl_1124)->M_4B2AD0();
    for (int i = 1; i < game_1200->count_48; i++) {
        SGObj* o = game_1200->objs_4c[i];
        if (o)
            ((SGPnl*)pnl_1124)->M_4B2910(o->f98, i);
    }
    ((SGPnl*)pnl_1124)->M_4B28B0(g_664520->field_1610->field_534);
    ((SGPnl*)pnl_10f4)->V_F4(g_664520->field_1610->field_52c);
    pnl_10ec->V_F4(g_664520->field_1610->field_528);
    int s = g_664520->field_1610->field_53c;
    if (s == 0)
        ((SGPnl*)pnl_1100)->M_4AF870();
    else if (s == 1)
        ((SGPnl*)pnl_1104)->M_4AF870();
    else
        ((SGPnl*)pnl_10fc)->M_4AF870();
#endif
}

// 0x4E6480 — per-frame flash of the +0x10E0 button (btn_1074[27]): while the
// world's +0x298 flag is set, toggle its state 8 <-> 10 once a second;
// otherwise force it back to 8.
#include "ui/C_cluster_4AF360.hpp"
#include "engine-late/C_vt62D238.hpp"
MATCH_FUNC(0x4E6480)
void C_scr_game::Flash_4E6480()
{
#ifndef MATCHED_NATIVE
    C_cluster_4AF360* b;
    if (g_6645c4->field_41c->obj_298->flag_4) {
        unsigned now = timeGetTime();
        if (now - flash_17c0 >= 1000) {
            flash_17c0 = now;
            b = (C_cluster_4AF360*)btn_1074[27];
            if (b->array_17c[0] != 8)
                b->M_4AF360(f1044, 8, 0, 0, 1, 0);
            else
                b->M_4AF360(f1044, 10, 0, 0, 1, 0);
        }
    } else {
        b = (C_cluster_4AF360*)btn_1074[27];
        if (b->array_17c[0] != 8)
            b->M_4AF4D0(0, f1044, 8);
    }
#endif
}

// 0x514410 - slot 52 (+0xD0) set-active, shared with scr_sed: the panel_ez
// body 0x4B9BB0, then app 0x41F980(+0x78 ? 0 : 1).
class S4B9BB0 { public: void M_4B9BB0(int a1); };
MATCH_FUNC(0x514410)
void C_scr_game::SetActive_514410(int a)
{
#ifndef MATCHED_NATIVE
    ((S4B9BB0*)this)->M_4B9BB0(a);
    if (f78)
        g_6645c4->M_41F980(0);
    else
        g_6645c4->M_41F980(1);
#endif
}
