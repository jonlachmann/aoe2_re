# SDL3 port plan

Written 2026-12-23. The goal is one native game binary for Windows, Linux and macOS on SDL3, built from the matched source. The source tree stays shared with the byte-exact VC6 build, and the user supplies the game data from their own install.

This replaces the approach in `docs/agent_plan.md` (2026-11-23), which planned to override lifted functions one at a time. With the source matched, the port builds from `Source/` alone and uses the lifted build only as a reference.

## Where we stand

| | |
|---|---|
| Game functions matched | 7030 of 7041 (11 WIP left, evening of 2026-12-23) |
| Verified, including CRT | 98.0% of functions (410 of 487 CRT bodies byte-identical) |
| Native probe build | 347 matched objects compile with clang and link; 226 names are still stubs |
| Platform surface | 13 DLLs, about 250 Win32 / DirectX imports (`docs/platform_imports.md`) |

- **The source is complete in a functional sense already.** Every game function has a body in `Source/`. WIPs are meant to be logic-identical and differ only in codegen. So the port does not have to wait for the last matches. It only needs the logic to be right.
- **The native build opens its window and runs the menus** (`Scripts/build_matched.sh`, then `Scripts/run_native.sh`; no emulation layer). A random map generates to the end; the first world update crashes. See "Screens and the world" below.
  - **Calls bind by address.** Matched files name a function through whatever class they saw it with. `Scripts/native_bind.py` reads every signature from clang's IR and generates a typed forwarder from each such name to the body at that address (about 1,280). The rest are stubs that print `stub: NAME` on first use (`AOE_STUB_ABORT=1` stops there); `build/matched/stubs.txt` lists them with the reason.
  - **Globals are in host layout.** `Scripts/native_data.py` writes each one from the exe's data with its declared type: 4-byte pointers and `long`s widened, pointers resolved to named globals, function bodies, imports and vtable slots.
  - **C library and files are native:** `Source/host/matched_crt.cpp`, `Source/host/matched_files.cpp`, `Scripts/host_symbols.txt`. A variadic body forwards with `VSPRINTF(out, fmt)` (`Source/crt/crt_callees.hpp`). The archive reader, the inflater (zlib) and the game's own compressor are tested on the user's data (`Scripts/matched_files_test.cpp`): every entry of the five archives reads back, and recompressing `empires2.dat` gives the shipped file byte for byte.
  - It is compiled with VC6's rules (`-fno-strict-aliasing -fwrapv -ffp-contract=off -ffp-eval-method=double`).
  - About 230 `MATCHED_NATIVE` guards are left in 76 files (2,900 at the start). What remains is mostly host and platform code, x86 assembly and the disc check.
  - About 126 calls pass no `this` or an argument too few: the original left the value in a register. They need a source fix, not a binding.
- **A wrong call can look right.** The compressor first linked one helper to a stub: output still unpacked correctly, only twice the size. Compare with the original's output (the exe's own code runs under unicorn), not just a round trip.
- **The lifted game is a working oracle.** `Source/lifted` on win32hle (SDL2-compat on SDL3) boots on macOS and plays Random Map. It is native code we can instrument, which makes it the cheapest reference to diff a port against.
- **The platform seams have engine names now:**

  | Class | Wraps |
  |---|---|
  | `TDrawSystem` / `TDrawArea` | DirectDraw, plus GDI text |
  | `TSound_Driver` | DirectSound |
  | `TMusic_System` | MCI and xaudio |
  | `TCommunications_Handler` | DirectPlay |
  | `TRegistry` | advapi32 |
  | the window procedure and message loop | window and input |

  `docs/platform_imports.md` lists every import with its callers.

## Ground rules

- **One source tree.** The VC6 gate (`match.py [N/N]`, `check_calls`) stays green for every port commit. A port change is either codegen-neutral under VC6 (types, `static_assert`s, named members) or sits behind a port-only macro (`AOE_PORT`) at the seams.
- **No game content in the repo or in releases.** The port asks for the user's install directory and reads the DAT, DRS, language and scenario files from there.
- **Every phase has an oracle check:**
  - per-turn sync checksums against the lifted build;
  - screenshots against the original under Wine;
  - recorded-game replays.
- **Vanilla first.** Widescreen, higher resolutions, new UI and engine fixes come after parity, behind options.

## Decisions

Each has a recommendation, so work can start. The ones marked **(you)** need your answer before their phase.

| Question | Options | Recommendation |
|---|---|---|
| D1. Pointer model | (a) 32-bit only; (b) 64-bit host with a 32-bit guest arena (extend `GPTR`/`ADDR`); (c) a real 64-bit-clean port | **(c).** macOS on arm64 can't run 32-bit code, so (a) drops the Mac. (b) runs every pointer field through a conversion and mixes two pointer kinds in one program, which breeds bugs. With classes and members named, (c) is a bounded audit (Phase 3). |
| D2. Where SDL3 plugs in | Emulate the Win32/DirectX APIs, or replace the engine's platform classes | **Replace the engine classes:** draw system, sound driver, music, comms, registry, window/input. Keep a thin compat header for the leftovers: file I/O, time, string and message-box calls. |
| D3. Text rendering **(you)** | The game draws text with GDI fonts onto its surfaces. Use SDL3_ttf with metric-compatible free fonts, or rasterise the user's own Windows fonts | **SDL3_ttf with metric-compatible free fonts** (for example Liberation or Arimo for Arial), shipped with the port; Windows fonts optional if present. Check against screenshots. |
| D4. Multiplayer | Speak DirectPlay's wire protocol (cross-play with the 1999 game), or carry the game's own command layer over UDP | **DirectPlay 4's wire protocol over TCP/IP** (user, 2026-12-23: keep cross-play if we can). It is published, and the game uses little of it. See "Cross-play with the original". |
| D5. Rendering | Keep the 8-bit paletted software renderer, or move to GPU sprites | **Keep it.** Present the 8-bit buffer through a palette lookup into a streaming `SDL_Texture`, with aspect-correct scaling. |
| D6. Intro movies | AVI through msvfw32 | **Skip at first** behind a flag; add a small decoder later. |
| D7. CRT and allocator | The 487 CRT/SmartHeap bodies | **Use the host libc and C++ runtime** in the port. The reconstructed CRT stays for the VC6 build only. |

## Cross-play with the original

Checked 2026-12-23 in the matched source and Microsoft's published specifications [MC-DPL4CS] (core) and [MC-DPL4R] (reliable mode). It looks feasible. Nothing has been tried against a running original yet.

**The wire protocol is small.**
- The game reaches DirectPlay through a few calls: enumerate and open a session, create a player, `Send`, `Receive`, message count, caps, session description.
- `HostSession_42E730` opens with flags `0x44`. It adds `0x2000`, DirectPlay's reliable mode, only for modem games. So TCP/IP needs [MC-DPL4CS] alone.
- The game sends with flags 0 and does its own acknowledging and resending (`gtdEnabled_1dcc`, always on once connected). Its header is `{cmd, count, 2 pad bytes, turn, serial}`, 12 bytes, then the payload.
- Sessions are found by UDP broadcast to port 47624; play uses TCP and UDP ports 2300 to 2400. Messages carry socket addresses, so play across NAT needs port forwarding or a VPN, as in 1999.

**What the port must keep:**
- Message structs at their original sizes: no `long` or pointer in anything passed to `Send`. Several are declared with `unsigned long` today (`Msg42AB80`, the checksum record).
- The application GUID and the version checks.
- The comms handler's own code. The new transport goes under it, at the DirectPlay calls.

**The hard part is identical floats.** Players exchange checksums (`tsyncchecker.cpp`), so every simulation result must equal the original's x87 result bit for bit.
- The original runs the x87 at 53 bits (the CRT sets it at startup, `0x600E98`; no other call that changes it was found). That is double arithmetic, which SSE and NEON do identically. So float *expressions* are evaluated in double: `-ffp-eval-method=double`.
- A float *local* that VC6 kept in an x87 register was not rounded either. Declare it `FPREG` (`Source/ptrint.h`): `float` under VC6, `double` natively.
- `Scripts/fp_compare.py` runs the exe's code and the port's side by side on random input. Of 45 leaf functions 42 are bit-exact (37 with plain float evaluation). The other three:
  - `0x47ADB0`: the local `total` needs `FPREG`; waits for the WIP in that file.
  - `0x57DE20`: float-to-int conversion out of range (a tiny or zero divisor). `_ftol` keeps the low 32 bits of a 64-bit result; SSE and arm64 each do something else. The port needs its own conversion where this can happen.
  - `0x4C2050`: an explicit `(float)` cast of an int above 2^24, which a real map does not reach.
- Not covered yet: functions that call others, and `sin`, `cos`, `atan2`, which the x87 computes in hardware. They need our own versions that reproduce its results.

**Order of work:** port-to-port games over this protocol first; then the headless harness (Phase 2) against the original's checksums; then a real game against the original under Wine.

## Phases

Phases 1–4 can start now, alongside the last matching. Only Phase 0 depends on matching itself.

### Phase 0: finish matching, and relink with VC6 (ongoing)

- Finish the remaining WIPs.
- Separately, link the whole VC6 object set (matched code, WIPs, the reconstructed CRT) into an exe and run it under Wine.

This is the classic decomp milestone. It proves nothing is missing and that the WIPs behave the same, before any porting starts.

**Done when** an exe built only from `Source/` boots to the menu and plays a Random Map under Wine like the original. Once every function is matched, its `.text` should compare equal to the original's.

### Phase 1: a real native build of the whole tree (can start now)

1. Turn the probe build into a CMake build of every TU with clang, gcc and MSVC (x64).
2. Remove the `MATCHED_NATIVE` exclusions by giving each file the shared declarations it needs. Keep them codegen-neutral under VC6.
3. Replace the generated stubs with real definitions until no stubs remain.
4. Link the platform imports against a temporary "null" backend.

**Done when:**
- the tree links natively on macOS arm64 and Linux x64 with zero generated stubs;
- it builds with `-Werror` on a chosen warning set;
- the VC6 gate is unchanged.

### Phase 2: a headless simulation harness (can start now)

1. Run the game logic with no window or sound. Load the DAT from the user's install, generate a random map from a seed, and step turns.
2. Feed commands from a script or a recorded game.
3. Log a checksum per turn: unit positions, resources, RNG state.
4. Run the same steps in the lifted build, which can be instrumented easily, and compare.

**Done when** a 30-minute AI-vs-AI game on a fixed seed gives the same per-turn checksums in the port and the lifted oracle.

### Phase 3: 64-bit cleanliness (can start now)

Audit with the compiler and scripts:

- clang's `-Wpointer-to-int-cast`, `-Wint-to-pointer-cast` and `-Wshorten-64-to-32`.
- About 550 lines in 88 files with raw `*(T*)((char*)p + off)` accesses: replace them with the named members.
- About 610 pointer→int and 560 int→pointer casts (clang's count, 2026-12-23): use `PTRINT` (`Source/ptrint.h`) or the real pointer type.
- Pointers kept in `int` fields: list nodes, user data, `lParam`.
- Any file I/O that reads or writes whole structs holding pointers.

**The source itself becomes 64-bit clean** (user, 2026-12-23: no WebAssembly or other 32-bit container). One real class per object, pointer fields declared as pointers. Under VC6 a pointer and an `int` give the same code, so nearly all of this is free.

How to convert a class, and the checks that find what the compiler does not:

- `Source/ptrint.h`: `PTRINT` for an integer that holds a pointer, `PAD(vc6, native)` for padding in a partial view, `OFF(CLASS, vc6, native)` for a raw offset. An object id is an `int`, never `PTRINT`: an id of -1 passed as `int` to a 64-bit parameter arrives as 0xFFFFFFFF.
- Views of one object share a field list (`*_fields.inc`). A stand-in's size is `sizeof(RealClass)` where the class is visible. `Scripts/view_pads.py` computes the pads of the rest from `data/types/view_classes.json`.
- `Scripts/audit_sizes.py`: allocations smaller than the native class.
- `Scripts/check_widths.py`: virtual calls whose view passes 32 bits where the body takes 64, or the reverse. VC6 cannot tell them apart, so these match and still crash. Past the eighth argument one wrong width shifts all later ones. Run it after a native build.
- `Scripts/check_args.py`: the same for int against float.
- `data/folded.json`: which class owns the native body of a function the linker folded.
- A header edit can move VC6's symbol numbering and break an unrelated match in the same file (0x41BC80, 0x51A2E0, 0x556D50, 0x501120). Unused `extern` declarations at the top of the file bring it back. Run the whole `match.py`.

**The startup path is done (2026-12-23).** The native game runs its own `WinMain`, both game-object constructors, registry, debug log, command line and window class, and stops at `CreateWindowExA`: the first thing the SDL3 backend has to supply. What that took, and how to do the next class:

- *Name the fields.* `RGE_Base_Game` and `TRIBE_Game` have a member for every offset the code uses, so the native layout may differ. Dump the 32-bit layout with clang (`-fdump-record-layouts`) before and after, to prove that no offset moved.
- *Vtables.* A constructor that stores its vtable by address says `SET_VTABLE(this, 62C1E0)` (`Source/vtable.h`). Natively that is the exe's table with each slot bound to the native function. About 200 such stores are left.
- *Constructors and destructors* carry no address in their name. `Scripts/check_calls.py --targets` reads from the exe where the original's calls to them go and writes `data/call_targets.json`; `native_bind.py` binds by it. Run it again after adding matches (needs `llvm-undname`).
- *Object sizes.* `new_5F8F60(0x1c94)` passes a 32-bit size, so natively every block is allocated twice as large and cleared.
- *Win32 handles stay `int`.* The backend hands out small numbers.
- `Source/host/matched_win32.cpp` has the Windows calls needed before the window. The registry is `registry.txt` in the run folder.

Past the window, `SetupSound_41E070`, `SetupComm_41DE50` and some other steps in `app/basegame.cpp` still have a native branch that only pretends to succeed. Switch each to the original body when its class is converted, as was done for the ones before the window. The game object's destructor (`0x5B1190`) is also still switched off natively.

Add `static_assert(offsetof(...))` checks that run only in the 32-bit/VC6 build. The original layouts stay documented, and the 64-bit layouts are free to differ.

**Done when** the Phase 2 harness runs clean under ASan and UBSan on 64-bit and still matches the oracle's checksums.

### Phase 4: the platform interface and the SDL3 backend (the interface can start now)

Add a small `Source/platform/` interface under the engine's platform classes. Under `AOE_PORT` the classes call it; the VC6 build keeps the original code. Implement it on SDL3, cheapest and most isolated first:

1. **Time, files, config:**
   - `timeGetTime` → `SDL_GetTicks`;
   - registry → an ini file under `SDL_GetPrefPath`;
   - case-insensitive file lookup into the user's install, for Linux and macOS.
2. **Window and input:** SDL events become the messages the window procedure handled: mouse, keys, focus, and IME through `SDL_StartTextInput`.
3. **Video:** the 8-bit buffer, palette and page flip (D5), with dirty rects kept as the engine uses them, plus text (D3).
4. **Sound:** DirectSound buffers → `SDL_AudioStream`s mixed per voice, with volume and pan as the sound driver sets them.
5. **Music:** the game's own xaudio MP3 decoder into an SDL audio stream. The CD-audio MCI path is stubbed. The decoder is `Source/lib/xaudio`; only its inner output loop (0x5F4280, x87 assembly) has a C version for the native build. All 433 MP3s of the game decode within 1 LSB of ffmpeg and mpg123 (`sound_test --mp3 OUT_DIR FILE...` writes the samples).
6. **Network:** a small DirectPlay 4 implementation on sockets behind the comms handler (D4). The DirectPlay lobby launch is stubbed.
7. **Intro movies:** last (D6).

**Done when:**
- the port plays a full skirmish on macOS, Linux and Windows with no Win32/DirectX symbol linked;
- screenshots of fixed scenes match the original under Wine, allowing for font differences.

**The window and input step is done (2026-12-23).** With SDL3 installed (`SDL3=PREFIX`, otherwise searched in the usual places) `Scripts/build_matched.sh` builds `Source/platform/` and the native game opens its window, runs the original `Setup`, window procedure, message loop and idle tick, shows its frames and exits cleanly when closed. Without SDL3 those calls stay stubs.

- `window.cpp`: the Win32 window, message, timer, mouse, keyboard and cursor calls the game makes. SDL events become messages for the game's own window procedure. Focus changes from SDL are posted, never sent, because they can arrive while a handler runs.
- `video.cpp`: small DirectDraw objects behind the game's existing calls, with surfaces in memory and the 8-bit primary shown through its palette. **This departs from D2:** `TDrawSystem` stays as it is, since its original code works and only a few DirectDraw calls are under it. 
- `text.cpp`: device contexts, fonts and text, rasterised by FreeType one bit per pixel, with heights computed as GDI does (D3). `AOE_FONTS` points at another font folder.
- `audio.cpp`: sound buffers and the music stream. `edit.cpp`: the text input control.
- `net.cpp`: DirectPlay 4 over TCP/IP, in the wire format of Microsoft's published specification [MC-DPL4CS] (D4), behind the interfaces of `game/dplay.hpp`. The communications object, its command queue, speed control, sync checker and lobby handler above it are the matched code. See "Multiplayer" below.
- `Scripts/platform_test.cpp` checks events, messages and blits on SDL's dummy display in every build. `AOE_SHOT=FILE.bmp` saves the frame once a second and `AOE_QUIT_AFTER=SECONDS` presses the close button. Screenshots hold game content: never commit them.
- `Scripts/native_varargs.pl` corrects variadic calls made through fixed-argument casts, which arm64 passes differently.
- A vtable slot whose function has no native body now reports itself as `stub: 0xADDR (through a table)`.
- **Drawing routines (done):** `crt/this_cod_native.hpp` holds C bodies for the assembly in `crt/this_cod_asm.cpp` (sprite decoder, line, occlusion outline). `Scripts/blit_test.py` runs random sprites through them and through the original code in an emulator and compares every pixel, in every build. The file's header lists the two known differences, both a few pixels at run edges.
- **Reference:** reG2 (the GTA2 port in the sibling `gta2_re` project) has the same shape: a compat layer under the Win32 names on SDL3 (`Port/compat`), and `Port/docs/64bit.md` for file formats that hold 4-byte pointers.

**Screens and the world (2026-12-23).**

| | State |
|---|---|
| Main menu, single player settings, campaigns, saved games, options, hotkeys, history, custom scenario | Work by clicking; frames looked at |
| Zone and editor lists | Open and work |
| Multiplayer | Two and three Macs play, see "Multiplayer" below |
| Credits, in-game menu, about, save game | Draw correctly when opened by force |
| Achievements, diplomacy, chat | Tried only with a made-up world |
| Technology tree | Frame is black: needs civilisation data |
| Data file, civilisations, sprites, players, random map | Load and generate to the end; the content of the map is not checked yet |
| First world update | Crashes: the current blocker |
| In-game screen | Compiles and matches, never run natively |
| Intro movies | Stub |

Tests without a hand on the mouse:

- `AOE_INPUT="3 move X,Y; 6 click X,Y; 7 key 27; 8 text Anna; 9 shot /abs/FILE.bmp"`: timed input, seconds first.
- `AOE_TEST_WORLD=SECONDS` starts a random map without the menus (`AOE_TEST_MAP`, `AOE_TEST_SIZE`, `AOE_TEST_PLAYERS`).
- `AOE_BOT=1` with it lets a simple bot (`Source/host/bot.cpp`) play the human side through the game's own command queue, so a run also
  tests orders, building, training, research and combat of player 1. With `AOE_TEST_SEED=N AOE_TEST_STEP=50` nothing is paced: an hour of
  game clock takes about 12 seconds. `AOE_BOT_LOG=1` prints every order. Run several seeds side by side, each in its own copy of the run folder.

**Multiplayer (2026-12-24).** Two and three copies of the native build play together, found on the LAN or by address.

- A host listens on UDP and TCP 47624 for searches; every copy uses one port from 2300 to 2400 on both. A host behind a router must forward
  47624 and 2300-2400, UDP and TCP, and so must the players who join: DirectPlay opens connections in both directions.
- The game's own layer orders, repeats and checks its messages, so the transport only has to deliver most datagrams.
- Checked with bots on every side and `AOE_TEST_SYNC=FILE`, which writes the random number and a hash over all objects and players for
  every world time; `Scripts/sync_test.py FILE FILE` compares the machines. Same on all sides: a LAN game, 10% loss with 80 ms delay, three
  players, going on after the host left (a vote, then a new host), a computer player, a saved game restored by both.
- `Scripts/net_test.sh` checks the transport alone, under the thread and the address sanitizer. `Scripts/net_game.sh` plays whole games through
  the menus. `AOE_NET_LOG=1` prints the protocol, `AOE_NET_PORT` moves the search port so that sets of games can run side by side,
  `AOE_NET_LOSS=PERCENT` and `AOE_NET_DELAY=MS` make the line worse.
- The clock starts anew in every run: the game compares milliseconds as signed numbers, which fails on a computer that has been on for 25 days.
- Open: play against the 1999 game (whether player datagrams go without a header there is from memory, not from the specification), the
  same game on Intel and Apple processors, hour-long games.

The disc check (`CheckCD_41F0C0`) answers yes natively: the installed files stand for the disc. Keep that guard.

### Phase 5: platform matrix and packaging (after Phase 4)

- **CI:** builds for Windows x64, Linux x64 and arm64, and macOS arm64 (universal if wanted). Each one runs the headless harness and the VC6 gate.
- **First run:** the port asks for the install directory (SDL's file dialog) and checks it holds the 1999 data files.
- **Saves and config** go to the user's preference path.
- **Releases** contain only the binary, SDL3 and the bundled fonts.

**Done when** a tagged release builds on all targets, and the same recorded game replays with equal checksums on every platform.

### Phase 6: multiplayer and parity, then retire the lifted build (after Phase 5)

- Two port builds on different OSes play a LAN game without desync.
- Saved games and scenarios from the original load in the port.
- Remove `Source/lifted` and win32hle from the run path; keep them as an archived oracle.

**Done when** cross-platform LAN games stay in sync for an hour, and the original's saves and scenarios load.

## Risks

- **Floating-point determinism (the biggest one).** The original uses x87 with 80-bit intermediates; native 64-bit builds use SSE on x64 and NEON on arm64. Lockstep multiplayer and replays need every build to compute the same floats.
  - Within the port: build with `-ffp-contract=off` and no fast-math, and ship our own trig functions instead of each platform's libm.
  - Against the original's recorded games: bit-exact replays are uncertain. Treat them as a stretch goal and measure them in Phase 2.
- **GDI text and metrics.** Panels lay out text from GDI measurements, so a font with different metrics can wrap or truncate differently. This decides D3.
- **Hidden 32-bit assumptions** beyond what the scans find, such as an array of pointers sized as `n * 4`, or a hash of a pointer value. ASan and the checksum harness are the safety net.
- **Threads.** DirectPlay and the sound driver run callbacks on their own threads. Map these explicitly onto SDL threads and audio callbacks.
- **Timing.** The game loop is paced on `timeGetTime` and `Sleep`. Keep the same tick semantics, so the game speed and the AI's timing don't change.
- **Third-party code in the source.** The reconstructed xaudio and SmartHeap bodies belong to other vendors. Decide whether a release ships them or replaces them, for example dr_mp3 for MP3 and the system `malloc`.

## How to staff it

One or two agents at a time, in sequence. Each works in a worktree, gates every commit with the VC6 check plus the native build, and hands over a short report. A sensible order:

1. Phase 0's relink and Phase 1 together.
2. Then Phases 2 and 3 together.
3. Then Phase 4, seam by seam.

The last matching waves can keep running beside Phase 1, as long as they don't edit the same files.

## The Mac app

`Scripts/build_app.sh` packs what `Scripts/build_matched.sh` linked as `build/app/Age of Empires II Native.app` and a zip of it, with SDL3,
FreeType and libpng inside. It holds no game files. On its first start (`Source/platform/install.cpp`) it asks for the folder of a 1999
installation, checks `empires2.exe` (only link time 0x37DDFC16) and the data files, and copies the folder to
`~/Library/Application Support/Age of Empires II Native/Game`. The game runs there: saves, settings and `native.log` are in the same place.

- Apple silicon only, and not older than the macOS that Homebrew's libraries were built for (`LSMinimumSystemVersion`).
- The signature is ad hoc. On another Mac the first start has to be allowed in System Settings, Privacy & Security.
- Tests: `AOE_DATA_DIR` replaces the place in the Library, `AOE_GAME_FOLDER` answers the folder question.
