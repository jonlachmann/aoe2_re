#include "C_vt62C9CC.hpp"

// ---- C_TribeWorld (vtable 0x62C9CC) overrides of base-world slots ----
class TWorldEntry {
public:
    virtual void slot_000();
    virtual void Load_004(int fd, TWorldSprite** sprites, TWorldSound** sounds);
};
class TTribeEntry : public TWorldEntry {
public:
    TTribeEntry(int fd);                      // 0x59B870
    char pad_04[0x2c];                        // sizeof == 0x30
};

// 0x5C8D40 — slot +0x30: entries with flag 1 are tribe entries (0x59B870,
// then their slot +0x04 load with the sprite and sound tables); the rest go
// to the base loader 0x5E3DE0. (Switch on the unsigned byte gives the
// and 0xff / dec test.)
MATCH_FUNC(0x5C8D40)
char C_TribeWorld::LoadEntry_5C8D40(int fd, short id, char flag)
{
    switch ((unsigned char)flag)
    {
    case 1:
        entries_54[id] = new TTribeEntry(fd);
        entries_54[id]->Load_004(fd, sprites_44, sounds_3c);
        return 1;
    }
    return C_vt62D238::LoadEntry_030(fd, id, flag);
}

// 0x5CE600 — slot +0xD0: base world update 0x5E5CF0, then the +0x298
// object's 0x5BFF90 when game time advanced (+0xA8 > 0).
MATCH_FUNC(0x5CE600)
char C_TribeWorld::Update_5CE600()
{
    delta_sec_a8 = 0.0f;
    C_vt62D238::Update_5E5CF0();
    if (delta_sec_a8 > 0.0f && obj_298)
        obj_298->M_5BFF90();
    return game_state_29;
}


// sub_5E3100 (VA 0x5E3100, 20 bytes) - member: forwards the byte arg to the
// pointer at +0x34 (a settings store). Null does nothing.
class Tc5E3100;
class T47C1F0 {
public:
    char pad_00[0x8ecd];
    unsigned char field_8ecd;
    void Other_47C1F0(int v);
};

class Tc5E3100 {
public:
    char pad_00[0x34];
    void* field_34;
    void Other_5E3100(int v);
};

// sub_5E3120 (VA 0x5E3120, 20 bytes) - member: forwards the arg to the pointer
// at +0x34 (the companion of sub_5E3100, a different store slot).
class Tc5E3120;
class T47C200 {
public:
    char pad_00[0x8ecd];
    void Other_47C200(int v);
};

class Tc5E3120 {
public:
    char pad_00[0x34];
    void* field_34;
    void Other_5E3120(int v);
};

// 0x5E7CB0 — two-argument thiscall on the pointer field at +0x34.
class T47D8B0 {
public:
    void Other_47D8B0(int a1, int a2);
};
class S5E7CB0 {
public:
    char pad_00[0x34];
    T47D8B0* field_34;            // +0x34
    void M_5E7CB0(int a1);
};

MATCH_FUNC(0x5E3100)
void Tc5E3100::Other_5E3100(int v)
{
    if (field_34 != 0)
        ((T47C1F0*)field_34)->Other_47C1F0(v);
}

MATCH_FUNC(0x5E3120)
void Tc5E3120::Other_5E3120(int v)
{
    if (field_34 != 0)
        ((T47C200*)field_34)->Other_47C200(v);
}
MATCH_FUNC(0x5E7CB0)
void S5E7CB0::M_5E7CB0(int a1)
{
    this->field_34->Other_47D8B0(a1, 0);
}

MATCH_FUNC(0x5E68D0)
char C_vt62C9CC::Get_5E68D0()
{
    return *(char*)((char*)this + 0x29);
}

MATCH_FUNC(0x5E4380)
void C_vt62C9CC::M_5E4380(int arg)
{
    Vat_34(arg);
}

MATCH_FUNC(0x5E3BE0)
void C_vt62C9CC::M_5E3BE0(int a, int b, int c, int d)
{
    field_34->Vt_2(a, b, c, d);
}
