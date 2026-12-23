// Sound on SDL3: the DirectSound objects the sound code (sim/tsound_driver.cpp) uses, mixed into
// one SDL audio stream, and the winmm mixer and MCI calls of the volume options and the music
// player (ui/tmusic_system*.cpp). There is no CD drive, so MCI reports that no device is there.
//
// The interfaces are C tables of function pointers: slot = original byte offset / 4. Slots the
// game does not call stay null. SDL mixes on its own thread: everything it reads is guarded by
// g_lock, and the game writes samples into a copy that Unlock hands over.
//
// For automated runs AOE_WAV=FILE.wav records the mix. SDL_AUDIODRIVER=dummy plays to nowhere in
// real time; when no device opens, DirectSoundCreate fails and the game runs without sound.
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <SDL3/SDL.h>

struct WaveFormat {   // WAVEFORMATEX
    unsigned short tag, channels;
    unsigned int rate, bytes_per_sec;
    unsigned short align, bits, extra;
};
struct BufferDesc { unsigned int size, flags, bytes, reserved; WaveFormat* fmt; };   // DSBUFFERDESC

enum { DESC_PRIMARY = 1, STATUS_PLAYING = 1, STATUS_LOOPING = 4, PLAY_LOOPING = 1 };
static const int INVALIDPARAM = (int)0x80070057, BADFORMAT = (int)0x88780064, NODRIVER = (int)0x88780078;
static const int OUT_RATE = 44100;

struct Samples { int refs; unsigned int bytes; unsigned char* data; unsigned char* edit; };
struct Buffer {
    void** vtbl;
    Buffer* next;
    Samples* samples;        // null for the primary buffer
    WaveFormat fmt;
    bool playing, looping;
    double pos;              // in frames
    int volume, pan;         // hundredths of dB
    unsigned int freq;
};
struct Sound { void** vtbl; int refs; };

static SDL_Mutex* g_lock;
static SDL_AudioStream* g_stream;
static Buffer* g_buffers;
static unsigned int g_wave_volume = 0xffff;   // the mixer's wave-out volume
static FILE* g_wav;
static unsigned int g_wav_bytes;

struct Guard {
    Guard() { SDL_LockMutex(g_lock); }
    ~Guard() { SDL_UnlockMutex(g_lock); }
};

// ---- mixing
static float Gain(int hundredths) { return hundredths <= -10000 ? 0.0f : (float)pow(10.0, hundredths / 2000.0); }

static float Sample(const Buffer* b, unsigned int frame, int ch)
{
    const unsigned char* p = b->samples->data + frame * b->fmt.align;
    if (b->fmt.bits == 8)
        return (p[ch] - 128) / 128.0f;
    return ((const short*)p)[ch] / 32768.0f;
}

static void Mix(Buffer* b, float* out, int frames)
{
    unsigned int n = b->samples->bytes / b->fmt.align;
    float gain = Gain(b->volume) * g_wave_volume / 65535.0f;
    float left = gain * (b->pan > 0 ? Gain(-b->pan) : 1.0f);
    float right = gain * (b->pan < 0 ? Gain(b->pan) : 1.0f);
    double step = (double)b->freq / OUT_RATE;
    int second = b->fmt.channels == 2;
    for (int i = 0; i < frames; i++) {
        if (b->pos >= n) {
            if (!b->looping) {
                b->playing = false;
                b->pos = 0;
                return;
            }
            b->pos = fmod(b->pos, n);
        }
        unsigned int f = (unsigned int)b->pos;
        unsigned int g = f + 1 < n ? f + 1 : b->looping ? 0 : f;
        float t = (float)(b->pos - f);
        float l = Sample(b, f, 0), r = Sample(b, f, second);
        out[2 * i] += left * (l + t * (Sample(b, g, 0) - l));
        out[2 * i + 1] += right * (r + t * (Sample(b, g, second) - r));
        b->pos += step;
    }
}

static void WavPut(unsigned int v, int n) { fwrite(&v, 1, n, g_wav); }
static void WavOpen(const char* path)
{
    g_wav = fopen(path, "wb");
    g_wav_bytes = 0;
    if (!g_wav)
        return;
    fwrite("RIFF\0\0\0\0WAVEfmt ", 1, 16, g_wav);
    WavPut(16, 4);
    WavPut(1, 2);
    WavPut(2, 2);
    WavPut(OUT_RATE, 4);
    WavPut(OUT_RATE * 4, 4);
    WavPut(4, 2);
    WavPut(16, 2);
    fwrite("data\0\0\0\0", 1, 8, g_wav);
}
static void WavWrite(const float* mix, int frames)
{
    for (int i = 0; i < frames * 2; i++)
        WavPut((unsigned short)(short)(mix[i] * 32767.0f), 2);
    g_wav_bytes += frames * 4;
    fseek(g_wav, 4, SEEK_SET);        // the sizes, so that the file is whole whenever the game stops
    WavPut(g_wav_bytes + 36, 4);
    fseek(g_wav, 40, SEEK_SET);
    WavPut(g_wav_bytes, 4);
    fseek(g_wav, 0, SEEK_END);
    fflush(g_wav);
}

static void SDLCALL Feed(void*, SDL_AudioStream* stream, int wanted, int)
{
    float mix[2 * 512];
    while (wanted > 0) {
        int frames = wanted / 8 + 1 < 512 ? wanted / 8 + 1 : 512;
        memset(mix, 0, sizeof mix);
        {
            Guard guard;
            for (Buffer* b = g_buffers; b; b = b->next)
                if (b->playing && b->samples)
                    Mix(b, mix, frames);
        }
        for (int i = 0; i < frames * 2; i++)
            mix[i] = mix[i] > 1.0f ? 1.0f : mix[i] < -1.0f ? -1.0f : mix[i];
        if (g_wav)
            WavWrite(mix, frames);
        SDL_PutAudioStreamData(stream, mix, frames * 8);
        wanted -= frames * 8;
    }
}

// ---- IDirectSoundBuffer
static unsigned int BufferRelease(Buffer* b)
{
    Guard guard;
    for (Buffer** p = &g_buffers; *p; p = &(*p)->next)
        if (*p == b) {
            *p = b->next;
            break;
        }
    if (b->samples && --b->samples->refs == 0) {
        free(b->samples->data);
        free(b->samples->edit);
        free(b->samples);
    }
    free(b);
    return 0;
}
static int GetCurrentPosition(Buffer* b, unsigned int* play, unsigned int* write)
{
    Guard guard;
    unsigned int n = b->samples ? b->samples->bytes / b->fmt.align : 0;
    unsigned int at = n ? (unsigned int)b->pos % n : 0;
    if (play)
        *play = at * b->fmt.align;
    if (write)   // what is safe to write starts a little later: 15 ms
        *write = n ? (at + (b->playing ? b->freq * 15 / 1000 : 0)) % n * b->fmt.align : 0;
    return 0;
}
static int GetStatus(Buffer* b, unsigned int* status)
{
    Guard guard;
    *status = b->playing ? STATUS_PLAYING | (b->looping ? STATUS_LOOPING : 0) : 0;
    return 0;
}
static int Lock(Buffer* b, unsigned int off, unsigned int bytes, void** p1, unsigned int* n1, void** p2, unsigned int* n2, unsigned int)
{
    Samples* s = b->samples;
    if (!s || off >= s->bytes || bytes > s->bytes)
        return INVALIDPARAM;
    unsigned int first = bytes < s->bytes - off ? bytes : s->bytes - off;
    *p1 = s->edit + off;
    *n1 = first;
    if (p2)
        *p2 = bytes > first ? s->edit : 0;
    if (n2)
        *n2 = bytes - first;
    return 0;
}
static int Unlock(Buffer* b, void* p1, unsigned int n1, void* p2, unsigned int n2)
{
    Guard guard;
    Samples* s = b->samples;
    memcpy(s->data + ((unsigned char*)p1 - s->edit), p1, n1);
    if (p2)
        memcpy(s->data + ((unsigned char*)p2 - s->edit), p2, n2);
    return 0;
}
static int Play(Buffer* b, unsigned int, unsigned int, unsigned int flags)
{
    Guard guard;
    b->playing = true;
    b->looping = (flags & PLAY_LOOPING) != 0;
    return 0;
}
static int Stop(Buffer* b)
{
    Guard guard;
    b->playing = false;
    return 0;
}
static int SetCurrentPosition(Buffer* b, unsigned int pos)
{
    Guard guard;
    if (!b->samples || pos >= b->samples->bytes)
        return INVALIDPARAM;
    b->pos = pos / b->fmt.align;
    return 0;
}
static int SetFormat(Buffer* b, WaveFormat* fmt)   // the primary buffer's: the mix has its own
{
    b->fmt = *fmt;
    return 0;
}
static int SetVolume(Buffer* b, int v)
{
    Guard guard;
    b->volume = v > 0 ? 0 : v;
    return 0;
}
static int SetPan(Buffer* b, int v)
{
    Guard guard;
    b->pan = v;
    return 0;
}
static int SetFrequency(Buffer* b, unsigned int v)   // 0: the format's own
{
    Guard guard;
    b->freq = v ? v : b->fmt.rate;
    return 0;
}
static void* g_buffer_vtbl[] = {
    0, 0, (void*)BufferRelease, 0, (void*)GetCurrentPosition, 0, 0, 0, 0, (void*)GetStatus, 0, (void*)Lock,
    (void*)Play, (void*)SetCurrentPosition, (void*)SetFormat, (void*)SetVolume, (void*)SetPan, (void*)SetFrequency,
    (void*)Stop, (void*)Unlock,
};

static Buffer* AddBuffer(const Buffer& from)
{
    Buffer* b = (Buffer*)calloc(1, sizeof(Buffer));
    *b = from;
    Guard guard;
    if (b->samples)
        b->samples->refs++;
    b->next = g_buffers;
    g_buffers = b;
    return b;
}

// ---- IDirectSound
static unsigned int SoundRelease(Sound* s)
{
    SDL_DestroyAudioStream(g_stream);   // returns when Feed no longer runs
    g_stream = 0;
    if (g_wav)
        fclose(g_wav);
    g_wav = 0;
    SDL_QuitSubSystem(SDL_INIT_AUDIO);
    free(s);
    return 0;
}
static int CreateSoundBuffer(Sound*, BufferDesc* desc, Buffer** out, void*)
{
    Buffer b = { g_buffer_vtbl };
    *out = 0;
    if (!(desc->flags & DESC_PRIMARY)) {
        if (!desc->fmt || !desc->bytes)
            return INVALIDPARAM;
        b.fmt = *desc->fmt;
        int bits = b.fmt.bits, ch = b.fmt.channels;
        if (b.fmt.tag != 1 || (bits != 8 && bits != 16) || (ch != 1 && ch != 2) || b.fmt.align != bits / 8 * ch || !b.fmt.rate)
            return BADFORMAT;
        b.freq = b.fmt.rate;
        b.samples = (Samples*)calloc(1, sizeof(Samples));
        b.samples->bytes = desc->bytes;
        b.samples->data = (unsigned char*)malloc(desc->bytes);
        b.samples->edit = (unsigned char*)malloc(desc->bytes);
        memset(b.samples->data, bits == 8 ? 0x80 : 0, desc->bytes);
        memset(b.samples->edit, bits == 8 ? 0x80 : 0, desc->bytes);
    }
    *out = AddBuffer(b);
    return 0;
}
static int GetCaps(Sound*, unsigned int* caps)
{
    caps[1] = 0xf;   // primary buffers in mono, stereo, 8 and 16 bits
    return 0;
}
static int DuplicateSoundBuffer(Sound*, Buffer* from, Buffer** out)
{
    Buffer b = *from;
    b.playing = false;
    b.pos = 0;
    *out = AddBuffer(b);
    return 0;
}
static int SetCooperativeLevel(Sound*, long, unsigned int) { return 0; }
static void* g_sound_vtbl[] = {
    0, 0, (void*)SoundRelease, (void*)CreateSoundBuffer, (void*)GetCaps, (void*)DuplicateSoundBuffer, (void*)SetCooperativeLevel,
};

extern "C" int sub_5ECE56(void*, Sound** out, void*)   // DirectSoundCreate; the game makes one
{
    *out = 0;
    if (g_stream || !SDL_InitSubSystem(SDL_INIT_AUDIO))
        return NODRIVER;
    if (!g_lock)
        g_lock = SDL_CreateMutex();
    SDL_AudioSpec spec = { SDL_AUDIO_F32, 2, OUT_RATE };
    g_stream = SDL_OpenAudioDeviceStream(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, &spec, Feed, 0);
    if (!g_stream) {
        SDL_QuitSubSystem(SDL_INIT_AUDIO);
        return NODRIVER;
    }
    if (const char* path = getenv("AOE_WAV"))
        WavOpen(path);
    SDL_ResumeAudioStreamDevice(g_stream);
    Sound* s = (Sound*)calloc(1, sizeof(Sound));
    s->vtbl = g_sound_vtbl;
    *out = s;
    return 0;
}

// ---- the winmm mixer: one device with one line, wave-out, that has a volume control
struct MixerLine { unsigned int size, destination, source, line, flags, user, component; };
struct MixerControls { unsigned int size, line, type, count, control_size; void* controls; };
struct MixerControl { unsigned int size, id, type, flags, items; char names[80]; int low, high; };
struct MixerDetails { unsigned int size, id, channels, items, value_size; unsigned int* values; };
enum { LINE_WAVEOUT = 0x1008, MIXERR_INVALLINE = 1024 };

extern "C" unsigned int mixerGetNumDevs() { return 1; }
extern "C" int mixerOpen(int* h, unsigned int, int, int, int) { *h = 1; return 0; }
extern "C" unsigned int mixerClose(int) { return 0; }
extern "C" int mixerGetLineInfoA(int, MixerLine* l, int)
{
    if (l->component != LINE_WAVEOUT)
        return MIXERR_INVALLINE;
    l->line = 1;
    return 0;
}
extern "C" int mixerGetLineControlsA(int, MixerControls* c, int)
{
    MixerControl* v = (MixerControl*)c->controls;
    v->id = 1;
    v->low = 0;
    v->high = 0xffff;
    return 0;
}
extern "C" int mixerGetControlDetailsA(int, MixerDetails* d, int)
{
    *d->values = g_wave_volume;
    return 0;
}
extern "C" int mixerSetControlDetails(int, MixerDetails* d, int)
{
    if (!g_lock)
        g_lock = SDL_CreateMutex();
    Guard guard;
    g_wave_volume = *d->values > 0xffff ? 0xffff : *d->values;
    return 0;
}

// ---- MCI: CD audio and MIDI
extern "C" int mciSendCommandA(int, unsigned int, unsigned int, long) { return 306; }   // MCIERR_DEVICE_NOT_INSTALLED
extern "C" unsigned int mciGetErrorStringA(int, char* buf, unsigned int n)
{
    if (n)
        snprintf(buf, n, "The specified device is not installed on the system.");
    return 1;
}
