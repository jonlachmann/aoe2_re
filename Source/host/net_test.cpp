// The DirectPlay over sockets (platform/net.cpp) by itself: a host and two others in one process search, join,
// talk, leave, and take over from the host. Run by Scripts/net_test.sh; prints each check.
#define __stdcall
#include "game/dplay.hpp"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <string>
#include <unistd.h>
#include <vector>

static int g_bad;
static void Check(bool ok, const char* what)
{
    printf("%s %s\n", ok ? "ok  " : "BAD ", what);
    g_bad += !ok;
}

static unsigned char TCP[16] = { 0xe0, 0x5e, 0xe9, 0x36, 0x77, 0x85, 0xcf, 0x11, 0x96, 0x0c, 0, 0x80, 0xc7, 0x53, 0x4e, 0x82 };
static unsigned char INET[16] = { 0xa0, 0x4d, 0xa5, 0xc4, 0xaf, 0xe0, 0xcf, 0x11, 0x9c, 0x4e, 0, 0xa0, 0xc9, 0x05, 0x42, 0x5e };
static unsigned char DP4[16] = { 0x30, 0xc5, 0xb1, 0x0a, 0x45, 0x47, 0xd1, 0x11, 0xa7, 0xa1, 0, 0, 0xf8, 0x03, 0xab, 0xfc };
static unsigned char DP1[16] = { 0xa0, 0xe9, 0x54, 0x54, 0x65, 0xdb, 0xce, 0x11, 0x92, 0x1c, 0, 0xaa, 0, 0x6c, 0x49, 0x72 };
static unsigned char LOBBY2[16] = { 0x80, 0xaf, 0xb4, 0x1b, 0x03, 0xa3, 0xd0, 0x11, 0x9c, 0x4f, 0, 0xa0, 0xc9, 0x05, 0x42, 0x5e };

struct Side {
    IDirectPlay4A* dp;
    int id;
    std::vector<DPSESSIONDESC2> found;
    std::vector<std::string> names;
    int type, about, from;        // the last message
    std::string text;

    Side(const char* address) : id(0)
    {
        IDPUnknown* u;
        sub_5ECE4A(TCP, &u, 0);
        u->QueryInterface(DP4, &dp);
        u->Release();
        sub_5ECE44(0, &u, 0, 0, 0);
        IDirectPlayLobby3A* lobby;
        u->QueryInterface(LOBBY2, &lobby);
        u->Release();
        char buffer[0x400];
        unsigned size = sizeof buffer;
        lobby->CreateAddress(TCP, INET, (void*)address, (unsigned)strlen(address), buffer, &size);
        lobby->Release();
        dp->InitializeConnection(buffer, 0);
    }
    static int Found(DPSESSIONDESC2* d, unsigned*, unsigned flags, void* self)
    {
        if (flags & 1)
            return 0;
        ((Side*)self)->found.push_back(*d);
        ((Side*)self)->names.push_back(d->name);
        return 1;
    }
    size_t Search(DPGuid app, unsigned timeout, unsigned flags)
    {
        DPSESSIONDESC2 d;
        memset(&d, 0, sizeof d);
        d.size = 80;
        d.app = app;
        found.clear();
        names.clear();
        dp->EnumSessions(&d, timeout, (void*)Found, this, flags);
        return found.size();
    }
    bool Player(const char* name)
    {
        DPNAME n = { sizeof n, 0, (char*)name, (char*)"1Y long name" };
        return dp->CreatePlayer(&id, &n, 0, 0, 0, 0) == 0 && id;
    }
    bool Get(int ms = 3000)       // the next message, as the game reads it
    {
        char data[4000];
        for (int t = 0; t < ms; t += 5, usleep(5000)) {
            int to;
            unsigned size = sizeof data;
            if (dp->Receive(&from, &to, 1, data, &size))
                continue;
            type = about = 0;
            text.assign(data, size);
            if (!from) {
                memcpy(&type, data, 4);
                if (type == 3 || type == 5) {
                    memcpy(&about, data + 8, 4);
                    char* name;
                    memcpy(&name, data + 40, sizeof name);
                    text = name;
                }
            }
            return true;
        }
        return false;
    }
    bool Name(int player, const char* want)
    {
        unsigned size = 0;
        dp->GetPlayerName(player, 0, &size);
        std::string b(size + 1, 0);
        return size && !dp->GetPlayerName(player, &b[0], &size) && !strcmp(((DPNAME*)&b[0])->shortName, want);
    }
};

int main()
{
    DPGuid app = { 0x1234, 0x5678, (int)getpid(), 0x55 }, other = { 9, 9, 9, 9 };
    Side a(""), b("127.0.0.1"), c("");
    DPSESSIONDESC2 d;
    memset(&d, 0, sizeof d);
    d.size = 80;
    d.flags = 0x44;
    d.app = app;
    d.maxPlayers = 3;
    d.name = (char*)"My Game [Anna]";
    Check(!a.dp->Open(&d, 2) && a.Player("Anna"), "a session is opened, with its first player");
    Check(b.Search(other, 300, 1) == 0, "another program's search finds nothing");
    Check(b.Search(app, 3000, 1) == 1 && b.names[0] == "My Game [Anna]" && b.found[0].curPlayers == 1 && b.found[0].maxPlayers == 3,
          "a search at an address finds it");
    Check(!b.dp->Open(&b.found[0], 1) && b.Player("Bo"), "the second joins");
    Check(a.Get() && a.type == 3 && a.about == b.id && a.text == "Bo", "the host hears of it");
    size_t n = 0;
    for (int i = 0; i < 20 && !n; i++, usleep(100000))
        n = c.Search(app, 500, 0x11);
    Check(n == 1 && c.found[0].curPlayers == 2, "the local network's list shows it once");
    Check(!c.dp->Open(&c.found[0], 1) && c.Player("Cleo"), "the third joins");
    Check(a.Get() && a.type == 3 && a.text == "Cleo" && b.Get() && b.type == 3 && b.about == c.id && b.text == "Cleo", "both others hear of it");
    Check(c.Name(a.id, "Anna") && c.Name(b.id, "Bo") && b.Name(a.id, "Anna") && b.Name(c.id, "Cleo") && a.Name(c.id, "Cleo"),
          "everybody knows every name");
    Check(b.Search(app, 300, 1) == 0, "a full session is not offered");
    Check(!b.dp->Send(b.id, 0, 0, (void*)"hello", 5) && a.Get() && a.text == "hello" && a.from == b.id && c.Get() && c.text == "hello",
          "a message to all arrives at both");
    std::string big(3900, 'x');
    Check(!c.dp->Send(c.id, a.id, 0, &big[0], 3900) && a.Get() && a.text == big && !b.Get(100), "a big one to one arrives there only");
    Check(!c.dp->Send(c.id, b.id, 1, &big[0], 3900) && b.Get() && b.text == big, "and a guaranteed one");
    Check(c.dp->Send(c.id, 77, 0, (void*)"x", 1) == (int)0x88770096, "sending to nobody is refused");
    IDirectPlay1* first;
    a.dp->QueryInterface(DP1, &first);
    first->EnableNewPlayers(0);
    first->Release();
    b.dp->DestroyPlayer(b.id);
    b.dp->Close();
    Check(a.Get() && a.type == 5 && a.about == b.id && c.Get() && c.type == 5 && c.about == b.id, "the second leaves, both hear");
    Check(b.Search(app, 300, 1) == 0, "a closed session is not offered");
    a.dp->DestroyPlayer(a.id);
    a.dp->Close();
    bool gone = c.Get() && c.type == 5 && c.about == a.id;
    Check(gone && c.Get() && c.type == 0x101, "the host leaves, the last one takes over");
    c.dp->Close();
    int ra = a.dp->Release(), rb = b.dp->Release(), rc = c.dp->Release();
    Check(!ra && !rb && !rc, "all objects are released");
    printf(g_bad ? "%d BAD\n" : "all good\n", g_bad);
    return g_bad != 0;
}
