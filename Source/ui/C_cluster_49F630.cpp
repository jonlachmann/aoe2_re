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
    void SetIndex_5BE8D0(int index);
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
