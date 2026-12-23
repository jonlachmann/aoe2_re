// EmotionalAIModule — "Emotional AI" module (0x40D370..0x40D690).
#include "ptrint.h"
#include "C_vt61D4A0.hpp"
#include "crt/crt_callees.hpp"
#include "globals.hpp"   // structure pass 2: named guest data
#include "matched_mem.h"
#include <string.h>
#include "vtable.h"

MATCH_FUNC(0x40D370)
EmotionalAIModule* EmotionalAIModule::Init_40D370(int a1, int a2)
{
    this->Init_411450(g_str_emotional_ai_64D344, 0x3ec, a2, a1);
    this->player_f0 = 0;
    SET_VTABLE(this, 61D4A0);
    for (int i = 0; i < 6; i++)
        this->level_f4[i] = 0x31;
    strcpy(this->name_10c[0], g_str_aggressive_64D338);
    strcpy(this->name_10c[1], g_str_compassionate_64D328);
    strcpy(this->name_10c[2], g_str_defensive_64D31C);
    strcpy(this->name_10c[3], g_str_friendly_64D310);
    strcpy(this->name_10c[4], g_str_passive_64D308);
    strcpy(this->name_10c[5], g_str_vengeful_64D2FC);
    return this;
}

MATCH_FUNC(0x40D4B0)
EmotionalAIModule* EmotionalAIModule::D_40D4B0(int flags)
{
    Dtor_40D640();
    if (flags & 1)
        free_5F90B0(this);
    return this;
}

// 0x40D4D0 — load ctor: AI module base (name, 0x3EC, player), the six levels
// from the save file, the default names.
extern void __cdecl sub_4BE980(int fd, void* buf, int n);   // read
class B40D4D0 {
public:
    B40D4D0(char* name, int id, int player, int a4);   // 0x411450
    ~B40D4D0();                                        // 0x4114F0
    void* vtbl_00;                // +0x00
    char pad_04[PAD(0xf0 - 4, 248)];
};
class T_40D4D0 : public B40D4D0 {
public:
    void* player_f0;              // +0xF0
    int level_f4[6];              // +0xF4
    char name_10c[6][0x1e];       // +0x10C
    T_40D4D0(int player, int fd);
};
MATCH_FUNC(0x40D4D0)
T_40D4D0::T_40D4D0(int player, int fd) : B40D4D0((char*)ADDR(0x64d344), 0x3ec, player, 0)
{
    this->player_f0 = 0;
    SET_VTABLE(this, 61D4A0);
    for (int i = 0; i < 6; i++)
        sub_4BE980(fd, &this->level_f4[i], 4);
    strcpy(this->name_10c[0], (char*)ADDR(0x64d338));
    strcpy(this->name_10c[1], (char*)ADDR(0x64d328));
    strcpy(this->name_10c[2], (char*)ADDR(0x64d31c));
    strcpy(this->name_10c[3], (char*)ADDR(0x64d310));
    strcpy(this->name_10c[4], (char*)ADDR(0x64d308));
    strcpy(this->name_10c[5], (char*)ADDR(0x64d2fc));
}

// 0x40D640 — destructor body: vtable 0x61D4A0, drop the player, then the AI
// module base destructor 0x4114F0.
MATCH_FUNC(0x40D640)
void EmotionalAIModule::Dtor_40D640()
{
    SET_VTABLE(this, 61D4A0);
    this->player_f0 = 0;
    Dtor_4114F0();
}

// 0x40D660 — slot +0x3C: write the six emotion levels.
extern void __cdecl sub_4BEBD0(int fd, void* p, int n);
MATCH_FUNC(0x40D660)
int EmotionalAIModule::Save_40D660(int fd)
{
    for (int i = 0; i < 6; i++)
        sub_4BEBD0(fd, &this->level_f4[i], 4);
    return 1;
}

MATCH_FUNC(0x40D690)
void EmotionalAIModule::SetPersonality_40D690(int kind)
{
    switch (kind)
    {
    case 0:
        this->level_f4[0] = 100;
        this->level_f4[4] = 10;
        this->level_f4[1] = 10;
        this->level_f4[3] = 10;
        this->level_f4[2] = 0;
        this->level_f4[5] = 0x46;
        break;
    case 4:
        this->level_f4[0] = 0x14;
        this->level_f4[4] = 0x64;
        this->level_f4[1] = 0x46;
        this->level_f4[3] = 0x32;
        this->level_f4[2] = 0x3c;
        this->level_f4[5] = 0;
        break;
    case 1:
        this->level_f4[0] = 0xa;
        this->level_f4[4] = 0x32;
        this->level_f4[1] = 0x64;
        this->level_f4[3] = 0x50;
        this->level_f4[2] = 0x32;
        this->level_f4[5] = 0;
        break;
    case 3:
        this->level_f4[0] = 0xa;
        this->level_f4[4] = 0x32;
        this->level_f4[1] = 0x46;
        this->level_f4[3] = 0x64;
        this->level_f4[2] = 0x32;
        this->level_f4[5] = 0x14;
        break;
    case 2:
        this->level_f4[0] = 0x14;
        this->level_f4[4] = 0x3c;
        this->level_f4[1] = 0x32;
        this->level_f4[3] = 0x32;
        this->level_f4[2] = 0x64;
        this->level_f4[5] = 0xa;
        break;
    case 5:
        this->level_f4[0] = 0x5a;
        this->level_f4[4] = 0xa;
        this->level_f4[1] = 0;
        this->level_f4[3] = 0x1e;
        this->level_f4[2] = 0x32;
        this->level_f4[5] = 0x64;
        break;
    }
}
