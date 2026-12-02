#include "C_pnl_edit.hpp"

extern void (*g_pfn_61c0b8)();
extern void (*g_pfn_61c0bc)();
extern void (__stdcall *g_61C2FC)(void* a1, int a2);


// 0x49ADC0 — pass the dword at +0 to the CRT-backed helper.
extern int __cdecl sub_5F90B0(int a1);

class Td4b2e30 {
public:
    void Other_4b2e30();
};
class Sd4B2E10 {
public:
    Sd4B2E10* D_4B2E10(int flags);
};

// 0x4B3740 — store two arguments then vtable call with constant one.
struct VT4B3740 {
    char pad_00[0x20];
    void (__stdcall *slot_20)(int a1);
};
class S4B3740 {
public:
    char pad_00[0x118];
    int field_118;                // +0x118
    int field_11c;                // +0x11c
    void M_4B3740(int a1, int a2);
};
MATCH_FUNC(0x4B2E10)
Sd4B2E10* Sd4B2E10::D_4B2E10(int flags)
{
    ((Td4b2e30*)this)->Other_4b2e30();
    if (flags & 1)
        sub_5F90B0((int)this);
    return this;
}
MATCH_FUNC(0x4B3740)
void S4B3740::M_4B3740(int a1, int a2)
{
    this->field_118 = a1;
    this->field_11c = a2;
    ((VT4B3740*)*(void**)this)->slot_20(1);
}

MATCH_FUNC(0x4B32F0)
void C_pnl_edit::M_4B32F0(int a1)
{
    this->Hook_4A07A0(a1);
    if (field_f8 != 0 && field_6c == 0) {
        g_61C2FC(field_f8, 0);
        field_108 = 1;
    }
}

MATCH_FUNC(0x4378C0)
void C_pnl_edit::M_4378C0()
{
}

MATCH_FUNC(0x5ED9F4)
void C_pnl_edit::M_5ED9F4()
{
    g_pfn_61c0b8();
}

MATCH_FUNC(0x5ED9FA)
void C_pnl_edit::M_5ED9FA()
{
    g_pfn_61c0bc();
}

extern void (__stdcall *g_61C278)(void* a1, int a2, int a3);
extern void (__stdcall *cv_61C084)(int a1, int a2);
extern void (__stdcall *cv_61C074)(int a1, int a2);
extern void (__stdcall *cv_61C07C)(int a1, int a2);

// 0x4B3690 — slot 8: clear the +0x6c flag then free the +0xf8 block.
MATCH_FUNC(0x4B3690)
void C_pnl_edit::slot08_4B3690(int a1)
{
    this->Hook_4A08C0(1);
    if (field_6c != 0 && a1 != 0 && field_f8 != 0 && field_108 == 0)
        g_61C278(field_f8, 0, 1);
}

// 0x4B2D50 — panel-edit reset constructor: run the base 0x4A0270 init and
// zero the +0xF8/+0x100/+0xFC/+0x10C/+0x114..+0x128/+0x150/+0x158..+0x15D/
// +0x160..+0x170 block, set the +0x108/+0x154 flags to 1, the +0xF2 mode
// byte to 0xA and return this. Source order is ctor-shaped: the vtable store
// and +0x80 = 1 come first (VC6 sinks them below the zero stores); putting
// them at the end hoists the vtable store above the zeros instead.
MATCH_FUNC(0x4B2D50)
C_pnl_edit* C_pnl_edit::M_4B2D50()
{
    this->Hook_4A0270();
    *(int*)((char*)this) = 0x622934;
    field_80 = 1;
    field_f8 = 0;
    field_100 = 0;
    field_fc = 0;
    field_10C = 0;
    field_114[0] = 0;
    field_114[1] = 0;
    field_114[2] = 0;
    field_114[3] = 0;
    field_114[4] = 0;
    field_114[5] = 0;
    field_150 = 0;
    array_158[0] = 0;
    array_158[1] = 0;
    array_158[2] = 0;
    array_158[3] = 0;
    array_158[4] = 0;
    array_158[5] = 0;
    field_160 = 0;
    field_164 = 0;
    field_168 = 0;
    field_16C = 0;
    field_170 = 0;
    field_108 = 1;
    field_154 = 1;
    field_f2 = 0xA;
    return this;
}

// 0x4B2F60 — panel-edit setup (11 args): record the edit style (+0x12C), max
// length (+0xFC, +1 for the terminator when positive), font (+0x130) and
// +0x14C, run the panel setup 0x4A0460 (colour 0xFF), then create the child
// EDIT control one pixel inside the panel (style 0x40200044 for style 7 else
// 0x40000080, menu id 1), stash `this` in GWL_USERDATA and subclass it with
// 0x4B3120 (old proc at +0x114). Allocate the +0xFC+2 text buffer (+0x100),
// load the initial text through 0x4B3160, take the BLACK_BRUSH for +0x10C, set
// the white +0x118/+0x120 colours, apply the font (WM_SETFONT) and pick the
// +0x148 format flags (0x2010 for style 7 else 0x2020; the dead 0x2000 store
// stays because the if/else assigns in both arms). Returns 1, 0 on failure.
// Guest-only: the USER32/GDI32 imports are not in the native link.
#ifndef MATCHED_NATIVE
struct T4B2F60Area {
    int field_0;                  // +0x00
    void* hwnd_4;                 // +0x04 parent HWND
};
extern "C" __declspec(dllimport) void* __stdcall CreateWindowExA(unsigned long ex, const char* cls,
    const char* name, unsigned long style, int x, int y, int w, int h, void* parent, void* menu,
    void* inst, void* param);
extern "C" __declspec(dllimport) long __stdcall SetWindowLongA(void* hwnd, int index, long v);
extern "C" __declspec(dllimport) long __stdcall GetWindowLongA(void* hwnd, int index);
extern "C" __declspec(dllimport) void* __stdcall GetStockObject(int i);
extern "C" __declspec(dllimport) long __stdcall SendMessageA(void* hwnd, unsigned msg, unsigned w, long l);
extern void* __cdecl sub_5F8FF0(unsigned int n, int size);   // calloc
extern char s_edit_6536F8[];                                 // "edit"
extern long __stdcall WndProc_4B3120(void* hwnd, unsigned msg, unsigned w, long l);

extern "C" __declspec(dllimport) int __stdcall MoveWindow(void* hwnd, int x, int y, int w,
    int h, int repaint);
extern "C" __declspec(dllimport) int __stdcall GetSystemMetrics(int index);
class C_TRIBE_Screen_Options {
public:
    void M_4A0630(int a1, int a2, int a3, int a4);
    int MouseDown_4A16C0(int button, int x, int y, int ctrl, int shift);
};

MATCH_FUNC(0x4B4520)
void C_pnl_edit::slot28_4B4520(int a1, int a2, int a3, int a4, int a5)
{
    ((C_TRIBE_Screen_Options*)this)->MouseDown_4A16C0(a1, a2, a3, a4, a5);
}

// 0x4B3580 — geometry for the static-text edit: forward the four origin/size
// words to the matched 4A0630, then if the +0xF8 window exists move it into
// the panel box (+0x160 border, +0x0C/+0x10 origin, +0x14/+0x18 extent) with
// repaint only when +0x108 is clear and +0x70/+0x6C are set. Then update the
// +0x138/+0x13C/+0x140/+0x144 text rectangle against +0x90/+0x94/+0x98/+0x9C
// and the +0x160 border: style 7 adds the +0x15 metric and one-pixel lead,
// otherwise it uses the 8-pixel lead. Returns +0x160 normally, or the
// +0x9C-derived height in style 7. WIP: VC6 keeps the +0x160 border in eax
// across the text-rect (copied to edi only around GetSystemMetrics, and left in
// eax for the non-7 return) while it keeps the +0x90 origin in ecx; this
// translation puts the border in edi for the whole function and the origin in
// eax, so ours is 272 vs 267 bytes although every window move, store and
// branch return is present.
WIP_FUNC(0x4B3580)
int C_pnl_edit::M_4B3580(int a2, int a3, int a4, int a5)
{
    ((C_TRIBE_Screen_Options*)this)->M_4A0630(a2, a3, a4, a5);
    if (field_f8 != 0)
    {
        int repaint;
        if (field_108 == 0 && field_70 != 0 && field_6c != 0)
            repaint = 1;
        else
            repaint = 0;
        MoveWindow(field_f8, field_0c + field_160, field_10 + field_160,
                   field_14 - field_160 * 2 - 1, field_18 - field_160 * 2 - 1, repaint);
    }
    int result = field_160;
    int v8 = field_90;
    if (field_12c == 7)
    {
        int v10 = v8 + result + 1;
        int v11 = result + field_94;
        field_138 = v10;
        field_13c = v11;
        int v12 = result;
        int v13 = field_98 - result - GetSystemMetrics(21) - 1;
        result = field_9c - v12;
        field_140 = v13;
        field_144 = result;
    }
    else
    {
        int v14 = v8 + result + 8;
        int v15 = result + field_94;
        field_138 = v14;
        field_13c = v15;
        field_140 = field_98 - result;
        field_144 = field_9c - result;
    }
    return result;
}

MATCH_FUNC(0x4B2F60)
int C_pnl_edit::M_4B2F60(void* area, void* parent, int x, int y, int w, int h, int font,
                         short maxlen, char* text, int style, int a11)
{
    field_12c = style;
    if (maxlen > 0)
        maxlen++;
    field_fc = maxlen;
    field_130 = font;
    field_14c = a11;
    if (!Hook_4A0460(area, parent, x, y, w, h, 0xff))
        return 0;
    unsigned long ws = (field_12c == 7) ? 0x40200044 : 0x40000080;
    field_f8 = CreateWindowExA(0, s_edit_6536F8, 0, ws, x + 1, y + 1, w - 2, h - 2,
        ((T4B2F60Area*)area)->hwnd_4, (void*)1, **(void***)field_20, 0);
    if (field_f8 == 0)
        return 0;
    SetWindowLongA(field_f8, -21, (long)this);
    field_114[0] = GetWindowLongA(field_f8, -4);
    SetWindowLongA(field_f8, -4, (long)WndProc_4B3120);
    field_100 = (int)sub_5F8FF0(field_fc + 2, 1);
    if (field_100 == 0)
        return 0;
    *(char*)field_100 = 0;
    field_104 = 0;
    if (text != 0 && *text != 0)
        M_4B3160(text);
    field_10C = (int)GetStockObject(4);
    field_114[1] = 0xffffff;
    field_114[3] = 0xffffff;
    field_114[5] = 0;
    field_114[2] = 0;
    field_114[4] = 0;
    if (field_130 != 0)
        SendMessageA(field_f8, 0x30, field_130, 0);
    field_148 = 0x2000;
    if (field_12c == 7)
        field_148 = 0x2010;
    else
        field_148 = 0x2020;
    return 1;
}
#endif

// 0x4B3860 — four-argument panel-edit dispatcher. When the guard chain
// (+0xF8, +0x6C, +0x70 set, +0x108 clear) passes, switch on a2:
//   7     -> return M_4A0CD0(a1, 7, a3, a4);
//   0x111 -> when a4 equals +0xF8 and HIWORD(a3) is 0x400 (the WORD cast
//            keeps shr+cmp; a bare (a3>>16)==0x400 folds to and/cmp), replay
//            g_61C278(+0xF8, 0, 1) and fall through to the default;
//   0x133 -> when +0x10C is set and a4 equals +0xF8, replay the
//            g_61C084(+0x128, a3), g_61C074(a3, 2), g_61C07C(a3, +0x120)
//            triple and return +0x10C;
// default -> M_4A0CD0(a1, a2, a3, a4).
MATCH_FUNC(0x4B3860)
int C_pnl_edit::M_4B3860(int a1, int a2, unsigned int a3, int a4)
{
    if (field_f8 != 0 && field_6c != 0 && field_70 != 0 && field_108 == 0)
    {
        switch (a2)
        {
        case 7:
            return Hook_4A0CD0(a1, 7, a3, a4);
        case 0x111:
            if (a4 == (int)field_f8 && (unsigned short)(a3 >> 16) == 0x400)
                g_61C278(field_f8, 0, 1);
            break;
        case 0x133:
            if (field_10C != 0 && a4 == (int)field_f8)
            {
                cv_61C084(a3, field_114[5]);
                cv_61C074(a3, 2);
                cv_61C07C(a3, field_114[3]);
                return field_10C;
            }
            break;
        }
    }
    return Hook_4A0CD0(a1, a2, a3, a4);
}


// 0x4B3950 — subclassed edit-control window procedure (hwnd, msg, wParam,
// lParam). While the control (+0xF8) is live, focused (+0x6C, +0x70) and not
// suspended (+0x108):
//   WM_KEYDOWN   -> offer the key to the +0x40 parent (slot +0x48) first; Tab
//                   reports Alt/Ctrl/Shift through slot +0x58 under the
//                   0x73E348 flag, Enter/Esc go to parent slot +0xC4 (Esc
//                   falls back to EM_UNDO), all returning 0;
//   WM_KEYUP Tab -> swallowed; WM_PAINT -> invalidate then default;
//   WM_ERASEBKGND -> fill the client rect with the +0x10C brush, return 1;
//   WM_CHAR      -> 0x4B3DB0 filter, 0 swallows it;
//   WM_SYSKEYDOWN -> unless +0x164/+0x168 are both set, refocus and repost it to
//                   the owner window (+0x20 -> +0x04); return 0;
//   WM_MOUSEMOVE -> app cursor bookkeeping, then forward the panel-relative
//                   point to parent slot +0x74.
// Everything else (and the fall-throughs) goes to the original proc at +0x114,
// repainting when EM_GETSEL changed across the call; WM_PASTE then runs
// 0x4B3220 and hides the cursor, mouse buttons are re-sent to the 0x66EA48
// manager's current target (slot +0x48) in owner coordinates.
// The catalog splits this function at 0x4B3C30 (0x4B3C30..0x4B3DAE is its
// tail), so match.py compares only the first 736 bytes; the whole 1118-byte
// body was checked against the original separately and is identical.
// Guest-only: the callees (0x4A1C10 as thiscall, 0x4B3220, 0x4B3DB0) and the
// USER32 slots are not in the native link, and nothing native calls it.
#ifndef MATCHED_NATIVE
struct T4B3950Owner {
    int field_0;                  // +0x00
    void* hwnd_4;                 // +0x04
};
class T4B3950Parent {
public:
    virtual void Vt_00();
    virtual void Vt_01();
    virtual void Vt_02();
    virtual void Vt_03();
    virtual void Vt_04();
    virtual void Vt_05();
    virtual void Vt_06();
    virtual void Vt_07();
    virtual void Vt_08();
    virtual void Vt_09();
    virtual void Vt_10();
    virtual void Vt_11();
    virtual void Vt_12();
    virtual void Vt_13();
    virtual void Vt_14();
    virtual void Vt_15();
    virtual void Vt_16();
    virtual void Vt_17();
    virtual int Vat_48(void* hwnd, int msg, int wparam, unsigned int lparam);   // +0x48
    virtual void Vt_19();
    virtual void Vt_20();
    virtual void Vt_21();
    virtual void Vt_22();
    virtual void Vt_23();
    virtual void Vt_24();
    virtual void Vt_25();
    virtual void Vt_26();
    virtual void Vt_27();
    virtual void Vt_28();
    virtual void Vat_74(int x, int y, int a3, int a4);                          // +0x74
    virtual void Vt_30();
    virtual void Vt_31();
    virtual void Vt_32();
    virtual void Vt_33();
    virtual void Vt_34();
    virtual void Vt_35();
    virtual void Vt_36();
    virtual void Vt_37();
    virtual void Vt_38();
    virtual void Vt_39();
    virtual void Vt_40();
    virtual void Vt_41();
    virtual void Vt_42();
    virtual void Vt_43();
    virtual void Vt_44();
    virtual void Vt_45();
    virtual void Vt_46();
    virtual void Vt_47();
    virtual void Vt_48();
    virtual int Vat_C4(C_pnl_edit* who, int a2, int a3, int a4);                // +0xC4
};
class T4B3950App {
public:
    char pad_00[0x1f8];
    int field_1f8;                // +0x1F8
    void M_41F920();
};
class T4B3950Target {
public:
    virtual void Vt_00();
    virtual void Vt_01();
    virtual void Vt_02();
    virtual void Vt_03();
    virtual void Vt_04();
    virtual void Vt_05();
    virtual void Vt_06();
    virtual void Vt_07();
    virtual void Vt_08();
    virtual void Vt_09();
    virtual void Vt_10();
    virtual void Vt_11();
    virtual void Vt_12();
    virtual void Vt_13();
    virtual void Vt_14();
    virtual void Vt_15();
    virtual void Vt_16();
    virtual void Vt_17();
    virtual int Vat_48(void* hwnd, int msg, int wparam, unsigned int lparam);   // +0x48
};
class T4B3950Screens {
public:
    T4B3950Target* Get_49F620();
};
struct T4B3950Rect { int l, t, r, b; };

extern T4B3950App* g_6645c4;
extern char g_66EA48;
extern int g_664508;
extern int g_73E348;
extern "C" __declspec(dllimport) short __stdcall GetKeyState(int vk);
extern int (__stdcall *g_61C2F4)(void* hwnd, int msg, void* w, void* l);  // SendMessageA
extern int (__stdcall *cv_61C038)(int dc, int obj);                    // SelectObject
extern int (__stdcall *g_61C2C4)(void* hwnd, T4B3950Rect* r);                 // GetClientRect
extern int (__stdcall *g_61C294)(int dc, T4B3950Rect* r, int brush);          // FillRect
extern int (__stdcall *g_61C300)(void* hwnd);                                 // SetFocus
extern int (__stdcall *g_61C32C)(void* hwnd, int msg, int w, unsigned int l); // PostMessageA
extern int (__stdcall *g_61C364)(int proc, void* hwnd, int msg, int w, unsigned int l);  // CallWindowProcA
extern int (__stdcall *g_61C2CC)(void* hwnd);                                 // UpdateWindow
extern int (__stdcall *g_61C284)(void* cursor);                               // SetCursor

MATCH_FUNC(0x4B3950)
int C_pnl_edit::M_4B3950(void* hwnd, unsigned int msg, int wparam, unsigned int lparam)
{
    int pt[2];
    int a4;
    T4B3950Rect rc;
    if (field_f8 != 0 && field_6c != 0 && field_70 != 0 && field_108 == 0)
    {
        switch (msg)
        {
        case 0x100:
            if (field_40 != 0)
            {
                if (field_40->Vat_48(hwnd, msg, wparam, lparam))
                    return 0;
                if (wparam == 9)
                {
                    int alt = GetKeyState(0x12) < 0;
                    int ctrl = GetKeyState(0x11) < 0;
                    int shift = GetKeyState(0x10) < 0;
                    g_73E348 = 1;
                    Vat_58(9, lparam, alt, ctrl, shift);
                    g_73E348 = 0;
                    return 0;
                }
                if (wparam == 0xd)
                {
                    field_40->Vat_C4(this, 0, 0, 0);
                    return 0;
                }
                if (wparam == 0x1b)
                {
                    if (field_40->Vat_C4(this, 1, 0, 0) == 0)
                        g_61C2F4(field_f8, 0xc7, 0, 0);
                    return 0;
                }
            }
            else if (wparam == 0x1b)
            {
                g_61C2F4(field_f8, 0xc7, 0, 0);
                return 0;
            }
            break;
        case 0x101:
            if (wparam == 9)
                return 0;
            break;
        case 0xf:
            g_61C278(hwnd, 0, 1);
            break;
        case 0x14:
            if (field_10C != 0)
            {
                cv_61C038(wparam, field_10C);
                g_61C2C4(hwnd, &rc);
                g_61C294(wparam, &rc, field_10C);
                return 1;
            }
            break;
        case 0x102:
            if (M_4B3DB0(wparam) == 0)
                return 0;
            break;
        case 0x104:
            if (field_164 == 0 || field_168 == 0)
            {
                g_61C300(field_20->hwnd_4);
                g_61C32C(field_20->hwnd_4, 0x104, wparam, lparam);
            }
            return 0;
        case 0x200:
            if (g_6645c4->field_1f8 == 0)
            {
                g_664508 = 1;
                g_6645c4->M_41F920();
            }
            if (field_40 != 0)
            {
                int a5;
                M_4A1C10(wparam, lparam, pt, &a4, &a5);
                field_40->Vat_74(field_0c + pt[0], field_10 + pt[1], a4, a5);
            }
            break;
        }
    }
    int sel = 0;
    int s1 = 0;
    int e1 = 0;
    int s2 = 0;
    int e2 = 0;
    if (field_f8 != 0 && msg != 0xb0)
    {
        sel = 1;
        g_61C2F4(field_f8, 0xb0, &s1, &e1);
    }
    int r = g_61C364(field_114[0], hwnd, msg, wparam, lparam);
    if (sel)
    {
        g_61C2F4(field_f8, 0xb0, &s2, &e2);
        if (s2 != s1 || e2 != e1)
        {
            g_61C278(field_f8, 0, 1);
            g_61C2CC(field_f8);
        }
    }
    if (msg == 0x302)
    {
        M_4B3220();
        if (g_6645c4->field_1f8 == 0 && g_664508 == 0)
            g_61C284(0);
    }
    else if (msg == 0x201 || msg == 0x202 || msg == 0x204 || msg == 0x205)
    {
        int x = (unsigned short)lparam + field_0c;
        int y = (unsigned short)(lparam >> 16) + field_10;
        T4B3950Target* t = ((T4B3950Screens*)&g_66EA48)->Get_49F620();
        r = t->Vat_48(field_20->hwnd_4, msg, wparam,
                      (unsigned short)x | ((unsigned long)(unsigned short)y << 16));
    }
    return r;
}
#endif  // MATCHED_NATIVE
