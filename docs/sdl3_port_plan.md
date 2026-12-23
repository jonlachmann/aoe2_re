# SDL3 port plan

Written 2026-12-23. The goal is one native game binary for Windows, Linux and macOS on SDL3, built from the matched source. The source tree stays shared with the byte-exact VC6 build, and the user supplies the game data from their own install.

This replaces the approach in `docs/agent_plan.md` (2026-11-23), which planned to override lifted functions one at a time. With the source matched, the port builds from `Source/` alone and uses the lifted build only as a reference.

## Where we stand

| | |
|---|---|
| Game functions matched | 6966 of 7042 (76 WIP left, 25 parked) |
| Verified, including CRT | 98.0% of functions (410 of 487 CRT bodies byte-identical) |
| Native probe build | 347 matched objects compile with clang and link, with stubs |
| Platform surface | 13 DLLs, about 250 Win32 / DirectX imports (`docs/platform_imports.md`) |

- **The source is complete in a functional sense already.** Every game function has a body in `Source/`. WIPs are meant to be logic-identical and differ only in codegen. So the port does not have to wait for the last 76 matches. It only needs the logic to be right.
- **A native probe build exists** (`Scripts/build_matched.sh`), but it doesn't run the game:
  - About 2,900 `#ifndef MATCHED_NATIVE` guards hide local views and declarations from it.
  - About 2,100 missing symbols are filled with stubs that return 0 (2026-12-23). Most already have a real body under another name; `Scripts/stub_map.py` lists each stub with its definition.
  - C library calls go to the host: `Source/host/matched_crt.cpp` for the game's statically linked CRT, `Scripts/host_symbols.txt` for direct libc / C++ runtime names. `vsprintf` is still a stub (reason in the file header).
  - Files work: `Source/host/matched_files.cpp` has the CRT and Win32 file calls on POSIX, with Windows paths mapped to the host's. The archive reader, the inflater (zlib) and the game's own compressor run natively. `build_matched.sh` tests them on the user's data (`Scripts/matched_files_test.cpp`): every entry of the five archives reads back, and recompressing `empires2.dat` gives the shipped file byte for byte.
  - It is compiled with VC6's rules (`-fno-strict-aliasing -fwrapv -ffp-contract=off`).
  - A call whose declared argument types differ from the body's links to a stub without any warning, and the result can look right: the compressor only packed badly. Compare with the original's output, not just a round trip.
  - About 360 stubs have a matched body that `#ifndef MATCHED_NATIVE` switches off. Few can simply be switched on: destructors and constructors use per-file stand-in base classes and original vtable addresses (they need the real class hierarchy), others keep pointers in `int` (Phase 3), call Windows / DirectPlay (platform phase) or are x86 assembly.
  - A guest-pointer layer (`GPTR`, `ADDR`) keeps 32-bit layouts on a 64-bit host in a few places.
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
| D4. Multiplayer **(you)** | Speak DirectPlay's wire protocol (cross-play with the 1999 game), or carry the game's own command layer over UDP | **The game's own command layer over UDP** (SDL3_net or plain sockets): LAN and direct IP between port builds. Cross-play with the original is a stretch goal. |
| D5. Rendering | Keep the 8-bit paletted software renderer, or move to GPU sprites | **Keep it.** Present the 8-bit buffer through a palette lookup into a streaming `SDL_Texture`, with aspect-correct scaling. |
| D6. Intro movies | AVI through msvfw32 | **Skip at first** behind a flag; add a small decoder later. |
| D7. CRT and allocator | The 487 CRT/SmartHeap bodies | **Use the host libc and C++ runtime** in the port. The reconstructed CRT stays for the VC6 build only. |

## Phases

Phases 1–4 can start now, alongside the last matching. Only Phase 0 depends on matching itself.

### Phase 0: finish matching, and relink with VC6 (ongoing)

- Finish the 76 WIPs.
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
- About 630 raw `*(T*)((char*)p + off)` accesses: replace them with the named members.
- About 200 pointer↔int casts: use `intptr_t` or the real pointer type.
- Pointers kept in `int` fields: list nodes, user data, `lParam`.
- Any file I/O that reads or writes whole structs holding pointers.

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
5. **Music:** the game's own xaudio MP3 decoder into an SDL audio stream. The CD-audio MCI path is stubbed.
6. **Network:** the comms handler's transport over UDP (D4). Lobby and session handling become a thin replacement for the DirectPlay lobby.
7. **Intro movies:** last (D6).

**Done when:**
- the port plays a full skirmish on macOS, Linux and Windows with no Win32/DirectX symbol linked;
- screenshots of fixed scenes match the original under Wine, allowing for font differences.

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
