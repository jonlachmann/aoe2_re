#include "C_vt621F6C.hpp"
#include "matched_mem.h"
#include "C_cluster_49F630.hpp"
#include "C_cluster_4A3BB0.hpp"
#include "ui/S4AGetBulk.hpp"
#include "ui/S4ASetBulk.hpp"

// 0x4A0250 — panel base deleting dtor: dtor 0x4A03B0, free when flags & 1.
extern void __cdecl sub_5F90B0(void* p);
class Td4a03b0 {
public:
    void Other_4a03b0();
};
MATCH_FUNC(0x4A0250)
C_vt621F6C* C_vt621F6C::D_4A0250(int flags)
{
    ((Td4a03b0*)this)->Other_4a03b0();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

// 0x4A0270 — default constructor of the 0x621F6C base object. Zero every
// scalar in the binary store order, set +0x38 = 2, +0x6C/+0x7C/+0x80/+0x88 = 1,
// +0xC0 = 0xFA, install the vtable word 0x621F6C at +0, then set
// +0xE8/+0xEC = -1 and return this. The +0x90..+0x9C block and the +0xF0..+0xF6
// bytes are stored out of numeric order (as observed).
MATCH_FUNC(0x4A0270)
C_vt621F6C_4A0270::C_vt621F6C_4A0270()
{
    prev_panel_04 = 0;
    prev_modal_08 = 0;
    x_0c = 0;
    y_10 = 0;
    width_14 = 0;
    height_18 = 0;
    name_1c = 0;
    render_area_20 = 0;
    position_mode_34 = 0;
    need_redraw_38 = 2;
    curr_child_3c = 0;
    parent_40 = 0;
    left_border_44 = 0;
    top_border_48 = 0;
    right_border_4c = 0;
    bottom_border_50 = 0;
    node_54 = 0;
    first_child_58 = 0;
    last_child_5c = 0;
    tab_prev_60 = 0;
    tab_next_64 = 0;
    mouse_captured_68 = 0;
    active_6c = 1;
    visible_70 = 0;
    tab_stop_74 = 0;
    have_focus_78 = 0;
    overlap_children_7c = 1;
    handle_mouse_80 = 1;
    field_88 = 1;
    clip_rgn_8c = 0;
    field_a0 = 0;
    field_a4 = 0;
    field_a8 = 0;
    field_ac = 0;
    field_b0 = 0;
    field_b4 = 0;
    field_b8 = 0;
    field_bc = 0;
    move_tolerance_c4 = 0;
    down_x_c8 = 0;
    down_y_cc = 0;
    down_ctrl_d0 = 0;
    down_shift_d4 = 0;
    down_time_d8 = 0;
    error_dc = 0;
    z_order_e0 = 0;
    field_e4 = 0;
    mouse_action_f0 = 0;
    down_button_f1 = 0;
    panel_type_f2 = 0;
    color_f3 = 0;
    fill_bg_f4 = 0;
    clip_to_parent_f5 = 0;
    draw_rect2_f6 = 0;
    rect_l_90 = 0;
    rect_t_94 = 0;
    rect_r_98 = 0;
    rect_b_9c = 0;
    hold_interval_c0 = 0xfa;
    field_00 = 0x621f6c;
    help_string_e8 = -1;
    help_page_ec = -1;
}

// 0x4A03B0 — panel base destructor body. Reinstall the 0x621F6C vtable word,
// release mouse capture (0x4A1CD0), drop the panel from the panel system
// (unlink its named node when registered, then clear the slots naming it),
// unlink and free its node in the parent chain, delete the clip region, ask
// the parent for a full redraw and free the name. No members with dtors, so
// no EH frame; the raw vtable store keeps the native layout (see 0x4A2C00).
extern "C" __declspec(dllimport) int __stdcall DeleteObject(void* h);
extern void __cdecl sub_5F90B0(void* p);
class C_vt621F6C_4A03B0 {
public:
    int field_00;
    ~C_vt621F6C_4A03B0();
};
MATCH_FUNC(0x4A03B0)
C_vt621F6C_4A03B0::~C_vt621F6C_4A03B0()
{
    C_vt621F6C* p = (C_vt621F6C*)this;
    field_00 = 0x621f6c;
    p->Hook_4A1CD0();
    if (p->name_1c != 0 && g_66EA48.HasPanel_49F9C0((T49F650Key*)p) != 0)
        g_66EA48.UnlinkPanel_49F6E0((const char*)((T49F650Key*)p)->Get_4A2060());
    g_66EA48.ForgetPanel_49F730((int)p);
    if (p->node_54 != 0) {
        if (p->parent_40 != 0) {
            p->parent_40->Unlink_4A05D0(p->node_54);
            p->parent_40 = 0;
        }
        sub_5F90B0(p->node_54);
        p->node_54 = 0;
    }
    p->first_child_58 = 0;
    if (p->clip_rgn_8c != 0) {
        DeleteObject((void*)p->clip_rgn_8c);
        p->clip_rgn_8c = 0;
    }
    if (p->parent_40 != 0)
        p->parent_40->SetRedraw_20(2);
    if (p->name_1c != 0)
        sub_5F90B0((void*)p->name_1c);
}

// 0x4A05D0 — detach a doubly-linked node: fix the +0x58/+0x5C head/tail when
// it is either end, relink its neighbours, clear the +0x3C owner slot when it
// matches, then zero the node's own links.
class T4A05D0Node {
public:
    int owner_00;                 // +0x00 owning registration
    T4A05D0Node* prev_04;         // +0x04
    T4A05D0Node* next_08;         // +0x08
};

// 0x4A0530 — link a node: append at the +0x5C tail when no anchor, otherwise
// insert after/before the anchor by the mode, then fix head/tail when the new
// node is either end.
MATCH_FUNC(0x4A0530)
void C_vt621F6C::M_4A0530(T4A05D0Node* a1, T4A05D0Node* a2, int a3)
{
    if (a2 == 0)
    {
        if ((*(T4A05D0Node **)&first_child_58) == 0)
        {
            a1->prev_04 = 0;
            a1->next_08 = 0;
        }
        else
        {
            T4A05D0Node* node = (*(T4A05D0Node **)&first_child_58);
            while (node->next_08)
                node = node->next_08;
            node->next_08 = a1;
            a1->prev_04 = node;
            a1->next_08 = 0;
        }
    }
    else if (a3 != 0)
    {
        a1->prev_04 = a2;
        a1->next_08 = a2->next_08;
        a2->next_08 = a1;
        if (a1->next_08)
            a1->next_08->prev_04 = a1;
    }
    else
    {
        a1->prev_04 = a2->prev_04;
        a1->next_08 = a2;
        a2->prev_04 = a1;
        if (a1->prev_04)
            a1->prev_04->next_08 = a1;
    }
    if (a1->prev_04 == 0)
        (*(T4A05D0Node **)&first_child_58) = a1;
    if (a1->next_08 == 0)
        (*(T4A05D0Node **)&last_child_5c) = a1;
}

MATCH_FUNC(0x4A05D0)
void C_vt621F6C::M_4A05D0(T4A05D0Node* node)
{
    if (node == (*(T4A05D0Node **)&first_child_58))
        (*(T4A05D0Node **)&first_child_58) = node->next_08;
    if (node == (*(T4A05D0Node **)&last_child_5c))
        (*(T4A05D0Node **)&last_child_5c) = node->prev_04;
    if (node->prev_04)
        node->prev_04->next_08 = node->next_08;
    if (node->next_08)
        node->next_08->prev_04 = node->prev_04;
    node->prev_04 = 0;
    node->next_08 = 0;
    if (curr_child_3c == node->owner_00)
        curr_child_3c = 0;
}

// 0x4A08C0 — mode store at +0x38 with guarded 0x61C30C/0x61C278 replays only
// when the +0x20 subtree and the +0x6C/+0x70 pair are all present.
extern int (__stdcall *g_61c30c)(int a1);
extern void (__stdcall *g_61c278)(int a1, int a2, int a3);
#include "ui/C_vt621F6C.hpp"

MATCH_FUNC(0x4A08C0)
void C_vt621F6C::Hook_4A08C0(int a1)
{
    if (a1 == 1 && need_redraw_38 == 2)
        return;
    need_redraw_38 = a1;
    if (a1 == 0)
        return;
    if (render_area_20 == 0)
        return;
    if (visible_70 == 0)
        return;
    if (active_6c == 0)
        return;
    int* p = (int*)render_area_20;
    if (g_61c30c(*(int*)((char*)p + 4)) == 0)
        return;
    g_61c278(*(int*)((char*)render_area_20 + 4), (int)((char*)this + 0x24), 0);
}

// 0x4A0A50 — panel base slot 12 (draw): clear the redraw state, then, when the
// panel has a draw area and is visible and active, erase its rect: through
// the parent's background slot (+0x3C with +0xF6 set, else +0x34) unless
// +0xF4 is set or there is no parent, else by filling it with colour +0xF3.
MATCH_FUNC(0x4A0A50)
void C_vt621F6C::Draw_4A0A50()
{
    need_redraw_38 = 0;
    if (render_area_20 == 0 || visible_70 == 0 || active_6c == 0)
        return;
    if (fill_bg_f4 == 0 && parent_40 != 0) {
        if (draw_rect2_f6 != 0)
            parent_40->DrawBackground_3C(clip_rect_24);
        else
            parent_40->DrawBackground_34(clip_rect_24);
        return;
    }
    render_area_20->Fill_460180(clip_rect_24, color_f3);
}

// 0x4A1AF0 — slot +0x7C double click: active panels without capture test the
// point and offer it to the children (tail first); then, when mouse input is
// enabled, button 1/2 go to slots +0xA4/+0xB8 and anything unhandled falls
// back to the +0x70 mouse-down slot.
MATCH_FUNC(0x4A1AF0)
int C_vt621F6C::DblClick_4A1AF0(char button, int x, int y, int ctrl, int shift)
{
    if (active_6c == 0)
        return 0;
    if (field_88 == 0)
        return 0;
    if (mouse_captured_68 == 0) {
        if (Contains_CC(x, y) == 0)
            return 0;
        for (T4A2280Node* n = last_child_5c; n != 0; n = n->field_4) {
            int r = n->field_0->DblClick_7C(button, x, y, ctrl, shift);
            if (r != 0)
                return r;
        }
    }
    if (handle_mouse_80 == 0)
        return 0;
    int r = 0;
    if (button == 1)
        r = LeftDblClick_A4(x, y, ctrl, shift);
    else if (button == 2)
        r = RightDblClick_B8(x, y, ctrl, shift);
    if (r != 0)
        return r;
    return MouseDown_70(button, x, y, ctrl, shift);
}

// 0x4A1CD0 — if the +0x68 registration is set, detach it from the manager at
// 0x66EA48 only when that manager reports this exact object, then clear it.
extern void (*g_pfn_61c320)();
#include "ui/C_TRIBE_Screen_Options.hpp"

MATCH_FUNC(0x4A1CD0)
void C_vt621F6C::Hook_4A1CD0()
{
    if (mouse_captured_68 != 0)
    {
        if (((C_cluster_49F630*)0x66ea48)->GetCapturePanel_48F970() == (int)this)
        {
            ((C_cluster_49F630*)0x66ea48)->SetCapturePanel_5BE8D0(0);
            g_pfn_61c320();
        }
        mouse_captured_68 = 0;
    }
}

// 0x4A1E50 — when the +0x40 subobject exists, forward through its 0x4A1EA0
// method; otherwise map the masked a1 selector to the +0xE0 value.
class T4A1EA0 {
public:
    void SetChildOrder_4A1EA0(void* a1, int a2, short a3);
};
// S4A1E50: ui/C_vt621F6C.hpp

MATCH_FUNC(0x4A1E50)
void S4A1E50::M_4A1E50(int a1, short a2)
{
    if (parent_40)
    {
        ((T4A1EA0*)parent_40)->SetChildOrder_4A1EA0(this, a1, a2);
        return;
    }
    int sel = a1 & 0xff;
    switch (sel)
    {
    case 0:
        z_order_e0 = a2;
        break;
    case 1:
        z_order_e0 = 0;
        break;
    case 2:
        z_order_e0 = 0;
        break;
    }
}

// 0x4A2060 — panel name pointer (+0x1C).
#include "ui/C_vt621F6C_views.hpp"   // S4A2060 / T4A5C10Panels
MATCH_FUNC(0x4A2060)
int S4A2060::Get_4A2060()
{
    return *(int*)((char*)this + 0x1c);
}

MATCH_FUNC(0x4A21A0)
int S4AGetBulk::Get_4A21A0()
{
    return *(int*)((char*)this + 0xe8);
}

// S4A2100: ui/C_vt621F6C.hpp

MATCH_FUNC(0x4A21B0)
void S4A2100::SetE8_4A21B0(int a, int b)
{
    help_string_e8 = a;
    help_page_ec = b;
}

// 0x4B9F70 — C_pnl_txt constructor. Call the base ctor at 0x4A0270 (installing
// the 0x621F6C base vtable), zero the +0xF8..+0x1A4 extension in the observed
// order, then install the C_pnl_txt vtable 0x623318 at +0 and set +0xF2 = 1.
MATCH_FUNC(0x4B9F70)
C_pnl_txt_4B9F70::C_pnl_txt_4B9F70()
{
    field_f8 = 0;
    field_fc = 0;
    field_fe = 0;
    field_100 = 0;
    field_102 = 0;
    field_104 = 0;
    field_106 = 0;
    field_118 = 0;
    field_11c = 0;
    field_120 = 0;
    field_124 = 0;
    field_128 = 7;
    field_12c = 0;
    field_130 = 2;
    field_134 = 2;
    field_138 = 0xffffff;
    field_13c = 0;
    field_140 = 0xffff;
    field_144 = 0;
    field_148 = 0;
    field_14c = 0;
    field_150 = 0;
    field_154 = 0;
    field_158 = 0;
    field_15c = 0;
    field_160 = 0;
    field_162 = 0;
    field_164 = 0;
    field_16c = 0;
    field_170 = 0;
    field_174 = 0;
    field_178 = 0;
    field_17c = 0;
    field_180 = 0;
    field_184 = 0;
    field_188 = 0;
    field_18c = 0;
    field_18d = 0;
    field_18e = 0;
    field_18f = 0;
    field_190 = 0;
    field_191 = 0;
    field_194 = 0;
    field_198 = 0;
    field_19c = 0;
    field_1a4 = 0;
    handle_mouse_80 = 0;
    field_108 = 0;
    field_10c = 0;
    field_110 = 0;
    field_114 = 0;
    field_168 = 0xff;
    field_00 = 0x623318;
    panel_type_f2 = 1;
}

// Minimal owners of the callees reached at the end of the ctor. Both bodies are
// already matched elsewhere (0x4A2070, 0x49F650); only the mangled symbols are
// needed here so the relocatable calls resolve.
#include "ui/C_vt622060.hpp"
#include "C_cluster_49F630.hpp"

// 0x4A00E0 — one-argument constructor of the 0x621F6C base object. Same
// zero-init sequence and defaults as the default ctor, but also clears +0x84,
// installs the vtable at +0, calls M_4A2070(a1) on this object, sets
// +0xE8/+0xEC = -1 and +0xF7 = 0, then, when the +0x1C name pointer is
// non-empty, inserts this object into the 0x66EA48 list through 0x49F650.
MATCH_FUNC(0x4A00E0)
C_vt621F6C_4A00E0::C_vt621F6C_4A00E0(char* a1)
{
    prev_panel_04 = 0;
    prev_modal_08 = 0;
    x_0c = 0;
    y_10 = 0;
    width_14 = 0;
    height_18 = 0;
    name_1c = 0;
    render_area_20 = 0;
    position_mode_34 = 0;
    need_redraw_38 = 2;
    curr_child_3c = 0;
    parent_40 = 0;
    left_border_44 = 0;
    top_border_48 = 0;
    right_border_4c = 0;
    bottom_border_50 = 0;
    node_54 = 0;
    first_child_58 = 0;
    last_child_5c = 0;
    tab_prev_60 = 0;
    tab_next_64 = 0;
    mouse_captured_68 = 0;
    active_6c = 1;
    visible_70 = 0;
    tab_stop_74 = 0;
    have_focus_78 = 0;
    overlap_children_7c = 1;
    handle_mouse_80 = 1;
    just_drawn_84 = 0;
    field_88 = 1;
    clip_rgn_8c = 0;
    field_a0 = 0;
    field_a4 = 0;
    field_a8 = 0;
    field_ac = 0;
    field_b0 = 0;
    field_b4 = 0;
    field_b8 = 0;
    field_bc = 0;
    hold_interval_c0 = 0xfa;
    move_tolerance_c4 = 0;
    down_x_c8 = 0;
    down_y_cc = 0;
    down_ctrl_d0 = 0;
    down_shift_d4 = 0;
    down_time_d8 = 0;
    error_dc = 0;
    z_order_e0 = 0;
    field_e4 = 0;
    mouse_action_f0 = 0;
    down_button_f1 = 0;
    panel_type_f2 = 0;
    color_f3 = 0;
    fill_bg_f4 = 0;
    clip_to_parent_f5 = 0;
    draw_rect2_f6 = 0;
    field_00 = 0x621f6c;
    rect_l_90 = 0;
    rect_t_94 = 0;
    rect_r_98 = 0;
    rect_b_9c = 0;
    ((C_vt621F6C*)this)->SetName_4A2070(a1);
    help_string_e8 = -1;
    help_page_ec = -1;
    need_restore_f7 = 0;
    if (name_1c != 0 && *(char*)name_1c != 0)
        ((C_cluster_49F630*)0x66ea48)->AddPanel_49F650((T49F650Key*)this, 0, 0);
}

#include "ui/T45F5C0Entry.hpp"

extern int (__stdcall *cv_61C05C)(void* a1, int a2, int a3, void* a4);
extern int __cdecl sub_5FF460(char* a1, char* a2);
extern char* __cdecl sub_5FEE50(char* a1, int a2);
extern int __cdecl sub_5FCE14(char* dst, char* fmt, ...);
extern void __cdecl sub_5F90B0(void* p);

// 0x4A2370 — one-argument constructor of the 0x622060-vtable object. Forward
// a1 to the base constructor at 0x4A00E0 (which installs the 0x621F6C base
// vtable), install the derived vtable word 0x622060 at +0, then run the
// 0x4A2AC0 setup on this object and return this.
MATCH_FUNC(0x4A2370)
C_vt622060_4A2370::C_vt622060_4A2370(char* a1)
    : C_vt621F6C_4A00E0(a1)
{
    *(int*)((char*)this + 0) = 0x622060;
    ((C_vt622060*)this)->Init_4A2AC0();
}

class Td4a2c00 {
public:
    void Other_4a2c00();
};
MATCH_FUNC(0x4A23C0)
C_vt622060* C_vt622060::D_4A23C0(int flags)
{
    ((Td4a2c00*)this)->Other_4a2c00();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

// 0x4A2C00 — release the 0x622060 object: reinstall the derived vtable word,
// run the 0x4A2C70 teardown (which frees the +0x480/+0x478/+0x208.. owned
// blocks) and let the base destructor at 0x4A03B0 finish. Carries the dtor
// address in the class name so the VC6 destructor symbol is byte-comparable.
// The vtable store must be compiler-emitted (before the EH state = 0 store),
// so under VC6 the dtor uses a local vptr-carrying base (B4A2C00, dtor =
// 0x4A03B0) with the guest layout; natively the raw-store form is kept.
#ifndef MATCHED_NATIVE
class B4A2C00 {
public:
    virtual void vslot_00(int a1);
    ~B4A2C00();                    // 0x4A03B0
    char pad_04[0x58 - 4];
    void* first_child_58;       // +0x58 child chain head (TPanel)
};
class C_vt622060_4A2C00 : public B4A2C00 {
public:
    virtual void vslot_00(int a1);
    ~C_vt622060_4A2C00();
};
#else
class C_vt622060_4A2C00 : public C_vt621F6C_4A00E0 {
public:
    ~C_vt622060_4A2C00();
};
#endif
class T4A2C00Node {
public:
    virtual void vslot_00(int a1);
};
MATCH_FUNC(0x4A2C00)
C_vt622060_4A2C00::~C_vt622060_4A2C00()
{
#ifdef MATCHED_NATIVE
    *(int*)((char*)this + 0) = 0x622060;
#endif
    ((C_vt622060*)this)->Teardown_4A2C70();
    int* head;
    while ((head = (int*)first_child_58) != 0)
    {
        T4A2C00Node* n = *(T4A2C00Node**)head;
        if (n)
            n->vslot_00(1);
    }
}

#include "gfx/TDrawArea.hpp"

// 0x4A2C70 — panel_ez teardown: delete the shadow draw area (+0x480), the
// edit brush (+0x478, only when not shared: +0x474 == 0), both background
// pictures, release the cached palette (+0x210), destroy the shadow remap
// object (+0x460, virtual deleting dtor) and the button shape (+0x45C).
MATCH_FUNC(0x4A2C70)
void C_vt622060::Teardown_4A2C70()
{
    if (bg_shape_480 != 0) {
        delete (TDrawArea*)bg_shape_480;
        bg_shape_480 = 0;
    }
    if (edit_color_478 != 0) {
        if (field_474 == 0)
            DeleteObject((void*)edit_color_478);
        edit_color_478 = 0;
    }
    if (bg_pic_208 != 0) {
        delete bg_pic_208;
        bg_pic_208 = 0;
    }
    if (bg_pic_alt_20C != 0) {
        delete bg_pic_alt_20C;
        bg_pic_alt_20C = 0;
    }
    if (palette_210 != 0) {
        g_66EA48.ReleasePalette_49FE00(palette_210);
        palette_210 = 0;
    }
    if (bg_remap_460 != 0) {
        ((T4A2C00Node*)bg_remap_460)->vslot_00(1);
        bg_remap_460 = 0;
    }
    if (btn_shape_45C != 0) {
        delete (T51E7F0Entry*)btn_shape_45C;
        btn_shape_45C = 0;
    }
}

// 0x4A2D50 — (re)build the shadow draw area (+0x480) when missing or when
// forced: with the draw system's +0x28 flags temporarily masked to bit 0,
// create the "<name> Shadow Panel" area, size it to the background picture
// (clamped to the panel), fill it with +0x468, draw the picture into it and
// remap the whole area through the +0x460 shadow table.
struct T4A2D50Sys {
    char pad_00[0x28];
    int flags_28;                 // +0x28
};
typedef int (__cdecl *Sprintf3_4A2D50)(char* dst, const char* fmt, int a1);
// WIP: 72 diff lines, same size (467). The flags re-read inside the branch
// needs the volatile read of `saved` (a plain read is CSE'd into ebp). What's
// left is a one-step eax->ecx->edx register rotation from the first temp on
// (orig: sys in edx then `mov eax,edx`; ours: sys in eax), which also moves the
// sprintf/FrameRect_51EB90/M_45FB60/Draw_51EFF0 argument preloads. Tried: sys local,
// s2 copy, volatile field, `x = x & 1`, all 24 orders of x0/y0/x1/y1 (no effect).
// Bucket RA-SCR (docs/wip_analysis.md). Scripts/permute.py: no exact form.
// W5-05: without the volatile every form CSEs the re-read into ebp (52-53 lines):
// inline mask helper/getter, int* and char* typed reads, sys/s2 pointer copies.
// W8: a float-typed `saved` copy (int <-> float views) gives 30 lines but CSEs the re-read
// (mov edi,edx): still wrong; kept the volatile form.
WIP_FUNC(0x4A2D50)
void C_vt622060::SetupShadowArea_4A2D50(int force)
{
#ifndef MATCHED_NATIVE
    char name[256];
    if (bg_shape_480 != 0 && force == 0)
        return;
    if (bg_pic_208 == 0 || bg_remap_460 == 0)
        return;
    int saved = *(volatile int*)&((T4A2D50Sys*)render_area_20->field_00)->flags_28;
    if (bg_shape_480 == 0) {
        ((T4A2D50Sys*)render_area_20->field_00)->flags_28 &= 1;
        ((Sprintf3_4A2D50)sub_5FCE14)(name, "%s Shadow Panel", name_1c);
        bg_shape_480 = (T4A2F90Shape*)new TDrawArea(name, 0);
    }
    if (bg_shape_480 != 0) {
        int x0, y0, x1, y1;
        bg_pic_208->FrameRect_51EB90(&x0, &y0, &x1, &y1, 0);
        int w = x1 - x0 + 1;
        int h = y1 - y0 + 1;
        if (w > width_14)
            w = width_14;
        if (h > height_18)
            h = height_18;
        if (((TDrawArea*)bg_shape_480)->Attach_45FB60(render_area_20->field_00, w, h, 0, 0) != 0) {
            ((TDrawArea*)bg_shape_480)->Fill_460180(0, fill_color_468);
            if (((TDrawArea*)bg_shape_480)->Lock_45FD90((int)"panel_ez::setup_shadow_area", 1) != 0) {
                bg_pic_208->Draw_51EFF0((TDrawArea*)bg_shape_480, 0, 0, 0, 0);
                ((TDrawArea*)bg_shape_480)->Set_461B40(bg_remap_460);
                ((TDrawArea*)bg_shape_480)->RemapRect_461B50(0, 0, w - 1, h - 1);
                ((TDrawArea*)bg_shape_480)->Unlock_45FE10((int)"panel_ez::setup_shadow_area");
            }
        }
    }
    ((T4A2D50Sys*)render_area_20->field_00)->flags_28 = saved;
#endif
}

// 0x4A2F30 — thiscall forwarder to 0x4A0C10.
#include "ui/S4A0C10.hpp"   // T4A0C10
MATCH_FUNC(0x4A2F30)
void C_vt622060::M_4A2F30(int a1)
{
    ((T4A0C10*)this)->Other_4A0C10(a1);
}

// 0x4A2F40 — two flag bytes at +0xF6/+0xF7: reset the +0x480 subobject on
// the first flag, then drive vtable slot 0xFC from the second. S4A2F40 is a
// call-only view for the one-argument +0xFC slot (local view kept: the
// header's slot_63 takes no argument).
class S4A2F40 {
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
    virtual void Vt_18();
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
    virtual void Vt_29();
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
    virtual void Vt_49();
    virtual void Vt_50();
    virtual void Vt_51();
    virtual void Vt_52();
    virtual void Vt_53();
    virtual void Vt_54();
    virtual void Vt_55();
    virtual void Vt_56();
    virtual void Vt_57();
    virtual void Vt_58();
    virtual void Vt_59();
    virtual void Vt_60();
    virtual void Vt_61();
    virtual void Vt_62();
    virtual void Dispatch_fc(int a1);
};

MATCH_FUNC(0x4A2F40)
void C_vt622060::Draw_4A2F40()
{
    if (need_restore_f7)
    {
        if (bg_shape_480)
            SetupShadowArea_4A2D50(1);
        need_restore_f7 = 0;
    }
    if (draw_rect2_f6)
        ((S4A2F40*)this)->Dispatch_fc(1);
    else
        ((S4A2F40*)this)->Dispatch_fc(0);
}

// The parent panel: only its +0x18/+0x1C extent is read.
struct T4A23E0Parent {
    char pad_00[0x18];
    int width;   // +0x18
    int height;  // +0x1C
};

extern int __cdecl sub_4BE490(int a1, int a2, int* a3, int* a4);
extern int __cdecl sub_5FCD56(char* str, char* fmt, ...);
extern int __cdecl sub_5FDCD4(char* path, int flags);
extern int __cdecl sub_5FDFB5(int fh, int off, int whence);
extern int __cdecl sub_5FDFA4(int fh);
extern void* __cdecl sub_5F8FF0(int n, int size);
extern int __cdecl sub_5FDADE(int fh, void* buf, int n);
extern int __cdecl sub_5FDA2B(int fh);

#define RGB_4A23E0(r, g, b) \
    ((int)(((unsigned char)(r) | ((unsigned short)((unsigned char)(g)) << 8)) | \
           (((unsigned int)(unsigned char)(b)) << 16)))

// 0x4A23E0 — panel setup from an info script. Store a10 at +0x484, set the
// name/id (0x4A33C0), size the panel (full parent extent when a5, else
// a8 x a9 centred on the parent when a6/a7 are -1), run the 0x4A0460 base
// init and the +0x100 resize, then read the info text: "<name>.sin" from disk
// when +0x204 is -1, else the 'bina' resource +0x204. sscanf it into the three
// resolution background pairs, palette, cursor, the +0x460/+0x464 shade, the
// two string tables, the scalars and six colour pairs, and apply them.
MATCH_FUNC(0x4A23E0)
int C_vt622060::M_4A23E0(int a1, int a2, char* a3, int a4, int a5,
                         int a6, int a7, int a8, int a9, int a10)
{
    char label[256] = "";
    int mustFree;
    char path[260];
    char bg2Pic[260], bg3Pal[260], bg1Pal[260], palName[260], bg2Pal[260];
    char cursorName[260], bg3Pic[260], strName[260], bg1Pic[260], str2Name[260];
    int size;
    int bg1PicId, bg1PalId, bg2PicId, bg2PalId, bg3PicId, bg3PalId;
    int palId, cursorId, shadeId, strId, str2Id, scalar1, scalar2;
    int b1, b2, b3, b4, b5, b6;
    int c1r, c1g, c1b, c2r, c2g, c2b, c3r, c3g, c3b;
    int c4r, c4g, c4b, c5r, c5g, c5b, c6r, c6g, c6b;
    char* buf;
    T4A23E0Parent* parent = (T4A23E0Parent*)a1;

    *(int*)((char*)this + 0x484) = a10;
    mustFree = -1;
    SetBackground_4A33C0(a3, a4);
    if (a5 != 0)
    {
        a6 = 0;
        a7 = 0;
        if (parent != 0)
        {
            a8 = parent->width;
            a9 = parent->height;
        }
        else
        {
            a8 = 0;
            a9 = 0;
        }
    }
    else if (a8 > 0 && a9 > 0 && parent != 0)
    {
        if (a6 == -1)
            a6 = parent->width / 2 - a8 / 2;
        if (a7 == -1)
            a7 = parent->height / 2 - a9 / 2;
    }
    if (Setup_4A0460(a1, a2, a6, a7, a8, a9,
                                                  0) == 0)
        return 0;
    slot_64(a8, a9);
    if (a5 != 0)
        SetPositioning_18(1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);

    buf = 0;
    if (*(int*)((char*)this + 0x204) == -1)
    {
        char* name = (char*)this + 0x100;
        if (name != 0 && *name != 0)
        {
            if (sub_5FEE50(name, '.') == 0)
                sub_5FCE14(path, "%s.sin", name);
            else
                sub_5FCE14(path, "%s", name);
            int fh = sub_5FDCD4(path, 0x8000);
            if (fh != -1)
            {
                sub_5FDFB5(fh, 0, 2);
                int len = sub_5FDFA4(fh);
                buf = (char*)sub_5F8FF0(len + 1, 1);
                if (buf != 0)
                {
                    sub_5FDFB5(fh, 0, 0);
                    sub_5FDADE(fh, buf, len);
                    mustFree = 1;
                }
                sub_5FDA2B(fh);
            }
        }
    }
    if (buf == 0)
    {
        if (*(int*)((char*)this + 0x204) == -1)
            return 1;
        buf = (char*)sub_4BE490(0x62696e61, *(int*)((char*)this + 0x204),
                                &mustFree, &size);
        if (buf == 0)
            return 1;
    }

    if (sub_5FCD56(buf,
            "%s %s %s %d %d   %s %s %s %d %d   %s %s %s %d %d   %s %s %d   "
            "%s %s %d   %s %s %d   %s %s %d   %s %s %d   %s %d   %s %d    "
            "%s %d %d %d %d %d %d   %s %d %d %d   %s %d %d %d   %s %d %d %d   "
            "%s %d %d %d  %s %d %d %d  %s %d %d %d",
            label, bg1Pic, bg1Pal, &bg1PicId, &bg1PalId,
            label, bg2Pic, bg2Pal, &bg2PicId, &bg2PalId,
            label, bg3Pic, bg3Pal, &bg3PicId, &bg3PalId,
            label, palName, &palId,
            label, cursorName, &cursorId,
            label, label, &shadeId,
            label, strName, &strId,
            label, str2Name, &str2Id,
            label, &scalar1,
            label, &scalar2,
            label, &b1, &b2, &b3, &b4, &b5, &b6,
            label, &c1r, &c1g, &c1b,
            label, &c2r, &c2g, &c2b,
            label, &c3r, &c3g, &c3b,
            label, &c4r, &c4g, &c4b,
            label, &c5r, &c5g, &c5b,
            label, &c6r, &c6g, &c6b) != -1)
    {
        SetInt_4A38F0(1);
        SetInt_4A3900(0);
        if (*(int*)(*(int*)((char*)this + 0x20) + 0x18) >= 0x400 &&
            sub_5FF460(bg2Pic, "none") != 0)
        {
            if (*(int*)(*(int*)((char*)this + 0x20) + 0x18) < 0x500)
            {
                M_4A3430(bg2Pic, bg2PicId);
                M_4A35A0(bg2Pal, bg2PalId);
            }
            else
            {
                M_4A3430(bg3Pic, bg3PicId);
                M_4A35A0(bg3Pal, bg3PalId);
            }
        }
        else
        {
            M_4A3430(bg1Pic, bg1PicId);
            M_4A35A0(bg1Pal, bg1PalId);
        }
        ((C_cluster_4A3BB0*)this)->SetCount_4A3BB0(shadeId);
        M_4A3760(palName, palId);
        SetAltBackground_4A38A0(cursorName, cursorId);
        SetInt_4A3910(scalar1);
        M_4A3710(scalar2, scalar2);
        Set_4A3920(b1, b2, b3, b4, b5, b6);
        Set_4A3960(RGB_4A23E0(c1r, c1g, c1b),
                                     RGB_4A23E0(c2r, c2g, c2b));
        Set_4A3980(RGB_4A23E0(c3r, c3g, c3b),
                                     RGB_4A23E0(c4r, c4g, c4b));
        Set_4A39A0(RGB_4A23E0(c5r, c5g, c5b),
                                     RGB_4A23E0(c6r, c6g, c6b));
        Set_4A39C0(RGB_4A23E0(c1r, c1g, c1b),
                                     RGB_4A23E0(c2r, c2g, c2b));
        SetInt_4A39E0(2);
        LoadButtonShape_4A3A50(strName, strId);
        SetButtonShape_4A39F0(str2Name, str2Id);
    }
    if (mustFree == 1)
        sub_5F90B0(buf);
    return 1;
}

// 0x4A2AC0 — initialize the 0x622060 object's extension fields. No calls and
// no arguments; the stores follow the binary order exactly, including the
// split -1/0 defaults at +0x204/+0x318/+0x458, the 0xFFFFFF triple block, the
// +0x328..+0x32D byte range, the +0x350 = 2 default and the late +0x464/+0x480/
// +0x488/+0x490/+0x494/+0x7E0/+0x48C zeroing.
MATCH_FUNC(0x4A2AC0)
void C_vt622060::Init_4A2AC0()
{
    *(int*)((char*)this + 0xf8) = 0x280;
    *(int*)((char*)this + 0xfc) = 0x1e0;
    *(unsigned char*)((char*)this + 0x100) = 0;
    *(int*)((char*)this + 0x204) = -1;
    *(int*)((char*)this + 0x208) = 0;
    *(int*)((char*)this + 0x20c) = 0;
    *(int*)((char*)this + 0x210) = 0;
    *(unsigned char*)((char*)this + 0x214) = 0;
    *(int*)((char*)this + 0x318) = -1;
    *(int*)((char*)this + 0x31c) = 0;
    *(int*)((char*)this + 0x320) = 0;
    *(int*)((char*)this + 0x324) = 0;
    *(unsigned char*)((char*)this + 0x328) = 0;
    *(unsigned char*)((char*)this + 0x329) = 0;
    *(unsigned char*)((char*)this + 0x32a) = 0;
    *(unsigned char*)((char*)this + 0x32b) = 0;
    *(unsigned char*)((char*)this + 0x32c) = 0;
    *(unsigned char*)((char*)this + 0x32d) = 0;
    *(int*)((char*)this + 0x330) = 0xffffff;
    *(int*)((char*)this + 0x334) = 0;
    *(int*)((char*)this + 0x338) = 0xffff;
    *(int*)((char*)this + 0x33c) = 0;
    *(int*)((char*)this + 0x340) = 0xffffff;
    *(int*)((char*)this + 0x344) = 0;
    *(int*)((char*)this + 0x348) = 0xffffff;
    *(int*)((char*)this + 0x34c) = 0;
    *(int*)((char*)this + 0x350) = 2;
    *(unsigned char*)((char*)this + 0x354) = 0;
    *(int*)((char*)this + 0x458) = -1;
    *(int*)((char*)this + 0x45c) = 0;
    *(int*)((char*)this + 0x460) = 0;
    *(unsigned char*)((char*)this + 0x468) = 0;
    *(unsigned char*)((char*)this + 0x469) = 0;
    *(int*)((char*)this + 0x46c) = 0;
    *(unsigned char*)((char*)this + 0x470) = 0;
    *(int*)((char*)this + 0x474) = 0;
    *(int*)((char*)this + 0x478) = 0;
    *(int*)((char*)this + 0x47c) = 0;
    *(int*)((char*)this + 0x464) = 0;
    *(int*)((char*)this + 0x480) = 0;
    *(int*)((char*)this + 0x488) = 0;
    *(int*)((char*)this + 0x490) = 0;
    *(int*)((char*)this + 0x494) = 0;
    *(int*)((char*)this + 0x7e0) = 0;
    *(int*)((char*)this + 0x48c) = 0;
}

// 0x4A3370 — mouse dispatch (slot +0x70): give the +0x470 pending-cursor
// check 0x4A6290 (a1..a3) the first look; otherwise forward all five args to
// the 0x4A16C0 base handler.
MATCH_FUNC(0x4A3370)
int C_vt622060::M_4A3370(int a1, int a2, int a3, int a4, int a5)
{
    if (M_4A6290((char)a1, a2, a3))
        return 1;
    return MouseDown_4A16C0(a1, a2, a3, a4, a5);
}

// 0x4A33C0 — name setter at +0x100 (0x103-byte buffer terminated at +0x203)
// and the +0x204 value; a null source clears the first byte.
extern void __cdecl sub_5FCB40(void* dst, void* src, int n);

MATCH_FUNC(0x4A33C0)
void C_vt622060::SetBackground_4A33C0(char* a1, int a2)
{
    if (a1)
    {
        sub_5FCB40(name_100, a1, 0x103);
        field_203 = 0;
        bg_id_204 = a2;
    }
    else
    {
        name_100[0] = 0;
        bg_id_204 = a2;
    }
}

// 0x4A3430 — load the object's +0x208 entry. Release any old entry (0x51EAE0
// then 0x5F90B0), seed the 0x104-byte name buffer, and, when a1 names a
// non-empty entry containing "none", build "%s" or "%s.shp" and allocate a
// 0x1C entry with (Buffer, FileHandle). Otherwise, when FileHandle != -1,
// allocate the entry from the empty default name and FileHandle. Store the new
// entry at +0x208; if it has not been marked valid at +0x14, delete it and
// clear the field. Return whether the field is still non-null.
MATCH_FUNC(0x4A3430)
int C_vt622060::M_4A3430(char* Str, int FileHandle)
{
    char Buffer[260];
    T51E7F0Entry* old = *(T51E7F0Entry**)((char*)this + 0x208);
    if (old != 0)
    {
        old->~T51E7F0Entry();
        sub_5F90B0(old);
        *(void**)((char*)this + 0x208) = 0;
    }
    if (Str != 0 && *Str != 0 && sub_5FF460(Str, (char*)ADDR(0x653520)) != 0)
    {
        if (sub_5FEE50(Str, '.') == 0)
            sub_5FCE14(Buffer, "%s.shp", Str);
        else
            sub_5FCE14(Buffer, "%s", Str);
        *(T51E7F0Entry**)((char*)this + 0x208) =
            new T51E7F0Entry(Buffer, FileHandle);
    }
    else if (FileHandle != -1)
    {
        *(T51E7F0Entry**)((char*)this + 0x208) =
            new T51E7F0Entry((char*)ADDR(0x662be0), FileHandle);
    }
    if (*(T51E7F0Entry**)((char*)this + 0x208) != 0 &&
        (*(T51E7F0Entry**)((char*)this + 0x208))->valid_14 == 0)
    {
        delete *(T51E7F0Entry**)((char*)this + 0x208);
        *(void**)((char*)this + 0x208) = 0;
    }
    return *(int*)((char*)this + 0x208) != 0;
}

// 0x4A35A0 — sibling of 0x4A3430 for the +0x20C entry. Same release/load/build/
// allocate/validate sequence; the only difference is the entry field offset.
MATCH_FUNC(0x4A35A0)
int C_vt622060::M_4A35A0(char* Str, int FileHandle)
{
    char Buffer[260];
    T51E7F0Entry* old = *(T51E7F0Entry**)((char*)this + 0x20c);
    if (old != 0)
    {
        old->~T51E7F0Entry();
        sub_5F90B0(old);
        *(void**)((char*)this + 0x20c) = 0;
    }
    if (Str != 0 && *Str != 0 && sub_5FF460(Str, (char*)ADDR(0x653520)) != 0)
    {
        if (sub_5FEE50(Str, '.') == 0)
            sub_5FCE14(Buffer, "%s.shp", Str);
        else
            sub_5FCE14(Buffer, "%s", Str);
        *(T51E7F0Entry**)((char*)this + 0x20c) =
            new T51E7F0Entry(Buffer, FileHandle);
    }
    else if (FileHandle != -1)
    {
        *(T51E7F0Entry**)((char*)this + 0x20c) =
            new T51E7F0Entry((char*)ADDR(0x662be0), FileHandle);
    }
    if (*(T51E7F0Entry**)((char*)this + 0x20c) != 0 &&
        (*(T51E7F0Entry**)((char*)this + 0x20c))->valid_14 == 0)
    {
        delete *(T51E7F0Entry**)((char*)this + 0x20c);
        *(void**)((char*)this + 0x20c) = 0;
    }
    return *(int*)((char*)this + 0x20c) != 0;
}

// 0x4A3710 — record the two selector bytes and publish a counter from the
// 0x61C040 allocator after notifying slot +0x10.
extern int (__stdcall *g_61C040)(int a1);

MATCH_FUNC(0x4A3710)
void C_vt622060::M_4A3710(int a1, int a2)
{
    this->slot_04(a1);
    fill_color_468 = a1;
    fill_color_alt_469 = a2;
    edit_color_478 = g_61C040(4);
    field_474 = 1;
    edit_color2_47C = 0;
}

// 0x4A3760 — rebuild the +0x210/+0x460 pair. Clear +0x210 through the
// 0x66EA48 record remover, release a +0x460 object through its slot 0 with 1,
// then when Delimiter != -1 (or a valid "none" string names it) build the
// +0x210 record via 0x49FB60(String1, Delimiter, 1). Store the result; if it is
// present and +0x464 is positive, read 256 palette entries through 0x61C05C
// and, only on success, allocate a 0x38 object constructed with (+0x20,
// +0x464, 0, entries) into +0x460. That populated path always returns 1.
MATCH_FUNC(0x4A3760)
int C_vt622060::M_4A3760(char* String1, int Delimiter)
{
    T45F5C0Entry pPalEntries[0x100];
    if (*(int*)((char*)this + 0x210) != 0)
    {
        ((C_cluster_49F630*)0x66ea48)->ReleasePalette_49FE00(*(int*)((char*)this + 0x210));
        *(int*)((char*)this + 0x210) = 0;
    }
    T460Obj* old = (T460Obj*)*(void**)((char*)this + 0x460);
    if (old != 0)
    {
        old->slot_000(1);
        *(void**)((char*)this + 0x460) = 0;
    }
    if (Delimiter == -1 &&
        (String1 == 0 || *String1 == 0 ||
         sub_5FF460(String1, (char*)ADDR(0x653520)) == 0))
        return 1;
    int v = ((C_cluster_49F630*)0x66ea48)->GetPalette_49FB60(String1, Delimiter, 1);
    *(int*)((char*)this + 0x210) = v;
    if (v != 0 && *(int*)((char*)this + 0x464) > 0)
    {
        if (cv_61C05C((void*)v, 0, 0x100, pPalEntries) != 0)
        {
            T4233E0_4233E0* obj =
                new T4233E0_4233E0(*(int*)((char*)this + 0x20),
                                   *(int*)((char*)this + 0x464), 0,
                                   (char*)pPalEntries);
            *(void**)((char*)this + 0x460) = obj;
        }
        return 1;
    }
    return 0;
}

// 0x4A38A0 — copy the name into +0x214, store the value at +0x318, return 1.
MATCH_FUNC(0x4A38A0)
int C_vt622060::SetAltBackground_4A38A0(char* a1, int a2)
{
    strcpy(name_214, a1);
    alt_bg_id_318 = a2;
    return 1;
}

MATCH_FUNC(0x4A38F0)
void C_vt622060::SetInt_4A38F0(int v)
{
    draw_fill_320 = v;
}

MATCH_FUNC(0x4A3900)
void C_vt622060::SetInt_4A3900(int v)
{
    draw_bevel_324 = v;
}

MATCH_FUNC(0x4A3910)
void C_vt622060::SetInt_4A3910(int v)
{
    bg_mode_31C = v;
}

MATCH_FUNC(0x4A3920)
void C_vt622060::Set_4A3920(unsigned char a, unsigned char b, unsigned char c,
                            unsigned char d, unsigned char e, unsigned char f)
{
    bevel_colors_328[0] = a;
    bevel_colors_328[1] = b;
    bevel_colors_328[2] = c;
    bevel_colors_328[3] = d;
    bevel_colors_328[4] = e;
    bevel_colors_328[5] = f;
}

MATCH_FUNC(0x4A3960)
void C_vt622060::Set_4A3960(int a, int b)
{
    btn_color0_330 = a;
    btn_color0b_334 = b;
}

MATCH_FUNC(0x4A3980)
void C_vt622060::Set_4A3980(int a, int b)
{
    btn_color1_338 = a;
    btn_color1b_33C = b;
}

MATCH_FUNC(0x4A39A0)
void C_vt622060::Set_4A39A0(int a, int b)
{
    btn_color2_340 = a;
    btn_color2b_344 = b;
}

MATCH_FUNC(0x4A39C0)
void C_vt622060::Set_4A39C0(int a, int b)
{
    text_color_348 = a;
    text_color2_34C = b;
}

MATCH_FUNC(0x4A39E0)
void C_vt622060::SetInt_4A39E0(int v)
{
    text_style_350 = v;
}

// 0x4A39F0 — set the +0x354 name from a1 (strcpy intrinsic) and the +0x458
// value from a2; a null name clears the first byte only.
#pragma intrinsic(strcpy)

MATCH_FUNC(0x4A39F0)
void C_vt622060::SetButtonShape_4A39F0(char* a1, int a2)
{
    if (a1)
    {
        strcpy(name_354, a1);
        btn_shape_id_458 = a2;
        return;
    }
    name_354[0] = 0;
    btn_shape_id_458 = a2;
}
#pragma function(strcpy)

MATCH_FUNC(0x4A3CB0)
char* S4AGetBulk::Get_4A3CB0()
{
    return (char*)this + 0x100;
}

MATCH_FUNC(0x4A3CC0)
int S4AGetBulk::Get_4A3CC0()
{
    return *(int*)((char*)this + 0x204);
}

MATCH_FUNC(0x4A3CD0)
int S4AGetBulk::Get_4A3CD0()
{
    return *(int*)((char*)this + 0x208);
}

MATCH_FUNC(0x4A3CE0)
int S4AGetBulk::Get_4A3CE0()
{
    return *(int*)((char*)this + 0x210);
}

MATCH_FUNC(0x4A3CF0)
void C_vt622060::Get_4A3CF0(int* a, int* b)
{
    *a = text_color_348;
    *b = text_color2_34C;
}

MATCH_FUNC(0x4A3D10)
int S4AGetBulk::Get_4A3D10()
{
    return *(int*)((char*)this + 0x350);
}

MATCH_FUNC(0x4A3D20)
char* S4AGetBulk::Get_4A3D20()
{
    return (char*)this + 0x354;
}

MATCH_FUNC(0x4A3D30)
int S4AGetBulk::Get_4A3D30()
{
    return *(int*)((char*)this + 0x458);
}

// 0x4A55F0 — eight-argument virtual dispatch at slot 0x13C: reject a zero
// result, otherwise push the +0x40 subobject's first dword and one into
// a2's 0x4BA530 method and report success. S4A55F0: call-only view for slot
// +0x13C (local view kept: C_vt622060 declares slots up to +0x134 only).
class S4A55F0 {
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
    virtual void Vt_18();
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
    virtual void Vt_29();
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
    virtual void Vt_49();
    virtual void Vt_50();
    virtual void Vt_51();
    virtual void Vt_52();
    virtual void Vt_53();
    virtual void Vt_54();
    virtual void Vt_55();
    virtual void Vt_56();
    virtual void Vt_57();
    virtual void Vt_58();
    virtual void Vt_59();
    virtual void Vt_60();
    virtual void Vt_61();
    virtual void Vt_62();
    virtual void Vt_63();
    virtual void Vt_64();
    virtual void Vt_65();
    virtual void Vt_66();
    virtual void Vt_67();
    virtual void Vt_68();
    virtual void Vt_69();
    virtual void Vt_70();
    virtual void Vt_71();
    virtual void Vt_72();
    virtual void Vt_73();
    virtual void Vt_74();
    virtual void Vt_75();
    virtual void Vt_76();
    virtual void Vt_77();
    virtual void Vt_78();
    virtual int Dispatch_13c(int a1, int a2, int a3, int a4, int a5,
                            int a6, int a7, int a8);
};

class T4BA530_4A55F0 {
public:
    void SetScrollbar_4BA530(int a1, int a2);
};

MATCH_FUNC(0x4A55F0)
int C_vt622060::M_4A55F0(void* out, void* list, int w)
{
    int sub = *(int*)((char*)list + 0x40);
    if (((S4A55F0*)this)->Dispatch_13c(sub, (int)out, (int)list, 0, 0, 0, w, 0) == 0)
        return 0;
    ((T4BA530_4A55F0*)list)->SetScrollbar_4BA530(*(int*)out, 1);
    return 1;
}

// T4A5C10: ui/C_vt621F6C.hpp

#include "sim/C_vt62C1E0.hpp"   // game object g_6645c4
// Helpers for 0x4A5C10; the palette/mixer subobjects are reached through the
// object at +0x20 and the g_6645C4 app fields at +0x1E8/+0x34.
#include "ui/C_TribePopUpHelp.hpp"
class T48A8C0Call {
public:
    int LoadCursors_48A8C0(char* a2, int a3, int a4);
};
class T460180Call {
public:
    int Fill_460180(int* a2, int val);
};
class T45EF10Call {
public:
    void Present_45EF10(long* a2);
};
#include "gfx/C_cluster_45F5C0.hpp"
// The panel system 0x66EA48 (ui/C_cluster_49F630.hpp) as 0x4A5C10 calls it:
// 0x49FE60/0x49FE90 are void there, but 0x4A5C10 returns whatever they leave
// in EAX, so this TU uses the int-returning view T4A5C10Panels
// (ui/C_vt621F6C_views.hpp; native forwarding aliases in host/matched_pe_aliases.cpp).

// 0x4A5C10 — refresh the pop-up help state through 4A1E20, then when +0x78 is
// set optionally reload the cursor set (g_6645C4+0x1E8 through 48A8C0 when the
// +0x214 flag or +0x318 index permits), and repaint the +0x20 draw object: if
// the palette at +0x210 (or g_6645C4+0x34 fallback) differs from the draw
// object's current +0x08 palette, run 460180(rect), 45EF10(release), 45F5C0
// (set palette) and vtable slot +0x20 with 2. Finally return the +0x46C result:
// when set and +0x78 is set the 49FE90 manager call, otherwise 49FE60; zero
// leaves 0. The +0x20 draw pointer is re-read through self at every use (a
// cached local makes VC6 pin it in EBX).
MATCH_FUNC(0x4A5C10)
void* T4A5C10::Other_4A5C10(int a2)
{
    char* self = (char*)this;
    ((C_TribePopUpHelp*)this)->SetFocus_4A1E20(a2);
    if (*(int*)(self + 0x78) != 0)
    {
        if (*(unsigned char*)(self + 0x214) != 0
            || *(int*)(self + 0x318) >= 0)
        {
            int v3 = *(int*)((char*)g_6645c4 + 0x1e8);
            if (v3 != 0)
                ((T48A8C0Call*)(size_t)v3)->LoadCursors_48A8C0(
                    (char*)(self + 0x214), *(int*)(self + 0x318), 0);
        }
        if (*(int**)(self + 0x20) != 0 && **(int**)(self + 0x20) != 0)
        {
            void* v5 = *(void**)(self + 0x210);
            if (v5 == 0)
                v5 = *(void**)((char*)g_6645c4 + 0x34);
            if (v5 != 0 && *(void**)(**(int**)(self + 0x20) + 8) != v5)
            {
                (*(T460180Call**)(self + 0x20))->Fill_460180(0, 0);
                ((T45EF10Call*)**(int**)(self + 0x20))->Present_45EF10(0);
                ((C_cluster_45F5C0*)**(int**)(self + 0x20))->SetPalette_45F5C0(v5);
                ((T4A5C10*)this)->Vt_08(2);
            }
        }
    }
    void* result = *(void**)(self + 0x46c);
    if (result != 0)
    {
        if (*(int*)(self + 0x78) != 0)
            return (void*)(size_t)((T4A5C10Panels*)ADDR(0x66ea48))->ReleaseHandle_49FE90();
        return (void*)(size_t)((T4A5C10Panels*)ADDR(0x66ea48))->M_49FE60();
    }
    return result;
}

// Callees of 0x4A6290: the 0x6645C4 app (cursor set 0x41FA40, 0x41FAA0) and
// its +0x1E8 object (0x48A850 stores the +0x488 cursor id).
#include "app/C_vt61DF78.hpp"   // basegame object (0x6645C4)
class T4A62901E8 {
public:
    void SetInt_48A850(int v);
};
// The 0x622060 vtable as seen by 0x4A6290 (+0xDC builds the pending text).
class T4A6290Vt {
public:
    virtual void s00(); virtual void s01(); virtual void s02(); virtual void s03();
    virtual void s04(); virtual void s05(); virtual void s06(); virtual void s07();
    virtual void s08(); virtual void s09(); virtual void s10(); virtual void s11();
    virtual void s12(); virtual void s13(); virtual void s14(); virtual void s15();
    virtual void s16(); virtual void s17(); virtual void s18(); virtual void s19();
    virtual void s20(); virtual void s21(); virtual void s22(); virtual void s23();
    virtual void s24(); virtual void s25(); virtual void s26(); virtual void s27();
    virtual void s28(); virtual void s29(); virtual void s30(); virtual void s31();
    virtual void s32(); virtual void s33(); virtual void s34(); virtual void s35();
    virtual void s36(); virtual void s37(); virtual void s38(); virtual void s39();
    virtual void s40(); virtual void s41(); virtual void s42(); virtual void s43();
    virtual void s44(); virtual void s45(); virtual void s46(); virtual void s47();
    virtual void s48(); virtual void s49(); virtual void s50(); virtual void s51();
    virtual void s52(); virtual void s53(); virtual void s54();
    virtual char Vdc(char** text, int* len, int a2, int a3);   // +0xDC
};
extern "C" __declspec(dllimport) void* __stdcall LoadCursorA(void* inst, const char* name);

// 0x4A6290 — consume the +0x470 pending-cursor flag: when set, clear it,
// restore the arrow cursor through the app (0x41FA40 with LoadCursorA
// IDC_ARROW, 0x41FAA0(0), +0x1E8 0x48A850 with +0x488) and, for a1 == 1, let
// slot +0xDC fill a 1000-byte text buffer and hand it to 0x4A6160 with +0x1C.
// Returns 1 when the flag was set, else 0.
MATCH_FUNC(0x4A6290)
int C_vt622060::M_4A6290(char a1, int a2, int a3)
{
    int n;
    char* p;
    char buf[1000];
    p = buf;
    if (*((unsigned char*)this + 0x470) == 1) {
        *((unsigned char*)this + 0x470) = 0;
        (*(C_vt61DF78**)ADDR(0x6645c4))->SetCursor_41FA40((int)LoadCursorA(0, (const char*)0x7f00));
        (*(C_vt61DF78**)ADDR(0x6645c4))->M_41FAA0(0);
        (*(T4A62901E8**)((char*)*(void**)ADDR(0x6645c4) + 0x1e8))
            ->SetInt_48A850(*(int*)((char*)this + 0x488));
        if (a1 == 1) {
            if (((T4A6290Vt*)this)->Vdc(&p, &n, a2, a3))
                M_4A6160(*(int*)((char*)this + 0x1c), buf, n, a2, a3);
        }
        return 1;
    }
    return 0;
}

// Owners of the 0x4A6360 callees: the panel name accessor 0x4A2060 and the
// 0x66EA48 screen registry's remove-by-name 0x49F960.
class T4A6360Panel {
public:
    char* Get_4A2060();
};

// 0x4A6360 — child-action handler (slot +0xC4). A child named "OKDialog" or
// "YesNoDialog" closes that dialog for action 0/1, "YesNoCancelDialog" for
// 0/1/2, and the event is consumed. Anything else goes to the 0x4A1BE0 base.
MATCH_FUNC(0x4A6360)
int C_vt622060::M_4A6360(T4A6360Panel* a1, int a2, int a3, int a4)
{
    if (a1) {
        if (a1->Get_4A2060() && !strcmp(a1->Get_4A2060(), "OKDialog")) {
            if (a2 == 0 || a2 == 1)
                ((C_cluster_49F630*)ADDR(0x66ea48))->DestroyPanel_49F960("OKDialog");
            return 1;
        }
        if (a1->Get_4A2060() && !strcmp(a1->Get_4A2060(), "YesNoDialog")) {
            if (a2 == 0 || a2 == 1)
                ((C_cluster_49F630*)ADDR(0x66ea48))->DestroyPanel_49F960("YesNoDialog");
            return 1;
        }
        if (a1->Get_4A2060() && !strcmp(a1->Get_4A2060(), "YesNoCancelDialog")) {
            if (a2 == 0 || a2 == 1 || a2 == 2)
                ((C_cluster_49F630*)ADDR(0x66ea48))->DestroyPanel_49F960("YesNoCancelDialog");
            return 1;
        }
    }
    return Forward_4A1BE0((C_vt621F6C*)a1, a2, a3, a4);
}

MATCH_FUNC(0x4A64F0)
void C_vt622060::Set_4A64F0()
{
    *(int*)((char*)this + 0x494) = 0x0;
}

MATCH_FUNC(0x4A6500)
void S4ASetBulk::SetInt_4A6500(int v)
{
    *(int*)((char*)this + 0x490) = v;
}

MATCH_FUNC(0x4A6510)
void S4ASetBulk::SetInt_4A6510(int v)
{
    *(int*)((char*)this + 0x48c) = v;
}

// 0x4A6520 — append one triple into the three +0x498/+0x5B0/+0x6C8 tables.
MATCH_FUNC(0x4A6520)
void C_vt622060::M_4A6520(C_vt621F6C* child, int a2, int a3)
{
    int& field_494 = *(int*)((char*)this + 0x494);   // next index, cap 0x46
    if (field_494 == 0x46)
        return;
    *(C_vt621F6C**)((char*)this + field_494 * 4 + 0x498) = child;
    *(int*)((char*)this + field_494 * 4 + 0x5b0) = a2;
    *(int*)((char*)this + field_494 * 4 + 0x6c8) = a3;
    field_494++;
}

// Layout/vtables used by 0x4A6570: the +0x498 hot-spot panels (slot +0xCC hit
// test), their +0x5B0 help-string ids and +0x6C8 sound ids, the +0x490 help
// panel (+0x14 show, +0xFC set text, +0x104 set string id, +0x6C visible).
class T4A6570Spot {
public:
    virtual void s00(); virtual void s01(); virtual void s02(); virtual void s03();
    virtual void s04(); virtual void s05(); virtual void s06(); virtual void s07();
    virtual void s08(); virtual void s09(); virtual void s10(); virtual void s11();
    virtual void s12(); virtual void s13(); virtual void s14(); virtual void s15();
    virtual void s16(); virtual void s17(); virtual void s18(); virtual void s19();
    virtual void s20(); virtual void s21(); virtual void s22(); virtual void s23();
    virtual void s24(); virtual void s25(); virtual void s26(); virtual void s27();
    virtual void s28(); virtual void s29(); virtual void s30(); virtual void s31();
    virtual void s32(); virtual void s33(); virtual void s34(); virtual void s35();
    virtual void s36(); virtual void s37(); virtual void s38(); virtual void s39();
    virtual void s40(); virtual void s41(); virtual void s42(); virtual void s43();
    virtual void s44(); virtual void s45(); virtual void s46(); virtual void s47();
    virtual void s48(); virtual void s49(); virtual void s50();
    virtual int HitTest_CC(int x, int y);   // +0xCC
};
class T4A6570Help {
public:
    virtual void s00(); virtual void s01(); virtual void s02(); virtual void s03();
    virtual void s04();
    virtual void Show_14(int v);            // +0x14
    virtual void s06(); virtual void s07(); virtual void s08(); virtual void s09();
    virtual void s10(); virtual void s11(); virtual void s12(); virtual void s13();
    virtual void s14(); virtual void s15(); virtual void s16(); virtual void s17();
    virtual void s18(); virtual void s19(); virtual void s20(); virtual void s21();
    virtual void s22(); virtual void s23(); virtual void s24(); virtual void s25();
    virtual void s26(); virtual void s27(); virtual void s28(); virtual void s29();
    virtual void s30(); virtual void s31(); virtual void s32(); virtual void s33();
    virtual void s34(); virtual void s35(); virtual void s36(); virtual void s37();
    virtual void s38(); virtual void s39(); virtual void s40(); virtual void s41();
    virtual void s42(); virtual void s43(); virtual void s44(); virtual void s45();
    virtual void s46(); virtual void s47(); virtual void s48(); virtual void s49();
    virtual void s50(); virtual void s51(); virtual void s52(); virtual void s53();
    virtual void s54(); virtual void s55(); virtual void s56(); virtual void s57();
    virtual void s58(); virtual void s59(); virtual void s60(); virtual void s61();
    virtual void s62();
    virtual void SetText_FC(char* text, int a2);           // +0xFC
    virtual void s64();
    virtual void SetStringId_104(int id, int a2, int a3);  // +0x104
    char pad_04[0x6c - 4];
    int field_6c;                 // +0x6C
};
class T4A6570App {
public:
    void PlaySound_4222C0(int id, int a2, int a3);
};
struct T4A6570Self {
    char pad_00[0x48c];
    int field_48c;                // +0x48C keep help visible
    T4A6570Help* field_490;       // +0x490 help panel
    int field_494;                // +0x494 hot-spot count
    T4A6570Spot* field_498[(0x5b0 - 0x498) / 4];  // +0x498
    int field_5b0[(0x6c8 - 0x5b0) / 4];           // +0x5B0 help string ids
    int field_6c8[(0x7e0 - 0x6c8) / 4];           // +0x6C8 sound ids
    T4A6570Spot* field_7e0;       // +0x7E0 current hot spot
};

// 0x4A6570 — mouse-move (slot +0x74): find the first +0x498 hot spot whose
// +0xCC hit test accepts (a1, a2). A new hot spot becomes +0x7E0, plays its
// +0x6C8 sound through 0x4222C0 and shows its +0x5B0 help string on the
// +0x490 panel. No hit clears +0x7E0 and blanks/hides the help. Always ends in
// the 0x4A1830 base handler.
MATCH_FUNC(0x4A6570)
int C_vt622060::M_4A6570(int a1, int a2, int a3, int a4)
{
    T4A6570Self* s = (T4A6570Self*)this;
    if (s->field_494 > 0) {
        int i;
        for (i = 0; i < s->field_494; i++) {
            if (s->field_498[i]->HitTest_CC(a1, a2)) {
                if (s->field_7e0 && s->field_7e0 == s->field_498[i])
                    break;
                s->field_7e0 = s->field_498[i];
                if (s->field_6c8[i] != -1)
                    (*(T4A6570App**)ADDR(0x6645c4))->PlaySound_4222C0(s->field_6c8[i], 0, 0);
                if (s->field_490 && s->field_5b0[i] != -1) {
                    s->field_490->SetStringId_104(s->field_5b0[i], 0, 0);
                    if (s->field_490->field_6c == 0)
                        s->field_490->Show_14(1);
                }
                break;
            }
        }
        if (i == s->field_494 && s->field_7e0) {
            s->field_7e0 = 0;
            if (s->field_490) {
                s->field_490->SetText_FC((char*)ADDR(0x662be0), 0);
                if (s->field_48c == 0)
                    s->field_490->Show_14(0);
            }
        }
    }
    return MouseMove_4A1830(a1, a2, a3, a4);
}

// pnl_txt setter view (bodies 0x4BBA00..0x4BBAC0 in ui/C_pnl_txt.cpp), kept
// here for 0x4A66F0.
#include "ui/C_pnl_txt.hpp"

// 0x4A66A0 — apply the +0x348/+0x34C text colours and the +0x350 style to a
// text panel.
MATCH_FUNC(0x4A66A0)
void C_vt622060::ApplyTextColors_4A66A0(S4BBA00* a1)
{
    if (!a1)
        return;
    a1->SetTextColors_4BBA80(text_color_348, text_color2_34C);
    a1->M_4BBA40(text_style_350);
    a1->M_4BBA60(text_style_350);
}

// 0x4A66F0 — apply the +0x330/+0x334 pair and two flags to a subobject.
MATCH_FUNC(0x4A66F0)
void C_vt622060::M_4A66F0(S4BBA00* a1)
{
    if (!a1)
        return;
    a1->SetTextColors_4BBA80(btn_color0_330, btn_color0b_334);
    a1->M_4BBA40(2);
    a1->M_4BBA60(2);
}

// 0x4A6730 — slot +0x154: create the 0x27C-byte TRIBE screen (C_vt62C064)
// on `parent`'s draw area with four colour records from the game object
// (index 13 when negative), then enter it through 0x5B0530. A failed
// allocation/setup flags this panel's +0xDC.
#include "sim/C_vt62C064.hpp"
MATCH_FUNC(0x4A6730)
int C_vt622060::M_4A6730(C_vt621F6C* parent, C_vt62C064** out, int a3, int a4,
                         int a5, int a6, int c7, int c8, int c9, int c10,
                         int a11, int a12)
{
    *out = new C_vt62C064;
    if (*out == 0 || (*out)->error_dc != 0) {
        error_dc = 1;
        return 0;
    }
    void* e7 = c7 >= 0 ? g_6645c4->Font_41F6A0(c7) : g_6645c4->Font_41F6A0(13);
    void* e8 = c8 >= 0 ? g_6645c4->Font_41F6A0(c8) : g_6645c4->Font_41F6A0(13);
    void* e9 = c9 >= 0 ? g_6645c4->Font_41F6A0(c9) : g_6645c4->Font_41F6A0(13);
    void* e10 = c10 >= 0 ? g_6645c4->Font_41F6A0(c10) : g_6645c4->Font_41F6A0(13);
    if (!(*out)->Setup_5AD5E0(parent->GetRenderArea_460650(), parent, a3, a4, a5, a6,
                              e7, e8, e9, e10, 0, 0, 0, 0, 0, 0, 0)) {
        error_dc = 1;
        return 0;
    }
    (*out)->Rebuild_5B0530();
    return 1;
}
