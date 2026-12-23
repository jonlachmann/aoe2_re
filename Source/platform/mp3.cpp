// The MP3 decoder as the sound driver (sim/tsound_driver.cpp) calls it. Opening one fails here:
// the driver then drops the stream and the game goes on without it. A decoder fills in these
// calls; the one in Source/lib/xaudio has the same entry points, so this file goes when it runs
// natively.
//
// The object `*out` points at holds the input stream at +0x04 and the format at +0x14: see
// T522Mp3Dec in the driver (rate, bytes per sample, stereo, bytes per decoded frame).
int sub_5EDA60(long* out) { *out = 0; return -104; }     // open: 0, or an error
void sub_5F0190(long) {}                                 // close
int sub_5EF7A0(long, void*) { return -1; }               // decode one frame of 16-bit PCM: 0 ok, -600 needs more input
void sub_5F0810(void*, void*, int) {}                    // input: append bytes
void sub_5F0880(void*) {}                                // input: drop what is there
void sub_5F08B0(void*) {}                                // the memory input module's methods
void sub_5EDCC0(long, void*) {}                          // register it
int sub_5EE200(long, int, int) { return -1; }            // open the input stream
int sub_5EE380(long) { return -1; }                      // start it
void sub_5EE620(long) {}                                 // stop it
void sub_5EE2F0(long) {}                                 // close it
