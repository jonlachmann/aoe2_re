// The one SDL3 window, shared by the platform backend's files.
#pragma once
#include <SDL3/SDL.h>

SDL_Window* PlatformWindow();       // null before the game creates its window
SDL_Renderer* PlatformRenderer();
void PlatformSetMode(int w, int h); // the game's resolution: what its window's client area measures
void PlatformSize(int* w, int* h);

void PlatformPresent();             // show what changed (video.cpp)
void PlatformShot(const char* file); // save the picture as it is now
void PlatformRepaint();             // the window lost its picture: show it again
void PlatformVideoClosed();         // the renderer is going away

bool PlatformWindowRect(int h, int* r);   // a visible child window's place in the picture
int PlatformFocus();

// text.cpp draws on a surface's pixels through a GDI device context
struct PlatformBits { unsigned char* bits; int w, h, pitch; };
int PlatformOpenDC(const PlatformBits& s);
void PlatformCloseDC(int dc);
bool PlatformDeleteObject(int h);   // a font, pen or region; false if the handle is not one
const unsigned char* PlatformPalette();   // 256 r, g, b, flags

// edit.cpp: the "edit" child windows
void EditCreate(int h, int parent, int id, unsigned long style);
void EditDestroy(int h);
bool EditIs(int h);
void EditSetText(int h, const char* s);
const char* EditText(int h);
long EditProc(int h, unsigned m, long wp, long lp);
bool PlatformEditsShown();
bool PlatformEditsBlinked();
void PlatformDrawEdits(const PlatformBits& frame);
