#include "C_vt62D238.hpp"


extern void __cdecl sub_5F90B0(void* p);

// Scalar deleting destructor wrappers.
extern void __cdecl sub_5F90B0(void* p);

class Td5e2cf0 {
public:
    void Other_5e2cf0();
};
class Sd5E2CD0 {
public:
    Sd5E2CD0* D_5E2CD0(int flags);
};
MATCH_FUNC(0x5E2CD0)
Sd5E2CD0* Sd5E2CD0::D_5E2CD0(int flags)
{
    ((Td5e2cf0*)this)->Other_5e2cf0();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

// 0x5E3090 — reset the clocks, turn state and per-player times.
MATCH_FUNC(0x5E3090)
void C_vt62D238::Reset_5E3090()
{
    world_time_10 = 0;
    old_world_time_14 = 0;
    world_time_delta_18 = 0;
    delta_sec_a8 = 0;
    field_1c = 0;
    last_tick_20 = 0;
    resync_28 = 0;
    field_80 = 0;
    turn_player_d0 = 0;
    for (int i = 0; i < 9; i++)
        player_time_d4[i] = 0;
}

MATCH_FUNC(0x5E51F0)
bool C_vt62D238::M_5E51F0()
{
    return true;
}

// ---- support for 0x5E5CF0 (world update) ----
extern "C" __declspec(dllimport) unsigned long __stdcall timeGetTime(void);

// CRT (0x5FCxxx), fixed-arity views so VC6 can merge stack pops.
extern void __cdecl srand_5FCA3B(unsigned seed);
extern int __cdecl rand_5FCA45();
extern int __cdecl sprintf_5FCE14(char* dst, const char* fmt, char* s, unsigned v);
extern int __cdecl sprintf_5FCE14(char* dst, const char* fmt, char* s);
extern void* __cdecl fopen_5FCE01(const char* name, const char* mode);
extern int __cdecl fprintf_5FD58E(void* f, const char* fmt);
extern int __cdecl fprintf_5FD58E(void* f, const char* fmt, int a);
extern int __cdecl fprintf_5FD58E(void* f, const char* fmt, int a, int b, int c);
extern int __cdecl fclose_5FCD00(void* f);

class T5E5CF0Comm {
public:
    int M_424560(unsigned a, unsigned b, unsigned c);
    void M_4241B0();
    int M_424A60(int x, int y, int player);
    int M_424620(unsigned* now, unsigned* old, unsigned* delta);
    void M_4242F0();
    int M_424AF0(int* x, int* y, int* z);

    int field_0;                 // +0x000
    int field_4;                 // +0x004
    char pad_008[0x520];
    int field_528;               // +0x528
    char pad_52c[0x8];
    int field_534;               // +0x534
    char pad_538[0x4];
    int field_53c;               // +0x53C
    char pad_540[0x8];
    int field_548;               // +0x548
};

struct T5E5CF0Game {
    char pad_0000[0x1610];
    T5E5CF0Comm* comm_1610;      // +0x1610
};

struct T5E5CF0Map {
    virtual void slot_000();
    virtual void slot_004();
    virtual void slot_008();
    virtual void slot_00c();
    virtual void slot_010();
    virtual void slot_014();
    virtual void slot_018();
    virtual void slot_01c();
    virtual void slot_020();
    virtual void slot_024();
    virtual void slot_028();
    virtual void Generate_02c(int w, int h, char* info, int seed); // +0x2C (0x5E5B30)

    int field_4;                 // +0x0004
    int width_8;                 // +0x0008
    int height_c;                // +0x000C
    char pad_0010[0x8e8c - 0x10];
    struct TWorldTile** rows_8e8c; // +0x8E8C tile rows (0x1C-byte tiles)
    char pad_8e90[0x8eb4 - 0x8e90];
    short tile_size_8eb4;        // +0x8EB4
};

class T5E5CF0Path {
public:
    int M_426740(unsigned world_time);
    void M_4266B0(unsigned seed);
};

class T5E5CF0Sim {
public:
    void M_43E480(int a, int b, float c, float d);
    void M_43A720();
    void M_43A440();
    void M_43DAD0();

    char pad_0000[0x25c0];
    T5E5CF0Path* path_25c0;      // +0x25C0
};

class T5E5CF0Obj6C { public: void M_4CEDE0(); };
class T5E5CF0Obj70 { public: void M_5248F0(); };
class T5E5CF0Obj80 { public: void M_49A6A0(); };
class T5E5CF0Obj90 { public: void M_45DB50(); };
class T5E5CF0Obj94 { public: void M_437030(); };
class T5E5CF0ObjAC { public: void M_4AF020(); };
class T5E5CF0Obj7DB { public: void M_48B5B0(); };

#include "app/C_vt61CE24.hpp"   // Vector3

class T5E5CF0Player {
public:
    virtual void slot_000();
    virtual void slot_004();
    virtual void slot_008();
    virtual void slot_00c();
    virtual void slot_010();
    virtual void slot_014();
    virtual void slot_018();
    virtual int IsAllied_01c(int other);
    virtual void slot_020();
    virtual void slot_024();
    virtual void slot_028();
    virtual void slot_02c();
    virtual void slot_030();
    virtual void slot_034();
    virtual void slot_038();
    virtual void slot_03c();
    virtual void slot_040();
    virtual void slot_044();
    virtual void slot_048();
    virtual void slot_04c();
    virtual void slot_050();
    virtual void slot_054();
    virtual void slot_058();
    virtual void slot_05c();
    virtual void slot_060();
    virtual void slot_064();
    virtual void slot_068();
    virtual void slot_06c();
    virtual void slot_070();
    virtual void slot_074();
    virtual void slot_078();
    virtual void Update_07c();
    virtual void slot_080();
    virtual void slot_084();
    virtual void slot_088();
    virtual void slot_08c();
    virtual void slot_090();
    virtual void slot_094();
    virtual void slot_098();
    virtual void slot_09c();
    virtual void slot_0a0();
    virtual void slot_0a4();
    virtual void slot_0a8();
    virtual void slot_0ac();
    virtual void slot_0b0();
    virtual void slot_0b4();
    virtual void slot_0b8();
    virtual void slot_0bc();
    virtual void slot_0c0();
    virtual void slot_0c4();
    virtual void slot_0c8();
    virtual void slot_0cc();
    virtual void slot_0d0();
    virtual void slot_0d4();
    virtual void slot_0d8();
    virtual void slot_0dc();
    virtual void slot_0e0();
    virtual void slot_0e4();
    virtual void slot_0e8();
    virtual void slot_0ec();
    virtual void slot_0f0();
    virtual void slot_0f4();
    virtual void slot_0f8();
    virtual void slot_0fc();
    virtual void slot_100();
    virtual void slot_104();
    virtual void slot_108();
    virtual void slot_10c();
    virtual void slot_110();
    virtual void slot_114();
    virtual void slot_118();
    virtual void slot_11c();
    virtual void slot_120();
    virtual void slot_124();
    virtual void WriteStatus_128(void* f, int full);
    virtual void slot_12c();
    virtual void slot_130();
    virtual void EnterTurn_134(int who);
    virtual void LeaveTurn_138(int who);

    void M_4ACA30(int x, int y, int a3);
    void M_4ACB40(char color);   // 0x4ACB40
    void M_4AE920();             // 0x4AE920

    char pad_004[0x38];
    int field_3c;                // +0x3C
    char pad_040[0x40];
    T5E5CF0Obj80* obj_80;        // +0x80
    char pad_084[0xc];
    T5E5CF0Obj90* obj_90;        // +0x90
    T5E5CF0Obj94* obj_94;        // +0x94
    char pad_098[0x4];
    int id_9c;                   // +0x9C
    unsigned char index_a0;      // +0xA0
    char pad_0a1;
    char won_a2;                 // +0xA2
    char pad_0a3[0x9];
    T5E5CF0ObjAC obj_ac;         // +0xAC
    char pad_0ad[0xbb];
    int view_x_168;              // +0x168
    int view_y_16c;              // +0x16C
};

class T5E5CF0Effect {
public:
    virtual ~T5E5CF0Effect();
    virtual Vector3& Pos_004();
    virtual void slot_008();
    virtual void slot_00c();
    virtual void slot_010();
    virtual void slot_014();
    virtual void slot_018();
    virtual void slot_01c();
    virtual void slot_020();
    virtual void slot_024();
    virtual void slot_028();
    virtual void slot_02c();
    virtual void slot_030();
    virtual void slot_034();
    virtual void slot_038();
    virtual void slot_03c();
    virtual void slot_040();
    virtual void slot_044();
    virtual void slot_048();
    virtual void slot_04c();
    virtual void slot_050();
    virtual void slot_054();
    virtual void slot_058();
    virtual void slot_05c();
    virtual void slot_060();
    virtual void slot_064();
    virtual void slot_068();
    virtual void slot_06c();
    virtual void slot_070();
    virtual void slot_074();
    virtual void slot_078();
    virtual void slot_07c();
    virtual void slot_080();
    virtual void slot_084();
    virtual void Tick_088();
    virtual void slot_08c();
    virtual void slot_090();
    virtual void slot_094();
    virtual void slot_098();
    virtual void slot_09c();
    virtual void slot_0a0();
    virtual void slot_0a4();
    virtual int Done_0a8();

    void M_46B080();
    void M_46B230(int id);
    void M_46BCE0(int a1, int a2);

    char pad_004[0xac];
    float field_b0;              // +0xB0
    char pad_0b4[0x8];
    T5E5CF0Effect* next_bc;      // +0xBC
    T5E5CF0Effect* prev_c0;      // +0xC0
    int field_c4;                // +0xC4
    int owner_c8;                // +0xC8
    char pad_0cc[0x4];
    int count_d0;                // +0xD0
    char pad_0d4[0x4];
    int* list_d8;                // +0xD8
    char pad_0dc[0x8];
    int* ids_e4;                 // +0xE4
    int id_count_e8;             // +0xE8
    char pad_0ec[0x8];
    int field_f4;                // +0xF4
};

class T5E5CF0Path1C { public: char* M_464FD0(); };
class T5E5CF0Cfg { public: char pad_00[0x2c]; int tile_div_2c; };


class T5E5CF0Chat { public: void M_4A5CE0(int id, int a2, int a3, int a4, int a5);
                      void M_4A5D40(char* text, int a2, int a3, int a4, int a5); };
#include "ui/C_cluster_49F630.hpp"

#include "sim/C_vt62C1E0.hpp"   // game object g_6645c4
extern int g_664530;
extern int g_64d4b8;
extern int g_664570;
extern int g_7726b4;
extern int g_7726b8;
extern void* g_7726bc;
extern unsigned g_7726c0;
extern T5E5CF0Obj7DB* g_66db7c;

// ---- world loaders / helpers (0x5E3E70..0x5E5CB0) ----
extern void __cdecl rge_read_4BE980(int fd, void* buf, int size);
extern void* __cdecl calloc_5F8FF0(int n, int size);
extern void __cdecl free_5F90B0(void* p);
typedef void (__cdecl* TWorldLogFn)(int log, const char* fmt, int v);
extern void __cdecl sub_4378C0(int a1, ...);
extern int g_669558;

class TWorldColor;
class TWorldSound {
public:
    TWorldSound(int fd, int a2);              // 0x51FB60
    void Play_51FEB0(unsigned now);           // 0x51FEB0
    void Init_5200A0();                       // 0x5200A0
    char pad_00[0x10];                        // sizeof == 0x10
};
class TWorldSprite {
public:
    TWorldSprite(int fd, TWorldSound** sounds, TWorldColor** colors); // 0x525080
    void Link_525610(TWorldSprite** sprites); // 0x525610
    void Tick_526810(unsigned now);           // 0x526810
    char pad_00[0x78];                        // sizeof == 0x78
};
class TWorldColor {
public:
    TWorldColor(int fd);                      // 0x423260
    char pad_00[0x38];                        // sizeof == 0x38
};

// 0x5E3E70 — slot +0x34: reads the entry count (+0x50), allocates the
// +0x54 table and loads each entry through slot +0x30 with its flag byte.
MATCH_FUNC(0x5E3E70)
char C_vt62D238::LoadEntries_5E3E70(int fd)
{
    rge_read_4BE980(fd, &entry_count_50, 2);
    if (entry_count_50 > 0)
    {
        entries_54 = (TWorldEntry**)calloc_5F8FF0(entry_count_50, 4);
        for (short i = 0; i < entry_count_50; i++)
        {
            char flag;
            rge_read_4BE980(fd, &flag, 1);
            LoadEntry_030(fd, i, flag);
        }
    }
    return 1;
}

// 0x5E3EE0 — reads a rows x cols table pair (+0x60 dwords, +0x64 16-byte
// records); a row is present when its stored pointer is non-zero.
MATCH_FUNC(0x5E3EE0)
void C_vt62D238::Load_5E3EE0(int fd)
{
    rge_read_4BE980(fd, &tbl_rows_5c, 2);
    rge_read_4BE980(fd, &tbl_cols_5e, 2);
    if (tbl_rows_5c > 0 && tbl_cols_5e > 0)
    {
        tbl_60 = (int**)calloc_5F8FF0(tbl_rows_5c, 4);
        tbl_64 = (int**)calloc_5F8FF0(tbl_rows_5c, 4);
        rge_read_4BE980(fd, tbl_60, tbl_rows_5c * 4);
        rge_read_4BE980(fd, tbl_64, tbl_rows_5c * 4);
        for (int i = 0; i < tbl_rows_5c; i++)
        {
            if (tbl_60[i])
            {
                tbl_60[i] = (int*)calloc_5F8FF0(tbl_cols_5e, 4);
                tbl_64[i] = (int*)calloc_5F8FF0(tbl_cols_5e, 16);
                rge_read_4BE980(fd, tbl_60[i], tbl_cols_5e * 4);
                rge_read_4BE980(fd, tbl_64[i], tbl_cols_5e * 16);
            }
        }
    }
}

// 0x5E3FD0 — reads the color count (+0x78) and builds each color (0x423260).
MATCH_FUNC(0x5E3FD0)
void C_vt62D238::LoadColors_5E3FD0(int fd)
{
    rge_read_4BE980(fd, &color_count_78, 2);
    if (color_count_78 > 0)
    {
        colors_7c = (TWorldColor**)calloc_5F8FF0(color_count_78, 4);
        for (int i = 0; i < color_count_78; i++)
            colors_7c[i] = new TWorldColor(fd);
    }
}

// 0x5E4070 — reads the sound count (+0x38) and builds each sound (0x51FB60).
MATCH_FUNC(0x5E4070)
void C_vt62D238::LoadSounds_5E4070(int fd, int a2)
{
    rge_read_4BE980(fd, &sound_count_38, 2);
    sounds_3c = (TWorldSound**)calloc_5F8FF0(sound_count_38, 4);
    for (int i = 0; i < sound_count_38; i++)
        sounds_3c[i] = new TWorldSound(fd, field_a4);
}

// 0x5E4110 — reads the sprite count (+0x40) and the presence table, builds
// each present sprite (0x525080), then links them (0x525610).
MATCH_FUNC(0x5E4110)
void C_vt62D238::LoadSprites_5E4110(int fd)
{
    int i;
    rge_read_4BE980(fd, &sprite_count_40, 2);
    sprites_44 = (TWorldSprite**)calloc_5F8FF0(sprite_count_40, 4);
    rge_read_4BE980(fd, sprites_44, sprite_count_40 * 4);
    for (i = 0; i < sprite_count_40; i++)
    {
        if (sprites_44[i])
            sprites_44[i] = new TWorldSprite(fd, sounds_3c, colors_7c);
    }
    for (i = 0; i < sprite_count_40; i++)
    {
        if (sprites_44[i])
            sprites_44[i]->Link_525610(sprites_44);
    }
}

// 0x5E45E0 — slot +0xC8: initialise every sound.
MATCH_FUNC(0x5E45E0)
void C_vt62D238::SoundsInit_5E45E0()
{
    for (int i = 0; i < sound_count_38; i++)
        sounds_3c[i]->Init_5200A0();
}

// 0x5E4630 — call 0x4AE920 on every present player.
MATCH_FUNC(0x5E4630)
void C_vt62D238::PlayersInit_5E4630()
{
    for (int i = 0; i < player_count_48; i++)
    {
        if (players_4c[i])
            players_4c[i]->M_4AE920();
    }
}

struct TWorldScen {
    char pad_000[0x25c];
    short player_color_25c[28];               // +0x25C, player i uses [i-1]
    short color_count_294;                    // +0x294
};

// 0x5E52C0 — slot +0xBC: give players 1..n their scenario colors (first
// come first served, at most +0x294 of them), the rest the lowest free
// color; player 0 (gaia) gets color 6. (Declaration order next/limit/n
// fixes the prologue schedule.)
MATCH_FUNC(0x5E52C0)
void C_vt62D238::AssignColors_5E52C0(TWorldScen* scen)
{
    int next = -1;
    int limit = scen->color_count_294;
    int n = player_count_48 + 1;
    if (limit > n)
        limit = n;
    char* used = (char*)calloc_5F8FF0(color_count_78, 1);
    char* done = (char*)calloc_5F8FF0(player_count_48, 1);
    int i;
    for (i = 1; i < player_count_48; i++)
    {
        if (i - 1 < limit && scen->player_color_25c[i - 1] >= 0
            && used[scen->player_color_25c[i - 1]] == 0)
        {
            players_4c[i]->M_4ACB40((char)scen->player_color_25c[i - 1]);
            used[scen->player_color_25c[i - 1]] = 1;
            done[i] = 1;
        }
    }
    for (i = 1; i < player_count_48; i++)
    {
        if (done[i] == 0)
        {
            do
                next++;
            while (used[next] == 1);
            players_4c[i]->M_4ACB40((char)next);
            used[next] = 1;
        }
    }
    free_5F90B0(used);
    free_5F90B0(done);
    players_4c[0]->M_4ACB40(6);
}

// 0x5E5B30 — slot +0x6C: world init after load — assign colors (slot +0xBC),
// slot +0x10C, map generation (+0x34 slot +0x2C), three player-update passes
// with the current player cleared, logging the RNG state between steps.
MATCH_FUNC(0x5E5B30)
char C_vt62D238::Init_5E5B30(TWorldScen* scen)
{
    g_7726b8 = 0;
    slot_0bc(scen);
    slot_10c(this);
    random_seed_90 = rand_5FCA45();
    ((TWorldLogFn)sub_4378C0)(g_669558, "  World: before_map_gen (rand=%d)", random_seed_90);
    map_34->Generate_02c(map_34->width_8, map_34->height_c, (char*)scen + 0x2a9, -1);
    MapNotify_5EA740();
    random_seed_90 = rand_5FCA45();
    ((TWorldLogFn)sub_4378C0)(g_669558, "  World: after_map_gen (rand=%d)", random_seed_90);
    random_seed_90 = rand_5FCA45();
    ((TWorldLogFn)sub_4378C0)(g_669558, "  World: after_player_random_start (rand=%d)", random_seed_90);
    short saved = curr_player_94;
    curr_player_94 = -1;
    for (int pass = 3; pass != 0; pass--)
    {
        g_7726b8++;
        for (short i = 0; i < player_count_48; i++)
        {
            if (players_4c[i])
            {
                players_4c[i]->Update_07c();
                players_4c[i]->obj_ac.M_4AF020();
            }
        }
    }
    curr_player_94 = saved;
    random_seed_90 = rand_5FCA45();
    ((TWorldLogFn)sub_4378C0)(g_669558, "  World: after_player_update (rand=%d)", random_seed_90);
    return 1;
}

// 0x5E5C70 — tick one sound per call, round robin over +0x38 (+0x2C cursor).
MATCH_FUNC(0x5E5C70)
void C_vt62D238::SyncA_5E5C70(unsigned now)
{
    if (sound_cycle_2c >= sound_count_38)
        sound_cycle_2c = 0;
    sounds_3c[sound_cycle_2c]->Play_51FEB0(now);
    sound_cycle_2c++;
}

// 0x5E5CB0 — tick one sprite per call, round robin over +0x40 (+0x30 cursor).
MATCH_FUNC(0x5E5CB0)
void C_vt62D238::SyncB_5E5CB0(unsigned now)
{
    if (sprite_cycle_30 >= sprite_count_40)
        sprite_cycle_30 = 0;
    if (sprites_44[sprite_cycle_30])
        sprites_44[sprite_cycle_30]->Tick_526810(now);
    sprite_cycle_30++;
}

// 0x5E5CF0 — world update (vtable slot +0xD0). Scales +0x114 by the game
// speed, polls the +0x68->+0x25C0 turn source (0x426740, stats slot 0x0E),
// advances world time by the real/turn elapsed ms, runs the comm handler
// (+0x0C->+0x1610) sync/turn protocol (chat errors 0x2333/0x2334/0x2335/0x2336,
// return 4 on a dropped game), then, when time moved, updates every player
// (alliance turn enter/leave slots +0x134/+0x138, the +0x1D8 effect list,
// player slot +0x7C), reseeds the RNG, writes the AILog status file and
// counts down the +0x188 timeout. Returns the +0x29 game state.
// Matching notes: the three chat-text buffers are sibling block-scoped
// arrays sharing one slot (VC6 then cross-jumps only from `push ecx`), and
// the comm pointer is taken into a local before 0x424A60 / 0x424AF0.
MATCH_FUNC(0x5E5CF0)
char C_vt62D238::Update_5E5CF0()
{
    char forced = 0;
    unsigned delta;
    unsigned saved_time;
    unsigned elapsed;
    unsigned real_elapsed;
    unsigned now;
    int res;
    int turn;
    int i;
    int j;
    int flags[9];

    saved_time = world_time_10;
    scaled_ms_118 = (int)(base_ms_114 * game_speed_24);
    unsigned t0 = timeGetTime();
    turn = sim_68->path_25c0->M_426740(world_time_10);
    g_6645c4->Add_41C800(0xe, timeGetTime() - t0);
    if (turn == 0 && g_664530 == 0)
    {
        world_time_delta_18 = 0;
        return game_state_29;
    }
    g_7726b4 = 0;
    now = timeGetTime();
    if (g_664530 != 0)
        turn = g_64d4b8;
    SyncA_5E5C70(now);
    SyncB_5E5CB0(now);
    if (last_tick_20 == 0)
        real_elapsed = 0;
    else
        real_elapsed = now - last_tick_20;
    if (turn == -1)
    {
        if (last_tick_20 == 0)
        {
            forced = 1;
            elapsed = 0;
        }
        else
        {
            elapsed = now - last_tick_20;
            if (elapsed > 100)
                elapsed = 100;
            else if (elapsed < 50 && game_0c->comm_1610->field_4 <= 0)
                return game_state_29;
        }
    }
    else
        elapsed = turn;
    last_tick_20 = now;
    old_world_time_14 = world_time_10;
    if (resync_28)
    {
        if (turn != -1)
            world_time_10 = (int)(elapsed * game_speed_24) + old_world_time_14;
        resync_28 = 0;
    }
    else
        world_time_10 = (int)(elapsed * game_speed_24) + old_world_time_14;

    delta = 0;
    if (game_0c->comm_1610->field_0 > 0)
    {
        if (game_0c->comm_1610->field_548 != 0)
            res = game_0c->comm_1610->M_424560(world_time_10, old_world_time_14, 0);
        else
        {
            delta = world_time_10 - old_world_time_14;
            res = game_0c->comm_1610->M_424560(delta, delta, delta);
        }
        if (res != 1)
        {
            T5E5CF0Chat* chat = (T5E5CF0Chat*)g_66EA48.Get_49F620();
            if (chat)
                chat->M_4A5CE0(0x2333, 0, 0x1c2, 0x64, 1);
            game_0c->comm_1610->M_4241B0();
        }
        T5E5CF0Comm* comm = game_0c->comm_1610;
        i = curr_player_94;
        if (comm->M_424A60(players_4c[i]->view_x_168, players_4c[i]->view_y_16c, i) != 1)
        {
            T5E5CF0Chat* chat = (T5E5CF0Chat*)g_66EA48.Get_49F620();
            if (chat)
                chat->M_4A5CE0(0x2333, 0, 0x1c2, 0x64, 1);
            game_0c->comm_1610->M_4241B0();
        }
    }

    if (game_0c->comm_1610->field_4 > 0)
    {
        unsigned base = saved_time;
        world_time_10 = base;
        if (wait_start_1e8 != 0)
        {
            if ((timeGetTime() - wait_start_1e8) * game_speed_24 < wait_ms_1ec)
                return game_state_29;
        }
        if (stop_time_1f0 > 0 && world_time_10 >= stop_time_1f0)
        {
            stop_time_1f0 = 0;
            g_6645c4->M_41F710();
            return game_state_29;
        }
        if (game_0c->comm_1610->field_548 != 0)
            res = game_0c->comm_1610->M_424620(&world_time_10, &old_world_time_14, &delta);
        else
        {
            res = game_0c->comm_1610->M_424620(&delta, &delta, &delta);
            old_world_time_14 = base;
            world_time_10 = delta + base;
        }
        wait_start_1e8 = timeGetTime();
        if (game_0c->comm_1610->field_53c == 0)
            wait_ms_1ec = delta * 2;
        else if (game_0c->comm_1610->field_53c == 1)
            wait_ms_1ec = delta;
        if (wait_ms_1ec > 1000)
            wait_ms_1ec = 1000;
        if (game_0c->comm_1610->field_53c == 2 || res != 1)
            wait_start_1e8 = 0;
        if (res != 1)
        {
            if (res == 3)
            {
                g_6645c4->M_41F710();
                T5E5CF0Chat* chat = (T5E5CF0Chat*)g_66EA48.Get_49F620();
                if (chat)
                {
                    char text[500];
                    sprintf_5FCE14(text, "%s - worldtime: %ld", g_6645c4->slot08_41C900(0x2335), world_time_10);
                    chat->M_4A5D40(text, 0, 0x1c2, 0x64, 1);
                }
                game_0c->comm_1610->M_4242F0();
                return 4;
            }
            if (res == 2)
            {
                g_6645c4->M_41F710();
                T5E5CF0Chat* chat = (T5E5CF0Chat*)g_66EA48.Get_49F620();
                if (chat)
                {
                    char text[500];
                    sprintf_5FCE14(text, "%s - worldtime: %ld", g_6645c4->slot08_41C900(0x2336), world_time_10);
                    chat->M_4A5D40(text, 0, 0x1c2, 0x64, 1);
                }
                game_0c->comm_1610->M_4242F0();
                return 4;
            }
            if (res == 0)
            {
                game_0c->comm_1610->M_4242F0();
                return 4;
            }
            if (res != 4)
            {
                g_6645c4->M_41F710();
                T5E5CF0Chat* chat = (T5E5CF0Chat*)g_66EA48.Get_49F620();
                if (chat)
                    chat->M_4A5CE0(0x2334, 0, 0x1c2, 0x64, 1);
                game_0c->comm_1610->M_4242F0();
                return 4;
            }
        }
        int x, y, z;
        sim_68->M_43E480(-1, -1, -1.0f, -1.0f);
        T5E5CF0Comm* comm_t = game_0c->comm_1610;
        res = comm_t->M_424AF0(&y, &x, &z);
        if (res != 1)
        {
            if (res == 2)
            {
                g_6645c4->M_41F710();
                T5E5CF0Chat* chat = (T5E5CF0Chat*)g_66EA48.Get_49F620();
                if (chat)
                {
                    char text[500];
                    sprintf_5FCE14(text, "%s - worldtime: %ld", g_6645c4->slot08_41C900(0x2336), world_time_10);
                    chat->M_4A5D40(text, 0, 0x1c2, 0x64, 1);
                }
                game_0c->comm_1610->M_4242F0();
                return 4;
            }
            if (res == 0)
            {
                game_0c->comm_1610->M_4242F0();
                return 4;
            }
        }
        else
        {
            T5E5CF0Comm* comm = game_0c->comm_1610;
            if (comm->field_528 != 0 && comm->field_534 == curr_player_94)
                players_4c[curr_player_94]->M_4ACA30(y, x, 1);
        }
    }

    world_time_delta_18 = world_time_10 - old_world_time_14;
    srand_5FCA3B(random_seed_90);
    obj_70->M_5248F0();
    if (world_time_delta_18 > 0 || forced)
    {
        T5E5CF0Player** cur = &players_4c[curr_player_94];
        view_x_98 = (*cur)->view_x_168;
        view_y_9c = (*cur)->view_y_16c;
        tile_scale_a0 = (float)map_34->tile_size_8eb4 * 2000.0f / ((T5E5CF0Cfg*)g_6645c4->field_68)->tile_div_2c;
        delta_sec_a8 = world_time_delta_18 * 0.001f;
        sim_68->M_43A720();
        obj_6c->M_4CEDE0();
        g_7726b8++;
        UpdateViews_5EAF70();
        for (j = 0; j < 9; j++)
            flags[j] = 0;
        for (i = 0; i < player_count_48; i++)
        {
            if (players_4c[i] == 0)
                continue;
            player_time_d4[i] += world_time_delta_18;
            sim_68->M_43A440();
            if (i != 0)
            {
                for (j = 1; j < player_count_48; j++)
                {
                    if (flags[j] == 0)
                    {
                        if (j == i || (players_4c[i]->IsAllied_01c(j) && players_4c[j]->IsAllied_01c(i)))
                        {
                            players_4c[j]->EnterTurn_134(i);
                            flags[j] = 1;
                        }
                    }
                }
            }
            T5E5CF0Effect* e = effects_1d8->next_bc;
            while (e != effects_1d8)
            {
                T5E5CF0Effect* next = e->next_bc;
                if (e->owner_c8 == i)
                {
                    if (e->Done_0a8() == 0)
                    {
                        effect_count_1dc--;
                        e->next_bc->prev_c0 = e->prev_c0;
                        e->prev_c0->next_bc = e->next_bc;
                        delete e;
                    }
                    else
                        e->Tick_088();
                }
                e = next;
            }
            players_4c[i]->Update_07c();
            if (i != 0)
            {
                for (j = 1; j < player_count_48; j++)
                {
                    if (flags[j])
                    {
                        if (i == player_count_48 - 1 || !players_4c[i + 1]->IsAllied_01c(j)
                            || !players_4c[j]->IsAllied_01c(i + 1))
                        {
                            players_4c[j]->LeaveTurn_138(i);
                            flags[j] = 0;
                        }
                    }
                }
            }
            sim_68->M_43DAD0();
            players_4c[i]->obj_ac.M_4AF020();
        }
        for (i = 0; i < player_count_48; i++)
            if (players_4c[i])
                players_4c[i]->obj_94->M_437030();
        if (g_66db7c)
            g_66db7c->M_48B5B0();
        int seed = rand_5FCA45();
        for (i = 0; i < player_count_48; i++)
            if (players_4c[i])
                players_4c[i]->obj_80->M_49A6A0();
        for (i = 0; i < player_count_48; i++)
            if (players_4c[i])
                players_4c[i]->obj_90->M_45DB50();
        srand_5FCA3B(seed);
        player_time_d4[turn_player_d0] = 0;
        turn_player_d0++;
        if (turn_player_d0 >= player_count_48)
            turn_player_d0 = 0;
        PostUpdate_0dc();
    }
    random_seed_90 = rand_5FCA45();
    sim_68->path_25c0->M_4266B0(random_seed_90);

    if (g_664570 == 1)
    {
        if (game_state_29 != 1 && (world_time_10 - g_7726c0 > 30000 || g_7726c0 == 0))
        {
            void* f = g_7726bc;
            if (f == 0)
            {
                char path[500];
                sprintf_5FCE14(path, "AILog\\%s.log", ((T5E5CF0Path1C*)g_6645c4->field_1C)->M_464FD0());
                f = fopen_5FCE01(path, "a");
                g_7726bc = f;
                if (f == 0)
                    return game_state_29;
            }
            int secs = world_time_10 / 1000;
            int mins = 0;
            int hours = 0;
            if (secs > 59)
            {
                mins = secs / 60;
                secs -= mins * 60;
                if (mins > 59)
                {
                    hours = mins / 60;
                    mins -= hours * 60;
                }
            }
            if (g_7726c0 == 0)
                WriteStatus_0b0(f, 1);
            else
                fprintf_5FD58E(f, "\nStatus Log at GameTime %02ld:%02ld:%02ld:\n", hours, mins, secs);
            for (j = 1; j < player_count_48; j++)
            {
                if (players_4c[j])
                {
                    if (g_7726c0 == 0)
                        players_4c[j]->WriteStatus_128(g_7726bc, 1);
                    else
                        players_4c[j]->WriteStatus_128(g_7726bc, 0);
                }
            }
            g_7726c0 = world_time_10 + 1;
        }
    }
    if (game_state_29 == 1 && g_664570 == 1 && g_7726bc)
    {
        fprintf_5FD58E(g_7726bc, "GAME OVER!\n");
        for (j = 1; j < player_count_48; j++)
        {
            if (players_4c[j])
            {
                if (players_4c[j]->won_a2 == 1)
                    fprintf_5FD58E(g_7726bc, "  Player #%d Won.\n", j);
                else
                    fprintf_5FD58E(g_7726bc, "  Player #%d Lost.\n", j);
            }
        }
        fclose_5FCD00(g_7726bc);
        g_7726bc = 0;
    }
    if (g_6645c4->Get9A9_4217B0() && g_6645c4->field_B4C)
    {
        timeout_188 -= real_elapsed;
        if (timeout_188 <= 0)
            Timeout_0d4();
    }
    return game_state_29;
}

// 0x5EA1F0 — pick the player whose byte +0xA0 equals id: the first one when
// +0x11C is -1, else the next one after +0x11C (wrapping).
MATCH_FUNC(0x5EA1F0)
void C_vt62D238::NextPlayer_5EA1F0(int id)
{
    int cur = field_11c;
    if (cur == -1) {
        for (int i = 0; i < player_count_48; i++) {
            if (players_4c[i]->index_a0 == id) {
                field_11c = i;
                return;
            }
        }
        return;
    }
    int n = player_count_48;
    int i = field_11c;
    int k = 0;
    while (i < n && k < n) {
        if (players_4c[i]->index_a0 == id && i != field_11c) {
            field_11c = i;
            return;
        }
        i = (i + 1) % n;
        k++;
    }
}

struct TWorldTileMaster { char pad_00[0x16]; short id_16; };
struct TWorldTileObj {
    int field_0;
    int id_4;                                 // +0x04
    TWorldTileMaster* master_8;               // +0x08
    T5E5CF0Player* owner_c;                   // +0x0C
};
struct TWorldTile {                           // 0x1C bytes
    char pad_00[0xd];
    unsigned char count_d;                    // +0x0D
    char pad_0e[6];
    TWorldTileObj** objs_14;                  // +0x14
    char pad_18[4];
};

// 0x5EA2C0 — id of the first object of master type `type` on tile (x, y),
// filtered by owner (flag: only `player`'s / only others'); *count gets the
// tile's object count. -1 when none.
MATCH_FUNC(0x5EA2C0)
int C_vt62D238::FindObj_5EA2C0(int player, int type, int x, int y, int* count, int flag)
{
    if (x >= 0 && y >= 0 && x < map_34->width_8 && y < map_34->height_c) {
        TWorldTile* t = &map_34->rows_8e8c[y][x];
        *count = t->count_d;
        int n = t->count_d;
        for (int i = 0; i < n; i++) {
            TWorldTileObj* o = t->objs_14[i];
            if (o == 0)
                return -1;
            if (player != -1) {
                if (o->owner_c->id_9c != player && flag == 0)
                    continue;
                if (o->owner_c->id_9c == player && flag != 0)
                    continue;
            }
            if (o->master_8->id_16 == type)
                return o->id_4;
        }
        return -1;
    }
    *count = 0;
    return -1;
}

// 0x5EA6E0 — slot +0x118: clear an id slot; negative ids index +0xB8
// (count +0xC0), others +0xAC (count +0xB4). Returns 1 when in range.
MATCH_FUNC(0x5EA6E0)
int C_vt62D238::ClearId_5EA6E0(int id)
{
    int neg;
    if (id < 0 && (neg = -id) < neg_id_count_c0)
    {
        neg_ids_b8[neg] = 0;
        return 1;
    }
    if (id > -1 && id < id_count_b4)
    {
        ids_ac[id] = 0;
        return 1;
    }
    return 0;
}

class T5EA740Mgr {
public:
    void M_4A8320(int w, int h, T5E5CF0Map* map, C_vt62D238* world); // 0x4A8320
};
extern T5EA740Mgr g_66FA50;

// 0x5EA740 — tell the 0x66FA50 manager about the map size.
MATCH_FUNC(0x5EA740)
int C_vt62D238::MapNotify_5EA740()
{
    T5E5CF0Map* map = map_34;
    if (map == 0)
        return 0;
    g_66FA50.M_4A8320(map->width_8, map->height_c, map, this);
    return 1;
}

class TWorldList {
public:
    void Remove_499DD0(int v, int a2);        // 0x499DD0
    int field_0;
    int* head_4;                              // +0x04, node value at +0
};

// 0x5EA880 — pop the head value of list 10/20/25/30/40/50/60 (+0xF8..+0x110);
// cases in body-address order (25 last).
MATCH_FUNC(0x5EA880)
int C_vt62D238::PopList_5EA880(int which)
{
    int v = 0;
    TWorldList* l;
    switch ((unsigned char)which)
    {
    case 10:
        l = lists_f8[0];
        if (l->head_4) { v = *l->head_4; l->Remove_499DD0(v, 0); }
        break;
    case 20:
        l = lists_f8[1];
        if (l->head_4) { v = *l->head_4; l->Remove_499DD0(v, 0); }
        break;
    case 30:
        l = lists_f8[2];
        if (l->head_4) { v = *l->head_4; l->Remove_499DD0(v, 0); }
        break;
    case 40:
        l = lists_f8[3];
        if (l->head_4) { v = *l->head_4; l->Remove_499DD0(v, 0); }
        break;
    case 50:
        l = lists_f8[4];
        if (l->head_4) { v = *l->head_4; l->Remove_499DD0(v, 0); }
        break;
    case 60:
        l = lists_f8[5];
        if (l->head_4) { v = *l->head_4; l->Remove_499DD0(v, 0); }
        break;
    case 25:
        l = lists_f8[6];
        if (l->head_4) { v = *l->head_4; l->Remove_499DD0(v, 0); }
        break;
    }
    return v;
}

class TWorldPath {
public:
    TWorldPath(int id);                       // 0x4A6E60
    ~TWorldPath();                            // 0x4A6ED0
    TWorldPath* next_00;                      // +0x00
    TWorldPath* prev_04;                      // +0x04
    char pad_08[0x14];
    unsigned time_1c;                         // +0x1C
    char pad_20[0x14];
};

// 0x5EACE0 — append a new path (id +0x1D4) to the ring at +0x19C.
MATCH_FUNC(0x5EACE0)
TWorldPath* C_vt62D238::AddPath_5EACE0()
{
    TWorldPath* p = new TWorldPath(next_path_id_1d4);
    if (p == 0)
        return 0;
    p->next_00 = (TWorldPath*)&path_head_19c;
    p->prev_04 = path_tail_1a0;
    path_tail_1a0->next_00 = p;
    path_tail_1a0 = p;
    path_count_1d0++;
    next_path_id_1d4++;
    p->time_1c = world_time_10;
    return p;
}

MATCH_FUNC(0x5EAD90)
int C_vt62D238::RemovePath_5EAD90(TWorldPath* p)
{
    if (p == 0)
        return 0;
    path_count_1d0--;
    p->next_00->prev_04 = p->prev_04;
    p->prev_04->next_00 = p->next_00;
    delete p;
    return 1;
}

MATCH_FUNC(0x5EADE0)
void C_vt62D238::ClearPaths_5EADE0()
{
    TWorldPath* head = (TWorldPath*)&path_head_19c;
    TWorldPath* p = path_head_19c;
    while (p != head) {
        TWorldPath* next = p->next_00;
        delete p;
        p = next;
    }
    path_head_19c = head;
    path_tail_1a0 = head;
    path_count_1d0 = 0;
    next_path_id_1d4 = 1;
}

MATCH_FUNC(0x5EAF10)
void C_vt62D238::ClearEffects_5EAF10()
{
    T5E5CF0Effect* e = effects_1d8->next_bc;
    while (e != effects_1d8) {
        T5E5CF0Effect* next = e->next_bc;
        delete e;
        e = next;
    }
    effects_1d8->next_bc = effects_1d8;
    effects_1d8->prev_c0 = effects_1d8;
    effect_count_1dc = 0;
    field_1e0 = 1;
}

extern float g_651144;
extern float g_61cda0;

// 0x5EAF70 — merge nearby effect groups: for each live group, every linked id
// whose group is close enough (same-height test for +0x3C players, XZ distance
// < 0x61CDA0) is absorbed (0x46BCE0 per member, then 0x46B080); dead links drop
// via 0x46B230.
// WIP: one diff left: the original squares d.z with `fld [d.z]; fld st(0); fmulp`,
// ours `fld [d.z]; fmul [d.z]` (tried pow, sq() inline, temps, double casts,
// d at function scope, copy-init, operand orders).
WIP_FUNC(0x5EAF70)
void C_vt62D238::UpdateViews_5EAF70()
{
    for (T5E5CF0Effect* e = effects_1d8->next_bc; e != effects_1d8; e = e->next_bc) {
        if (e->field_f4 == 0 && e->count_d0 > 0) {
            int* ids = e->ids_e4;
            for (int k = 0; k < e->id_count_e8; k++) {
                if (ids[k] != -1 && ids[k] != e->field_c4) {
                    T5E5CF0Effect* o = FindEffect_5EB0F0(ids[k]);
                    if (o != 0 && o->field_f4 != 1) {
                        if (players_4c[e->owner_c8]->field_3c != 1
                            || (float)fabs(e->field_b0 - o->field_b0) <= g_651144) {
                            Vector3 d;
                            d = e->Pos_004() - o->Pos_004();
                            if ((float)sqrt(d.x * d.x + d.z * d.z) < g_61cda0) {
                                while (o->count_d0 > 0)
                                    e->M_46BCE0(o->list_d8[0], -1);
                                e->M_46B080();
                            }
                        }
                    } else
                        e->M_46B230(ids[k]);
                }
            }
        }
    }
}

MATCH_FUNC(0x5EB0F0)
T5E5CF0Effect* C_vt62D238::FindEffect_5EB0F0(int id)
{
    if (id != -1) {
        for (T5E5CF0Effect* e = effects_1d8->next_bc; e != effects_1d8; e = e->next_bc)
            if (e->field_c4 == id)
                return e;
    }
    return 0;
}
