// AOE_TEST_WORLD=SECONDS: a check of the game world without the screens. Once the main menu is up,
// it sets up a small random map with one human and one computer player as the setup screen
// would, starts it, runs world updates for that long, prints what can be checked and exits.
// AOE_TEST_VIEW=1 shows the game screen instead of running the updates and ending the program,
// AOE_TEST_VIEW=2 only its map view and minimap, on a screen without the panels.
// AOE_TEST_SEED=N makes the run repeatable: the clock only moves with the updates, so N decides the map and all random numbers. AOE_TEST_SPEED multiplies the game speed.
// AOE_TEST_STEP is the time between two updates in a run with a seed, in ms: a longer step is a faster test.
// AOE_BOT=1 lets a simple bot play the human player (bot.cpp); the run ends when the game is won or lost.
// AOE_TEST_UNITS=N lists the units of the computer players every N seconds with their actions.
// AOE_TEST_SPOT=x,y draws the objects around a tile at the end.
// AOE_TEST_STOP=N stops in the debugger after N seconds.
// AOE_TEST_LEVEL is the difficulty: 0 hardest, 2 moderate, 4 easiest.
// AOE_TEST_MAP, AOE_TEST_SIZE and AOE_TEST_PLAYERS change the map type, its size and the player count.
#ifndef AOE_ORIGINAL   // Scripts/orig: this file and bot.cpp also run inside the 1999 exe
#include <signal.h>
#include <unistd.h>
#endif
#include <math.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include "vtable.h"
#include "ptrint.h"
#include "sim/C_vt62C1E0.hpp"
#include "engine-late/C_vt62D238.hpp"
#include "ui/C_vt621E20.hpp"
#include "ui/C_vt6213C0.hpp"
#include "ui/C_vt622368.hpp"
#include "app/C_vt61CE24.hpp"
#include "app/C_vt61CAB4.hpp"
#include "app/C_vt61D2C0.hpp"
#include "game/C_global_66451C.hpp"
#include "globals.hpp"
#include "ui/C_cluster_49F630.hpp"
#include "ui/C_vt621F6C.hpp"
#include "engine-late/C_view.hpp"
#include "gfx/C_diam_map_rge.hpp"
#include "game/C_vt61E9CC.hpp"
#include "ui/C_vt622F54.hpp"

extern void (*g_on_idle)();      // platform/window.cpp

static int Env(const char* name, int none)
{
    const char* v = getenv(name);
    return v ? atoi(v) : none;
}

extern unsigned (*g_test_clock)();   // matched_win32.cpp
static unsigned g_clock_ms, g_clock_reads, g_clock_wait;
// moves only with the updates, so that two builds see the same times, and once in so many readings for loops that wait
static unsigned TestClock()
{
    if (++g_clock_reads > g_clock_wait) {
        g_clock_reads = 0;
        g_clock_ms++;
    }
    return g_clock_ms;
}

// AOE_TEST_STATE=FILE: one line for every update: its number, world time, the random number generator and a hash over all
// objects and players. Updates AOE_TEST_FROM to AOE_TEST_TO are also written out in full. Scripts/orig/compare.py reads it.
static unsigned g_hash;
static void Mix(unsigned v) { g_hash = (g_hash ^ v) * 16777619u; g_hash ^= g_hash >> 15; }
static unsigned Word(float f) { unsigned u; memcpy(&u, &f, 4); Mix(u); return u; }
static unsigned Word(int i) { Mix(i); return i; }
extern int g_rand_seed_661c14;

// AOE_TEST_RAND=FILE: who took every random number, from the start of the map: pairs of caller and number (-1: a new seed).
// Scripts/orig/rand.py names the callers of both builds and shows the first that differs.
void (*g_rand_trace)(void* caller, int value);
static FILE* g_rand_file;
#ifndef AOE_ORIGINAL
extern "C" const char _mh_execute_header;
#endif
static void TraceRand(void* caller, int value)
{
#ifdef AOE_ORIGINAL
    unsigned r[2] = { (unsigned)caller, (unsigned)value };
#else
    unsigned r[2] = { (unsigned)((const char*)caller - &_mh_execute_header), (unsigned)value };
#endif
    fwrite(r, sizeof r, 1, g_rand_file);
}

static int Owner(RGE_Game_World* w, RGE_Static_Object* o)
{
    for (int i = 0; i < w->player_count_48; i++)
        if (w->players_4c[i] == o->owner_0c)
            return i;
    return -1;
}
static void WriteState(RGE_Game_World* w, int n)
{
    static FILE* f;
    static int from, to;
    if (!f) {
        const char* name = getenv("AOE_TEST_STATE") ? getenv("AOE_TEST_STATE") : getenv("AOE_TEST_SYNC");
        if (!name || !(f = fopen(name, "w")))
            return;
        from = Env("AOE_TEST_FROM", -1);
        to = Env("AOE_TEST_TO", from);
    }
    bool full = n >= from && n <= to;
    int objects = 0;
    g_hash = 2166136261u;
    for (int i = 0; i < w->player_count_48; i++) {
        RGE_Player* p = w->players_4c[i];
        for (int k = 0; k < p->attr_count; k++) {
            unsigned v = Word(p->attrs[k]);
            if (full)
                fprintf(f, "%d player %d attribute %d %08x %g\n", n, i, k, v, p->attrs[k]);
        }
    }
    for (int i = 0; i < w->id_count_b4; i++) {
        RGE_Static_Object* o = (RGE_Static_Object*)w->ids_ac[i];
        if (!o)
            continue;
        objects++;
        int type = o->master_08->id_10, owner = Owner(w, o), state = o->object_state_48, kind = o->attribute_type_held_4c;
        Word(i);
        Word(type);
        Word(owner);
        Word(state);
        Word(kind);
        unsigned x = Word(o->world_x_38), y = Word(o->world_y_3c), z = Word(o->world_z_40), hp = Word(o->hp_30),
                 held = Word(o->attribute_amount_held_44);
        if (full)
            fprintf(f, "%d object %d type %d owner %d state %d at %08x %08x %08x hp %08x holds %08x of %d (%.4f %.4f)", n, i, type, owner,
                    state, x, y, z, hp, held, kind, o->world_x_38, o->world_y_3c);
        RGE_Action_List* l = o->master_08->type_04 >= 0x28 ? (RGE_Action_List*)((RGE_Action_Object*)o)->actions_130 : 0;
        for (RGE_Action* a = l ? (RGE_Action*)l->CurrentAction_406170() : 0; a; a = a->subActions_34 ? (RGE_Action*)a->subActions_34->CurrentAction_406170() : 0) {
            int kind = Word((int)a->actionType_04), state = Word((int)a->state_0c), target = Word(a->target_10 ? a->target_10->id_04 : -1);
            if (full)
                fprintf(f, " %d:%d(%d)", kind, state, target);
        }
        if (full)
            fprintf(f, "\n");
    }
    fprintf(f, "%d time %u random %08x objects %d hash %08x\n", n, w->world_time_10, (unsigned)g_rand_seed_661c14, objects, g_hash);
    fflush(f);
}

void BotUpdate(RGE_Game_World* w);   // bot.cpp
bool BotDone(RGE_Game_World* w);
void BotReport(RGE_Game_World* w);

static void PrintData(RGE_Game_World* w)
{
    printf("world test: %d sounds, %d sprites, %d colours, %d civilisations\n", w->sound_count_38, w->sprite_count_40,
           w->color_count_78, w->entry_count_50);
    for (int i = 0; i < w->entry_count_50; i++) {
        RGE_Master_Player* c = (RGE_Master_Player*)w->entries_54[i];
        int n = 0;
        for (int k = 0; k < c->count_18; k++)
            n += c->objs_1c[k] != 0;
        printf("world test:   civ %2d %-14.20s %d master slots, %d used, %d attributes\n", i, c->name_04, c->count_18, n,
               c->attr_count_20);
    }
}

static void PrintPlayers(RGE_Game_World* w)
{
    printf("world test: time %u, map %d x %d, %d players, %d ids\n", w->world_time_10, w->map_34->width, w->map_34->height,
           w->player_count_48, w->id_used_b0);
    for (int i = 0; i < w->player_count_48; i++) {
        RGE_Player* p = w->players_4c[i];
        printf("world test:   player %d %-16.20s civ %d, %d objects, %d animated, %d other;", i, p->str_98 ? p->str_98 : "",
               p->civ_155, p->list_78->count, p->list_7c->count, p->list_80->count);
        for (int k = 0; k < 4 && k < p->attr_count; k++)
            printf(" %g", p->attrs[k]);
        printf("; stance");   // 0 ally, 1 neutral, 3 enemy
        for (int k = 0; k < w->player_count_48; k++)
            printf(" %d", p->diplomacy[k]);
        printf("\n");
    }
    if (Env("AOE_TEST_VIEW", 0) && w->player_count_48 > 1) {   // where the human player's objects stand
        S622368List* l = w->players_4c[1]->list_78;
        for (int i = 0; i < l->count; i++) {
            RGE_Static_Object* o = (RGE_Static_Object*)l->items[i];
            printf("world test:   object %d state %d at %g %g %g, %s a tile\n", o->master_08->id_10, o->object_state_48,
                   o->world_x_38, o->world_y_3c, o->world_z_40, o->tile_1c ? "on" : "without");
        }
    }
}

// how many tiles each terrain has and how many objects of each class GAIA got
static void PrintMap(RGE_Game_World* w)
{
    int tiles[256], kinds[256];
    memset(tiles, 0, sizeof(tiles));
    memset(kinds, 0, sizeof(kinds));
    for (int i = 0; i < w->map_34->width * w->map_34->height; i++)
        tiles[w->map_34->tiles_04[i].terrain]++;
    printf("world test: terrain");
    for (int i = 0; i < 256; i++)
        if (tiles[i])
            printf(" %d:%d", i, tiles[i]);
    for (int i = 0; i < w->id_used_b0 && i < w->id_count_b4; i++)
        if (w->ids_ac[i] && ((RGE_Static_Object*)w->ids_ac[i])->owner_0c == w->players_4c[0])
            kinds[((RGE_Static_Object*)w->ids_ac[i])->master_08->cls_16 & 0xff]++;
    printf("\nworld test: GAIA object classes");
    for (int i = 0; i < 256; i++)
        if (kinds[i])
            printf(" %d:%d", i, kinds[i]);
    printf("\n");
}

// type, id, place, hit points, goods carried and the chain of actions as kind:state(target)
static void PrintUnits(RGE_Game_World* w)
{
    printf("world test: units at %u\n", w->world_time_10);
    for (int i = 2; i < w->player_count_48; i++) {
        RGE_Player* p = w->players_4c[i];
        for (int k = 0; k < p->list_78->count; k++) {
            RGE_Action_Object* o = (RGE_Action_Object*)p->list_78->items[k];
            printf("world test:     %d %-10.20s type %d id %d (%.1f %.1f) hp %g holds %g of %d", i, o->master_08->name_08 ? (char*)o->master_08->name_08 : "",
                   o->master_08->id_10, o->id_04, o->world_x_38, o->world_y_3c, o->hp_30, o->attribute_amount_held_44,
                   o->attribute_type_held_4c);
            RGE_Action_List* l = o->master_08->type_04 >= 0x28 ? (RGE_Action_List*)o->actions_130 : 0;
            for (RGE_Action* a = l ? (RGE_Action*)l->CurrentAction_406170() : 0; a; a = a->subActions_34 ? (RGE_Action*)a->subActions_34->CurrentAction_406170() : 0)
                printf(" %d:%d(%d)", a->actionType_04, a->state_0c, a->target_10 ? a->target_10->id_04 : -1);
            printf("\n");
        }
    }
}

// AOE_TEST_SPOT=x,y: the objects of the tiles around a place: a unit, B building, T tree or other fixed object, * several
static void PrintSpot(RGE_Game_World* w, int x0, int y0)
{
    char map[41][41];
    memset(map, '.', sizeof(map));
    for (int i = 0; i < w->id_count_b4; i++) {
        RGE_Static_Object* o = (RGE_Static_Object*)w->ids_ac[i];
        if (!o || o->object_state_48 > 6)
            continue;
        RGE_Master_Static_Object* m = o->master_08;
        char c = m->type_04 == 0x50 ? 'B' : m->type_04 >= 0x46 ? 'a' : 'T';
        if (m->radius_x_34 <= 0)
            continue;
        for (int x = (int)(o->world_x_38 - m->radius_x_34 + 0.01f); x <= (int)(o->world_x_38 + m->radius_x_34 - 0.01f); x++)
            for (int y = (int)(o->world_y_3c - m->radius_y_38 + 0.01f); y <= (int)(o->world_y_3c + m->radius_y_38 - 0.01f); y++)
                if (abs(x - x0) <= 20 && abs(y - y0) <= 20)
                    map[y - y0 + 20][x - x0 + 20] = map[y - y0 + 20][x - x0 + 20] == '.' || c != 'a' ? c : '*';
    }
    for (int k = 0; k < 41; k++)
        printf("world test: %3d %.41s\n", y0 - 20 + k, map[k]);
}

#ifndef AOE_ORIGINAL
// the two views as the game screen makes them (0x4D70C0) and places them at 800 x 600 (0x4DA9A0)
class G4D70View {
public:
    G4D70View();
    char room[2 * 0x978];
};
class G4D70Map {
public:
    G4D70Map();
    char room[2 * 0x228];
};
class TScr4D70 {
public:
    TScr4D70(char* name);
    char room[2 * 0x978];
};
static void ShowViews(TRIBE_Game* g)
{
    TPanel* screen = (TPanel*)new TScr4D70("Game Screen");
    ((TScreenPanel*)screen)->Setup_4B9B60((PTRINT)g->drawArea_6C, (PTRINT)"game.sin", 0xc388, 1);
    RGE_View* view = (RGE_View*)new G4D70View();
    view->Setup_5D2410((PTRINT)screen->render_area_20, (PTRINT)screen, 0, 0, 0, 0, 0, 1, "Main View");
    view->SetTable_5D4000((ViewObjTable*)g->world_41C);
    view->SetWorld_5D40C0((ViewWorld*)g->CurrentPlayer_41F840());
    RGE_Diamond_Map* map = (RGE_Diamond_Map*)new G4D70Map();
    ((C_vt61E9CC*)map)->Setup_443B00((PTRINT)screen->render_area_20, (PTRINT)screen, 0, 0, 0, 0, 0, 0, (PTRINT)g->mapSaveArea_10A0);
    map->SetWorld_443D90(g->world_41C);
    map->SetPlayer_4441C0((DiamMapPlayer*)g->CurrentPlayer_41F840());
    map->sel_154 = (DiamMapSel*)view;
    ((TPanel*)view)->SetFixedPos_1C(0, 0x19, 0x320, 0x1ae);
    ((TPanel*)map)->SetFixedPos_1C(0x1ff, 0x1d1, 0x10a, 0x86);
    map->LoadMask_443B50("map800.bmp", 0xc4eb);
    ((TPanel*)view)->SetRedraw_20(1);
    ((TPanel*)map)->SetRedraw_20(1);
    g_panel_system_66ea48.SetCurrentPanel_49F770("Game Screen", 0);
    g_panel_system_66ea48.DestroyPanel_49F960(g_str_main_menu_652338);
}

#endif

static void Run()
{
    static int ready;
    if (!g_panel_system_66ea48.FindPanel_49F630(g_str_main_menu_652338) || ++ready < 5)
        return;
    g_on_idle = 0;
    int seconds = Env("AOE_TEST_WORLD", 1), players = Env("AOE_TEST_PLAYERS", 2);
    TRIBE_Game* g = g_game_6645c4;
    g->Set9D0_421B60(0);
    g->Set9D4_421AB0(0);
    g->Set9D8_421AC0(0);
    g->Set928_421A60(0);
    g->M_421A80("");
    g->SetInt_5BAF20(1);
    g->SetInt_5BAF40(1);
    g->Set9B3_421B90(8);
    g->Set9B1_421B70(1);
    g->Set9AE_421B40(0);
    g->SetByte_5BB180(0);
    g->SetByte_5BB170(1);
    g->Set9BE_421C20(Env("AOE_TEST_LEVEL", 2));
    g->Set9BF_421710(0);
    g->SetByte_5BB1D0(0);
    g->SetByte_5BB1E0(0);
    g->SetByte_5BB1F0(0);
    g->SetByte_5BB210(0);
    for (int i = 0; i < 8; i++) {
        g->SetByte_5BAFA0(i, i + 1);
        g->SetInt_5BAFD0(i, i);
        g->Set_5BB000(i, i + 1);
        g->Set_421C30(i, 1);
        g->SetByte2_5BB040(i, 0);
        g->SetRecord_5BB080(i, 0);
        g_comm_handler_664520->SetPlayerState_42D5B0(i + 1, i == 0 ? 2 : i < players ? 4 : 0);
    }
    g->M_5BAEC0(Env("AOE_TEST_MAP", 9));
    g->M_5BAD80(Env("AOE_TEST_SIZE", 0));
    g->SetInt_5BAD60(0);

    if (getenv("AOE_TEST_SEED")) {
        g_clock_ms = 10000 + Env("AOE_TEST_SEED", 0) * 17;
        g_clock_wait = 100000;
        g_test_clock = TestClock;
        g->seed_48 = 1000 + Env("AOE_TEST_SEED", 0);   // of the map; -1: any
        g_rand_seed_661c14 = g->seed_48;
        if (getenv("AOE_TEST_RAND") && (g_rand_file = fopen(getenv("AOE_TEST_RAND"), "wb")))
            g_rand_trace = TraceRand;
    }
    unsigned t = timeGetTime();
    if (!g->CreateWorld_5B57F0()) {
        printf("world test: the data file did not load\n");
        _Exit(1);
    }
    printf("world test: data file loaded in %u ms\n", timeGetTime() - t);
    RGE_Game_World* w = g->world_41C;
    PrintData(w);
    t = timeGetTime();
    if (!g->LaunchGame_5B88C0(0)) {
        printf("world test: the game did not start\n");
        _Exit(1);
    }
    printf("world test: map and players made in %u ms\n", timeGetTime() - t);
    printf("world test: map seed %d, random %08x\n", g->seed_50, (unsigned)g_rand_seed_661c14);
    WriteState(w, -1);   // before the first update
    PrintPlayers(w);
    PrintMap(w);
#ifndef AOE_ORIGINAL
    if (Env("AOE_TEST_VIEW", 0) == 2) {   // go on with the map view and the minimap alone
        ShowViews(g);
        fflush(stdout);
        return;
    }
#endif
    if (getenv("AOE_TEST_VIEW")) {   // go on with the game's own screen and message loop
        printf("world test: game screen %d\n", g->M_5B9430());
        fflush(stdout);
        return;
    }
    g_clock_wait = 2;   // the screen fades in
    if (!g->M_5B9430()) {   // lost units and messages are reported to the game screen
        printf("world test: no game screen\n");
        _Exit(1);
    }
    if (g->Hook_41F660(1))   // the game screen ends the start pause
        g->M_41F710();
    w->game_speed_24 *= Env("AOE_TEST_SPEED", 1);
    int step = Env("AOE_TEST_STEP", 5), bot = Env("AOE_BOT", 0);
    int n = 0, units = Env("AOE_TEST_UNITS", 0), next = 0, stop = Env("AOE_TEST_STOP", 0);
    if (g_test_clock) {   // loading and the screens may have waited; from here on only the updates move it
        g_clock_ms = 1000000 + Env("AOE_TEST_SEED", 0) * 17;
        g_clock_reads = 0;
        g_clock_wait = 100000;
        g_rand_seed_661c14 = g->seed_48;   // the screens used a few
    }
    for (t = timeGetTime(); timeGetTime() - t < (unsigned)seconds * 1000; n++) {
        WriteState(w, n);
        w->Update_0d0();
        if (bot) {
            BotUpdate(w);
            if (BotDone(w))
                break;
        }
        if (stop && timeGetTime() - t >= (unsigned)stop * 1000) {
            stop = 0;
            raise(SIGTRAP);
        }
        if (units && timeGetTime() - t >= (unsigned)next * 1000) {
            PrintUnits(w);
            next += units;
        }
        if (g_test_clock)
            g_clock_ms += step, g_clock_reads = 0;
        else
            usleep(5000);
    }
    if (g_rand_file)
        fflush(g_rand_file);
    printf("world test: %d updates in %d s\n", n, seconds);
    int x, y;
    if (getenv("AOE_TEST_SPOT") && sscanf(getenv("AOE_TEST_SPOT"), "%d,%d", &x, &y) == 2)
        PrintSpot(w, x, y);
    PrintPlayers(w);
    if (bot)
        BotReport(w);
    fflush(stdout);
    _Exit(0);
}

// AOE_TEST_SYNC=FILE: the state lines of AOE_TEST_STATE for a game that is played through the screens, one for every
// world time, from each machine of a network game: the files must agree line by line (Scripts/sync_test.sh).
// AOE_BOT=1 with it plays this machine's own player.
static void Watch()
{
    static unsigned last = (unsigned)-1;
    static bool bot = Env("AOE_BOT", 0) != 0;
    RGE_Game_World* w = g_game_6645c4 ? (RGE_Game_World*)g_game_6645c4->world_41C : 0;
    if (!w || !w->players_4c || g_game_6645c4->gameMode_1D8 != 4 || w->world_time_10 == last)
        return;
    last = w->world_time_10;
    WriteState(w, 0);
    if (bot)
        BotUpdate(w);
}

void SetupWorldTest()
{
    if (getenv("AOE_TEST_SYNC")) {
        setvbuf(stdout, 0, _IOLBF, 0);
        g_on_idle = Watch;
    }
    if (getenv("AOE_TEST_WORLD")) {
        setvbuf(stdout, 0, _IOLBF, 0);   // a stopped run keeps its output
        g_on_idle = Run;
    }
}
