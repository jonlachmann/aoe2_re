// Test of the native sound path: the game's sound code (sim/tsound_driver.cpp) over
// Source/platform/audio.cpp. It plays an effect from the archives, WAV and MP3 streams with SDL's
// dummy driver while AOE_WAV=FILE records the mix, then looks for the source samples in the
// recording. The mix has twice the sources' rate, so every other frame must be a source sample.
// Usage: AOE_WAV=FILE sound_test GAME_DIR. Without game data only the
// parts that need none run.
//        sound_test --mp3 OUT_DIR FILE.mp3...: decode each into OUT_DIR/NAME.pcm (16-bit samples,
// for a comparison with another decoder).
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

// the MP3 decoder (Source/lib/xaudio), as the sound driver calls it
int sub_5EDA60(PTRINT* out);
void sub_5F0190(PTRINT dec);
int sub_5EF7A0(PTRINT dec, void* buf);
void sub_5F0810(void* in, void* buf, int n);
void sub_5F08B0(void* methods);
void sub_5EDCC0(PTRINT dec, void* methods);
int sub_5EE200(PTRINT dec, int name, int id);
int sub_5EE380(PTRINT dec);
void sub_5EE620(PTRINT dec);
void sub_5EE2F0(PTRINT dec);
struct Mp3Info { int changed_0; void* out_4; unsigned bytes_8; int width_c; int stereo_10; int rate_14; };
struct Mp3In { int pad_00[5]; void* h_14; };
struct Mp3Dec { void* name_0; Mp3In* in_4; void* pad_08[3]; Mp3Info* info_14; };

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
static std::vector<unsigned char> ReadAll(const std::string& path)
{
    std::vector<unsigned char> b;
    if (FILE* f = fopen(path.c_str(), "rb")) {
        fseek(f, 0, SEEK_END);
        b.resize(ftell(f));
        rewind(f);
        b.resize(fread(&b[0], 1, b.size(), f));
        fclose(f);
    }
    return b;
}
static Pcm ReadWav(const std::string& path)
{
    std::vector<unsigned char> b = ReadAll(path);
    return b.empty() ? Pcm() : Samples(&b[0], b.size());
}

// all frames of an mp3, fed in the driver's 4096-byte pieces
static Pcm Decode(const std::string& path, int* rate, int* channels)
{
    std::vector<unsigned char> b = ReadAll(path);
    Pcm out;
    PTRINT dec = 0;
    void* methods[11];
    T(sub_5EDA60(&dec) == 0);
    if (!dec)
        return out;
    sub_5F08B0(methods);
    sub_5EDCC0(dec, methods);
    T(sub_5EE200(dec, 0, -1) == 0);
    T(sub_5EE380(dec) == 0);
    Mp3Dec* d = (Mp3Dec*)dec;
    short frame[2 * 1152];
    size_t at = 0;
    for (;;) {
        int r = sub_5EF7A0(dec, frame);
        if (r == 0) {
            *rate = d->info_14->rate_14;
            *channels = d->info_14->stereo_10 ? 2 : 1;
            out.insert(out.end(), frame, frame + d->info_14->bytes_8 / 2);
        } else if (r == -103 && at < b.size()) {   // needs more input
            size_t n = b.size() - at < 0x1000 ? b.size() - at : 0x1000;
            sub_5F0810(d->in_4->h_14, &b[at], n);
            at += n;
        } else if (r != -600)                      // -600: not a frame, look for the next
            break;
    }
    sub_5EE620(dec);
    sub_5EE2F0(dec);
    sub_5F0190(dec);
    return out;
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
    if (argc > 2 && !strcmp(argv[1], "--mp3")) {
        for (int i = 3; i < argc; i++) {
            int rate = 0, channels = 0;
            Pcm p = Decode(argv[i], &rate, &channels);
            std::string name = argv[i];
            name = std::string(argv[2]) + "/" + name.substr(name.rfind('/') + 1) + ".pcm";
            printf("%s: %d Hz, %d channels, %lu frames\n", name.c_str(), rate, channels,
                   (unsigned long)(channels ? p.size() / channels : 0));
            FILE* f = fopen(name.c_str(), "wb");
            T(f != 0 && !p.empty());
            if (f) {
                fwrite(p.empty() ? 0 : &p[0], 2, p.size(), f);
                fclose(f);
            }
        }
        return bad != 0;
    }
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
    T(d->LoadEx_521090((PTRINT)"scenario\\none.mp3", 0, 0, 6) == -1);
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
    const char* names[] = { "terrain\\Wind1.wav", "terrain\\Wave1.wav", "scenario\\b1a.mp3" };
    const char* files[] = { "Sound/terrain/Wind1.wav", "Sound/terrain/Wave1.wav", "Sound/scenario/b1a.mp3" };
    Pcm streams[3];
    for (int k = 0; k < 3; k++) {
        int hz = 0, channels = 0;
        streams[k] = k < 2 ? ReadWav(files[k]) : Decode(files[k], &hz, &channels);
        T(k < 2 || (hz == 22050 && channels == 1));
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
        Report(names[2], rec, streams[2], "22050 Hz");
    }
    printf("sound test: %d checks, %d failed\n", checks, bad);
    return bad != 0;
}
