// C_cluster_49F630 — the panel-system object (single global instance at
// 0x66EA48), methods 0x49F620..0x49FB00. Former per-TU views S49F620 /
// S49F620Global / S49F620Sink (the 0x49F620 accessor owner) are this object:
// every caller passes 0x66EA48 and 0x49F620 just returns its +0x10 word.
// 0x49F650 inserts a 0x0C-byte node into the circular list headed at +0x14
// after a name lookup misses; 0x49FA50 walks that same list by name bytes;
// 0x49F960 unlinks and destroys one; 0x49F730 clears the +0x04..+0x1C panel
// slots that still name a removed panel.
#pragma once

#include "Function.hpp"

// A registered panel: deleting destructor in slot 0, name pointer at +0x1C
// (read through the 0x4A2060 accessor).
class T49F650Key {
public:
    virtual void Vt_00(int flags);  // slot +0x00 scalar deleting destructor
    int Get_4A2060();             // unresolved accessor at 0x4A2060 (+0x1C name)
    void SetIndex_5BE8D0(int v);  // unresolved owner setter at 0x5BE8D0
};

// Circular doubly-linked node: key at +0x00, previous at +0x04, next at +0x08.
struct S49FA50Node {
    T49F650Key* field_0;          // +0x00 registered panel
    S49FA50Node* field_4;         // +0x04 previous node
    S49FA50Node* field_8;         // +0x08 next node
};

class C_cluster_49F630 {
public:
    int field_00;                 // +0x00 (unknown)
    int field_04;                 // +0x04 panel slot (cleared by 0x49F730)
    int field_08;                 // +0x08 panel slot (cleared by 0x49F730)
    int field_0c;                 // +0x0C panel slot (cleared by 0x49F730)
    int current_10;               // +0x10 current panel (0x49F620 accessor)
    S49FA50Node* head_14;         // +0x14 circular list sentinel head
    int count_18;                 // +0x18 node count
    int field_1c;                 // +0x1C panel slot (cleared by 0x49F730)

    int Get_49F620();                 // 0x49F620 returns current_10
    int M_49F630(const char* name);   // 0x49F630 find registered panel by name
    int M_49F650(T49F650Key* key, int a2, int a3);
    void M_49F730(int panel);         // 0x49F730 forget a panel in the slots
    int M_49F960(const char* name);   // 0x49F960 unlink + destroy named node
    int M_49F9C0(T49F650Key* key);    // 0x49F9C0 named-node presence check
    S49FA50Node* M_49FA50(const char* name); // 0x49FA50 node lookup by name
    void Hook_49FB00(int a1, int a2); // unresolved switch at 0x49FB00
};
