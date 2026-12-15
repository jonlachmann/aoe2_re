#include "C_cluster_49F630.hpp"
#pragma intrinsic(strcmp)

extern void* __cdecl sub_5F8FF0(unsigned int a1, int a2);
extern void __cdecl sub_5F90B0(void* p);

// Registered panel view for 0x49F7C0..0x4A0000 (vtable slots +0x08, +0xD0,
// +0xE0, +0xE4; +0x40 help/tooltip owner, +0x74 flag). The folded accessors
// 0x48F970/0x5BE8D0 (+0x04), 0x47D9F0 (+0x08) and 0x5BFB20 (set +0x08)
// are shared bodies.
struct T49FHelp;
class T49FPanel {
public:
#define V49F(n) virtual void v##n();
    V49F(00) V49F(01) V49F(02) V49F(03) V49F(04) V49F(05) V49F(06) V49F(07)
    virtual void Vt_08(int a1);
    V49F(09) V49F(10) V49F(11) V49F(12) V49F(13) V49F(14) V49F(15) V49F(16)
    V49F(17) V49F(18) V49F(19) V49F(20) V49F(21) V49F(22) V49F(23) V49F(24)
    V49F(25) V49F(26) V49F(27) V49F(28) V49F(29) V49F(30) V49F(31) V49F(32)
    V49F(33) V49F(34) V49F(35) V49F(36) V49F(37) V49F(38) V49F(39) V49F(40)
    V49F(41) V49F(42) V49F(43) V49F(44) V49F(45) V49F(46) V49F(47) V49F(48)
    V49F(49) V49F(50) V49F(51)
    virtual void Vt_52(int a1);   // +0xD0
    V49F(53) V49F(54) V49F(55)
    virtual void Vt_E0();         // +0xE0
    virtual int Vt_E4();          // +0xE4
#undef V49F
    char pad_04[0x40 - 0x04];
    T49FHelp* help_40;            // +0x40
    char pad_44[0x74 - 0x44];
    int f74;                      // +0x74
    T49FPanel* Get_48F970();
    void Set_5BE8D0(T49FPanel* p);
    T49FPanel* Get_47D9F0();
    void SetInt_5BFB20(T49FPanel* p);
    const char* Get_4A2060();
};
struct T49FHelp {
    char pad_00[0x3c];
    int f3c;                      // +0x3C
    void SetCurrChild_4A1DD0(T49FPanel* p);
};
extern int g_664528;
extern void (__stdcall *g_61C2CC)(int a1);

MATCH_FUNC(0x49F620)
int C_cluster_49F630::GetCurrentPanel_49F620()
{
    return current_10;
}

// 0x49F630 — find the registered panel by name and return the node's key
// pointer as an int, or 0 when the scan misses.
MATCH_FUNC(0x49F630)
int C_cluster_49F630::FindPanel_49F630(const char* name)
{
    S49FA50Node* n = FindNode_49FA50(name);
    if (n != 0)
        return (int)n->panel_0;
    return 0;
}

// 0x49F650 — when the 0x49FA50 name scan misses, allocate a 0x0C-byte node,
// record the key object, register it through 0x5BE8D0(0) and splice it into
// the circular list at +0x14 (previous/next pair around the head) before
// bumping the +0x18 count; then, when the second argument is set, hand the key
// and third argument to 0x49FB00. Returns 0 only when the allocation fails.
MATCH_FUNC(0x49F650)
int C_cluster_49F630::AddPanel_49F650(T49F650Key* key, int a2, int a3)
{
    const char* name = (const char*)key->Get_4A2060();
    if (FindNode_49FA50(name) == 0)
    {
        S49FA50Node* n = (S49FA50Node*)sub_5F8FF0(1, 0xC);
        if (n == 0)
            return 0;
        n->panel_0 = key;
        key->SetIndex_5BE8D0(0);
        n->prev_4 = head_14->prev_4;
        n->next_8 = head_14;
        head_14->prev_4 = n;
        n->prev_4->next_8 = n;
        count_18 = 1 + count_18;
    }
    if (a2 != 0)
        SwitchPanel_49FB00((int)key, a3);
    return 1;
}

// 0x49F6E0 — unlink the node registered under the given name and free it,
// keeping the panel. 1 when a node was removed.
MATCH_FUNC(0x49F6E0)
int C_cluster_49F630::UnlinkPanel_49F6E0(const char* name)
{
    if (name == 0)
        return 0;
    S49FA50Node* node = FindNode_49FA50(name);
    if (node == 0)
        return 0;
    count_18--;
    node->prev_4->next_8 = node->next_8;
    node->next_8->prev_4 = node->prev_4;
    sub_5F90B0(node);
    return 1;
}

// 0x49F730 — clear every slot word that still names the given panel:
// +0x10 first, then +0x04/+0x08/+0x0C/+0x1C.
MATCH_FUNC(0x49F730)
void C_cluster_49F630::ForgetPanel_49F730(int panel)
{
    if (current_10 == panel)
        current_10 = 0;
    if (capturePanel_04 == panel)
        capturePanel_04 = 0;
    if (field_08 == panel)
        field_08 = 0;
    if (focusPanel_0c == panel)
        focusPanel_0c = 0;
    if (field_1c == panel)
        field_1c = 0;
}

// 0x49F770 — lookup through 0x49FA50, drop the +0x04 registration, clear the
// +0x08/+0x0C pair, then hand the found slot value and a2 to 0x49FB00.
#include "ui/T4A1CD0_49F770.hpp"

MATCH_FUNC(0x49F770)
int C_cluster_49F630::SetCurrentPanel_49F770(const char* name, int a2)
{
    S49FA50Node* p = FindNode_49FA50(name);
    if (p)
    {
        if (capturePanel_04)
            ((T4A1CD0_49F770*)capturePanel_04)->Other_4A1CD0();
        focusPanel_0c = 0;
        field_08 = 0;
        SwitchPanel_49FB00((int)p->panel_0, a2);
        return 1;
    }
    return 0;
}

// 0x49F7C0 — return from the current panel to its capture panel (+0x04 of
// the current one). With a1 the current panel is unregistered and destroyed
// (0x49F960), else it becomes the capture panel's own capture.
MATCH_FUNC(0x49F7C0)
int C_cluster_49F630::ReturnFromPanel_49F7C0(int a1)
{
    T49FPanel* cur = (T49FPanel*)current_10;
    if (cur) {
        T49FPanel* p = cur->Get_48F970();
        if (p && p != (cur = (T49FPanel*)current_10)) {
            if (a1 == 0) {
                p->Set_5BE8D0(cur);
            } else {
                if (p->Get_48F970() == cur)
                    p->Set_5BE8D0(0);
                DestroyPanel_49F960(cur->Get_4A2060());
            }
            current_10 = (int)p;
            p->Vt_52(1);
            ((T49FPanel*)current_10)->Vt_08(2);
            g_61C2CC(g_664528);
            return 1;
        }
    }
    return 0;
}

// 0x49F850 — set the +0x0C focus panel: hand the old one to the new panel
// (0x5BFB20), drop the old tooltip binding (+0x1C via its help owner's
// 0x4A1DD0), then bind the new panel's help owner or activate it (+0xD0).
MATCH_FUNC(0x49F850)
void C_cluster_49F630::SetFocusPanel_49F850(int panel)
{
    T49FPanel* p = (T49FPanel*)panel;
    if (focusPanel_0c && p)
        p->SetInt_5BFB20((T49FPanel*)focusPanel_0c);
    T49FPanel* old = (T49FPanel*)focusPanel_0c;
    if (old == 0) {
        T49FPanel* t = (T49FPanel*)field_1c;
        if (t && t->help_40)
            t->help_40->SetCurrChild_4A1DD0(t);
    } else if (old->f74 == 0 && old->help_40) {
        old->help_40->SetCurrChild_4A1DD0((T49FPanel*)field_1c);
    }
    field_1c = 0;
    focusPanel_0c = (int)p;
    if (p && p != (T49FPanel*)current_10) {
        T49FHelp* h = p->help_40;
        if (h) {
            field_1c = h->f3c;
            h->SetCurrChild_4A1DD0(p);
            return;
        }
        field_1c = 0;
        p->Vt_52(1);
    }
}

// 0x49F8E0 — refresh the +0x0C mirror from +0x10; when the old mirror is a
// different non-zero object, hand it to the +0x10 object's thiscall setter
// 0x5BFB20 (it stores the value at its own +0x08) first.
class T49F8E0Obj {
public:
    void SetInt_5BFB20(int v);
};
MATCH_FUNC(0x49F8E0)
void C_cluster_49F630::RefreshFocus_49F8E0()
{
    if (focusPanel_0c != 0 && focusPanel_0c != current_10)
        ((T49F8E0Obj*)current_10)->SetInt_5BFB20(focusPanel_0c);
    focusPanel_0c = current_10;
}

// 0x49F910 — focus the +0x0C panel's child (+0x08): activate it (+0xD0)
// and make it the capture (+0x04), +0x08 and +0x0C panel.
MATCH_FUNC(0x49F910)
int C_cluster_49F630::FocusChild_49F910()
{
    if (focusPanel_0c == 0)
        return 0;
    T49FPanel* p = ((T49FPanel*)focusPanel_0c)->Get_47D9F0();
    if (p == 0)
        return 0;
    p->Vt_52(1);
    ((T49FPanel*)this)->Set_5BE8D0(p);
    ((T49FPanel*)this)->SetInt_5BFB20(p);
    focusPanel_0c = (int)p;
    return 1;
}

// 0x49F960 — unlink the node registered under the given name, run the panel's
// deleting destructor and free the node. 1 when a node was removed.
MATCH_FUNC(0x49F960)
int C_cluster_49F630::DestroyPanel_49F960(const char* name)
{
    if (name == 0)
        return 0;
    S49FA50Node* node = FindNode_49FA50(name);
    if (node == 0)
        return 0;
    count_18--;
    node->prev_4->next_8 = node->next_8;
    node->next_8->prev_4 = node->prev_4;
    if (node->panel_0)
        node->panel_0->Vt_00(1);
    sub_5F90B0(node);
    return 1;
}

// 0x49FA50 — walk the +0x14 circular list comparing node names to the given
// string via inline strcmp; a NULL input, an empty list or a list without a
// matching node returns 0, and a matching node is re-checked and returned.
// 0x5BE8D0 is code-folded in the binary: three classes alias that one body.
// These PE-named forwarding methods bind their callers to the matched
// S5BE940::SetIndex_5BE8D0 code instead of a host stub. They live in this TU
// (not the owner) so the gate's per-object suffix lookup stays unambiguous.
#include "sim/S5BE940.hpp"
class T49FB00Obj {
public:
    virtual void Vt_00();
    virtual void Vt_01();
    virtual void Vt_02();
    virtual void Vt_03();
    virtual void Vt_04();
    virtual void Vt_05();
    virtual void Vt_06();
    virtual void Vt_07();
    virtual void Vt_08(int a1);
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
    virtual void Vt_52(int a1);
    void SetIndex_5BE8D0(int a1); // shared 0x5BE8D0 setter
};

void T49F650Key::SetIndex_5BE8D0(int index)
{
    ((S5BE940*)this)->SetIndex_5BE8D0(index);
}
void T49FB00Obj::SetIndex_5BE8D0(int index)
{
    ((S5BE940*)this)->SetIndex_5BE8D0(index);
}
void C_cluster_49F630::SetCapturePanel_5BE8D0(int index)
{
    ((S5BE940*)this)->SetIndex_5BE8D0(index);
}

MATCH_FUNC(0x49FA50)
S49FA50Node* C_cluster_49F630::FindNode_49FA50(const char* name)
{
    if (name == 0)
        return 0;
    S49FA50Node* n = head_14->next_8;
    while (n != head_14)
    {
        if (strcmp((char*)n->panel_0->Get_4A2060(), name) == 0)
            break;
        n = n->next_8;
    }
    if (n != head_14 &&
        strcmp((char*)n->panel_0->Get_4A2060(), name) == 0)
        return n;
    return 0;
}

// 0x49F9C0 — 1 when the key's +0x1C name is present in the +0x14 list, 0 for
// a null key or a missed lookup.
MATCH_FUNC(0x49F9C0)
int C_cluster_49F630::HasPanel_49F9C0(T49F650Key* key)
{
    if (key != 0)
    {
        const char* name = (const char*)key->Get_4A2060();
        if (FindNode_49FA50(name) != 0)
            return 1;
    }
    return 0;
}
#pragma function(strcmp)

// 0x49FB00 — switch the active object: clear the previous object's own slot
// 0xD0 flag, install a1, mark it active, then signal slot 0x20 with 2.
extern int g_664528;
extern void (__stdcall *g_61C2CC)(int a1);
MATCH_FUNC(0x49FB00)
void C_cluster_49F630::SwitchPanel_49FB00(int panel, int a2)
{
    T49FB00Obj* obj = (T49FB00Obj*)panel;
    obj->SetIndex_5BE8D0(current_10);
    if (current_10)
        ((T49FB00Obj*)current_10)->Vt_52(0);
    current_10 = (int)obj;
    obj->Vt_52(1);
    ((T49FB00Obj*)current_10)->Vt_08(2);
    g_61C2CC(g_664528);
    if (a2)
        RefreshFocus_49F8E0();
}

// 0x49FF20 — when the +0xACC handle is live, clear it, enumerate into the
// third element of a seven-int local block, then loop transforming the block
// through the two 0x61C2E0/0x61C2DC calls until enumeration stops, and finally
// publish +0xAD0 through 0x61C2F8.
extern int (__stdcall *g_61C2E8)(void* a1, int a2, int a3, int a4, int a5);
extern int (__stdcall *g_61C2E0)(void* a1);
extern int (__stdcall *g_61C2DC)(void* a1);
extern void (__stdcall *g_61C2F8)(int a1, int a2, void* a3, int a4);

MATCH_FUNC(0x49FF20)
void C_cluster_49F630::M_49FF20()
{
    if (field_acc == 0)
        return;
    int local[7];
    int (__stdcall *pEnum)(void*, int, int, int, int) = g_61C2E8;
    field_acc = 0;
    if (pEnum(&local[0], 0, 0, 0, 1) != 0)
    {
        int (__stdcall *pE0)(void*) = g_61C2E0;
        int (__stdcall *pDC)(void*) = g_61C2DC;
        do
        {
            pE0(&local[0]);
            pDC(&local[0]);
        } while (pEnum(&local[0], 0, 0, 0, 1) != 0);
    }
    g_61C2F8(0x6f, field_ad0, 0, 0);
}

MATCH_FUNC(0x49FFA0)
int C_cluster_49F630::Get_49FFA0()
{
    return field_ad4;
}

MATCH_FUNC(0x49FFB0)
void C_cluster_49F630::Set_49FFB0()
{
    field_ad4 = 1;
}

MATCH_FUNC(0x49FFC0)
void C_cluster_49F630::Clear_49FFC0()
{
    field_ad4 = 0;
}

// 0x49FFD0 — vtable slot +0x00: broadcast panel slot +0xE0 over the list.
MATCH_FUNC(0x49FFD0)
void C_cluster_49F630::Slot00_49FFD0()
{
    for (S49FA50Node* n = head_14->next_8; n != 0 && n != head_14; n = n->next_8) {
        if (n->panel_0)
            ((T49FPanel*)n->panel_0)->Vt_E0();
    }
}

// 0x4A0000 — vtable slot +0x04: 1 unless some panel's slot +0xE4 says 0.
MATCH_FUNC(0x4A0000)
int C_cluster_49F630::Slot01_4A0000()
{
    int r = 1;
    for (S49FA50Node* n = head_14->next_8; n != 0 && n != head_14; n = n->next_8) {
        if (n->panel_0 && !((T49FPanel*)n->panel_0)->Vt_E4())
            r = 0;
    }
    return r;
}

// 0x4A0040 — restore the window/text system colours captured at init
// (+0xADC/+0xAE0) when they changed.
extern "C" __declspec(dllimport) unsigned long __stdcall GetSysColor(int index);
extern "C" __declspec(dllimport) int __stdcall SetSysColors(int n, const int* elems, const unsigned long* vals);
MATCH_FUNC(0x4A0040)
void C_cluster_49F630::M_4A0040()
{
    if (field_ad8) {
        if (GetSysColor(5) != (unsigned long)field_adc || GetSysColor(8) != (unsigned long)field_ae0) {
            int elems[2];
            unsigned long vals[2];
            vals[0] = field_adc;
            elems[0] = 5;
            elems[1] = 8;
            vals[1] = field_ae0;
            SetSysColors(2, elems, vals);
        }
    }
}

class S4A00B0Inner {
public:
    char pad_00[0xf7];
    unsigned char field_f7;
};

MATCH_FUNC(0x4A00B0)
void C_cluster_49F630::Mark_4A00B0()
{
    S49FA50Node* n = head_14->next_8;
    while (n != head_14) {
        S4A00B0Inner* q = (S4A00B0Inner*)n->panel_0;
        if (q != 0)
            q->field_f7 = 1;
        n = n->next_8;
    }
}
