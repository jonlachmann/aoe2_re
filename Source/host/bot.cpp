// AOE_BOT=1: a simple player for test games. It sits in this machine's own seat of the world test (or of a network game, AOE_TEST_SYNC) and plays through the
// game's own command queue (the packets a human's clicks send), so a game also tests orders, building, training,
// research and combat for the human side. One look at the world every game second.
//
// The plan: villagers from the town centre, houses before the limit, drop places by the resources, a barracks,
// the next age when it is paid for, then soldiers, who attack the nearest enemy in groups.
// AOE_BOT_LOG=1 prints every order.
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "vtable.h"
#include "ptrint.h"
#include "sim/C_vt62C1E0.hpp"
#include "engine-late/C_vt62D238.hpp"
#include "ui/C_vt6213C0.hpp"
#include "ui/C_vt622368.hpp"
#include "ui/C_vt621110.hpp"
#include "ui/C_vt621200.hpp"
#include "app/C_vt61CE24.hpp"
#include "app/C_vt61CAB4.hpp"
#include "app/C_vt61D2C0.hpp"
#include "sim/C_vt62B5A0.hpp"
#include "sim/C_vt62AAE0.hpp"
#include "game/C_vt61E8A0.hpp"
#include "globals.hpp"

enum { FOOD, WOOD, STONE, GOLD };
enum { MAX = 400 };
static int ME = 1;   // in a network game: whoever sits at this machine
typedef RGE_Action_Object Obj;

static RGE_Game_World* g_w;
static TRIBE_Player* g_me;
static int g_log = -1;
static struct { int trained, built, researched, orders, attacks, failed; } g_n;
static struct { int id, res, target; unsigned until, since; } g_job[4096];   // villager id -> what it gathers
static unsigned g_avoid[65536];   // object id -> not before this time: a villager came back from it at once
static unsigned g_house_at, g_place_at[1000], g_attack_at;

static TRIBE_Command* Cmd() { return (TRIBE_Command*)g_w->sim_68; }
static int Bits(float f) { int i; memcpy(&i, &f, 4); return i; }
static int Type(Obj* o) { return o->master_08->id_10; }
static int Class(Obj* o) { return o->master_08->cls_16; }
static float Dist(Obj* o, float x, float y) { double a = o->world_x_38 - x, b = o->world_y_3c - y; return (float)sqrt(a * a + b * b); }
static float Has(int k) { return g_me->attrs[k]; }
static void Log(const char* what, int a, float x, float y)
{
    if (g_log)
        printf("bot %5u: %s %d (%.1f %.1f) food %.0f wood %.0f stone %.0f gold %.0f pop %.0f\n", g_w->world_time_10 / 1000, what, a, x, y,
               Has(FOOD), Has(WOOD), Has(STONE), Has(GOLD), Has(11));
}

static bool In(int id, const int* set) { for (; *set; set++) if (*set == id) return true; return false; }
static const int TOWN[] = { 109, 71, 141, 142, 0 }, HOUSE[] = { 70, 463, 464, 465, 0 }, BARRACKS[] = { 12, 498, 132, 20, 0 };
static const int MILL[] = { 68, 129, 130, 131, 0 }, LUMBER[] = { 562, 563, 564, 565, 0 }, MINING[] = { 584, 585, 586, 587, 0 };
static const int FARM[] = { 50, 0 }, RANGE[] = { 87, 10, 14, 0 }, STABLE[] = { 101, 86, 153, 0 };
static const int SMITH[] = { 103, 18, 19, 105, 0 }, MARKET[] = { 84, 116, 137, 0 };

static int Mine(Obj** out, const int* types, bool done)
{
    int n = 0;
    for (int i = 0; i < g_me->list_78->count && n < MAX; i++) {
        Obj* o = (Obj*)g_me->list_78->items[i];
        if (o && o->object_state_48 <= 2 && (!done || o->object_state_48 == 2) && In(Type(o), types))
            out[n++] = o;
    }
    return n;
}
static int Count(const int* types, bool done) { Obj* o[MAX]; return Mine(o, types, done); }

static int Villagers(Obj** out)
{
    int n = 0;
    for (int i = 0; i < g_me->list_78->count && n < MAX; i++) {
        Obj* o = (Obj*)g_me->list_78->items[i];
        if (o && o->object_state_48 == 2 && Class(o) == 4 && !o->inside_obj_20)
            out[n++] = o;
    }
    return n;
}

static bool Soldier(Obj* o)
{
    int c = Class(o);
    return o->master_08->type_04 == 0x46 && (c == 0 || c == 6 || c == 12 || c == 13 || c == 23 || c == 36) && o->object_state_48 == 2
        && !o->inside_obj_20 && Type(o) != 448;
}

// what a villager can gather from this object, or -1
static int Gives(Obj* o)
{
    if (o->object_state_48 > 6)
        return -1;
    int c = Class(o), t = Type(o);
    if (c == 15) return o->owner_0c == g_w->players_4c[0] ? WOOD : -1;
    if (t == 66) return GOLD;
    if (t == 102) return STONE;
    if (t == 59 || t == 594 || t == 65) return FOOD;
    return -1;
}

// the best to gather for a villager at (vx, vy) who carries to (x, y)
static Obj* Nearest(int res, float x, float y, float vx, float vy)
{
    Obj* best = 0;
    float bd = 1e9f;
    for (int i = 0; i < g_w->id_used_b0 && i < g_w->id_count_b4; i++) {
        Obj* o = (Obj*)g_w->ids_ac[i];
        if (!o || Gives(o) != res || (o->owner_0c != g_w->players_4c[0] && o->owner_0c != (RGE_Player*)g_me))
            continue;
        if (g_avoid[o->id_04 & 65535] > g_w->world_time_10)
            continue;
        float d = Dist(o, x, y) + 0.4f * Dist(o, vx, vy);
        if (d < bd)
            bd = d, best = o;
    }
    return best;
}

static void Order(Obj** units, int n, Obj* target, float x, float y)
{
    for (int i = 0; i < n; i += 40)
        ((RGE_Command*)g_w->sim_68)->SendOrder_43D500((TCmdObj**)(units + i), (short)(n - i < 40 ? n - i : 40), (TCmdObj*)target, Bits(x), Bits(y));
    g_n.orders++;
}

static bool Affordable(int type) { short why; return g_me->masters_74[type] && ((RGE_Master_Static_Object*)g_me->masters_74[type])->enabled_5a && g_me->CanAfford_59F7F0((short)type, &why, 1.0f, 0, 0, 0); }

// a building of this type as near as it fits to a place; false when it has to wait
static bool Build(int type, float x, float y, int gap, Obj** builders, int n)
{
    if (g_w->world_time_10 < g_place_at[type] || !n || !Affordable(type))
        return false;
    C_vt621110_VT* m = (C_vt621110_VT*)g_me->masters_74[type];
    float r = ((RGE_Master_Static_Object*)m)->radius_x_34, half = fmodf(r, 1.0f) > 0.25f ? 0.5f : 0.0f;
    for (int ring = (int)r + gap; ring < 30; ring++)
        for (int k = 0; k < ring * 8; k++) {
            int side = k / (ring * 2), at = k % (ring * 2) - ring;
            float px = floorf(x) + half + (side == 0 ? at : side == 1 ? ring : side == 2 ? -at : -ring);
            float py = floorf(y) + half + (side == 0 ? -ring : side == 1 ? at : side == 2 ? ring : -at);
            if (px < r + 1 || py < r + 1 || px > g_w->map_34->width - r - 1 || py > g_w->map_34->height - r - 1)
                continue;
            int by;   // the check the order itself gets (0x58B050): 0 is free
            if (m->CheckPlacement_24((S47A080Player*)g_me, px, py, &by, 1, 1, 1, 1, 1, 1, 0, 0))
                continue;
            Cmd()->SendBuild_58DA50((T62AAE0XObj**)builders, (short)n, type, Bits(px), Bits(py), 0);
            g_place_at[type] = g_w->world_time_10 + 20000;
            g_n.built++;
            Log("build", type, px, py);
            return true;
        }
    g_n.failed++;
    g_place_at[type] = g_w->world_time_10 + 20000;
    Log("no place for", type, x, y);
    return false;
}

static bool Idle(Obj* o) { return o->IsIdle_408A00(); }

static bool Train(Obj* at, int type)
{
    if (!Idle(at) || !Affordable(type))
        return false;
    Cmd()->SendTrain_58D8D0(ME, at->id_04, type, 1);
    g_n.trained++;
    Log("train", type, at->world_x_38, at->world_y_3c);
    return true;
}

static bool Research(Obj* at, int tech)
{
    if (!Idle(at) || !g_me->Can_59FA60(tech, 0, 0, 0))
        return false;
    Cmd()->SendResearch_58D950((T62AAE0XObj*)at, tech);
    g_n.researched++;
    Log("research", tech, at->world_x_38, at->world_y_3c);
    return true;
}

// the nearest enemy, units before buildings
static Obj* Enemy(float x, float y, float* dist, bool scouts)
{
    Obj* best = 0;
    float bd = 1e9f;
    for (int p = 1; p < g_w->player_count_48; p++) {
        RGE_Player* pl = g_w->players_4c[p];
        if (p == ME || g_me->diplomacy[p] != 3)
            continue;
        for (int i = 0; i < pl->list_78->count; i++) {
            Obj* o = (Obj*)pl->list_78->items[i];
            if (!o || o->object_state_48 > 2 || o->inside_obj_20 || o->master_08->type_04 < 0x46 || (!scouts && Type(o) == 448))
                continue;
            float d = Dist(o, x, y) + (o->master_08->type_04 == 0x50 ? 6 : 0);
            if (d < bd)
                bd = d, best = o;
        }
    }
    *dist = bd;
    return best;
}

static void Fight(float cx, float cy)
{
    Obj *army[MAX], *idle[MAX];
    int n = 0, k = 0;
    for (int i = 0; i < g_me->list_78->count && n < MAX; i++) {
        Obj* o = (Obj*)g_me->list_78->items[i];
        if (o && Soldier(o)) {
            army[n++] = o;
            if (Idle(o))
                idle[k++] = o;
        }
    }
    static bool out;
    float d;
    Obj* e = Enemy(cx, cy, &d, true);
    bool home = e && d < 22;   // the town is attacked: everybody, at once
    if (n >= 20)
        out = true;
    else if (n < 4)
        out = false;
    if ((!out && !home) || !k || g_w->world_time_10 < g_attack_at)
        return;
    g_attack_at = g_w->world_time_10 + 5000;
    if (!home)
        e = Enemy(idle[0]->world_x_38, idle[0]->world_y_3c, &d, false);   // never after the scout
    if (!e)
        return;
    Order(idle, k, e, e->world_x_38, e->world_y_3c);
    g_n.attacks++;
    Log("attack", Type(e), e->world_x_38, e->world_y_3c);
}

static void Look()
{
    static const int SOLDIERS[][2] = { { 473, 0 }, { 77, 0 }, { 75, 0 }, { 74, 0 }, { 358, 0 }, { 93, 0 }, { 24, 1 }, { 4, 1 }, { 38, 2 }, { 448, 2 } };
    Obj *v[MAX], *b[MAX], *town[MAX];
    int nv = Villagers(v), nt = Mine(town, TOWN, true), age = (int)Has(6);
    if (!nv && !nt)
        return;
    float cx = nt ? town[0]->world_x_38 : v[0]->world_x_38, cy = nt ? town[0]->world_y_3c : v[0]->world_y_3c;
    unsigned now = g_w->world_time_10;

    // who gathers what
    int busy[4] = { 0, 0, 0, 0 };
    Obj* idle[MAX];
    int ni = 0;
    for (int i = 0; i < nv; i++) {
        int id = v[i]->id_04 & 4095;
        if (Idle(v[i]) && now >= g_job[id].until)
            idle[ni++] = v[i];
        else if (g_job[id].id == v[i]->id_04)
            busy[g_job[id].res]++;
    }

    // buildings: the ones who gather wood build
    Obj* builder[2] = { v[0], nv > 1 ? v[1] : v[0] };
    int nb = nv > 1 ? 2 : 1;
    if (ni)
        builder[0] = idle[0], nb = 1;
    bool started = false;
    if (Has(4) < 3 + age * 2 && Has(11) < 195 && now >= g_house_at && Build(70, cx, cy, 3, builder, nb))
        started = true, g_house_at = now + 30000;
    Obj* close;
    if (!started && nv >= 7 && !Count(LUMBER, false) && (close = Nearest(WOOD, cx, cy, cx, cy)))
        started = Build(562, close->world_x_38, close->world_y_3c, 0, builder, nb);
    if (!started && nv >= 9 && !Count(MILL, false) && (close = Nearest(FOOD, cx, cy, cx, cy)))
        started = Build(68, close->world_x_38, close->world_y_3c, 0, builder, nb);
    if (!started && nv >= 14 && Count(BARRACKS, false) < 1 + (age > 0))
        started = Build(12, cx, cy, 6, builder, nb);
    if (!started && nv >= 16 && !Count(MINING, false) && (close = Nearest(GOLD, cx, cy, cx, cy)))
        started = Build(584, close->world_x_38, close->world_y_3c, 0, builder, nb);
    if (!started && age >= 1 && !Count(RANGE, false))
        started = Build(87, cx, cy, 7, builder, nb);
    if (!started && age >= 1 && !Count(STABLE, false))
        started = Build(101, cx, cy, 7, builder, nb);
    if (!started && age >= 1 && !Count(SMITH, false))
        started = Build(103, cx, cy, 7, builder, nb);
    if (!started && age >= 1 && Has(WOOD) > 400 && !Count(MARKET, false))
        started = Build(84, cx, cy, 7, builder, nb);
    if (started)
        for (int i = 0; i < nb; i++)
            g_job[builder[i]->id_04 & 4095].until = now + 5000;

    // work for the idle: what is shortest for the number who gather it already
    static const float WANT[4][4] = { { 6, 4, 0, 0.5f }, { 6, 4, 0.3f, 2 }, { 6, 3, 0.5f, 4 }, { 6, 3, 0.5f, 5 } };
    for (int i = started ? nb : 0; i < ni; i++) {
        int res = 0;
        float low = 1e9f;
        for (int k = 0; k < 4; k++)
            if (WANT[age & 3][k] > 0 && (nv >= 14 || k < 2)) {
                float s = (busy[k] + 1) / WANT[age & 3][k] + Has(k) / 1000;
                if (s < low)
                    low = s, res = k;
            }
        int job = idle[i]->id_04 & 4095;
        if (g_job[job].id == idle[i]->id_04 && now - g_job[job].since < 15000)
            g_avoid[g_job[job].target & 65535] = now + 90000;
        Obj* camp[MAX];
        const int* drop = res == WOOD ? LUMBER : res == FOOD ? MILL : MINING;
        float dx = cx, dy = cy;
        int nc = Mine(camp, drop, true);
        if (nc)
            dx = camp[nc - 1]->world_x_38, dy = camp[nc - 1]->world_y_3c;
        close = Nearest(res, dx, dy, idle[i]->world_x_38, idle[i]->world_y_3c);
        if (res == FOOD && (!close || Dist(close, cx, cy) > 18)) {   // no more wild food: a farm of its own
            Obj* one[1] = { idle[i] };
            if (Build(50, cx, cy, 2, one, 1)) {
                g_place_at[50] = now + 1500;
                g_job[idle[i]->id_04 & 4095].id = idle[i]->id_04;
                g_job[idle[i]->id_04 & 4095].res = FOOD;
                g_job[idle[i]->id_04 & 4095].until = now + 5000;
                busy[FOOD]++;
                continue;
            }
            close = Nearest(res = WOOD, cx, cy, idle[i]->world_x_38, idle[i]->world_y_3c);
        }
        if (!close)
            continue;
        Order(idle + i, 1, close, close->world_x_38, close->world_y_3c);
        g_job[idle[i]->id_04 & 4095].id = idle[i]->id_04;
        g_job[job].res = res;
        g_job[job].target = close->id_04;
        g_job[job].since = now;
        g_job[job].until = now + 5000;
        busy[res]++;
        Log(res == FOOD ? "gather food" : res == WOOD ? "gather wood" : res == GOLD ? "gather gold" : "gather stone", idle[i]->id_04, close->world_x_38, close->world_y_3c);
    }

    // the town centre: the next age from 22 villagers on, villagers before
    static const int NEXT[4] = { 101, 102, 103, 0 }, NEED[4] = { 22, 32, 45, 999 };
    for (int i = 0; i < nt; i++) {
        if (nv >= NEED[age & 3] && Research(town[i], NEXT[age & 3]))
            continue;
        if (nv < (NEED[age & 3] > 60 ? 60 : NEED[age & 3]))
            Train(town[i], 83);
    }
    // soldiers, but not with the food the next age costs
    bool save = age < 3 && nv >= NEED[age] - 2;
    if (!save || Has(FOOD) > (age == 0 ? 600 : 1100))
        for (int s = 0; s < (int)(sizeof(SOLDIERS) / sizeof(*SOLDIERS)); s++) {
            int n = Mine(b, SOLDIERS[s][1] == 0 ? BARRACKS : SOLDIERS[s][1] == 1 ? RANGE : STABLE, true);
            for (int i = 0; i < n; i++)
                Train(b[i], SOLDIERS[s][0]);
        }
    Fight(cx, cy);
}

// lost, or no enemy left
bool BotDone(RGE_Game_World* w)
{
    if (!g_me || g_me->b_a2 || w->game_over_2a)
        return g_me != 0;
    for (int p = 1; p < w->player_count_48; p++)
        if (p != ME && g_me->diplomacy[p] == 3 && w->players_4c[p]->b_a2 != 2)
            return false;
    return true;
}

void BotReport(RGE_Game_World* w)
{
    Obj* v[MAX];
    int soldiers = 0;
    for (int i = 0; i < g_me->list_78->count; i++)
        soldiers += Soldier((Obj*)g_me->list_78->items[i]);
    printf("bot: %s at %u:%02u; age %d, %d villagers, %d soldiers, %d objects; ordered: %d units, %d buildings (%d without a place), %d techs, %d attacks\n",
           !BotDone(w) ? "still playing" : g_me->b_a2 == 2 ? "lost" : "won", w->world_time_10 / 60000,
           w->world_time_10 / 1000 % 60, (int)Has(6), Villagers(v), soldiers, g_me->list_78->count, g_n.trained, g_n.built, g_n.failed,
           g_n.researched, g_n.attacks);
}

void BotUpdate(RGE_Game_World* w)
{
    static unsigned next;
    if (g_log < 0)
        g_log = getenv("AOE_BOT_LOG") != 0;
    g_w = w;
    ME = w->curr_player_94;
    g_me = (TRIBE_Player*)w->players_4c[ME];
    if (w->world_time_10 < next)
        return;
    next = w->world_time_10 + 1000;
    Look();
}
