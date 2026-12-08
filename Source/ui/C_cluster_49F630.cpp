#include "C_cluster_49F630.hpp"
#pragma intrinsic(strcmp)

extern void* __cdecl sub_5F8FF0(unsigned int a1, int a2);
extern void __cdecl sub_5F90B0(void* p);

MATCH_FUNC(0x49F620)
int C_cluster_49F630::Get_49F620()
{
    return current_10;
}

// 0x49F630 — find the registered panel by name and return the node's key
// pointer as an int, or 0 when the scan misses.
MATCH_FUNC(0x49F630)
int C_cluster_49F630::M_49F630(const char* name)
{
    S49FA50Node* n = M_49FA50(name);
    if (n != 0)
        return (int)n->field_0;
    return 0;
}

// 0x49F650 — when the 0x49FA50 name scan misses, allocate a 0x0C-byte node,
// record the key object, register it through 0x5BE8D0(0) and splice it into
// the circular list at +0x14 (previous/next pair around the head) before
// bumping the +0x18 count; then, when the second argument is set, hand the key
// and third argument to 0x49FB00. Returns 0 only when the allocation fails.
MATCH_FUNC(0x49F650)
int C_cluster_49F630::M_49F650(T49F650Key* key, int a2, int a3)
{
    const char* name = (const char*)key->Get_4A2060();
    if (M_49FA50(name) == 0)
    {
        S49FA50Node* n = (S49FA50Node*)sub_5F8FF0(1, 0xC);
        if (n == 0)
            return 0;
        n->field_0 = key;
        key->SetIndex_5BE8D0(0);
        n->field_4 = head_14->field_4;
        n->field_8 = head_14;
        head_14->field_4 = n;
        n->field_4->field_8 = n;
        count_18 = 1 + count_18;
    }
    if (a2 != 0)
        M_49FB00((int)key, a3);
    return 1;
}

// 0x49F730 — clear every slot word that still names the given panel:
// +0x10 first, then +0x04/+0x08/+0x0C/+0x1C.
MATCH_FUNC(0x49F730)
void C_cluster_49F630::M_49F730(int panel)
{
    if (current_10 == panel)
        current_10 = 0;
    if (field_04 == panel)
        field_04 = 0;
    if (field_08 == panel)
        field_08 = 0;
    if (field_0c == panel)
        field_0c = 0;
    if (field_1c == panel)
        field_1c = 0;
}

// 0x49F770 — lookup through 0x49FA50, drop the +0x04 registration, clear the
// +0x08/+0x0C pair, then hand the found slot value and a2 to 0x49FB00.
class T4A1CD0_49F770 {
public:
    void Other_4A1CD0();
};

MATCH_FUNC(0x49F770)
int C_cluster_49F630::M_49F770(const char* name, int a2)
{
    S49FA50Node* p = M_49FA50(name);
    if (p)
    {
        if (field_04)
            ((T4A1CD0_49F770*)field_04)->Other_4A1CD0();
        field_0c = 0;
        field_08 = 0;
        M_49FB00((int)p->field_0, a2);
        return 1;
    }
    return 0;
}

// 0x49F8E0 — refresh the +0x0C mirror from +0x10; when the old mirror is a
// different non-zero object, hand it to the +0x10 object's thiscall setter
// 0x5BFB20 (it stores the value at its own +0x08) first.
class T49F8E0Obj {
public:
    void SetInt_5BFB20(int v);
};
MATCH_FUNC(0x49F8E0)
void C_cluster_49F630::M_49F8E0()
{
    if (field_0c != 0 && field_0c != current_10)
        ((T49F8E0Obj*)current_10)->SetInt_5BFB20(field_0c);
    field_0c = current_10;
}

// 0x49F960 — unlink the node registered under the given name, run the panel's
// deleting destructor and free the node. 1 when a node was removed.
MATCH_FUNC(0x49F960)
int C_cluster_49F630::M_49F960(const char* name)
{
    if (name == 0)
        return 0;
    S49FA50Node* node = M_49FA50(name);
    if (node == 0)
        return 0;
    count_18--;
    node->field_4->field_8 = node->field_8;
    node->field_8->field_4 = node->field_4;
    if (node->field_0)
        node->field_0->Vt_00(1);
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
class S5BE940 {
public:
    void SetIndex_5BE8D0(int index);
};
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
void C_cluster_49F630::Set_5BE8D0(int index)
{
    ((S5BE940*)this)->SetIndex_5BE8D0(index);
}

MATCH_FUNC(0x49FA50)
S49FA50Node* C_cluster_49F630::M_49FA50(const char* name)
{
    if (name == 0)
        return 0;
    S49FA50Node* n = head_14->field_8;
    while (n != head_14)
    {
        if (strcmp((char*)n->field_0->Get_4A2060(), name) == 0)
            break;
        n = n->field_8;
    }
    if (n != head_14 &&
        strcmp((char*)n->field_0->Get_4A2060(), name) == 0)
        return n;
    return 0;
}

// 0x49F9C0 — 1 when the key's +0x1C name is present in the +0x14 list, 0 for
// a null key or a missed lookup.
MATCH_FUNC(0x49F9C0)
int C_cluster_49F630::M_49F9C0(T49F650Key* key)
{
    if (key != 0)
    {
        const char* name = (const char*)key->Get_4A2060();
        if (M_49FA50(name) != 0)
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
void C_cluster_49F630::M_49FB00(int panel, int a2)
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
        M_49F8E0();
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

class S4A00B0Inner {
public:
    char pad_00[0xf7];
    unsigned char field_f7;
};

MATCH_FUNC(0x4A00B0)
void C_cluster_49F630::Mark_4A00B0()
{
    S49FA50Node* n = head_14->field_8;
    while (n != head_14) {
        S4A00B0Inner* q = (S4A00B0Inner*)n->field_0;
        if (q != 0)
            q->field_f7 = 1;
        n = n->field_8;
    }
}
