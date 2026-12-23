// Tests for the native file layer (Source/host/matched_files.cpp) and the archive and save
// readers on top of it, linked against the whole matched object set by build_matched.sh.
// Usage: files_test [GAME_DIR] [AOE2.EXE]; the parts that need either are skipped without it.
// Only reads the game directory; everything it writes goes to its own temporary directory.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>
#include <zlib.h>
#include <string>
#include <vector>
#include "crt/crt_callees.hpp"
#include "host/matched_guest_image.h"

int sub_5FDCD4(char*, int);
int sub_5FDCD4(char*, int, int);
int sub_5FE1FC(void*, char*, ...);
int fscanf_5FE1FC(void*, const char*, short*, short*, short*, unsigned char*, float*);
int sub_5FD58E(void*, const char*, ...);
int sub_5FCD56(char*, char*, ...);
int remove_5FCC3E(const char*);
int sub_4BE0F0(char* name, char* ftype, char* dir, int use_file);
void sub_4BE300(char* name);
long sub_4BE490(int type, int id, int* owned, int* size);
int sub_4BE550(int type, int id, char* name, void** out);
int sub_4BE760(char*, int);
int sub_4BE7E0(char*, int, int);
int sub_4BE860(int);
void sub_4BE980(int, void*, int);
void sub_4BEBD0(int, void*, int);
extern "C" {
void* FindFirstFileA(const char*, void*);
int FindNextFileA(void*, void*);
int FindClose(void*);
int CloseHandle(void*);
int DeleteFileA(const char*);
}

static int checks, bad;
#define T(c) (checks++, (c) ? 0 : (bad++, printf("FAIL %s:%d %s\n", __FILE__, __LINE__, #c)))
typedef std::vector<unsigned char> Bytes;

static Bytes Slurp(const std::string& p)
{
    Bytes b;
    FILE* f = fopen(p.c_str(), "rb");
    if (!f)
        return b;
    fseek(f, 0, SEEK_END);
    b.resize(ftell(f));
    rewind(f);
    if (!b.empty() && fread(&b[0], 1, b.size(), f) != b.size())
        b.clear();
    fclose(f);
    return b;
}

static void Put(const char* p, const char* s, int n)
{
    FILE* f = fopen(p, "wb");
    fwrite(s, 1, n, f);
    fclose(f);
}

static Bytes Inflate(const Bytes& in)
{
    Bytes out(1 << 16);
    z_stream z;
    memset(&z, 0, sizeof z);
    inflateInit2(&z, -15);
    z.next_in = (Bytef*)&in[0];
    z.avail_in = in.size();
    int r = Z_OK;
    while (r == Z_OK) {
        if (z.total_out == out.size())
            out.resize(out.size() * 2);
        z.next_out = &out[z.total_out];
        z.avail_out = out.size() - z.total_out;
        r = inflate(&z, Z_NO_FLUSH);
    }
    out.resize(r == Z_STREAM_END ? z.total_out : 0);
    inflateEnd(&z);
    return out;
}

static void Descriptors()
{
    char b[64];
    T(read_5FDADE(0, b, 1) == -1 && close_5FDA2B(0) == -1 && write_5FE04F(1, b, 1) == -1);
    mkdir("Sub", 0755);
    Put("Sub/MiXed.txt", "hello", 5);
    const char* ways[] = { "sub\\mixed.TXT", "SUB/MIXED.txt", "c:\\sub\\mixed.txt", "Sub\\MiXed.txt", ".\\sub\\mixed.txt" };
    for (int i = 0; i < 5; i++) {
        int fd = sub_5FDCD4((char*)ways[i], 0x8000);
        T(fd > 2);
        T(read_5FDADE(fd, b, 64) == 5 && !memcmp(b, "hello", 5) && eof_5FFF63(fd) == 1);
        T(lseek_5FDFB5(fd, 1, 0) == 1 && eof_5FFF63(fd) == 0 && close_5FDA2B(fd) == 0);
    }
    T(sub_5FDCD4((char*)"none.txt", 0x8000) == -1 && sub_5FDCD4((char*)"sub", 0x8000) == -1 && sub_5FDCD4((char*)"", 0) == -1);
    int fd = sub_5FDCD4((char*)"SUB\\new.bin", 0x8301, 0x180);   // lands in the real Sub
    T(fd > 2 && write_5FE04F(fd, (void*)"abc", 3) == 3 && close_5FDA2B(fd) == 0 && Slurp("Sub/new.bin").size() == 3);
    fd = sub_5FDCD4((char*)"sub\\NEW.bin", 0x8309, 0x180);
    write_5FE04F(fd, (void*)"z", 1);
    close_5FDA2B(fd);
    T(Slurp("Sub/new.bin").size() == 1);
    T(remove_5FCC3E("sub\\new.BIN") == 0 && access("Sub/new.bin", F_OK) != 0);
}

static void Streams()
{
    char b[64], w[64];
    Put("t.txt", "a 5\r\nb\rc\x1a" "junk", 14);
    void* f = fopen_5FCE01("T.TXT", "r");
    T(f && fread_5FFD23(b, 1, 64, f) == 7 && !memcmp(b, "a 5\nb\rc", 7) && fclose_5FCD00(f) == 0);
    f = fopen_5FCE01("t.txt", "rb");
    T(f && fread_5FFD23(b, 1, 64, f) == 14);
    T(fseek_5FFB8D(f, -4, 2) == 0 && ftell_5FFE0B(f) == 10 && fclose_5FCD00(f) == 0);
    T(fopen_5FCE01("nope", "r") == 0 && fopen_5FCE01("Sub", "r") == 0);
    f = fopen_5FCE01("o.txt", "wt");
    T(f && sub_5FD58E(f, "%s %d %d %d %d %.2f", "word", 1, -2, 3, 200, 0.5) > 0);
    fclose_5FCD00(f);
    short x, y, z;
    unsigned char c;
    float g;
    f = fopen_5FCE01("o.txt", "r");
    T(sub_5FE1FC(f, (char*)"%s", w) == 1 && !strcmp(w, "word"));
    T(fscanf_5FE1FC(f, "%hd %hd %hd %hhu %f", &x, &y, &z, &c, &g) == 5 && x == 1 && y == -2 && z == 3 && c == 200 && g == 0.5f);
    T(sub_5FE1FC(f, (char*)"%s", w) == -1);
    fclose_5FCD00(f);
    int n;
    T(sub_5FCD56((char*)"k 42", (char*)"%s %d", w, &n) == 2 && n == 42);
}

struct LongForm { unsigned attrib; long create, access, write; unsigned long size; char name[260]; };
struct IntForm { unsigned attrib, create, access, write, size; char name[260]; };

static void Searches()
{
    mkdir("Find", 0755);
    Put("Find/b.GAM", "12", 2);
    Put("Find/A.gam", "1", 1);
    Put("Find/c.txt", "", 0);
    Put("Find/.hidden.gam", "", 0);
    LongForm l;
    IntForm i;
    char raw[0x118];
    long h = findfirst_5FEB15("find\\*.gam", &l);
    T(h > 0 && !strcmp(l.name, "A.gam") && l.size == 1 && l.write > 1700000000 && !(l.attrib & 0x10));
    T(findnext_5FEBDF(h, &l) == 0 && !strcmp(l.name, "b.GAM") && l.size == 2);
    T(findnext_5FEBDF(h, &l) == -1 && findnext_5FEBDF(h, &l) == -1);
    h = findfirst_5FEB15("find\\?.gam", &i);
    T(h > 0 && !strcmp(i.name, "A.gam") && i.size == 1);
    T(findfirst_5FEB15("FIND\\C.TXT", raw) > 0 && !strcmp(raw + 20, "c.txt"));
    T(findfirst_5FEB15("find\\*.zip", &l) == -1 && findfirst_5FEB15("gone\\*.*", &l) == -1);
    unsigned d[0x50];
    void* w = FindFirstFileA("find\\*.*", d);
    int n = 1;
    T(w != (void*)-1 && !strcmp((char*)d + 0x2c, "A.gam") && d[8] == 1 && d[6] > 0x1D00000);
    while (FindNextFileA(w, d))
        n++;
    T(n == 3 && FindClose(w) == 1);
    int other;
    T(CloseHandle(&other) == 0 && CloseHandle(0) == 0);
    T(DeleteFileA("find\\C.txt") == 1 && DeleteFileA("find\\C.txt") == 0);
}

// Every entry of an archive, read through the game's loader, against the file itself.
static void Archive(const std::string& dir, const char* name, int map)
{
    Bytes b = Slurp(dir + "Data/" + name);
    if (b.empty())
        return;
    sub_4BE0F0((char*)name, (char*)"tribe", (char*)(dir + "data\\").c_str(), !map);
    int* h = (int*)&b[0];
    int n = 0, same = 0;
    for (int t = 0; t < h[14]; t++) {
        int* e = h + 16 + t * 3;
        for (int k = 0; k < e[2]; k++) {
            int* s = (int*)&b[e[1]] + k * 3;
            int owned, size;
            long p = sub_4BE490(e[0], s[0], &owned, &size);
            n++;
            same += p && size == s[2] && owned == !map && !memcmp((void*)p, &b[s[1]], size);
            if (p && owned)
                free((void*)p);
        }
    }
    T(n > 0 && same == n);
    printf("  %s (%s): %d of %d entries read back\n", name, map ? "mapped" : "read", same, n);
    int* e = h + 16;
    int* s = (int*)&b[e[1]];
    char tmp[260];
    void* f;
    T(sub_4BE550(e[0], s[0], tmp, &f) == 1 && f && fclose_5FCD00(f) == 0);
    T(Slurp(tmp) == Bytes(b.begin() + s[1], b.begin() + s[1] + s[2]) && DeleteFileA(tmp) == 1);
    sub_4BE300((char*)name);
    int owned, size;
    T(sub_4BE490(e[0], s[0], &owned, &size) == 0);
}

static Bytes ReadSave(const char* path, size_t n, unsigned seed)
{
    Bytes out(n + 1);
    int fd = sub_4BE760((char*)path, 0x8000);
    T(fd > 2);
    for (size_t at = 0; at < n;) {
        size_t k = (seed = seed * 214013 + 2531011) >> 8;
        k = k % 7 == 0 ? k % 200000 : k % 300;
        if (k > n - at)
            k = n - at;
        sub_4BE980(fd, &out[at], (int)k);
        at += k;
    }
    T(sub_4BE860(fd) == 0);
    out.resize(n);
    return out;
}

static Bytes Save(const char* what, const Bytes& data)
{
    int fd = sub_4BE7E0((char*)"save.gam", 0x8301, 0x180);
    T(fd > 2);
    unsigned seed = 5;
    for (size_t at = 0; at < data.size();) {
        size_t k = 1 + ((seed = seed * 214013 + 2531011) >> 8) % 90000;
        if (k > data.size() - at)
            k = data.size() - at;
        sub_4BEBD0(fd, (void*)&data[at], (int)k);
        at += k;
    }
    T(sub_4BE860(fd) == 0);
    Bytes packed = Slurp("save.gam");
    T(!packed.empty() && Inflate(packed) == data);
    T(ReadSave("SAVE.gam", data.size(), 9) == data);
    printf("  %s: %zu bytes, %zu compressed\n", what, data.size(), packed.size());
    return packed;
}

int main(int argc, char** argv)
{
    char game[1024] = "", tmp[] = "/tmp/aoe2_files_XXXXXX";
    bool image = argc > 2 && LoadGuestImage(argv[2]) == 0;
    if (argc > 1 && !realpath(argv[1], game))
        game[0] = 0;
    if (!mkdtemp(tmp) || chdir(tmp) != 0)
        return 2;
    Descriptors();
    Streams();
    Searches();
    if (image) {
        SyncGuestGlobals();   // compressor tables, "compression on"
        Bytes d;
        unsigned seed = 1;
        for (int i = 0; i < 300000; i++)
            d.push_back((seed = seed * 214013 + 2531011) >> 16);
        Save("random", d);
        for (int i = 0; i < 300000; i++)
            d[i] = i % 1000 < 900 ? 0 : d[i] & 7;
        Save("runs", d);
        d.resize(1);
        Save("one byte", d);
        if (game[0]) {
            std::string dir = std::string(game) + "/";
            const char* drs[] = { "gamedata.drs", "terrain.drs", "interfac.drs", "sounds.drs", "graphics.drs" };
            for (int i = 0; i < 5; i++)
                for (int map = 0; map < 2; map++)
                    Archive(dir, drs[i], map);
            Bytes dat = Slurp(dir + "Data/empires2.dat");
            if (!dat.empty()) {
                Bytes plain = Inflate(dat);
                T(!plain.empty() && ReadSave((dir + "DATA\\EMPIRES2.DAT").c_str(), plain.size(), 3) == plain);
                T(Save("empires2.dat", plain) == dat);   // byte for byte what shipped
            }
        } else
            printf("  no game directory: archives not tested\n");
    } else
        printf("  no AOE2.EXE: archives and saves not tested\n");
    chdir("/");
    system((std::string("rm -rf '") + tmp + "'").c_str());
    printf("files test: %d checks, %d failed\n", checks, bad);
    return bad != 0;
}
