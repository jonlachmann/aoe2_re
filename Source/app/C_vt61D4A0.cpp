// C_vt61D4A0 — "Emotional AI" module (0x40D370..0x40D690).
#include "C_vt61D4A0.hpp"
#include "matched_mem.h"
#include <string.h>

MATCH_FUNC(0x40D370)
C_vt61D4A0* C_vt61D4A0::Init_40D370(int a1, int a2)
{
    this->Init_411450((char*)ADDR(0x64d344), 0x3ec, a2, a1);
    this->player_f0 = 0;
    this->vtbl_00 = (void*)0x61d4a0;
    for (int i = 0; i < 6; i++)
        this->level_f4[i] = 0x31;
    strcpy(this->name_10c[0], (char*)ADDR(0x64d338));
    strcpy(this->name_10c[1], (char*)ADDR(0x64d328));
    strcpy(this->name_10c[2], (char*)ADDR(0x64d31c));
    strcpy(this->name_10c[3], (char*)ADDR(0x64d310));
    strcpy(this->name_10c[4], (char*)ADDR(0x64d308));
    strcpy(this->name_10c[5], (char*)ADDR(0x64d2fc));
    return this;
}

// 0x40D640 — destructor body: vtable 0x61D4A0, drop the player, then the AI
// module base destructor 0x4114F0.
MATCH_FUNC(0x40D640)
void C_vt61D4A0::Dtor_40D640()
{
    this->vtbl_00 = (void*)0x61d4a0;
    this->player_f0 = 0;
    Dtor_4114F0();
}

// 0x40D660 — slot +0x3C: write the six emotion levels.
extern void __cdecl sub_4BEBD0(int fd, void* p, int n);
MATCH_FUNC(0x40D660)
int C_vt61D4A0::Save_40D660(int fd)
{
    for (int i = 0; i < 6; i++)
        sub_4BEBD0(fd, &this->level_f4[i], 4);
    return 1;
}

MATCH_FUNC(0x40D690)
void C_vt61D4A0::SetPersonality_40D690(int kind)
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
