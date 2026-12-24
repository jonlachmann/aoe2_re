// The network seam: everything the game asks of DirectPlay (dplayx.dll), COM and Winsock.
//
// DirectPlay 4 over TCP/IP, as far as the game uses it: objects with the interfaces of game/dplay.hpp
// that speak Microsoft's published protocol [MC-DPL4CS]. The game's own code (game/Com_hand.cpp,
// tlobbyhandler.cpp) does the rest: acknowledging, resending, turns, checksums.
//
// The protocol in short. Every program listens on one TCP and one UDP port between 2300 and 2400; a
// host also on 47624, where searches arrive. System messages go over TCP, each on a connection the
// sender opened to the receiver's port, and carry that port of the sender, so that answers find it.
// The game's messages go over UDP, straight from player to player. Each program is a "system player";
// the game's players belong to one. The host gives out the ids and tells everybody about a newcomer.
// An address 0.0.0.0 in a message means "the machine this came from".
//
// As in DirectPlay a thread of its own serves the network, so a machine that is loading still answers.
// One lock per object guards everything; callbacks into the game run without it, on the game's thread.
//
// AOE_NET_LOG=1 writes what happens to standard error.
#define __stdcall
#include "game/dplay.hpp"
#include <arpa/inet.h>
#include <deque>
#include <errno.h>
#include <fcntl.h>
#include <ifaddrs.h>
#include <map>
#include <net/if.h>
#include <netdb.h>
#include <netinet/in.h>
#include <netinet/tcp.h>
#include <poll.h>
#include <pthread.h>
#include <set>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <string>
#include <sys/socket.h>
#include <sys/time.h>
#include <time.h>
#include <unistd.h>
#include <vector>

enum {
    DPOK = 0,
    DPERR_ALREADYINITIALIZED = (int)0x88770005,
    DPERR_BUFFERTOOSMALL = (int)0x8877001e,
    DPERR_CANTCREATESESSION = (int)0x88770046,
    DPERR_INVALIDPLAYER = (int)0x88770096,
    DPERR_NOCONNECTION = (int)0x887700aa,
    DPERR_NOMESSAGES = (int)0x887700be,
    DPERR_NOSESSIONS = (int)0x887700dc,
    DPERR_TIMEOUT = (int)0x887700f0,
    DPERR_UNAVAILABLE = (int)0x887700fa,
    DPERR_NONEWPLAYERS = (int)0x8877014a,
    DPERR_INVALIDPARAMS = (int)0x80070057,
    DP_E_NOINTERFACE = (int)0x80004002,
    REGDB_E_CLASSNOTREG = (int)0x80040154
};

typedef unsigned char Byte;
typedef std::string Bytes;

// GUIDs as they lie in memory
static const Byte IID_DP1[16] = { 0xa0, 0xe9, 0x54, 0x54, 0x65, 0xdb, 0xce, 0x11, 0x92, 0x1c, 0, 0xaa, 0, 0x6c, 0x49, 0x72 };
static const Byte IID_DP4A[16] = { 0x30, 0xc5, 0xb1, 0x0a, 0x45, 0x47, 0xd1, 0x11, 0xa7, 0xa1, 0, 0, 0xf8, 0x03, 0xab, 0xfc };
static const Byte IID_LOBBY2A[16] = { 0x80, 0xaf, 0xb4, 0x1b, 0x03, 0xa3, 0xd0, 0x11, 0x9c, 0x4f, 0, 0xa0, 0xc9, 0x05, 0x42, 0x5e };
static const Byte CLSID_DP[16] = { 0x20, 0x6d, 0xeb, 0xd1, 0x23, 0x89, 0xd0, 0x11, 0x9d, 0x97, 0, 0xa0, 0xc9, 0x0a, 0x43, 0xcb };
static const Byte SP_TCPIP[16] = { 0xe0, 0x5e, 0xe9, 0x36, 0x77, 0x85, 0xcf, 0x11, 0x96, 0x0c, 0, 0x80, 0xc7, 0x53, 0x4e, 0x82 };
static const Byte AID_INET[16] = { 0xa0, 0x4d, 0xa5, 0xc4, 0xaf, 0xe0, 0xcf, 0x11, 0x9c, 0x4e, 0, 0xa0, 0xc9, 0x05, 0x42, 0x5e };
static bool Same(const void* a, const void* b) { return !memcmp(a, b, 16); }

static unsigned Now()
{
    timespec t;
    clock_gettime(CLOCK_MONOTONIC, &t);
    return (unsigned)(t.tv_sec * 1000ULL + t.tv_nsec / 1000000);
}

static int Setting(const char* name, int none)
{
    const char* v = getenv(name);
    return v ? atoi(v) : none;
}
// For tests: AOE_NET_PORT moves the port searches go to, so that several sets of games can run side by side;
// AOE_NET_LOSS=PERCENT drops that many datagrams, AOE_NET_DELAY=MS holds each back for half to one and a half times that.
static const int HOST_PORT = Setting("AOE_NET_PORT", 47624), LOSS = Setting("AOE_NET_LOSS", 0), DELAY = Setting("AOE_NET_DELAY", 0);

static void Log(const char* fmt, ...)
{
    static const bool on = getenv("AOE_NET_LOG") != 0;
    if (!on)
        return;
    char text[400];
    va_list ap;
    va_start(ap, fmt);
    vsnprintf(text, sizeof text, fmt, ap);
    va_end(ap);
    fprintf(stderr, "net %u: %s\n", Now() % 1000000, text);
}

struct Lock {
    pthread_mutex_t* m;
    Lock(pthread_mutex_t* mutex) : m(mutex) { pthread_mutex_lock(m); }
    ~Lock() { pthread_mutex_unlock(m); }
};

struct Addr {
    unsigned ip;                  // both in network byte order; ip 0 = the machine that said it
    unsigned short port;
    Addr() : ip(0), port(0) {}
    Addr(unsigned i, unsigned short p) : ip(i), port(p) {}
    bool operator==(const Addr& o) const { return ip == o.ip && port == o.port; }
    Bytes Text() const
    {
        char t[32], n[INET_ADDRSTRLEN];
        in_addr a = { ip };
        snprintf(t, sizeof t, "%s:%d", inet_ntop(AF_INET, &a, n, sizeof n), ntohs(port));
        return t;
    }
};
static bool Loopback(unsigned ip) { return (ntohl(ip) >> 24) == 127; }

// ---- messages ----

enum { SIGNATURE = 0x79616c70, TOKEN = 0xFAB00000u, SIZE_MASK = 0xFFFFF, OUR_VERSION = 11 };   // "play"; DirectX 6.1a
enum {
    M_SESSIONS_REPLY = 1, M_SESSIONS = 2, M_ENUM_PLAYERS = 4, M_REQUEST_ID = 5, M_REQUEST_REPLY = 7, M_CREATE_PLAYER = 8,
    M_DELETE_PLAYER = 0xb, M_ADD_FORWARD_REQUEST = 0x13, M_PING = 0x16, M_PING_REPLY = 0x17, M_YOU_ARE_DEAD = 0x18,
    M_DESC_CHANGED = 0x1a, M_ADD_FORWARD_REPLY = 0x24, M_PLAYERS_REPLY = 0x29, M_ADD_FORWARD = 0x2e,
    M_ADD_FORWARD_ACK = 0x2f, M_I_AM_HOST = 0x35, M_CREATE_VERIFY = 0x38
};
enum { PL_SYSTEM = 1, PL_HOST = 2, PL_GROUP = 4, PL_LOCAL = 8 };                  // player flags
enum { SF_NO_NEW_PLAYERS = 1, SF_MIGRATE_HOST = 4, SF_JOIN_DISABLED = 0x20, SF_KEEP_ALIVE = 0x40 };   // session flags
enum { FIRST_PORT = 2300, LAST_PORT = 2400, HEADER = 20, BIGGEST = 3999 };    // BIGGEST: the game's buffer

struct Writer {
    Bytes b;
    Writer(int command)           // the 28 bytes in front of every system message; Finish fills in size and port
    {
        b.assign(HEADER, 0);
        U32(SIGNATURE);
        U32(OUR_VERSION | command << 16);
    }
    void Raw(const void* p, size_t n) { b.append((const char*)p, n); }
    void U32(unsigned v) { Raw(&v, 4); }
    void Set(size_t at, unsigned v) { memcpy(&b[at], &v, 4); }
    unsigned Here() const { return (unsigned)b.size() - HEADER; }   // offsets count from the signature
    void Wide(const Bytes& s)     // UTF-16 with its end; the game's text is one byte a letter
    {
        for (size_t i = 0; i <= s.size(); i++) {
            Byte two[2] = { i < s.size() ? (Byte)s[i] : (Byte)0, 0 };
            Raw(two, 2);
        }
    }
    void Address(const Addr& a)
    {
        Byte s[16] = { 2 };
        memcpy(s + 2, &a.port, 2);
        memcpy(s + 4, &a.ip, 4);
        Raw(s, 16);
    }
};

struct Reader {
    const Byte* p;
    size_t n, at;
    bool ok;
    Reader(const Byte* data, size_t size, size_t from = 0) : p(data), n(size), at(from), ok(from <= size) {}
    bool Has(size_t k)
    {
        if (!ok || k > n - at)
            ok = false;
        return ok;
    }
    unsigned U32()
    {
        unsigned v = 0;
        if (Has(4)) {
            memcpy(&v, p + at, 4);
            at += 4;
        }
        return v;
    }
    void Raw(void* out, size_t k)
    {
        if (Has(k)) {
            memcpy(out, p + at, k);
            at += k;
        } else
            memset(out, 0, k);
    }
    void Skip(size_t k)
    {
        if (Has(k))
            at += k;
    }
    Bytes Wide()
    {
        Bytes s;
        while (Has(2)) {
            unsigned c = p[at] | p[at + 1] << 8;
            at += 2;
            if (!c)
                break;
            s += c < 256 ? (char)c : '?';
        }
        if (s.size() > 120)       // the game keeps names in 128 bytes
            s.resize(120);
        return s;
    }
    Addr Address(unsigned from)
    {
        Byte s[16];
        Raw(s, 16);
        Addr a;
        memcpy(&a.port, s + 2, 2);
        memcpy(&a.ip, s + 4, 4);
        if (!a.ip)
            a.ip = from;
        return a;
    }
};

struct Player {
    int id, flags, system;        // system: the system player of its machine
    unsigned version;
    Bytes shortName, longName;
    Addr tcp, udp;
    unsigned heard, pings;        // of a system player: when we last heard from the machine, unanswered pings
    bool local;
    Player() : id(0), flags(0), system(0), version(OUR_VERSION), heard(Now()), pings(0), local(false) {}
};

struct Session {
    DPSESSIONDESC2 desc;          // no pointers in it: name beside it
    Bytes name;
    Addr host;
    unsigned seen;
};

// one message waiting for the game. Type 0 is a player's; others are DirectPlay's own (from id 0).
struct Waiting {
    int type, from, to, id;
    unsigned current;
    Bytes data, shortName, longName;
};

// DPMSG_CREATEPLAYERORGROUP; the game's view of it is T429A50Msg in Com_hand.cpp
struct SystemMessage {
    unsigned type;
    int playerType, id, current;
    void* data;
    int dataSize;
    DPNAME name;
    int parent, flags;
};

struct Conn {
    int fd;
    bool ours, connecting;        // ours: we opened it, and write to it; others only bring messages
    Addr peer;                    // the port the other side listens on (0 until it says so)
    Bytes in, out;
    unsigned since;
};

static void Prepare(int fd)
{
    int on = 1;
    fcntl(fd, F_SETFL, fcntl(fd, F_GETFL) | O_NONBLOCK);
    fcntl(fd, F_SETFD, FD_CLOEXEC);
#ifdef SO_NOSIGPIPE
    setsockopt(fd, SOL_SOCKET, SO_NOSIGPIPE, &on, sizeof on);
#endif
}

static sockaddr_in ToSock(const Addr& a)
{
    sockaddr_in s;
    memset(&s, 0, sizeof s);
    s.sin_family = AF_INET;
    s.sin_port = a.port;
    s.sin_addr.s_addr = a.ip;
    return s;
}

static int Listen(int type, int first, int last, bool shared, unsigned short* port)
{
    for (int p = first; p <= last; p++) {
        int fd = socket(AF_INET, type, 0), on = 1;
        if (fd < 0)
            return -1;
        Prepare(fd);
        if (type == SOCK_STREAM || shared)
            setsockopt(fd, SOL_SOCKET, SO_REUSEADDR, &on, sizeof on);
#ifdef SO_REUSEPORT
        if (shared)
            setsockopt(fd, SOL_SOCKET, SO_REUSEPORT, &on, sizeof on);   // two hosts on one machine both hear a broadcast
#endif
        if (type == SOCK_DGRAM) {
            int big = 256 * 1024;
            setsockopt(fd, SOL_SOCKET, SO_BROADCAST, &on, sizeof on);
            setsockopt(fd, SOL_SOCKET, SO_RCVBUF, &big, sizeof big);
        }
        sockaddr_in s = ToSock(Addr(INADDR_ANY, htons((unsigned short)p)));
        if (!bind(fd, (sockaddr*)&s, sizeof s) && (type != SOCK_STREAM || !listen(fd, 16))) {
            *port = s.sin_port;
            return fd;
        }
        close(fd);
    }
    return -1;
}

typedef int (*SessionCallback)(DPSESSIONDESC2*, unsigned*, unsigned, void*);
typedef int (*PlayerCallback)(int, int, DPNAME*, unsigned, void*);

class DirectPlay4 : public IDirectPlay4A {
    // The first version's interface, which the game asks for to close the game to newcomers.
    struct First : public IDirectPlay1 {
        DirectPlay4* dp;
        int QueryInterface(void* iid, void* out) { return dp->QueryInterface(iid, out); }
        int AddRef() { return dp->AddRef(); }
        int Release() { return dp->Release(); }
        void s0c() {} void s10() {} void s14() {} void s18() {} void s1c() {} void s20() {} void s24() {}
        int EnableNewPlayers(int enable) { return dp->Enable(enable); }
    } first;

    int refs;
    pthread_mutex_t mutex;
    pthread_cond_t changed;
    pthread_t thread;
    bool running, stop;
    int wake[2];
    int tcp, udp, hostTcp, hostUdp;                    // sockets, -1 = closed
    unsigned short tcpPort, udpPort;
    std::vector<Conn*> conns;

    Addr target;                                       // where to look for games; ip 0 = everywhere near
    std::vector<Session> found;
    bool searching;                                    // keep asking
    unsigned searchEvery, searched;
    Byte searchApp[16];

    bool open, host;
    DPSESSIONDESC2 desc;
    Bytes name;
    int me, hostId;                                    // system players: ours, the host's
    std::map<int, Player> players;
    std::deque<Waiting> queue;
    unsigned nextIndex, nextUnique;
    int askResult, askId;                              // answer to what the game's thread waits for
    bool asked;
    struct Joining { Addr to; std::set<int> waiting; unsigned since; };
    std::map<int, Joining> joining;                    // host: newcomers whose arrival the others still confirm

public:
    DirectPlay4() : refs(1), running(false), stop(false), tcp(-1), udp(-1), hostTcp(-1), hostUdp(-1), tcpPort(0), udpPort(0),
        searching(false), searchEvery(0), searched(0), open(false), host(false), me(0), hostId(0), nextIndex(0), nextUnique(0),
        askResult(0), askId(0), asked(false)
    {
        first.dp = this;
        target.port = htons(HOST_PORT);
        pthread_mutex_init(&mutex, 0);
        pthread_cond_init(&changed, 0);
        memset(&desc, 0, sizeof desc);
        wake[0] = wake[1] = -1;
    }
    virtual ~DirectPlay4()
    {
        Leave();
        if (running) {
            {
                Lock l(&mutex);
                stop = true;
            }
            Wake();
            pthread_join(thread, 0);
            for (size_t i = 0; i < conns.size(); i++) {
                close(conns[i]->fd);
                delete conns[i];
            }
            close(tcp);
            close(udp);
            close(wake[0]);
            close(wake[1]);
        }
        pthread_cond_destroy(&changed);
        pthread_mutex_destroy(&mutex);
    }

    // ---- the interface ----
    int QueryInterface(void* iid, void* out)
    {
        void* r = Same(iid, IID_DP4A) ? (void*)(IDirectPlay4A*)this : Same(iid, IID_DP1) ? (void*)(IDirectPlay1*)&first : 0;
        *(void**)out = r;
        if (!r)
            return DP_E_NOINTERFACE;
        AddRef();
        return DPOK;
    }
    int AddRef() { return __sync_add_and_fetch(&refs, 1); }
    int Release()
    {
        int n = __sync_sub_and_fetch(&refs, 1);
        if (!n)
            delete this;
        return n;
    }
    int Close()
    {
        Leave();
        return DPOK;
    }

    // "host name or address" from the lobby object below; empty = search the local network
    int InitializeConnection(void* address, unsigned)
    {
        const Byte* a = (const Byte*)address;
        size_t at = 0, end = 20;
        Bytes where;
        for (int chunk = 0; chunk < 8 && at + 20 <= end; chunk++) {        // GUID, size, data; the first says the whole size
            unsigned size;
            memcpy(&size, a + at + 16, 4);
            if (!chunk && size == 4)
                memcpy(&end, a + 20, 4), end &= 0xffff;
            if (Same(a + at, AID_INET))
                where.assign((const char*)a + at + 20, size);
            at += 20 + size;
        }
        where = where.c_str();
        while (!where.empty() && where[0] == ' ')
            where.erase(0, 1);
        while (!where.empty() && where[where.size() - 1] == ' ')
            where.erase(where.size() - 1);
        unsigned ip = 0;
        if (!where.empty()) {
            addrinfo hint, *list = 0;
            memset(&hint, 0, sizeof hint);
            hint.ai_family = AF_INET;
            hint.ai_socktype = SOCK_STREAM;
            if (getaddrinfo(where.c_str(), 0, &hint, &list) || !list) {
                Log("no such machine: %s", where.c_str());
                ip = INADDR_NONE;
            } else
                ip = ((sockaddr_in*)list->ai_addr)->sin_addr.s_addr;
            if (list)
                freeaddrinfo(list);
        }
        Lock l(&mutex);
        target.ip = ip;
        found.clear();
        return DPOK;             // a wrong name shows as "no games found", as an address where nobody hosts does
    }

    int EnumSessions(DPSESSIONDESC2* want, unsigned timeout, void* callback, void* context, unsigned flags)
    {
        enum { ASYNC = 0x10, STOP = 0x20 };
        std::vector<Session> list;
        {
            Lock l(&mutex);
            if (flags & STOP) {
                searching = false;
                return DPOK;
            }
            if (!Start())
                return DPERR_UNAVAILABLE;
            memcpy(searchApp, &want->app, 16);
            if (!timeout)
                timeout = 5000;
            if (flags & ASYNC) {  // what is known now; the thread goes on asking
                if (!searching)
                    Search();
                searching = true;
                searchEvery = timeout < 1000 ? 1000 : timeout;
            } else {
                found.clear();
                unsigned start = Now(), again = start + 1000;
                Search();
                while (Now() - start < timeout && !(target.ip && !found.empty())) {   // one machine asked: its answer is all
                    WaitFor(50);
                    if (Now() >= again) {
                        Search();
                        again += 1000;
                    }
                }
            }
            unsigned keep = (flags & ASYNC) ? searchEvery * 3 + 500 : ~0u;
            for (size_t i = 0; i < found.size(); i++)
                if (Now() - found[i].seen <= keep)
                    list.push_back(found[i]);
        }
        SessionCallback call = (SessionCallback)callback;
        for (size_t i = 0; i < list.size(); i++) {
            list[i].desc.name = (char*)list[i].name.c_str();
            list[i].desc.password = 0;
            if (!call(&list[i].desc, &timeout, 0, context))
                return DPOK;
        }
        call(0, &timeout, 1, context);                 // that was all
        return DPOK;
    }

    int Open(DPSESSIONDESC2* d, unsigned flags)
    {
        Lock l(&mutex);
        if (open)
            return DPERR_ALREADYINITIALIZED;
        if (!Start())
            return DPERR_NOCONNECTION;
        searching = false;
        return (flags & 2) ? Host(d) : Join(d);
    }

    int CreatePlayer(int* id, DPNAME* n, void*, void*, unsigned, unsigned)
    {
        Lock l(&mutex);
        if (!open)
            return DPERR_NOCONNECTION;
        Player p;
        if (host) {
            if (desc.curPlayers >= desc.maxPlayers && desc.maxPlayers)
                return DPERR_NONEWPLAYERS;
            p.id = NewId();
        } else {
            Writer w(M_REQUEST_ID);
            w.U32(PL_LOCAL);
            int r = Ask(HostAddr(), w);
            if (r)
                return r;
            p.id = askId;
        }
        p.flags = PL_LOCAL;
        p.system = me;
        p.local = true;
        if (n && n->shortName)
            p.shortName = n->shortName;
        if (n && n->longName)
            p.longName = n->longName;
        players[p.id] = p;
        Writer w(M_CREATE_PLAYER);
        w.U32(0);
        w.U32(p.id);
        w.U32(0);
        w.U32(28);
        w.U32(0);
        Pack(w, p);
        w.Raw("\0\0\0\0\0", 6);
        ToMachines(w);
        Count();
        *id = p.id;
        Log("our player %08x '%s'", p.id, p.shortName.c_str());
        return DPOK;
    }

    int DestroyPlayer(int id)
    {
        Lock l(&mutex);
        std::map<int, Player>::iterator i = players.find(id);
        if (i == players.end() || !i->second.local)
            return DPERR_INVALIDPLAYER;
        Announce(id);
        players.erase(i);
        Count();
        return DPOK;
    }

    int EnumPlayers(void*, void* callback, void* context, int)
    {
        std::vector<Player> list;
        {
            Lock l(&mutex);
            for (std::map<int, Player>::iterator i = players.begin(); i != players.end(); ++i)
                if (!(i->second.flags & PL_SYSTEM))
                    list.push_back(i->second);
        }
        for (size_t i = 0; i < list.size(); i++) {
            DPNAME n = { sizeof(DPNAME), 0, (char*)list[i].shortName.c_str(), (char*)list[i].longName.c_str() };
            if (!((PlayerCallback)callback)(list[i].id, 1, &n, list[i].local ? 8 : 16, context))
                break;
        }
        return DPOK;
    }

    int GetCaps(void* caps, int)
    {
        DPCAPS* c = (DPCAPS*)caps;
        c->flags = 0x40;          // guaranteed delivery exists
        c->rest[0] = 65479;       // biggest message
        c->rest[1] = 0;
        c->rest[2] = 65536;       // players
        c->rest[3] = 0;           // speed: unknown
        c->rest[4] = 500;         // latency, ms: DirectPlay's own guess for TCP/IP
        c->rest[5] = 65536;
        c->rest[6] = HEADER;
        c->rest[7] = 5000;
        return DPOK;
    }
    int GetPlayerCaps(int, void* caps, int flags) { return GetCaps(caps, flags); }

    int GetMessageCount(int, unsigned* count)
    {
        Lock l(&mutex);
        *count = (unsigned)queue.size();
        return DPOK;
    }

    int GetPlayerName(int id, void* out, unsigned* size)
    {
        Lock l(&mutex);
        std::map<int, Player>::iterator i = players.find(id);
        if (i == players.end())
            return DPERR_INVALIDPLAYER;
        const Bytes &s = i->second.shortName, &g = i->second.longName;
        unsigned need = (unsigned)(sizeof(DPNAME) + s.size() + g.size() + 2);
        if (!out || *size < need) {
            *size = need;
            return DPERR_BUFFERTOOSMALL;
        }
        DPNAME* n = (DPNAME*)out;
        n->size = sizeof(DPNAME);
        n->flags = 0;
        n->shortName = (char*)(n + 1);
        n->longName = n->shortName + s.size() + 1;
        strcpy(n->shortName, s.c_str());
        strcpy(n->longName, g.c_str());
        *size = need;
        return DPOK;
    }

    int GetSessionDesc(void* out, unsigned* size)
    {
        Lock l(&mutex);
        if (!open)
            return DPERR_NOCONNECTION;
        unsigned need = (unsigned)(sizeof desc + name.size() + 1);
        if (!out || *size < need) {
            *size = need;
            return DPERR_BUFFERTOOSMALL;
        }
        DPSESSIONDESC2* d = (DPSESSIONDESC2*)out;
        *d = desc;
        d->name = (char*)(d + 1);
        d->password = 0;
        strcpy(d->name, name.c_str());
        return DPOK;
    }

    int Receive(int* from, int* to, unsigned flags, void* data, unsigned* size)
    {
        enum { PEEK = 8 };
        Lock l(&mutex);
        if (queue.empty())
            return DPERR_NOMESSAGES;
        const Waiting& w = queue.front();
        unsigned need = (unsigned)(!w.type ? w.data.size() : w.type == 0x31 || w.type == 0x101 ? 4
            : sizeof(SystemMessage) + w.shortName.size() + w.longName.size() + 2);
        *from = w.from;
        *to = w.to;
        if (!data || *size < need) {
            *size = need;
            return DPERR_BUFFERTOOSMALL;
        }
        *size = need;
        if (!w.type)
            memcpy(data, w.data.data(), need);
        else if (need == 4)
            memcpy(data, &w.type, 4);
        else {
            SystemMessage* m = (SystemMessage*)data;
            memset(m, 0, sizeof *m);
            m->type = w.type;
            m->playerType = 1;    // a player, not a group
            m->id = w.id;
            m->current = w.current;
            m->name.size = sizeof(DPNAME);
            m->name.shortName = (char*)(m + 1);
            m->name.longName = m->name.shortName + w.shortName.size() + 1;
            strcpy(m->name.shortName, w.shortName.c_str());
            strcpy(m->name.longName, w.longName.c_str());
        }
        if (!(flags & PEEK))
            queue.pop_front();
        return DPOK;
    }

    int Send(int from, int to, unsigned flags, void* data, unsigned size)
    {
        Lock l(&mutex);
        if (!open)
            return DPERR_NOCONNECTION;
        if (to) {
            std::map<int, Player>::iterator i = players.find(to);
            if (i == players.end())
                return DPERR_INVALIDPLAYER;
            SendTo(i->second, from, flags, data, size);
            return DPOK;
        }
        for (std::map<int, Player>::iterator i = players.begin(); i != players.end(); ++i)
            if (!(i->second.flags & PL_SYSTEM) && i->first != from)
                SendTo(i->second, from, flags, data, size);
        return DPOK;
    }

    int CancelMessage(int, int) { return DPOK; }      // nothing waits: every Send is done when it returns

    void s0c() {} void s14() {} void s1c() {} void s20() {} void s28() {} void s2c() {} void s3c() {} void s40() {}
    void s48() {} void s50() {} void s5c() {} void s6c() {} void s70() {} void s74() {} void s78() {} void s7c() {}
    void s80() {} void s84() {} void s88() {} void s8c() {} void s90() {} void s94() {} void s9c() {} void sa0() {}
    void sa4() {} void sa8() {} void sac() {} void sb0() {} void sb4() {} void sb8() {} void sbc() {} void sc0() {}
    void sc4() {} void sc8() {}

private:
    int Enable(int enable)
    {
        Lock l(&mutex);
        if (!open)
            return DPERR_NOCONNECTION;
        if (host) {
            unsigned was = desc.flags;
            desc.flags = enable ? was & ~SF_NO_NEW_PLAYERS : was | SF_NO_NEW_PLAYERS;
            if (was != desc.flags) {
                Writer w(M_DESC_CHANGED);
                w.U32(0);
                w.U32(20 + 80);
                w.U32(0);
                WriteDesc(w);
                w.Wide(name);
                ToMachines(w);
            }
        }
        return DPOK;
    }

    // ---- from here on the lock is held ----
    bool Start()                  // the sockets and the thread, at the first use
    {
        if (running)
            return true;
        tcp = Listen(SOCK_STREAM, FIRST_PORT, LAST_PORT, false, &tcpPort);
        udp = Listen(SOCK_DGRAM, FIRST_PORT, LAST_PORT, false, &udpPort);
        if (tcp < 0 || udp < 0 || pipe(wake)) {
            Log("no free port between %d and %d", FIRST_PORT, LAST_PORT);
            if (tcp >= 0)
                close(tcp);
            if (udp >= 0)
                close(udp);
            tcp = udp = -1;
            return false;
        }
        Prepare(wake[0]);
        Prepare(wake[1]);
        stop = false;
        running = !pthread_create(&thread, 0, Thread, this);
        Log("listening on tcp %d, udp %d", ntohs(tcpPort), ntohs(udpPort));
        return running;
    }
    void Wake()
    {
        if (wake[1] >= 0 && write(wake[1], "", 1) < 0) {
        }
    }
    void WaitFor(int ms)          // gives the lock away until something happened, or that long
    {
        timeval n;
        gettimeofday(&n, 0);
        long long us = n.tv_usec + ms * 1000LL;
        timespec t;
        t.tv_sec = n.tv_sec + us / 1000000;
        t.tv_nsec = us % 1000000 * 1000;
        pthread_cond_timedwait(&changed, &mutex, &t);
    }

    int Host(DPSESSIONDESC2* d)
    {
        unsigned short port;
        hostUdp = Listen(SOCK_DGRAM, HOST_PORT, HOST_PORT, true, &port);
        hostTcp = Listen(SOCK_STREAM, HOST_PORT, HOST_PORT, true, &port);
        if (hostUdp < 0) {
            Log("port %d is taken: nobody could find this game", HOST_PORT);
            CloseHostSockets();
            return DPERR_CANTCREATESESSION;
        }
        desc = *d;
        name = d->name ? d->name : "";
        desc.size = 80;
        desc.name = desc.password = 0;
        desc.curPlayers = 0;
        arc4random_buf(&desc.inst, 16);
        desc.reserved1 = arc4random();                 // ids are masked with it
        desc.reserved2 = 0;
        nextIndex = nextUnique = 0;
        open = host = true;
        AddSelf(NewId(), PL_HOST);
        Wake();
        Log("hosting '%s', %d players", name.c_str(), desc.maxPlayers);
        return DPOK;
    }

    int Join(DPSESSIONDESC2* d)
    {
        size_t k = 0;
        while (k < found.size() && !Same(&found[k].desc.inst, &d->inst))
            k++;
        if (k == found.size())
            return DPERR_NOSESSIONS;
        Session s = found[k];
        Writer w(M_REQUEST_ID);
        w.U32(PL_SYSTEM | PL_LOCAL);
        int r = Ask(s.host, w);
        if (r)
            return r;
        desc = s.desc;
        name = s.name;
        host = false;
        AddSelf(askId, 0);
        Writer f(M_ADD_FORWARD_REQUEST);
        f.U32(0);
        f.U32(me);
        f.U32(0);
        f.U32(28);
        size_t at = f.b.size();
        f.U32(0);
        Pack(f, players[me]);
        f.Set(at, f.Here());
        f.Wide("");
        f.U32(Now());
        r = Ask(s.host, f, 20000);                     // the host first waits for the others, up to 15 s
        if (r) {
            players.clear();
            me = 0;
            return r;
        }
        Log("joined '%s' as %08x", name.c_str(), me);
        return DPOK;
    }

    int Ask(const Addr& to, Writer& w, unsigned limit = 5000)   // send and wait for the answer
    {
        asked = false;
        askResult = 0;
        unsigned start = Now();
        Post(to, w);
        while (!asked) {
            if (Now() - start > limit)
                return DPERR_TIMEOUT;
            if (Failed(to))
                return DPERR_NOSESSIONS;
            WaitFor(50);
        }
        return askResult;
    }
    void Answer(int result)
    {
        asked = true;
        askResult = result;
    }

    int NewId()                   // [MC-DPL4CS] 3.2.5.4
    {
        int id;
        do
            id = (int)((++nextUnique << 16 | (nextIndex++ & 0xffff)) ^ desc.reserved1);
        while (!id || players.count(id));
        return id;
    }
    void AddSelf(int id, int flags)
    {
        me = id;
        if (flags & PL_HOST)
            hostId = id;
        Player p;
        p.id = p.system = id;
        p.flags = PL_SYSTEM | PL_GROUP | PL_LOCAL | flags;
        p.local = true;
        players[id] = p;
    }
    void Count()
    {
        unsigned n = 0;
        for (std::map<int, Player>::iterator i = players.begin(); i != players.end(); ++i)
            n += !(i->second.flags & PL_SYSTEM);
        desc.curPlayers = n;
    }
    Addr HostAddr() { return players.count(hostId) ? players[hostId].tcp : Addr(); }

    void Leave()
    {
        Lock l(&mutex);
        searching = false;
        if (!open)
            return;
        std::vector<int> mine;
        for (std::map<int, Player>::iterator i = players.begin(); i != players.end(); ++i)
            if (i->second.local && i->first != me)
                mine.push_back(i->first);
        mine.push_back(me);                            // the machine itself last
        for (size_t i = 0; i < mine.size(); i++)
            Announce(mine[i]);
        for (unsigned start = Now(); Now() - start < 1000 && Unsent();)
            WaitFor(20);
        End();
    }
    void End()
    {
        Log("left the session");
        open = host = false;
        me = hostId = 0;
        players.clear();
        joining.clear();
        queue.clear();
        found.clear();
        CloseHostSockets();
        for (size_t i = 0; i < conns.size(); i++)      // the thread closes them; the kernel still delivers what is sent
            conns[i]->since = 0, conns[i]->peer = Addr(), shutdown(conns[i]->fd, SHUT_WR);
        Wake();
    }
    void CloseHostSockets()
    {
        if (hostUdp >= 0)
            close(hostUdp);
        if (hostTcp >= 0)
            close(hostTcp);
        hostUdp = hostTcp = -1;
    }

    // ---- players in messages ----
    Addr Tell(const Addr& a) { return Addr(Loopback(a.ip) ? 0 : a.ip, a.port); }   // 127.x means nothing elsewhere: "where I am"
    void Pack(Writer& w, const Player& p)              // DPLAYI_PACKEDPLAYER
    {
        unsigned s = p.shortName.empty() ? 0 : (unsigned)p.shortName.size() * 2 + 2;
        unsigned g = p.longName.empty() ? 0 : (unsigned)p.longName.size() * 2 + 2;
        unsigned head[12] = { 48 + s + g + 32, (unsigned)p.flags & ~(p.local ? 0 : PL_LOCAL), (unsigned)p.id, s, g, 32, 0, 0,
                              (unsigned)p.system, 48, p.version, 0 };
        w.Raw(head, 48);
        if (s)
            w.Wide(p.shortName);
        if (g)
            w.Wide(p.longName);
        PackAddr(w, p);
    }
    void PackAddr(Writer& w, const Player& p)
    {
        w.Address(p.local ? Addr(0, tcpPort) : Tell(p.tcp));
        w.Address(p.local ? Addr(0, udpPort) : Tell(p.udp));
    }
    bool Unpack(Reader& r, unsigned from, Player* p)
    {
        size_t start = r.at;
        r.U32();
        p->flags = r.U32() & (PL_SYSTEM | PL_HOST | PL_GROUP);
        p->id = r.U32();
        unsigned s = r.U32(), g = r.U32(), sp = r.U32(), data = r.U32(), count = r.U32();
        p->system = r.U32();
        unsigned fixed = r.U32();
        p->version = r.U32();
        r.at = start;
        r.Skip(fixed);
        return Names(r, s != 0, g != 0) && Rest(r, sp, data, count, from, p);
    }
    Bytes nameA, nameB;
    bool Names(Reader& r, bool a, bool b)
    {
        nameA = a ? r.Wide() : Bytes();
        nameB = b ? r.Wide() : Bytes();
        return r.ok;
    }
    bool Rest(Reader& r, unsigned sp, unsigned data, unsigned count, unsigned from, Player* p)
    {
        size_t at = r.at;
        if (sp >= 32) {
            p->tcp = r.Address(from);
            p->udp = r.Address(from);
        }
        r.at = at;
        r.Skip(sp);
        r.Skip(data);
        if (count > 1000)
            return false;
        r.Skip(count * 4);
        p->shortName = nameA;
        p->longName = nameB;
        return r.ok && p->id;
    }
    void PackSuper(Writer& w, const Player& p)         // DPLAYI_SUPERPACKEDPLAYER
    {
        w.U32(16);
        w.U32(p.flags & ~PL_LOCAL);
        w.U32(p.id);
        w.U32((p.shortName.empty() ? 0 : 1) | (p.longName.empty() ? 0 : 2) | 1 << 2);   // names; one byte for the address size
        w.U32((p.flags & PL_SYSTEM) ? p.version : p.system);
        if (!p.shortName.empty())
            w.Wide(p.shortName);
        if (!p.longName.empty())
            w.Wide(p.longName);
        w.Raw("\x20", 1);
        PackAddr(w, p);
    }
    unsigned Sized(Reader& r, int kind)
    {
        unsigned v = 0;
        if (kind)
            r.Raw(&v, kind == 3 ? 4 : kind);
        return v;
    }
    bool UnpackSuper(Reader& r, unsigned from, Player* p)
    {
        size_t start = r.at;
        unsigned size = r.U32();
        p->flags = r.U32() & (PL_SYSTEM | PL_HOST | PL_GROUP);
        p->id = r.U32();
        unsigned mask = r.U32();
        r.at = start;
        r.Skip(size);
        unsigned v = r.U32();
        p->system = (p->flags & PL_SYSTEM) ? p->id : (int)v;
        p->version = (p->flags & PL_SYSTEM) ? v : OUR_VERSION;
        if (!Names(r, mask & 1, mask & 2))
            return false;
        r.Skip(Sized(r, mask >> 4 & 3));               // the game's own data, which it does not use
        unsigned sp = Sized(r, mask >> 2 & 3);
        unsigned count = 0;
        if (!Rest(r, sp, 0, 0, from, p))
            return false;
        count = Sized(r, mask >> 6 & 3);
        if (count > 1000)
            return false;
        r.Skip(count * 4);
        if (mask & 0x100)
            r.Skip(4);
        count = Sized(r, mask >> 9 & 3);
        if (count > 1000)
            return false;
        r.Skip(count * 4);
        return r.ok;
    }
    void WriteDesc(Writer& w)
    {
        unsigned d[20] = { 80, desc.flags };
        memcpy(d + 2, &desc.inst, 16);
        memcpy(d + 6, &desc.app, 16);
        d[10] = desc.maxPlayers;
        d[11] = desc.curPlayers;
        d[14] = desc.reserved1;
        d[15] = desc.reserved2;
        d[16] = desc.user1;
        d[17] = desc.user2;
        d[18] = desc.user3;
        d[19] = desc.user4;
        w.Raw(d, 80);
    }
    void ReadDesc(Reader& r, DPSESSIONDESC2* out)
    {
        unsigned d[20];
        r.Raw(d, 80);
        memset(out, 0, sizeof *out);
        out->size = 80;
        out->flags = d[1];
        memcpy(&out->inst, d + 2, 16);
        memcpy(&out->app, d + 6, 16);
        out->maxPlayers = d[10];
        out->curPlayers = d[11];
        out->reserved1 = d[14];
        out->reserved2 = d[15];
        out->user1 = d[16];
        out->user2 = d[17];
        out->user3 = d[18];
        out->user4 = d[19];
    }

    // ---- sending ----
    void Finish(Bytes& b)
    {
        unsigned size = (unsigned)b.size() | TOKEN;
        memcpy(&b[0], &size, 4);
        b[4] = 2;
        memcpy(&b[6], &tcpPort, 2);
    }
    Conn* Find(const Addr& to)
    {
        for (size_t i = 0; i < conns.size(); i++)
            if (conns[i]->ours && conns[i]->fd >= 0 && conns[i]->peer == to)
                return conns[i];
        return 0;
    }
    bool Failed(const Addr& to) { return !Find(to); }
    Conn* Connect(const Addr& to)
    {
        if (Conn* c = Find(to))
            return c;
        int fd = socket(AF_INET, SOCK_STREAM, 0), on = 1;
        if (fd < 0)
            return 0;
        Prepare(fd);
        setsockopt(fd, IPPROTO_TCP, TCP_NODELAY, &on, sizeof on);
        sockaddr_in s = ToSock(to);
        Conn* c = new Conn;
        c->fd = fd;
        c->ours = true;
        c->peer = to;
        c->since = Now();
        c->connecting = connect(fd, (sockaddr*)&s, sizeof s) != 0;
        if (c->connecting && errno != EINPROGRESS) {
            Log("cannot reach %s: %s", to.Text().c_str(), strerror(errno));
            close(fd);
            delete c;
            return 0;
        }
        conns.push_back(c);
        return c;
    }
    void Post(const Addr& to, Writer& w)               // over TCP; the thread does the writing
    {
        if (!to.port || !to.ip)
            return;
        Finish(w.b);
        if (Conn* c = Connect(to))
            c->out += w.b;
        Wake();
    }
    void ToMachines(Writer& w)
    {
        for (std::map<int, Player>::iterator i = players.begin(); i != players.end(); ++i)
            if ((i->second.flags & PL_SYSTEM) && !i->second.local)
                Post(i->second.tcp, w);
    }
    void Announce(int gone)
    {
        Writer w(M_DELETE_PLAYER);
        w.U32(0);
        w.U32(gone);
        w.U32(0);
        w.U32(0);
        w.U32(0);
        ToMachines(w);
    }
    bool Unsent()
    {
        for (size_t i = 0; i < conns.size(); i++)
            if (conns[i]->ours && !conns[i]->out.empty())
                return true;
        return false;
    }
    struct Held { unsigned when; Addr to; Bytes b; };
    std::vector<Held> held;
    void Datagram(const Addr& to, const Bytes& b)
    {
        if (LOSS && (int)(arc4random() % 100) < LOSS)
            return;
        if (!DELAY)
            return SendDatagram(to, b);
        Held h = { Now() + DELAY / 2 + arc4random() % (DELAY + 1), to, b };
        held.push_back(h);
        if (write(wake[1], "", 1) < 0) {
        }
    }
    void SendHeld()
    {
        for (size_t i = 0; i < held.size();)
            if ((int)(Now() - held[i].when) >= 0) {
                SendDatagram(held[i].to, held[i].b);
                held.erase(held.begin() + i);
            } else
                i++;
    }
    void SendDatagram(const Addr& to, const Bytes& b)
    {
        sockaddr_in s = ToSock(to);
        if (sendto(udp, b.data(), b.size(), 0, (sockaddr*)&s, sizeof s) < 0 && open)
            Log("datagram to %s: %s", to.Text().c_str(), strerror(errno));    // lost, as any datagram may be; the game sends again
    }
    void SendTo(const Player& p, int from, unsigned flags, const void* data, unsigned size)
    {
        enum { GUARANTEED = 1 };
        if (p.local) {
            Take(from, p.id, data, size);
            return;
        }
        Bytes ids((const char*)&from, 4);
        ids.append((const char*)&p.id, 4);
        if ((flags & GUARANTEED) || size > 8000) {
            Bytes b(HEADER, 0);
            b += ids;
            b.append((const char*)data, size);
            Finish(b);
            if (Conn* c = Connect(p.tcp))
                c->out += b;
            Wake();
            return;
        }
        ids.append((const char*)data, size);           // in a datagram a player's message goes without the header
        Datagram(p.udp, ids);
    }
    void Search()
    {
        searched = Now();
        if (target.ip == INADDR_NONE)
            return;
        Writer w(M_SESSIONS);
        w.Raw(searchApp, 16);
        w.U32(0);
        w.U32(1);                                      // games one can join
        Finish(w.b);
        if (target.ip) {
            Datagram(target, w.b);
            return;
        }
        // every network this machine is on, and the machine itself
        std::set<unsigned> to;
        ifaddrs* all = 0;
        if (!getifaddrs(&all)) {
            for (ifaddrs* i = all; i; i = i->ifa_next)
                if (i->ifa_addr && i->ifa_addr->sa_family == AF_INET && (i->ifa_flags & IFF_UP) && (i->ifa_flags & IFF_BROADCAST)
                    && i->ifa_broadaddr)
                    to.insert(((sockaddr_in*)i->ifa_broadaddr)->sin_addr.s_addr);
            freeifaddrs(all);
        }
        to.insert(htonl(INADDR_LOOPBACK));
        for (std::set<unsigned>::iterator i = to.begin(); i != to.end(); ++i)
            Datagram(Addr(*i, htons(HOST_PORT)), w.b);
    }

    // ---- receiving, on the thread ----
    void Take(int from, int to, const void* data, size_t size)
    {
        if (size > BIGGEST || queue.size() > 20000)
            return;
        Waiting w;
        w.type = 0;
        w.from = from;
        w.to = to;
        w.id = 0;
        w.current = 0;
        w.data.assign((const char*)data, size);
        queue.push_back(w);
    }
    void Notice(int type, const Player* p)             // DirectPlay's own messages, only for a player that exists
    {
        for (std::map<int, Player>::iterator i = players.begin(); i != players.end(); ++i)
            if (i->second.local && !(i->second.flags & PL_SYSTEM)) {
                Waiting w;
                w.type = type;
                w.from = 0;
                w.to = i->first;
                w.id = p ? p->id : 0;
                w.current = desc.curPlayers;
                if (p) {
                    w.shortName = p->shortName;
                    w.longName = p->longName;
                }
                queue.push_back(w);
            }
    }
    void Heard(int player)
    {
        std::map<int, Player>::iterator i = players.find(player);
        if (i != players.end())
            i = players.find(i->second.system);
        if (i != players.end()) {
            i->second.heard = Now();
            i->second.pings = 0;
        }
    }
    void GameMessage(const Byte* p, size_t n)          // from, to, data
    {
        if (!open || n < 8)
            return;
        int from, to;
        memcpy(&from, p, 4);
        memcpy(&to, p + 4, 4);
        std::map<int, Player>::iterator f = players.find(from), t = players.find(to);
        if (f == players.end() || f->second.local || t == players.end() || !t->second.local)
            return;
        Heard(from);
        Take(from, to, p + 8, n - 8);
    }
    void Message(const Byte* p, size_t n, unsigned ip, Conn* c)   // one whole message with its header
    {
        Reader h(p, n);
        h.U32();
        Addr sender = h.Address(ip);
        sender.ip = ip;
        if (c && !c->ours)
            c->peer = sender;
        const Byte* m = p + HEADER;                    // offsets in the message count from here
        size_t k = n - HEADER;
        Reader r(m, k);
        if (k < 8 || r.U32() != SIGNATURE) {
            GameMessage(m, k);
            return;
        }
        int command = r.U32() >> 16;
        if (command != M_PING && command != M_PING_REPLY)
            Log("%s says %02x, %d bytes", sender.Text().c_str(), command, (int)n);
        switch (command) {
        case M_SESSIONS: {
            Byte app[16];
            r.Raw(app, 16);
            r.U32();
            unsigned flags = r.U32();
            bool full = desc.maxPlayers && desc.curPlayers >= desc.maxPlayers;
            if (!r.ok || !open || !host || !Same(app, &desc.app))
                break;
            if (!(flags & 2) && (full || (desc.flags & (SF_NO_NEW_PLAYERS | SF_JOIN_DISABLED))))
                break;
            Writer w(M_SESSIONS_REPLY);
            WriteDesc(w);
            w.U32(92);
            w.Wide(name);
            Post(sender, w);
            break;
        }
        case M_SESSIONS_REPLY: {
            Session s;
            ReadDesc(r, &s.desc);
            unsigned at = r.U32();
            Reader t(m, k, at);
            s.name = at ? t.Wide() : Bytes();
            s.host = sender;
            s.seen = Now();
            if (!r.ok || !Same(&s.desc.app, searchApp) || open)
                break;
            size_t i = 0;
            while (i < found.size() && !Same(&found[i].desc.inst, &s.desc.inst))
                i++;
            if (i == found.size())
                found.push_back(s);
            else if (!Loopback(ip))                    // of two ways to it, the network's
                found[i] = s;
            else {
                found[i].desc = s.desc;
                found[i].seen = s.seen;
            }
            break;
        }
        case M_REQUEST_ID: {
            unsigned flags = r.U32();
            if (!open || !host || !r.ok)
                break;
            bool full = desc.maxPlayers && desc.curPlayers >= desc.maxPlayers;
            bool closed = (desc.flags & SF_NO_NEW_PLAYERS) || ((flags & PL_SYSTEM) && (desc.flags & SF_JOIN_DISABLED));
            Writer w(M_REQUEST_REPLY);
            w.U32(full || closed ? 0 : NewId());
            for (int i = 0; i < 8; i++)
                w.U32(0);
            w.U32(full || closed ? DPERR_NONEWPLAYERS : 0);
            Post(sender, w);
            break;
        }
        case M_REQUEST_REPLY: {
            int id = r.U32();
            r.Skip(32);
            int result = r.U32();
            if (r.ok && !asked) {
                askId = id;
                Answer(result ? result : id ? 0 : DPERR_NONEWPLAYERS);
            }
            break;
        }
        case M_ADD_FORWARD_REQUEST: {
            Player q;
            r.Skip(12);
            r.at = r.U32();
            r.ok = r.at < k;
            if (!open || !host || !Unpack(r, ip, &q) || !(q.flags & PL_SYSTEM) || (players.count(q.id) && players[q.id].local))
                break;
            q.flags &= ~PL_HOST;
            q.system = q.id;
            q.tcp = sender;       // what it sent from is right, whatever it believes
            q.udp.ip = ip;
            Joining j;
            j.to = sender;
            j.since = Now();
            for (std::map<int, Player>::iterator i = players.begin(); i != players.end(); ++i)
                if ((i->second.flags & PL_SYSTEM) && !i->second.local && i->first != q.id) {
                    Writer w(M_ADD_FORWARD);
                    w.U32(i->first);
                    w.U32(q.id);
                    w.U32(0);
                    w.U32(28);
                    w.U32(0);
                    Pack(w, q);
                    Post(i->second.tcp, w);
                    j.waiting.insert(i->first);
                }
            players[q.id] = q;
            joining[q.id] = j;
            Welcome();
            break;
        }
        case M_ADD_FORWARD_ACK: {
            int id = r.U32(), who = 0;
            for (std::map<int, Player>::iterator i = players.begin(); i != players.end(); ++i)
                if ((i->second.flags & PL_SYSTEM) && i->second.tcp == sender)
                    who = i->first;
            if (joining.count(id))
                joining[id].waiting.erase(who);
            Welcome();
            break;
        }
        case M_ADD_FORWARD: {
            Player q;
            r.Skip(12);
            r.at = r.U32();
            r.ok = r.at < k;
            if (!open || host || !Unpack(r, ip, &q) || (players.count(q.id) && players[q.id].local))
                break;
            q.system = q.id;
            players[q.id] = q;
            Writer w(M_ADD_FORWARD_ACK);
            w.U32(q.id);
            Post(HostAddr(), w);
            break;
        }
        case M_ADD_FORWARD_REPLY: {
            int error = r.U32();
            if (!asked && !open)
                Answer(error ? error : DPERR_NONEWPLAYERS);
            break;
        }
        case M_ENUM_PLAYERS:
            if (open && host)
                SendPlayers(sender);
            break;
        case M_PLAYERS_REPLY: {
            unsigned count = r.U32();
            r.U32();
            unsigned at = r.U32();
            r.U32();
            unsigned descAt = r.U32(), nameAt = r.U32();
            if (open || asked || !me || !r.ok)
                break;
            Reader d(m, k, descAt), t(m, k, nameAt), q(m, k, at);
            DPSESSIONDESC2 now;
            ReadDesc(d, &now);
            if (!d.ok)
                break;
            std::map<int, Player> all;
            int boss = 0;
            for (unsigned i = 0; i < count; i++) {
                Player x;
                if (!UnpackSuper(q, ip, &x))
                    break;
                if (x.id != me)
                    all[x.id] = x;
                if (x.flags & PL_HOST)
                    boss = x.id;
            }
            if (!boss) {
                Answer(DPERR_NOSESSIONS);
                break;
            }
            all[me] = players[me];
            players = all;
            desc = now;
            if (nameAt)
                name = t.Wide();
            hostId = boss;
            players[boss].tcp = sender;
            Count();
            open = true;
            Answer(0);
            break;
        }
        case M_CREATE_PLAYER:
        case M_CREATE_VERIFY: {
            Player q;
            r.Skip(12);
            r.at = r.U32();
            r.ok = r.at < k;
            if (!open || !Unpack(r, ip, &q) || (q.flags & PL_SYSTEM) || players.count(q.id))
                break;
            if (!players.count(q.system) || players[q.system].local)
                break;
            q.tcp = players[q.system].tcp;
            q.udp = players[q.system].udp;
            Log("player %08x '%s' at %s", q.id, q.shortName.c_str(), q.udp.Text().c_str());
            players[q.id] = q;
            Count();
            Notice(3, &q);
            break;
        }
        case M_DELETE_PLAYER: {
            r.U32();
            int id = r.U32();
            if (open && players.count(id) && !players[id].local)
                Remove(id);
            break;
        }
        case M_DESC_CHANGED: {
            r.U32();
            unsigned nameAt = r.U32();
            r.U32();
            DPSESSIONDESC2 now;
            ReadDesc(r, &now);
            Reader t(m, k, nameAt);
            if (!open || host || !r.ok)
                break;
            desc = now;
            if (nameAt)
                name = t.Wide();
            Count();
            break;
        }
        case M_I_AM_HOST: {
            r.U32();
            int id = r.U32();
            if (!open || !players.count(id))
                break;
            if (host) {           // two think they are: the one who was first stays
                Writer w(M_YOU_ARE_DEAD);
                Post(sender, w);
                break;
            }
            hostId = id;
            players[id].flags |= PL_HOST;
            break;
        }
        case M_YOU_ARE_DEAD:
            if (open && sender == HostAddr()) {
                Notice(0x31, 0);
                std::map<int, Player> rest;
                for (std::map<int, Player>::iterator i = players.begin(); i != players.end(); ++i)
                    if (i->second.local)
                        rest.insert(*i);
                players = rest;
            }
            break;
        case M_PING:
        case M_PING_REPLY: {
            int id = r.U32();
            unsigned ticks = r.U32();
            if (!open || !players.count(id)) {
                if (open && host && command == M_PING) {
                    Writer w(M_YOU_ARE_DEAD);
                    Post(sender, w);
                }
                break;
            }
            Heard(id);
            if (command == M_PING) {
                Writer w(M_PING_REPLY);
                w.U32(me);
                w.U32(ticks);
                Post(sender, w);
            }
            break;
        }
        default:
            Log("message %02x is not handled", command);
        }
    }

    void SendPlayers(const Addr& to)
    {
        Writer w(M_PLAYERS_REPLY);
        w.U32((unsigned)players.size());
        w.U32(0);
        size_t at = w.b.size();
        w.U32(0);
        w.U32(0);
        w.U32(36);
        w.U32(36 + 80);
        w.U32(0);
        WriteDesc(w);
        w.Wide(name);
        w.Set(at, w.Here());
        for (std::map<int, Player>::iterator i = players.begin(); i != players.end(); ++i)
            PackSuper(w, i->second);
        Post(to, w);
    }
    void Welcome()                // newcomers everybody knows of, or for whom we waited long enough
    {
        for (std::map<int, Joining>::iterator i = joining.begin(); i != joining.end();)
            if (i->second.waiting.empty() || Now() - i->second.since > 15000) {
                SendPlayers(i->second.to);
                joining.erase(i++);
            } else
                ++i;
    }

    void Remove(int id)           // a player, or a machine with its players
    {
        Player gone = players[id];
        std::vector<Player> list;
        for (std::map<int, Player>::iterator i = players.begin(); i != players.end(); ++i)
            if (i->first == id || ((gone.flags & PL_SYSTEM) && i->second.system == id))
                list.push_back(i->second);
        for (size_t i = 0; i < list.size(); i++)
            players.erase(list[i].id);
        Count();
        for (size_t i = 0; i < list.size(); i++) {
            Log("%s %08x is gone", (list[i].flags & PL_SYSTEM) ? "machine" : "player", list[i].id);
            if (!(list[i].flags & PL_SYSTEM))
                Notice(5, &list[i]);
        }
        joining.erase(id);
        for (std::map<int, Joining>::iterator i = joining.begin(); i != joining.end(); ++i)
            i->second.waiting.erase(id);
        if (id == hostId)
            NextHost();
        else if (host)
            Welcome();
    }
    void NextHost()               // [MC-DPL4CS] 3.1.7.1: the lowest system player
    {
        hostId = 0;
        if (!(desc.flags & SF_MIGRATE_HOST)) {
            Notice(0x31, 0);
            return;
        }
        for (std::map<int, Player>::iterator i = players.begin(); i != players.end(); ++i)
            if ((i->second.flags & PL_SYSTEM) && (!hostId || (unsigned)i->first < (unsigned)hostId))
                hostId = i->first;
        if (hostId != me)
            return;
        Log("we are the host now");
        host = true;
        nextUnique += 0x100;      // ids of our own from here on
        nextIndex += 0x100;
        players[me].flags |= PL_HOST;
        unsigned short port;
        hostUdp = Listen(SOCK_DGRAM, HOST_PORT, HOST_PORT, true, &port);
        hostTcp = Listen(SOCK_STREAM, HOST_PORT, HOST_PORT, true, &port);
        for (std::map<int, Player>::iterator i = players.begin(); i != players.end(); ++i)
            if ((i->second.flags & PL_SYSTEM) && !i->second.local) {
                Writer w(M_I_AM_HOST);
                w.U32(i->first);
                w.U32(me);
                w.U32(PL_SYSTEM | PL_HOST | PL_GROUP);
                w.U32(32);
                PackAddr(w, players[me]);
                Post(i->second.tcp, w);
            }
        Notice(0x101, 0);
    }

    void Lost(const Addr& to, bool tried)              // a connection ended without a goodbye
    {
        if (!open || !to.port)
            return;
        for (std::map<int, Player>::iterator i = players.begin(); i != players.end(); ++i)
            if ((i->second.flags & PL_SYSTEM) && !i->second.local && i->second.tcp == to) {
                if (!tried && Connect(to))
                    return;                            // is it still there? If not, that connection fails and we come back
                int id = i->first;
                Log("machine %08x does not answer", id);
                if (host)
                    for (std::map<int, Player>::iterator k = players.begin(); k != players.end(); ++k)
                        if (k->second.system == id && k->first != id)
                            Announce(k->first);
                if (host)
                    Announce(id);
                Remove(id);
                return;
            }
    }

    static void* Thread(void* self)
    {
        ((DirectPlay4*)self)->Run();
        return 0;
    }
    void Run()
    {
        std::vector<Byte> buffer(65536);
        for (;;) {
            std::vector<pollfd> polls;
            std::vector<Conn*> of;
            {
                Lock l(&mutex);
                int fds[5] = { wake[0], tcp, udp, hostTcp, hostUdp };
                for (int i = 0; i < 5; i++) {
                    pollfd p = { fds[i], POLLIN, 0 };  // poll skips a negative descriptor
                    polls.push_back(p);
                    of.push_back(0);
                }
                for (size_t i = 0; i < conns.size(); i++) {
                    pollfd p = { conns[i]->fd, (short)(POLLIN | (conns[i]->connecting || !conns[i]->out.empty() ? POLLOUT : 0)), 0 };
                    polls.push_back(p);
                    of.push_back(conns[i]);
                }
            }
            poll(&polls[0], (nfds_t)polls.size(), DELAY ? 5 : 100);
            Lock l(&mutex);
            if (stop)
                return;
            while (read(wake[0], &buffer[0], 64) > 0) {
            }
            // only sockets that are still ours: the game's thread may have closed the host's meanwhile
            int accepting[2] = { tcp, hostTcp }, datagrams[2] = { udp, hostUdp };
            for (int i = 0; i < 2; i++)
                Accept(accepting[i]);
            for (int i = 0; i < 2; i++)
                Datagrams(datagrams[i], &buffer[0], buffer.size());
            for (size_t i = 5; i < polls.size(); i++)
                if (polls[i].revents)
                    Serve(of[i], polls[i].revents, &buffer[0], buffer.size());
            for (size_t i = 0; i < conns.size(); i++)
                if (conns[i]->fd >= 0 && conns[i]->connecting && Now() - conns[i]->since > 10000)
                    Drop(conns[i]);
            for (size_t i = 0; i < conns.size();)
                if (conns[i]->fd < 0) {
                    delete conns[i];
                    conns.erase(conns.begin() + i);
                } else
                    i++;
            SendHeld();
            Timers();
            pthread_cond_broadcast(&changed);
        }
    }
    void Accept(int from)
    {
        sockaddr_in s;
        socklen_t n = sizeof s;
        for (int fd; from >= 0 && (fd = accept(from, (sockaddr*)&s, &n)) >= 0; n = sizeof s) {
            Prepare(fd);
            Conn* c = new Conn;
            c->fd = fd;
            c->ours = c->connecting = false;
            c->peer = Addr(s.sin_addr.s_addr, 0);
            c->since = Now();
            conns.push_back(c);
        }
    }
    void Datagrams(int fd, Byte* buffer, size_t size)
    {
        sockaddr_in s;
        socklen_t from = sizeof s;
        for (ssize_t n; fd >= 0 && (n = recvfrom(fd, buffer, size, 0, (sockaddr*)&s, &from)) >= 0; from = sizeof s) {
            unsigned head = 0;
            if (n >= 4)
                memcpy(&head, buffer, 4);
            if (n >= HEADER && head == (TOKEN | (unsigned)n))
                Message(buffer, n, s.sin_addr.s_addr, 0);
            else
                GameMessage(buffer, n);
        }
    }
    void Drop(Conn* c)
    {
        bool tried = c->ours && c->connecting;
        Addr to = c->peer;
        if (tried)
            Log("no connection to %s", to.Text().c_str());
        close(c->fd);
        c->fd = -1;
        Lost(to, tried);
    }
    void Serve(Conn* c, int what, Byte* buffer, size_t size)
    {
        if (c->fd < 0)
            return;
        if (c->connecting && (what & (POLLOUT | POLLERR | POLLHUP))) {
            int error = 0;
            socklen_t n = sizeof error;
            getsockopt(c->fd, SOL_SOCKET, SO_ERROR, &error, &n);
            if (error) {
                Drop(c);
                return;
            }
            c->connecting = false;
        }
        while (!c->connecting && !c->out.empty()) {
            ssize_t n = send(c->fd, c->out.data(), c->out.size(), 0);
            if (n <= 0) {
                if (n < 0 && errno != EAGAIN && errno != EINTR) {
                    Drop(c);
                    return;
                }
                break;
            }
            c->out.erase(0, n);
        }
        if (!(what & (POLLIN | POLLHUP | POLLERR)))
            return;
        bool ended = false;
        for (;;) {
            ssize_t n = recv(c->fd, buffer, size, 0);
            if (n > 0) {
                c->in.append((const char*)buffer, n);
                continue;
            }
            ended = !n || (errno != EAGAIN && errno != EINTR);
            break;
        }
        size_t at = 0;
        while (c->in.size() - at >= 4) {
            unsigned head;
            memcpy(&head, c->in.data() + at, 4);
            unsigned length = head & SIZE_MASK, token = head >> 20;
            if ((token != 0xFAB && token != 0xBAB && token != 0xCAB) || length < HEADER) {
                Log("not DirectPlay: closing the connection");
                ended = true;
                at = c->in.size();
                break;
            }
            if (c->in.size() - at < length)
                break;
            Message((const Byte*)c->in.data() + at, length, c->peer.ip, c);
            at += length;
        }
        c->in.erase(0, at);
        if (ended)
            Drop(c);
    }
    void Timers()
    {
        unsigned now = Now();
        if (searching && !open && now - searched >= searchEvery)
            Search();
        if (!open)
            return;
        Welcome();
        if (!(desc.flags & SF_KEEP_ALIVE))
            return;
        for (std::map<int, Player>::iterator i = players.begin(); i != players.end(); ++i) {
            Player& p = i->second;
            if (!(p.flags & PL_SYSTEM) || p.local || now - p.heard < 35000 * (p.pings + 1))
                continue;
            if (p.pings >= 8) {
                Lost(p.tcp, true);
                return;                                // the list has changed
            }
            p.pings++;
            Writer w(M_PING);
            w.U32(me);
            w.U32(now);
            Post(p.tcp, w);
        }
    }
};

// The lobby object: only used to build the address for InitializeConnection. Starting the game from a lobby
// program needs its third version, which there is none of.
class Lobby : public IDirectPlayLobby3A {
    int refs;
public:
    Lobby() : refs(1) {}
    virtual ~Lobby() {}
    int QueryInterface(void* iid, void* out)
    {
        *(void**)out = 0;
        if (!Same(iid, IID_LOBBY2A))
            return DP_E_NOINTERFACE;
        *(IDirectPlayLobby3A**)out = this;
        AddRef();
        return DPOK;
    }
    int AddRef() { return ++refs; }
    int Release()
    {
        int n = --refs;
        if (!n)
            delete this;
        return n;
    }
    int CreateAddress(void* provider, void* type, void* data, unsigned size, void* address, unsigned* addressSize)
    {
        static const Byte total[16] = { 0x60, 0xf5, 0x18, 0x13, 0x2c, 0x91, 0xd0, 0x11, 0x9d, 0xaa, 0, 0xa0, 0xc9, 0x0a, 0x43, 0xcb };
        static const Byte service[16] = { 0xc0, 0x16, 0xd9, 0x07, 0xaf, 0xe0, 0xcf, 0x11, 0x9c, 0x4e, 0, 0xa0, 0xc9, 0x05, 0x42, 0x5e };
        unsigned need = 24 + 36 + 20 + size, sixteen = 16, four = 4;
        if (*addressSize < need) {
            *addressSize = need;
            return DPERR_BUFFERTOOSMALL;
        }
        Bytes b((const char*)total, 16);
        b.append((const char*)&four, 4).append((const char*)&need, 4);
        b.append((const char*)service, 16).append((const char*)&sixteen, 4).append((const char*)provider, 16);
        b.append((const char*)type, 16).append((const char*)&size, 4).append((const char*)data, size);
        memcpy(address, b.data(), need);
        *addressSize = need;
        return DPOK;
    }
    int Connect(int, void*, void*) { return DPERR_UNAVAILABLE; }
    int GetConnectionSettings(int, void*, unsigned*) { return DPERR_UNAVAILABLE; }
    int ReceiveLobbyMessage(int, int, unsigned*, void*, unsigned*) { return DPERR_NOMESSAGES; }
    int SendLobbyMessage(int, int, void*, int) { return DPERR_UNAVAILABLE; }
    int SetConnectionSettings(int, int, DPLCONNECTION*) { return DPERR_UNAVAILABLE; }
    int WaitForConnectionSettings(int) { return DPERR_UNAVAILABLE; }
    void s14() {} void s18() {} void s1c() {} void s28() {} void s34() {} void s38() {} void s3c() {} void s40() {} void s44() {}
};

// DirectPlayLobbyCreateA
extern "C" int sub_5ECE44(void*, IDPUnknown** out, void*, void*, unsigned)
{
    *out = new Lobby;
    return DPOK;
}
// DirectPlayCreate
extern "C" int sub_5ECE4A(void*, IDPUnknown** out, void*)
{
    *out = new DirectPlay4;
    return DPOK;
}
// DirectPlayEnumerateA: TCP/IP is the one service there is
extern "C" int sub_5ECE50(void* callback, void* context)
{
    ((int (*)(const void*, const char*, int, int, void*))callback)(SP_TCPIP, "Internet TCP/IP Connection For DirectPlay", 4, 6, context);
    return DPOK;
}

extern "C" long CoInitialize(void*) { return 0; }
extern "C" void CoUninitialize() {}
extern "C" long CoCreateInstance(void* cls, void*, unsigned long, void* iid, void* out)
{
    *(void**)out = 0;
    if (!Same(cls, CLSID_DP))
        return REGDB_E_CLASSNOTREG;
    DirectPlay4* dp = new DirectPlay4;
    int r = dp->QueryInterface(iid, out);
    dp->Release();
    return r;
}
extern "C" long CoCreateGuid(void* guid)
{
    unsigned char* g = (unsigned char*)guid;
    arc4random_buf(g, 16);
    g[7] = (g[7] & 0x0f) | 0x40;   // a random (version 4) GUID
    g[8] = (g[8] & 0x3f) | 0x80;
    return 0;
}

// Winsock, used only to list this machine's addresses (game/tlocaladdresslist.cpp).
struct HostEnt { char* name; char** aliases; short type, length; unsigned char** addrs; };   // crt_callees.hpp THostent

int sub_6087E0(int, void*) { return 0; }                                      // WSAStartup
extern "C" int WSACleanup() { return 0; }                                      // WSACleanup
int sub_6087EC(char* name, int size) { return gethostname(name, size); }      // gethostname
HostEnt* sub_6087F2(const char* name)                                         // gethostbyname, of this machine
{
    enum { MOST = 7 };   // the game keeps eight records
    static in_addr found[MOST];
    static unsigned char* list[MOST + 1];
    static char* none[1];
    static HostEnt host;
    int n = 0;
    ifaddrs* all = 0;
    if (getifaddrs(&all) == 0) {
        for (ifaddrs* i = all; i && n < MOST; i = i->ifa_next) {
            if (!i->ifa_addr || i->ifa_addr->sa_family != AF_INET)
                continue;
            found[n] = ((sockaddr_in*)i->ifa_addr)->sin_addr;
            if ((ntohl(found[n].s_addr) >> 24) == 127)
                continue;
            list[n] = (unsigned char*)&found[n];
            n++;
        }
        freeifaddrs(all);
    }
    list[n] = 0;
    host.name = (char*)name;
    host.aliases = none;
    host.type = AF_INET;
    host.length = 4;
    host.addrs = list;
    return n ? &host : 0;
}
