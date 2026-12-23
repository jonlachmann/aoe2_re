// Test of the native sound path: the game's sound code (sim/tsound_driver.cpp) over
// Source/platform/audio.cpp. It plays an effect from the archives and a WAV stream with SDL's
// dummy driver while AOE_WAV=FILE records the mix, then looks for the source samples in the
// recording. The mix has twice the sources' rate, so every other frame must be a source sample.
// Usage: AOE_WAV=FILE sound_test GAME_DIR. Without game data only the
// parts that need none run.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <string>
#include <vector>
#include "sim/C_cluster_5200F0.hpp"
#include "sim/C_cluster_520720.hpp"
#include "sim/C_cluster_520CE0.hpp"
#include "ui/S498DC0.hpp"

int sub_4BE0F0(char* name, char* ftype, char* dir, int use_file);
extern "C" bool SDL_SetHintWithPriority(const char* name, const char* value, int priority);
long sub_4BE490(int type, int id, int* owned, int* size);

typedef std::vector<short> Pcm;
static int checks, bad;
#define T(c) (checks++, (c) ? 0 : (bad++, printf("FAIL %s:%d %s\n", __FILE__, __LINE__, #c)))

static unsigned U32(const unsigned char* p) { return p[0] | p[1] << 8 | p[2] << 16 | (unsigned)p[3] << 24; }

// the data chunk of a 16-bit WAV
static Pcm Samples(const unsigned char* p, size_t n)
{
    Pcm out;
    for (size_t i = 12; i + 8 <= n; i += 8 + U32(p + i + 4))
        if (!memcmp(p + i, "data", 4)) {
            size_t bytes = U32(p + i + 4);
            if (bytes > n - i - 8)
                bytes = n - i - 8;
            out.resize(bytes / 2);
            memcpy(&out[0], p + i + 8, out.size() * 2);
            break;
        }
    return out;
}
static Pcm ReadWav(const std::string& path)
{
    std::vector<unsigned char> b;
    if (FILE* f = fopen(path.c_str(), "rb")) {
        fseek(f, 0, SEEK_END);
        b.resize(ftell(f));
        rewind(f);
        b.resize(fread(&b[0], 1, b.size(), f));
        fclose(f);
    }
    return b.empty() ? Pcm() : Samples(&b[0], b.size());
}

// Where in the recording (stereo) the source (mono) starts, or -1; *same: how many of its samples are there.
static long Locate(const Pcm& rec, const Pcm& src, size_t* same)
{
    size_t probe = 0;
    while (probe < src.size() && abs(src[probe]) < 300)
        probe++;
    long frames = rec.size() / 2, best = -1;
    *same = 0;
    for (long at = 0; at + 2 * (long)probe + 64 < frames; at++) {
        size_t n = 0;
        for (size_t i = 0; i < 32 && probe + i < src.size(); i++)
            n += abs(rec[2 * (at + 2 * (probe + i))] - src[probe + i]) <= 1;
        if (n < 32)
            continue;
        n = 0;
        for (size_t i = 0; i < src.size() && at + 2 * (long)i < frames; i++)
            n += abs(rec[2 * (at + 2 * i)] - src[i]) <= 1 && abs(rec[2 * (at + 2 * i) + 1] - src[i]) <= 1;
        if (n > *same) {
            *same = n;
            best = at;
        }
    }
    return best;
}
static double Rms(const Pcm& p)
{
    double s = 0;
    for (size_t i = 0; i < p.size(); i++)
        s += (double)p[i] * p[i];
    return p.empty() ? 0 : __builtin_sqrt(s / p.size());
}
static void Report(const char* what, const Pcm& rec, const Pcm& src, const char* rate)
{
    size_t same;
    long at = Locate(rec, src, &same);
    printf("%s: %lu samples (%s), rms %.0f, found at %.2f s, %lu identical\n", what, (unsigned long)src.size(), rate,
           Rms(src), at / 44100.0, (unsigned long)same);
    T(at >= 0);
    T(Rms(src) > 20);
    T(same == src.size());
}

int main(int argc, char** argv)
{
    const char* wav = getenv("AOE_WAV");
    bool data = argc > 1 && chdir(argv[1]) == 0;
    TSoundMixer* m = (TSoundMixer*)calloc(1, sizeof(TSoundMixer));

    // no device: the original's answer to a failed DirectSoundCreate
    const int OVERRIDE = 2;
    SDL_SetHintWithPriority("SDL_AUDIO_DRIVER", "none", OVERRIDE);
    m->M_5200F0(1, (PTRINT)"sound\\");
    T(!m->Get_520400() && m->dsound_0c == 0);
    C_cluster_520720 silent;
    silent.M_520720((PTRINT)m, 0, 0xc47c);
    silent.Play_520A80(1);
    T(!silent.IsPlaying_520C40());
    silent.Dtor_520740();
    m->Dtor_520120();

    SDL_SetHintWithPriority("SDL_AUDIO_DRIVER", "dummy", OVERRIDE);
    m->M_5200F0(1, (PTRINT)"sound\\");
    T(m->Get_520400());
    T(m->field_124 == 1 && m->field_1C == 0);   // the mixer's volume, at its maximum
    m->M_520410(-5000, 1);
    T(m->value_298 == 0xffff / 2);
    m->M_520410(0, 1);

    TSound_Driver* d = (TSound_Driver*)calloc(1, sizeof(TSound_Driver));
    d->Init_520CC0(0, 1);
    d->CopyName_520DD0((char*)"sound\\");
    d->SetInt_520F50(m->dsound_0c);
    for (int i = 0; i < 400; i++)   // every mp3 is refused, and nothing is left open
        if (d->LoadEx_521090((PTRINT)"scenario\\b1a.mp3", 0, 0, 6) != -1)
            T(!"mp3 opened");
    if (!data || access("Data/sounds.drs", R_OK) != 0) {
        printf("sound test: no game data, the playing parts are skipped\n");
        printf("sound test: %d checks, %d failed\n", checks, bad);
        return bad != 0;
    }

    // an effect: button1.wav from the archives
    sub_4BE0F0((char*)"sounds.drs", (char*)"tribe", (char*)"data\\", 1);
    sub_4BE0F0((char*)"interfac.drs", (char*)"tribe", (char*)"data\\", 0);
    int owned = 0, size = 0;
    long res = sub_4BE490(0x77617620, 0xc47c, &owned, &size);
    T(res != 0);
    Pcm effect = res ? Samples((unsigned char*)res, size) : Pcm();
    unsigned rate = res ? U32((unsigned char*)res + 24) : 1;
    C_cluster_520720 s;
    s.M_520720((PTRINT)m, 0, 0xc47c);
    T(s.Play_520A80(1) == 1);
    T(s.IsPlaying_520C40());
    int ms = 0;
    for (; s.IsPlaying_520C40() && ms < 20000; ms += 5)
        usleep(5000);
    T(ms > 500.0 * effect.size() / rate && ms < 3000.0 * effect.size() / rate + 500);
    s.Dtor_520740();

    // a stream longer than its two-second buffer, refilled from the idle call as the game does
    const char* names[] = { "terrain\\Wind1.wav", "terrain\\Wave1.wav" };
    const char* files[] = { "Sound/terrain/Wind1.wav", "Sound/terrain/Wave1.wav" };
    Pcm streams[2];
    for (int k = 0; k < 2; k++) {
        streams[k] = ReadWav(files[k]);
        double seconds = streams[k].size() / 22050.0;
        int id = d->LoadEx_521090((PTRINT)names[k], 0, 0, 2);
        T(id != -1);
        T(d->Play_5215F0(id) == 1);
        T(d->IsPlaying_5217F0(id));
        for (ms = 0; d->IsPlaying_5217F0(id) && ms < 60000; ms += 10) {
            usleep(10000);
            d->M_5214E0();
        }
        T(seconds > 2 && ms > 500 * seconds && ms < 1500 * seconds + 500);
        T(d->Release_521470(id) == 1);
    }

    // the music player without a CD drive
    d->Teardown_520CE0();
    m->Dtor_520120();
    TMusic_System* cd = (TMusic_System*)calloc(1, sizeof(TMusic_System));
    cd->mode_104 = 1;
    T(cd->Open_4988E0() == 0 && cd->active_114 == 0);

    if (wav) {
        Pcm rec = ReadWav(wav);
        char hz[16];
        snprintf(hz, sizeof hz, "%u Hz", rate);
        Report("effect", rec, effect, hz);
        Report(names[0], rec, streams[0], "22050 Hz");
        Report(names[1], rec, streams[1], "22050 Hz");
    }
    printf("sound test: %d checks, %d failed\n", checks, bad);
    return bad != 0;
}
