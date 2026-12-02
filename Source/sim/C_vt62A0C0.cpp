#include "C_vt62A0C0.hpp"

MATCH_FUNC(0x584F80)
int __stdcall C_vt62A0C0::M_584F80(char* p)
{
    if (p == 0)
        return 0;
    char* o = *(char**)(p + 8);
    short id = *(short*)(o + 0x16);
    if (id == 1 || id == 0x2a)
        return 0;
    return 1;
}

MATCH_FUNC(0x589AE0)
int C_vt62A0C0::M_589AE0(int unused)
{
    (void)unused;
    return 5;
}

void __cdecl sub_4BE980(int fd, char* buf, int n);

// 0x4C-byte record (ctor 0x589AF0, load 0x589B70).
class T589B70Rec {
public:
    short kind_00;                // +0x00
    short field_02;               // +0x02
    char field_04;                // +0x04
    char pad_05;
    short field_06;               // +0x06
    short field_08;               // +0x08
    short field_0a;               // +0x0A
    char field_0c;                // +0x0C
    char field_0d;                // +0x0D
    short field_0e;               // +0x0E
    char field_10;                // +0x10
    char field_11;                // +0x11
    char field_12;                // +0x12
    char pad_13;
    short field_14;               // +0x14
    short field_16;               // +0x16
    short field_18;               // +0x18
    short field_1a;               // +0x1A
    int field_1c;                 // +0x1C
    int field_20;                 // +0x20
    int field_24;                 // +0x24
    char field_28;                // +0x28
    char pad_29[3];
    int field_2c;                 // +0x2C
    short field_30;               // +0x30
    short field_32;               // +0x32
    void* ref_34;                 // +0x34
    void* ref_38;                 // +0x38
    void* ref_3c;                 // +0x3C
    void* ref_40;                 // +0x40
    void* ref_44;                 // +0x44
    void* ref_48;                 // +0x48

    void Load_589B70(int fd, void** tab_a, void** tab_b);
};

// 0x589B70 — read the record from the cached file fd field by field (0x4BE980),
// then six short ids resolved through tab_a (+0x34..+0x40) and tab_b
// (+0x44, +0x48); id -1 gives null. The record has no vtable: it is the
// 0x4C-byte entry next to C_vt62A0C0 (ctor 0x589AF0), not that class.
MATCH_FUNC(0x589B70)
void T589B70Rec::Load_589B70(int fd, void** tab_a, void** tab_b)
{
    short id;
    sub_4BE980(fd, (char*)&field_02, 2);
    sub_4BE980(fd, (char*)&field_04, 1);
    sub_4BE980(fd, (char*)&field_06, 2);
    sub_4BE980(fd, (char*)&field_08, 2);
    sub_4BE980(fd, (char*)&field_0a, 2);
    sub_4BE980(fd, (char*)&field_0e, 2);
    sub_4BE980(fd, (char*)&field_14, 2);
    sub_4BE980(fd, (char*)&field_16, 2);
    sub_4BE980(fd, (char*)&field_18, 2);
    sub_4BE980(fd, (char*)&field_1a, 2);
    sub_4BE980(fd, (char*)&field_1c, 4);
    sub_4BE980(fd, (char*)&field_20, 4);
    sub_4BE980(fd, (char*)&field_24, 4);
    sub_4BE980(fd, (char*)&field_28, 1);
    sub_4BE980(fd, (char*)&field_2c, 4);
    sub_4BE980(fd, (char*)&field_0c, 1);
    sub_4BE980(fd, (char*)&field_0d, 1);
    sub_4BE980(fd, (char*)&field_30, 2);
    sub_4BE980(fd, (char*)&field_32, 2);
    sub_4BE980(fd, (char*)&field_10, 1);
    sub_4BE980(fd, (char*)&field_11, 1);
    sub_4BE980(fd, (char*)&field_12, 1);
    sub_4BE980(fd, (char*)&id, 2);
    ref_34 = (id == -1) ? 0 : tab_a[id];
    sub_4BE980(fd, (char*)&id, 2);
    ref_38 = (id == -1) ? 0 : tab_a[id];
    sub_4BE980(fd, (char*)&id, 2);
    ref_3c = (id == -1) ? 0 : tab_a[id];
    sub_4BE980(fd, (char*)&id, 2);
    ref_40 = (id == -1) ? 0 : tab_a[id];
    sub_4BE980(fd, (char*)&id, 2);
    ref_44 = (id == -1) ? 0 : tab_b[id];
    sub_4BE980(fd, (char*)&id, 2);
    ref_48 = (id == -1) ? 0 : tab_b[id];
}

MATCH_FUNC(0x585DC0)
int C_vt62A0C0::M_585DC0()
{
    if (*(int*)((char*)this + 0x28) == 0x2bc &&
        *(int*)((char*)this + 0x34) == -1)
        slot_21(0);
    return 9;
}
