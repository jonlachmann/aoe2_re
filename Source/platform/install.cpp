// The Mac app's first start. The app holds no game files: it asks for the folder of a 1999 installation, checks it, and
// copies it to ~/Library/Application Support/Age of Empires II Native, where the game then runs (saves and settings
// live there too). For tests: AOE_DATA_DIR replaces that place, AOE_GAME_FOLDER answers the question.
#include <limits.h>
#include <SDL3/SDL.h>
#include <copyfile.h>
#include <removefile.h>
#include <dirent.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include <sys/stat.h>
#include <unistd.h>
#include <string>

static const char TITLE[] = "Age of Empires II";
static const char EXE[] = "empires2.exe";
static const unsigned EXE_STAMP = 0x37DDFC16;   // link time of the only version the native code was made from

// the entry of a folder with this name in any case, or ""
static std::string Entry(const std::string& dir, const char* name)
{
    std::string found;
    if (DIR* d = opendir(dir.c_str())) {
        while (struct dirent* e = readdir(d))
            if (!strcasecmp(e->d_name, name))
                found = dir + "/" + e->d_name;
        closedir(d);
    }
    return found;
}

static bool RightVersion(const std::string& exe)
{
    unsigned char b[0x400];
    FILE* f = fopen(exe.c_str(), "rb");
    size_t n = f ? fread(b, 1, sizeof(b), f) : 0;
    if (f)
        fclose(f);
    if (n < sizeof(b) || b[0] != 'M' || b[1] != 'Z')
        return false;
    unsigned pe = b[0x3c] | b[0x3d] << 8 | b[0x3e] << 16 | (unsigned)b[0x3f] << 24;
    if (pe > sizeof(b) - 12 || memcmp(b + pe, "PE\0\0", 4))
        return false;
    return (b[pe + 8] | b[pe + 9] << 8 | b[pe + 10] << 16 | (unsigned)b[pe + 11] << 24) == EXE_STAMP;
}

// "" when the folder holds what the game needs, else what is wrong with it
static std::string Problem(const std::string& dir)
{
    std::string exe = Entry(dir, EXE), data = Entry(dir, "Data");
    if (exe.empty())
        return "There is no empires2.exe in this folder.";
    if (!RightVersion(exe))
        return "The empires2.exe in this folder is another version. This app needs the original 1999 release "
               "of The Age of Kings, without The Conquerors or a later patch.";
    static const char* const files[] = { "empires2.dat", "gamedata.drs", "graphics.drs", "interfac.drs", "sounds.drs", "terrain.drs" };
    for (int i = 0; i < 6; i++)
        if (data.empty() || Entry(data, files[i]).empty())
            return std::string("The file Data/") + files[i] + " is missing. Please choose a full installation.";
    return "";
}

struct Answer { bool done; std::string path; };
static void SDLCALL Chosen(void* to, const char* const* files, int)
{
    Answer* a = (Answer*)to;
    if (files && files[0])
        a->path = files[0];
    a->done = true;
}

static std::string AskFolder()
{
    if (const char* given = getenv("AOE_GAME_FOLDER"))
        return given;
    Answer a = { false, "" };
    SDL_ShowOpenFolderDialog(Chosen, &a, 0, 0, false);
    while (!a.done) {
        SDL_PumpEvents();
        SDL_Delay(20);
    }
    return a.path;
}

static bool Ask(const std::string& text)
{
    fprintf(stderr, "install: %s\n", text.c_str());
    if (getenv("AOE_GAME_FOLDER"))
        return false;
    const SDL_MessageBoxButtonData buttons[] = {
        { SDL_MESSAGEBOX_BUTTON_ESCAPEKEY_DEFAULT, 0, "Quit" },
        { SDL_MESSAGEBOX_BUTTON_RETURNKEY_DEFAULT, 1, "Choose Folder..." },
    };
    const SDL_MessageBoxData box = { SDL_MESSAGEBOX_INFORMATION, 0, TITLE, text.c_str(), 2, buttons, 0 };
    int hit = 0;
    return SDL_ShowMessageBox(&box, &hit) && hit == 1;
}

static bool MakeDirs(const std::string& dir)
{
    for (size_t i = 1; i != std::string::npos;) {
        i = dir.find('/', i + 1);
        if (mkdir(dir.substr(0, i).c_str(), 0755) && errno != EEXIST)
            return false;
    }
    return true;
}

static bool Copy(const std::string& from, const std::string& to)
{
    // a half finished copy of an earlier try is ours: it never has the final name
    std::string part = to + ".part";
    removefile_state_t none = 0;
    removefile(part.c_str(), none, REMOVEFILE_RECURSIVE);
    char real[PATH_MAX];   // of a link copyfile would copy only the link: the game would then play in, and change, the original
    if (!realpath(from.c_str(), real)) {
        fprintf(stderr, "install: %s\n", strerror(errno));
        return false;
    }
    if (copyfile(real, part.c_str(), 0, COPYFILE_ALL | COPYFILE_RECURSIVE | COPYFILE_CLONE) || rename(part.c_str(), to.c_str())) {
        fprintf(stderr, "install: %s\n", strerror(errno));
        return false;
    }
    return true;
}

// Moves to the folder the game runs in and returns the path of its executable (whose data the native code reads);
// 0 when the user gave up.
const char* PlatformAppFolder()
{
    static std::string exe;
    const char* set = getenv("AOE_DATA_DIR");
    const char* home = getenv("HOME");
    std::string dir = set ? set : std::string(home ? home : ".") + "/Library/Application Support/Age of Empires II Native";
    std::string game = dir + "/Game";
    if (Problem(game) != "") {
        SDL_SetAppMetadata(TITLE, 0, 0);
        if (!SDL_Init(SDL_INIT_VIDEO)) {
            fprintf(stderr, "install: %s\n", SDL_GetError());
            return 0;
        }
        struct stat st;
        if (!stat(game.c_str(), &st)) {   // never overwrite a folder that may hold saved games
            std::string text = "The game folder is damaged: " + Problem(game) + "\n\nMove it away and start again:\n" + game;
            fprintf(stderr, "install: %s\n", text.c_str());
            if (!getenv("AOE_GAME_FOLDER"))
                SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, TITLE, text.c_str(), 0);
            return 0;
        }
        std::string text = "Please choose the folder where Age of Empires II: The Age of Kings is installed "
                           "(the one with empires2.exe). The game files are copied; the folder itself is not changed.";
        for (bool asked = false;; asked = true) {
            if ((!getenv("AOE_GAME_FOLDER") || asked) && !Ask(text))
                return 0;
            std::string from = AskFolder();
            if (from.empty())
                continue;
            std::string wrong = Problem(from);
            if (wrong.empty() && MakeDirs(dir) && Copy(from, game))
                break;
            text = wrong.empty() ? "The files could not be copied. Is there enough space on the disk?" : wrong;
        }
    }
    if (chdir(game.c_str()))
        return 0;
    if (!isatty(2)) {   // started from the Finder: messages and crash reports go to a file there
        freopen("native.log", "w", stderr);
        setvbuf(stderr, 0, _IONBF, 0);   // a crash must not lose the lines before it
        dup2(2, 1);
    }
    exe = Entry(game, EXE);
    return exe.c_str();
}
