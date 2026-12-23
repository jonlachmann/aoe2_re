// Native probe: a matched body reads the game object through the real class, whose fields
// keep their names while pointers in it are 8 bytes wide.
#include <cstdio>
#include <cstdlib>

#include "sim/C_vt62C1E0.hpp"
#include "ui/C_vt6234C8.hpp"

TRIBE_Game* g_game_6645c4 = 0;

int main()
{
    int failures = 0;
    g_game_6645c4 = (TRIBE_Game*)calloc(1, sizeof(TRIBE_Game));
    g_game_6645c4->field_424 = 0x1234;

    TRIBE_Dialog_Object_List* a = (TRIBE_Dialog_Object_List*)calloc(1, sizeof(TRIBE_Dialog_Object_List));

    a->mode_81c = 1;
    short hit = a->CurrentId_4BDE70();
    if (hit != 0x1234) { printf("CurrentId_4BDE70: %d != 0x1234\n", hit); failures++; }

    a->mode_81c = 2;
    short miss = a->CurrentId_4BDE70();
    if (miss != -1) { printf("CurrentId_4BDE70 gate: %d != -1\n", miss); failures++; }

    printf("game object probe: %d failures\n", failures);
    return failures != 0;
}
