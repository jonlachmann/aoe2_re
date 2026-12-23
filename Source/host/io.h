// <io.h> for the native build: the file search of matched_files.cpp.
#pragma once
struct _finddata_t {
    unsigned attrib;
    int time_create, time_access, time_write;
    unsigned size;
    char name[260];
};
extern "C" long _findfirst(const char* spec, struct _finddata_t* fd);
extern "C" int _findnext(long h, struct _finddata_t* fd);
