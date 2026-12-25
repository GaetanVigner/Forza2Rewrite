<!-- title_readme:icon begin ea55ab6e -->
<img src="docs/icon.png" alt="Forza Motorsport 2 icon" width="128" height="128" align="right"/>

<!-- title_readme:icon end -->
<!-- title_readme:header begin 18f0c859 -->
# Forza Motorsport 2 (Xbox 360) — native PC recompilation (static recomp) on Any360

**Forza Motorsport 2 on PC, as native code.** This is an Xbox 360 recompilation: the game's PowerPC executable is statically recompiled (a recomp, not an emulator) into a native PC port, then moved step by step onto [Any360](https://github.com/GaetanVigner/Any360), native Xbox 360 system calls and a Vulkan renderer, for Windows desktops, Linux and the Steam Deck. Unlike an Xbox 360 decompilation, the original game code runs from the first day. It starts from a recompilation of the game's executable with ReXGlue v0.10.0, built directly on Any360 from its first day: its coroutines run on Any360's guest fibers (XAPI's fiber family on host fibers).

<!-- title_readme:header end -->
**Status: Alpha.** Playable from boot to a race's results screen, but slow: about 14 to 16 frames a second in a race (menus at 60). Saves are written and read back, audio plays, and a career event starts and runs. Not checked yet: a career race to its end, force feedback on a real controller.

<!-- title_readme:badges begin f8f97d7d -->
[![Latest release](https://img.shields.io/github/v/release/GaetanVigner/Forza2Rewrite?label=release)](https://github.com/GaetanVigner/Forza2Rewrite/releases/latest) ![Platform](https://img.shields.io/badge/platform-Windows%20%7C%20Linux-lightgrey)

<!-- title_readme:badges end -->
<!-- title_readme:screenshots begin da39a3ee -->
<!-- title_readme:screenshots end -->
<!-- title_readme:play begin d7b9ea56 -->
## Play it

1. Download the latest release: [https://github.com/GaetanVigner/Forza2Rewrite/releases/latest](https://github.com/GaetanVigner/Forza2Rewrite/releases/latest) (Windows x64; no game data in it).
2. Dump your own copy of the game (see below) next to the executable, in `game\`.
3. Launch it through [Any360Launcher](https://github.com/GaetanVigner/Any360Launcher), which finds your games, sets the options (resolution scale, frame rate, anti-aliasing, controls) and starts the port; or run the executable directly.

**No game data and no game binaries are here.** You need your own copy of the game (the Europe disc, title 4D5307EA); the recompiled C++ is generated on your machine from your disc's `default.xex`.

<!-- title_readme:play end -->
<!-- title_readme:benchmark begin c09db873 -->
## Benchmark

Not measured yet.

<!-- title_readme:benchmark end -->
<!-- title_readme:progress begin 0d460403 -->
## Progress

<!-- title_readme:progress end -->
<!-- progress:begin -->
[![Forza Motorsport 2: rewrite progress](docs/progress/progress.svg)](docs/progress/PROGRESS.md)

| | Where it stands |
|---|---|
| **System calls** | 251 of 265 on `any360::sys`, 11 more in Any360 but not bound yet (ReXGlue answers them), 3 stubs |
| **Graphics** | `any360::gfx`, a Vulkan renderer handling 285 of 286 Xbox 360 GPU features |
| **Host** | ReXGlue's loader, threads and window; Any360's own host is not started |
| **Game code** | 0 of 42,620 functions rewritten in C++ (0%) |

Updated 2026-12-25, built and tested with Any360 0.1.1391 (33aaad82). Every system call, module and rewritten function: [PROGRESS.md](docs/progress/PROGRESS.md). What is missing, step by step: [ROADMAP.md](docs/progress/ROADMAP.md). Function by function: [functions.csv](docs/progress/functions.csv).
<!-- progress:end -->

<!-- title_readme:stages begin f1ed0c61 -->
The game's PowerPC executable is translated ahead of time into C++ ([ReXGlue](https://github.com/rexglue/rexglue-sdk)) and compiled for the PC, so the game's own code runs directly on the processor. Under it, something has to stand in for the console: its system calls, its GPU, the libraries the game was linked with. In a recompilation port that is an emulation layer. Here it is replaced piece by piece by native code, and the game's own functions are then rewritten in C++, each proven against the original, until the result is an ordinary portable program.

| Step | What runs under the game | State here |
|---|---|---|
| Recompiled | ReXGlue's runtime: emulated kernel, emulated GPU | `default.xex` fully translated (the branch targets the analyzer misses are declared in [config/overrides.toml](config/overrides.toml), the functions reached only through data in [config/discovered-functions.toml](config/discovered-functions.toml)) |
| System calls | `any360::sys`, native implementations of the Xbox 360 system calls | all eight groups, by default (`--any360_sys_groups=none` for ReXGlue's kernel) |
| Graphics | `any360::gfx`, a Vulkan renderer fed by the game's own draw commands | by default (`--any360_gpu=false` for ReXGlue's GPU) |
| Library functions | `any360::xdk`, host versions of the XDK functions linked into the game | XAPI's fiber family (SwitchToFiber, CreateFiber, DeleteFiber, ConvertThreadToFiber, ConvertFiberToThread) bound to Any360's guest fibers, found by their instructions at build time; the C runtime (copies, string compares, number parsing, math), the D3D runtime's state setters and the XAudio mix, checked on Any360 0.1.1391 against the game's own code in the menus and a race (173 M calls, 0 different) and in 149 self-test cases (0 different); libpng's row filter, zlib's inflate, the I3DL2 reverb and a few C runtime functions are bound too, their proof still to come |
| Game code | C++ rewritten function by function, checked against the recompiled original | in progress (the count is in the table above) |

Every system call, module and function, and what is missing in order: [docs/progress/PROGRESS.md](docs/progress/PROGRESS.md), [docs/progress/ROADMAP.md](docs/progress/ROADMAP.md).

<!-- title_readme:stages end -->
## What still runs on ReXGlue

Offline audit against Any360 0.1.1452 (2026-12-25): of the game's 265 imports, 11 are still answered by ReXGlue's runtime.

- **Present in `any360::sys`, but bound by neither of Any360's binding includes** (`system_exports.inc`, the graphics binding): VdEnableDisableClockGating, VdGetCurrentDisplayGamma, VdGetCurrentDisplayInformation, VdIsHSIOTrainingSucceeded, VdPersistDisplay, VdQueryVideoFlags, VdQueryVideoMode, VdRetrainEDRAM, VdRetrainEDRAMWorker, VdSetDisplayMode, XGetVideoMode. Any360's F95 (an opt-in binding include, with a test) covers these for every title.
- **Missing from Any360:** none.
- **Online only:** none on ReXGlue. The network and Xbox Live calls are bound to `any360::sys`, which stubs some of them (see Any360's BLOCKERS.md).
- **The runtime's base:** the recompiled code's context and memory, startup, logging and settings, plus the loader and the window (Any360's own host is not started).
- **Controller input:** goes through `any360::sys` and Any360's input lock; the port has no input code of its own.
- **Button prompts:** drawn by Any360's glyph pages. The port only recognises the game's button art (`src/glyph_adapter.cpp`).

<!-- title_readme:built-on begin 2e0af26b -->
## Built on

- **[Any360](https://github.com/GaetanVigner/Any360)**, the runtime: a system layer, a Vulkan renderer and a library of native functions written once for every Xbox 360 game, with the tools that measure how much of a game runs on them. A game is a test bench for it, not its target: what one game needed is there for the next.
  - **`any360::sys`**: the console's system calls (files, threads, memory, profile and saves, audio with a native XMA decoder, input), each tested against the reference runtime.
  - **`any360::gfx`**: the Xbox 360 GPU's command stream drawn by a Vulkan renderer (resolution scale, host anti-aliasing, frame rates above the console's).
  - **`any360::xdk`**: the functions games link from the XDK, each with a reference model, unit tests and a benchmark, compared with the game's own code in game before it is bound.
- **[Any360Launcher](https://github.com/GaetanVigner/Any360Launcher)**, the launcher: one place to find, configure and start every Any360 game.

The other Xbox 360 games recompiled on Any360, each with the same report:

- [Crackdown](https://github.com/GaetanVigner/CrackdownRewrite)
- [The Simpsons Game](https://github.com/GaetanVigner/TheSimpsonsGameRewrite)
- [Test Drive Unlimited](https://github.com/GaetanVigner/TDURewrite)
- [Call of Duty: Black Ops](https://github.com/GaetanVigner/CoDBoRewrite)
- [Mirror's Edge](https://github.com/GaetanVigner/MirrorsEdgeRewrite)
- [WWE SmackDown vs. Raw 2009](https://github.com/GaetanVigner/SvR2009Rewrite)
- [Split/Second](https://github.com/GaetanVigner/SplitSecondRewrite)
- [Far Cry 3](https://github.com/GaetanVigner/FarCry3Rewrite)
- [Forza Motorsport 2](https://github.com/GaetanVigner/Forza2Rewrite) (this repository)
- [Fable II](https://github.com/GaetanVigner/Fable2Rewrite)
- [Grand Theft Auto IV](https://github.com/GaetanVigner/GTA4Rewrite)
- [Burnout Paradise](https://github.com/GaetanVigner/BurnoutParadiseRewrite)

How Any360 is designed and how far it is: [the project page](https://github.com/GaetanVigner/Any360), [its progress](https://github.com/GaetanVigner/Any360/blob/main/docs/progress.svg), [the rule native functions follow](https://github.com/GaetanVigner/Any360/blob/main/docs/NATIVE_FUNCTIONS.md).

<!-- title_readme:built-on end -->
<!-- title_readme:running begin 86ca2783 -->
## Running it

Both bindings are on by default:

```
forza2.exe
```

`--any360_gpu=false` draws the game through ReXGlue's GPU instead of `any360::gfx`; `--any360_sys_groups=none` puts the Xbox system calls back on ReXGlue's kernel.

`--any360_fps_overlay=true` draws Any360's frame counter over the top-left corner of the picture (frames per second, frame time and the slowest of the last half second, median and 10% / 1% lows of the last 512 frames, GPU time a frame): the same for every game on `any360::gfx`, off by default and free when off. The Any360Launcher's Video options switch it on. In game, Any360's keys: F2 shows or hides it, F5 saves a screenshot, F6 profiles every thread, F8 records a GPU capture (docs/GFX.md in Any360).

<!-- title_readme:running end -->
<!-- title_readme:building begin 469395b7 -->
## Building it yourself

Windows, Visual Studio 2022 with the C++ and Clang tools, an install of the ReXGlue SDK v0.10.0 (`-Sdk`, the folder with `bin\rexglue.exe`, `include\` and `lib\`), an [Any360](https://github.com/GaetanVigner/Any360) checkout (`-Any360`) and FFmpeg's headers for the XMA decoder (`-FFmpeg`).

1. Extract your disc into `game\` (for example with [extract-xiso](https://github.com/XboxDev/extract-xiso)), or make `game\` a junction to it, so that `game\default.xex` exists.
2. `powershell -File codegen.ps1 -Sdk <sdk>` generates the C++ into `generated\default\`.
3. `powershell -File build.ps1 -Sdk <sdk> -Any360 <any360> -FFmpeg <headers>` builds `out\build\forza2.exe` (set `CMAKE_BUILD_PARALLEL_LEVEL` to 3 or so with 32 GB of RAM: the recompiled units are large).
4. Run `out\build\forza2.exe`. It finds `game\` next to itself or in the repository; logs are written to `out\build\logs\`.

<!-- title_readme:building end -->
<!-- title_readme:fork begin da39a3ee -->
<!-- title_readme:fork end -->
<!-- title_readme:credits begin b1d0cd2b -->
## Credits

- Forza Motorsport 2 by Turn 10 Studios, published by Microsoft Game Studios (2007).
- [ReXGlue SDK](https://github.com/rexglue/rexglue-sdk), the recompiler and runtime (BSD 3-Clause).
- [Any360](https://github.com/GaetanVigner/Any360) for the system layer, the renderer and the native library functions.

<!-- title_readme:credits end -->
<!-- title_readme:legal begin e45ae3d1 -->
## Legal and licence

An unofficial fan project, not affiliated with or endorsed by Microsoft or Turn 10 Studios. It is not a replacement for the game: you still need to own a copy, and nothing of the game is in this repository.

License: [GNU Affero General Public License v3.0](LICENSE) for this project's own code. Third-party components keep their own licences; the game's data and assets belong to their owners and are not included.

No game data, no game binaries and no keys are in this repository or its releases: you need your own copy of the game.

AI tools (Claude Code) are used for code analysis, development, testing and documentation of this rewrite; changes are directed and tested by the maintainer.

<!-- title_readme:legal end -->