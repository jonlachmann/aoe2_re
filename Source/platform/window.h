// The one SDL3 window, shared by the platform backend's files.
#pragma once
#include <SDL3/SDL.h>

SDL_Window* PlatformWindow();       // null before the game creates its window
SDL_Renderer* PlatformRenderer();
void PlatformSetMode(int w, int h); // the game's resolution: what its window's client area measures
void PlatformSize(int* w, int* h);

void PlatformPresent();             // show what changed (video.cpp)
void PlatformRepaint();             // the window lost its picture: show it again
void PlatformVideoClosed();         // the renderer is going away

// text.cpp draws on a surface's pixels through a GDI device context
struct PlatformBits { unsigned char* bits; int w, h, pitch; };
int PlatformOpenDC(const PlatformBits& s);
void PlatformCloseDC(int dc);
bool PlatformDeleteObject(int h);   // a font, pen or region; false if the handle is not one
const unsigned char* PlatformPalette();   // 256 r, g, b, flags
