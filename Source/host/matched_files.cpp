// Native file layer for the matched build: the VC6 CRT file functions (by address name) and
// the few Win32 file calls the game makes, on POSIX. Built by Scripts/build_matched.sh.
//
// Paths: '\' becomes '/', names are matched without regard to case, and a drive letter is
// dropped, so "c:\aoeai.txt" is aoeai.txt in the game directory (the current directory).
// Text mode: reading drops CR and stops at Ctrl-Z as VC6 does; writing leaves plain LF.
#include <ctype.h>
#include <dirent.h>
#include <errno.h>
#include <fcntl.h>
#include <limits.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <time.h>
#include <unistd.h>
#include <zlib.h>
#include <algorithm>
#include <string>
#include <vector>
#include "crt/crt_callees.hpp"

// C-linkage names whose C++ namesakes also exist
#ifdef __APPLE__
#define CNAME(s) __asm__("_" s)
#else
#define CNAME(s) __asm__(s)
#endif

// ---- paths
static bool FindInDir(const std::string& dir, const std::string& name, std::string* real)
{
    DIR* d = opendir(dir.empty() ? "." : dir.c_str());
    if (!d)
        return false;
    bool found = false;
    while (struct dirent* e = readdir(d))
        if (strcasecmp(e->d_name, name.c_str()) == 0) {
            *real = e->d_name;
            found = true;
            break;
        }
    closedir(d);
    return found;
}

// A missing file keeps the spelling given, below the real spelling of its directories.
static std::string HostPath(const char* p)
{
    if (isalpha((unsigned char)p[0]) && p[1] == ':') {
        p += 2;
        while (*p == '\\' || *p == '/')
            p++;
    }
    std::string s(p);
    std::replace(s.begin(), s.end(), '\\', '/');
    if (s.empty() || access(s.c_str(), F_OK) == 0)
        return s;
    std::string out;
    size_t i = 0;
    while (i < s.size()) {
        if (s[i] == '/') {
            out += '/';
            while (i < s.size() && s[i] == '/')
                i++;
            continue;
        }
        size_t e = s.find('/', i);
        if (e == std::string::npos)
            e = s.size();
        std::string part = s.substr(i, e - i), real;
        if (access((out + part).c_str(), F_OK) != 0 && FindInDir(out, part, &real))
            part = real;
        out += part;
        i = e;
    }
    return out;
}

// ---- descriptors. 0..2 are never the game's: a stubbed open would give 0.
static bool GameFd(int fd)
{
    if (fd > 2)
        return true;
    errno = EBADF;
    return false;
}

static int Open(const char* path, int flags)
{
    static const int access_mode[4] = { O_RDONLY, O_WRONLY, O_RDWR, O_RDWR };
    if (!path || !*path)
        return -1;
    int f = access_mode[flags & 3] | O_CLOEXEC;
    if (flags & 0x0008) f |= O_APPEND;
    if (flags & 0x0100) f |= O_CREAT;
    if (flags & 0x0200) f |= O_TRUNC;
    if (flags & 0x0400) f |= O_EXCL;
    int fd = open(HostPath(path).c_str(), f, 0644);
    struct stat st;
    if (fd >= 0 && fstat(fd, &st) == 0 && S_ISDIR(st.st_mode)) {   // VC6 can't open a directory
        close(fd);
        errno = EACCES;
        return -1;
    }
    return fd;
}

int sub_5FDCD4(char* path, int flags) { return Open(path, flags); }
int sub_5FDCD4(char* path, int flags, int) { return Open(path, flags); }
int COpen(const char* path, int flags, int mode) CNAME("sub_5FDCD4");
int COpen(const char* path, int flags, int) { return Open(path, flags); }

int close_5FDA2B(int fd) { return GameFd(fd) ? close(fd) : -1; }
long lseek_5FDFB5(int fd, long off, int from) { return GameFd(fd) ? (long)lseek(fd, off, from) : -1; }
void commit_5FE314(int fd) { if (GameFd(fd)) fsync(fd); }

int read_5FDADE(int fd, void* buf, unsigned int n)
{
    if (!GameFd(fd))
        return -1;
    unsigned got = 0;
    while (got < n) {
        ssize_t r = read(fd, (char*)buf + got, n - got);
        if (r < 0 && errno == EINTR)
            continue;
        if (r < 0)
            return got ? (int)got : -1;
        if (r == 0)
            break;
        got += (unsigned)r;
    }
    return (int)got;
}

int write_5FE04F(int fd, void* buf, int n)
{
    if (!GameFd(fd) || n < 0)
        return -1;
    int put = 0;
    while (put < n) {
        ssize_t r = write(fd, (char*)buf + put, n - put);
        if (r < 0 && errno == EINTR)
            continue;
        if (r <= 0)
            return put ? put : -1;
        put += (int)r;
    }
    return put;
}

int eof_5FFF63(int fd)
{
    struct stat st;
    if (!GameFd(fd) || fstat(fd, &st) != 0)
        return -1;
    return lseek(fd, 0, SEEK_CUR) >= st.st_size;
}

int remove_5FCC3E(const char* path) { return unlink(HostPath(path).c_str()); }

char* getdcwd_5FF240(int, char* buf, int maxlen)
{
    return getcwd(buf, buf ? maxlen : 0);
}

char* getdrive_5FF0A3() { return (char*)3; }   // an int in truth: 3 is C:

// ---- streams. fopen_5FCE01 is matched code: getstream, then openfile.
void* getstream_602979() { return (void*)1; }

// the file as VC6 reads it in text mode: without the CR of a CR LF, up to a ctrl-Z. In memory: a
// game start reads some 80 scripts this way.
static FILE* TextFile(FILE* raw)
{
    std::string all;
    char buf[4096];
    size_t got;
    while ((got = fread(buf, 1, sizeof buf, raw)) > 0)
        all.append(buf, got);
    fclose(raw);
    std::string text;
    for (size_t i = 0; i < all.size() && all[i] != 0x1a; i++)
        if (all[i] != '\r' || i + 1 >= all.size() || all[i + 1] != '\n')
            text += all[i];
    FILE* t = fmemopen(0, text.size() + 1, "w+b");
    if (t) {
        fwrite(text.data(), 1, text.size(), t);
        rewind(t);
    }
    return t;
}

void* openfile_602809(const char* name, const char* mode, int, void*)
{
    if (!name || !*name || !mode)
        return 0;
    // VC6 stops at the first letter it doesn't know ("wa" is "w")
    char m[4] = { mode[0], 0, 0, 0 };
    bool text = true, plus = false;
    for (const char* p = mode + 1; *p; p++) {
        if (*p == '+') plus = true;
        else if (*p == 'b') text = false;
        else if (*p != 't') break;
    }
    if (!strchr("rwa", m[0]))
        return 0;
    if (plus)
        m[1] = '+';
    std::string path = HostPath(name);
    struct stat st;
    if (stat(path.c_str(), &st) == 0 && S_ISDIR(st.st_mode))
        return 0;
    FILE* f = fopen(path.c_str(), m);
    for (int again = 0; !f && errno != ENOENT && again < 5; again++) {
        usleep(2000);
        f = fopen(path.c_str(), m);
    }
    if (!f && strcasestr(name, "data\\load"))   // the computer player's scripts: without them it only sits there
        fprintf(stderr, "native: cannot open %s (%s): %s\n", path.c_str(), mode, strerror(errno));
    if (f && text && m[0] == 'r' && !plus && !(f = TextFile(f)))
        fprintf(stderr, "native: cannot read %s: %s\n", path.c_str(), strerror(errno));
    return f;
}

extern "C" void* sub_5FCE01_fopen(const char* name, const char* mode) { return fopen_5FCE01(name, mode); }
int fclose_5FCD00(void* f) { return f ? fclose((FILE*)f) : -1; }
int fseek_5FFB8D(void* f, int off, int from) { return f ? fseek((FILE*)f, off, from) : -1; }
long ftell_5FFE0B(void* f) { return f ? ftell((FILE*)f) : -1; }
unsigned int fread_5FFD23(void* p, int size, int n, void* f) { return f ? (unsigned)fread(p, size, n, (FILE*)f) : 0; }
int fwrite_5FFC19(void* p, int size, int n, void* f) { return f ? (int)fwrite(p, size, n, (FILE*)f) : 0; }
char* fgets_5FCD8A(char* s, int n, void* f) { return f ? fgets(s, n, (FILE*)f) : 0; }
int fputc_6001EB(int c, void* f) { return f ? fputc(c, (FILE*)f) : -1; }
int fflush_5FD481(void* f) { return fflush((FILE*)f); }
void flsall_5FD521(int) { fflush(0); }

#define SCAN(f, fmt) \
    if (!f) return -1; \
    va_list ap; \
    va_start(ap, fmt); \
    int n = vfscanf((FILE*)f, fmt, ap); \
    va_end(ap); \
    return n;
static int Scan(void* f, const char* fmt, ...) { SCAN(f, fmt) }
int sub_5FE1FC(void* f, const char* fmt, ...) { SCAN(f, fmt) }
int sub_5FE1FC(void* f, char* fmt, ...) { SCAN(f, fmt) }
int fscanf_5FE1FC(void* f, const char* fmt, ...) { SCAN(f, fmt) }
int fscanf_5FE1FC(void* f, const char* fmt, int* a) { return Scan(f, fmt, a); }
int fscanf_5FE1FC(void* f, const char* fmt, int* a, int* b) { return Scan(f, fmt, a, b); }
int fscanf_5FE1FC(void* f, const char* fmt, short* a) { return Scan(f, fmt, a); }
int fscanf_5FE1FC(void* f, const char* fmt, short* a, short* b) { return Scan(f, fmt, a, b); }
int fscanf_5FE1FC(void* f, const char* fmt, char* a, short* b) { return Scan(f, fmt, a, b); }
int fscanf_5FE1FC(void* f, const char* fmt, short* a, short* b, short* c, unsigned char* d, float* e)
{
    return Scan(f, fmt, a, b, c, d, e);
}
int fscanf_5FE1FC(void* f, const char* fmt, char* a, char* b, char* c, char* d, char* e, char* g,
                  char* h, char* i, char* j, char* k, char* l, char* m, char* o, char* p, char* q,
                  char* r, char* s, short* t, short* u, short* v)
{
    return Scan(f, fmt, a, b, c, d, e, g, h, i, j, k, l, m, o, p, q, r, s, t, u, v);
}

int sub_5FCD56(char* s, char* fmt, ...)
{
    if (!s)
        return -1;
    va_list ap;
    va_start(ap, fmt);
    int n = vsscanf(s, fmt, ap);
    va_end(ap);
    return n;
}

#define PRINT(f, fmt) \
    if (!f || !fmt) return -1; \
    va_list ap; \
    va_start(ap, fmt); \
    int n = vfprintf((FILE*)f, fmt, ap); \
    va_end(ap); \
    return n;
static int Print(void* f, const char* fmt, ...) { PRINT(f, fmt) }
int sub_5FD58E(void* f, const char* fmt, ...) { PRINT(f, fmt) }
int sub_5FD58E_fprintf(void* f, const char* fmt, ...) { PRINT(f, fmt) }
int CPrint(void* f, const char* fmt, ...) CNAME("sub_5FD58E");
int CPrint(void* f, const char* fmt, ...) { PRINT(f, fmt) }
int fprintf_5FD58E(void* f, const char* fmt) { return Print(f, fmt); }
int fprintf_5FD58E(void* f, const char* fmt, int a) { return Print(f, fmt, a); }
int fprintf_5FD58E(void* f, const char* fmt, int a, int b, int c) { return Print(f, fmt, a, b, c); }

// ---- directory searches
struct Found {
    std::string name;
    struct stat st;
};
struct Search {
    std::vector<Found> files;
    size_t next;
};

static bool Wild(const char* p, const char* s)
{
    for (; *p; p++, s++) {
        if (*p == '*') {
            while (*p == '*')
                p++;
            for (;; s++) {
                if (Wild(p, s))
                    return true;
                if (!*s)
                    return false;
            }
        }
        if (!*s || (*p != '?' && tolower((unsigned char)*p) != tolower((unsigned char)*s)))
            return false;
    }
    return *s == 0;
}

static bool ByName(const Found& a, const Found& b) { return strcasecmp(a.name.c_str(), b.name.c_str()) < 0; }

// NTFS order (by name). Dot files are the host's own (.DS_Store) and stay hidden.
static Search* Start(const char* spec)
{
    if (!spec || !*spec)
        return 0;
    std::string s(spec);
    size_t cut = s.find_last_of("\\/:");
    std::string dir = cut == std::string::npos ? "" : HostPath(s.substr(0, cut + 1).c_str());
    std::string pat = cut == std::string::npos ? s : s.substr(cut + 1);
    if (pat == "*.*")
        pat = "*";
    DIR* d = opendir(dir.empty() ? "." : dir.c_str());
    if (!d)
        return 0;
    Search* r = new Search;
    r->next = 0;
    while (struct dirent* e = readdir(d)) {
        Found f;
        f.name = e->d_name;
        if (f.name[0] == '.' || f.name.size() > 259 || !Wild(pat.c_str(), e->d_name))
            continue;
        if (stat((dir.empty() || dir[dir.size() - 1] == '/' ? dir + f.name : dir + "/" + f.name).c_str(), &f.st) == 0)
            r->files.push_back(f);
    }
    closedir(d);
    if (r->files.empty()) {
        delete r;
        return 0;
    }
    std::sort(r->files.begin(), r->files.end(), ByName);
    return r;
}

static unsigned Attributes(const struct stat& st)
{
    return (S_ISDIR(st.st_mode) ? 0x10 : 0x20) | (st.st_mode & S_IWUSR ? 0 : 1);
}

// struct _finddata_t: attributes, three times and the size, then the name. Callers that
// declare the numbers as long have them 8 bytes wide here (see crt/crt_callees.hpp).
static int NextData(Search* s, void* out, int name_offset)
{
    if (!s || s->next >= s->files.size())
        return -1;
    const Found& f = s->files[s->next++];
    long v[5] = { (long)Attributes(f.st), (long)f.st.st_ctime, (long)f.st.st_atime,
                  (long)f.st.st_mtime, (long)f.st.st_size };
    for (int i = 0; i < 5; i++)
        if (name_offset == 40 && i)
            ((long*)out)[i] = v[i];
        else
            *(int*)((char*)out + (name_offset == 40 ? 0 : i * 4)) = (int)v[i];
    strcpy((char*)out + name_offset, f.name.c_str());
    return 0;
}

// Handles are small numbers: some callers keep them in an int.
static std::vector<Search*> g_searches;

long FindFirstData(const char* spec, void* out, int name_offset)
{
    Search* s = Start(spec);
    if (!s)
        return -1;
    NextData(s, out, name_offset);
    size_t i = 0;
    while (i < g_searches.size() && g_searches[i])
        i++;
    if (i == g_searches.size())
        g_searches.push_back(0);
    g_searches[i] = s;
    return (long)i + 1;
}

// The game never calls _findclose, so a search is freed when it runs out; one that is dropped
// earlier stays, as it does in the original.
int FindNextData(long h, void* out, int name_offset)
{
    Search* s = h > 0 && h <= (long)g_searches.size() ? g_searches[h - 1] : 0;
    if (!s)
        return -1;
    int r = NextData(s, out, name_offset);
    if (r == -1) {
        delete s;
        g_searches[h - 1] = 0;
    }
    return r;
}

long findfirst_5FEB15(const char* spec, void* out) { return FindFirstData(spec, out, 20); }
int findnext_5FEBDF(long h, void* out) { return FindNextData(h, out, 20); }
extern "C" long _findfirst(const char* spec, void* out) { return FindFirstData(spec, out, 20); }
extern "C" int _findnext(int h, void* out) { return FindNextData(h, out, 20); }

// ---- Win32
struct HostHandle {
    int fd;
    HostHandle* next;
};
static HostHandle* g_handles;
struct View {
    void* p;
    size_t size;
    View* next;
};
static View* g_views;

static HostHandle* NewHandle(int fd)
{
    HostHandle* h = new HostHandle;
    h->fd = fd;
    h->next = g_handles;
    return g_handles = h;
}

static HostHandle* FileHandle(void* h)
{
    for (HostHandle* p = g_handles; p; p = p->next)
        if (p == h)
            return p;
    return 0;
}

extern "C" void* CreateFileA(const char* name, unsigned long acc, unsigned long, void*, unsigned long disp,
                             unsigned long, void*)
{
    // CREATE_NEW 1, CREATE_ALWAYS 2, OPEN_EXISTING 3, OPEN_ALWAYS 4, TRUNCATE_EXISTING 5
    static const int how[6] = { 0, 0x500, 0x300, 0, 0x100, 0x200 };
    if (disp < 1 || disp > 5)
        return (void*)-1;
    int fd = Open(name, how[disp] | (acc & 0x40000000 ? (acc & 0x80000000 ? 2 : 1) : 0));
    return fd < 0 ? (void*)-1 : NewHandle(fd);
}

extern "C" int CloseHandle(void* h)
{
    for (HostHandle** p = &g_handles; *p; p = &(*p)->next)
        if (*p == h) {
            HostHandle* dead = *p;
            *p = dead->next;
            close(dead->fd);
            delete dead;
            return 1;
        }
    return 0;
}

// the 16-bit style file calls: the handle is the descriptor (OFSTRUCT is not filled in)
extern "C" int OpenFile(const char* name, void*, unsigned) { return Open(name, 0); }
extern "C" long _hread(int fd, void* buf, long n) { return read(fd, buf, n); }
extern "C" int _lclose(int fd) { return close(fd) == 0 ? 0 : -1; }
extern "C" long _llseek(int fd, long at, int origin) { return lseek(fd, at, origin); }

// read-only file mappings: a second descriptor, as the caller closes the file first
extern "C" void* CreateFileMappingA(void* file, void*, unsigned long, unsigned long, unsigned long, const char*)
{
    HostHandle* h = FileHandle(file);
    struct stat st;
    if (!h || fstat(h->fd, &st) != 0 || st.st_size == 0)
        return 0;
    int fd = dup(h->fd);
    return fd < 0 ? 0 : NewHandle(fd);
}

extern "C" void* MapViewOfFile(void* map, unsigned long, unsigned long, unsigned long, unsigned long)
{
    HostHandle* h = FileHandle(map);
    struct stat st;
    if (!h || fstat(h->fd, &st) != 0)
        return 0;
    void* p = mmap(0, st.st_size, PROT_READ, MAP_PRIVATE, h->fd, 0);
    if (p == MAP_FAILED)
        return 0;
    View* v = new View;
    v->p = p;
    v->size = st.st_size;
    v->next = g_views;
    g_views = v;
    return p;
}

extern "C" int UnmapViewOfFile(const void* p)
{
    for (View** v = &g_views; *v; v = &(*v)->next)
        if ((*v)->p == p) {
            View* dead = *v;
            *v = dead->next;
            munmap(dead->p, dead->size);
            delete dead;
            return 1;
        }
    return 0;
}

extern "C" int DeleteFileA(const char* path) { return path && remove_5FCC3E(path) == 0; }

// WIN32_FIND_DATAA: attributes, three FILETIMEs, size high and low, two reserved, name at 0x2C
static int NextFind(Search* s, void* out)
{
    if (s->next >= s->files.size())
        return 0;
    const Found& f = s->files[s->next++];
    unsigned* d = (unsigned*)out;
    memset(d, 0, 0x140);
    d[0] = Attributes(f.st);
    long t[3] = { (long)f.st.st_ctime, (long)f.st.st_atime, (long)f.st.st_mtime };
    for (int i = 0; i < 3; i++) {
        unsigned long long ft = ((unsigned long long)t[i] + 11644473600ULL) * 10000000ULL;
        d[1 + i * 2] = (unsigned)ft;
        d[2 + i * 2] = (unsigned)(ft >> 32);
    }
    d[7] = (unsigned)((unsigned long long)f.st.st_size >> 32);
    d[8] = (unsigned)f.st.st_size;
    strcpy((char*)out + 0x2c, f.name.c_str());
    return 1;
}

extern "C" void* FindFirstFileA(const char* spec, void* out)
{
    Search* s = Start(spec);
    if (!s)
        return (void*)-1;
    NextFind(s, out);
    return s;
}

extern "C" int FindNextFileA(void* h, void* out) { return h && h != (void*)-1 ? NextFind((Search*)h, out) : 0; }

extern "C" int FindClose(void* h)
{
    if (!h || h == (void*)-1)
        return 0;
    delete (Search*)h;
    return 1;
}

// Windows guarantees the closing separator
extern "C" unsigned long GetTempPathA(unsigned long n, char* buf)
{
    const char* t = getenv("TMPDIR");
    std::string s(t && *t ? t : "/tmp");
    if (s[s.size() - 1] != '/')
        s += '/';
    if (s.size() + 1 > n)
        return s.size() + 1;
    strcpy(buf, s.c_str());
    return s.size();
}

extern "C" unsigned GetTempFileNameA(const char* path, const char* prefix, unsigned unique, char* name)
{
    std::string dir = HostPath(path);
    if (dir.empty())
        dir = ".";
    if (dir[dir.size() - 1] != '/')
        dir += '/';
    if (dir.size() + 12 > 260)
        return 0;
    unsigned n = unique ? unique & 0xffff : (unsigned)(time(0) ^ getpid()) & 0xffff;
    for (int tries = 0; tries < 0xffff; tries++, n = (n + 1) & 0xffff) {
        if (!n)
            continue;
        sprintf(name, "%s%.3s%X.TMP", dir.c_str(), prefix, n);
        if (unique)
            return n;
        int fd = open(name, O_CREAT | O_EXCL | O_RDWR | O_CLOEXEC, 0600);
        if (fd >= 0) {
            close(fd);
            return n;
        }
        if (errno != EEXIST)
            return 0;
    }
    return 0;
}

// ---- the archive and save-file reader (ui/tu_4BE0F0.cpp): the other forms callers declare
int sub_4BE760(char* path, int flags);
int sub_4BE7E0(char* path, int flags, int mode);
int sub_4BE860(int fd);
int sub_4BE700(int fd, int size);
void sub_4BE950(int fd, void* buf, int n);
void sub_4BE980(int fd, void* buf, int n);
void sub_4BEBD0(int fd, void* buf, int n);
int rge_open_4BE760(char* path, int flags) { return sub_4BE760(path, flags); }
static int (*const Close)(int) = sub_4BE860;   // before the variadic form makes it ambiguous
void rge_close_4BE860(int fd) { Close(fd); }
int sub_4BE860(int fd, ...) { return Close(fd); }
void rge_read_4BE980(int fd, void* buf, int n) { sub_4BE980(fd, buf, n); }
void sub_4BE950(void* fd, void* buf, int n) { sub_4BE950((int)(long)fd, buf, n); }
void sub_4BEBD0(void* fd, void* buf, int n) { sub_4BEBD0((int)(long)fd, buf, n); }
int CArchiveSection(int fd, int size) CNAME("sub_4BE700");
int CArchiveSection(int fd, int size) { return sub_4BE700(fd, size); }

int M_443960();
int sub_443960() { return M_443960(); }

// 0x5ED91B, the game's inflater, is an x86 coroutine: zlib does the same job (as in
// host/overrides.c for the lifted build). Lengths come back as consumed / produced.
// 0: call again, -1: end of stream, -2: corrupt. The state block is zeroed when fresh and
// just freed when done, so the whole z_stream and what it allocates live inside it.
struct InflateState {
    int live;
    size_t used;
    z_stream z;
    char heap[0x10000];   // zlib asks for about 40 KB
};

int sub_5ED915() { return sizeof(InflateState); }

static void* InflateAlloc(void* state, unsigned n, unsigned size)
{
    InflateState* s = (InflateState*)state;
    size_t want = ((size_t)n * size + 15) & ~(size_t)15;
    size_t at = (s->used + 15) & ~(size_t)15;
    if (at + want > sizeof(s->heap) - 16)
        return 0;
    s->used = at + want;
    return (void*)(((size_t)s->heap + 15 & ~(size_t)15) + at);
}

static void InflateFree(void*, void*) {}

int sub_5ED91B(long src, int src_off, int* src_len, long dst, int dst_off, int* dst_len, long state, int)
{
    InflateState* s = (InflateState*)state;
    if (!s->live) {
        s->z.zalloc = InflateAlloc;
        s->z.zfree = InflateFree;
        s->z.opaque = s;
        if (inflateInit2(&s->z, -15) != Z_OK)
            return -2;
        s->live = 1;
    }
    s->z.next_in = (Bytef*)src + src_off;
    s->z.avail_in = *src_len;
    s->z.next_out = (Bytef*)dst + dst_off;
    s->z.avail_out = *dst_len;
    int r = inflate(&s->z, Z_NO_FLUSH);
    *src_len -= s->z.avail_in;
    *dst_len -= s->z.avail_out;
    return r == Z_STREAM_END ? -1 : r == Z_OK || r == Z_BUF_ERROR ? 0 : -2;
}
