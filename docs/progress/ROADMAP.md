# Forza Motorsport 2: roadmap

Generated on 2026-12-25 with [PROGRESS.md](PROGRESS.md). The rewrite is done when nothing of the Xbox 360 or of ReXGlue's runtime is left under the game: every system call on `any360::sys`, graphics on `any360::gfx`, Any360 as the host, and the game's code as portable C++. Steps are in working order; each lists what it still needs.

## 1. System calls on any360::sys

251 of 265 imports run on `any360::sys`; 14 do not yet.

| Group | Calls to switch | Ready in Any360 | In Any360, not bound | Missing in Any360 |
|---|---|---|---|---|
| xam | 3 | 0 | 0 | 3 |
| video | 11 | 0 | 11 | 0 |

<details><summary>xam: 3 calls</summary>

`NetDll_XNetGetConnectStatus` (stub) `NetDll_XNetRegisterKey` (stub) `NetDll_XNetUnregisterKey` (stub)

</details>

<details><summary>video: 11 calls</summary>

`VdEnableDisableClockGating` (unbound) `VdGetCurrentDisplayGamma` (unbound) `VdGetCurrentDisplayInformation` (unbound) `VdIsHSIOTrainingSucceeded` (unbound) `VdPersistDisplay` (unbound) `VdQueryVideoFlags` (unbound) `VdQueryVideoMode` (unbound) `VdRetrainEDRAM` (unbound) `VdRetrainEDRAMWorker` (unbound) `VdSetDisplayMode` (unbound) `XGetVideoMode` (unbound)

</details>

## 2. Graphics on any360::gfx

The title draws through `any360::gfx`: by default (`--any360_gpu=false` for ReXGlue's GPU).

GPU features `any360::gfx` does not handle yet (1 of 286; none stops this title today, each is one a title may need):

| Family | Features |
|---|---|
| texture formats | k_1_REVERSE |

## 3. Any360 as the host

Shared by every title (Any360's own roadmap); the title follows once they land.

| Any360 step | What | State |
|---|---|---|
| 11 | third and fourth titles (Test Drive Unlimited, Sonic 06) | partial: Test Drive Unlimited boots to its title screen with all eight groups on `any360::sys` and no call reaching the runtime; gameplay, saves and sound not checked yet; Sonic 06 not started |
| 12 | paths no title took yet: `XMA*` decoding, STFS packages, several users, guide UIs, Live offline, xbdm | partial: 850 of 2,914 exports native with scenario tests; the reference stubs sorted ([docs/SYS_STUBS.md](https://github.com/GaetanVigner/Any360/blob/main/docs/SYS_STUBS.md)): none left to implement, all 114 Xenia stubs too answered natively (avatars, media, profile and user, content, information, Kinect, settings and others, guide screens, modules, input, network and notifications, the SMC and the last ones) (2 object and module calls, 10 content, network, callback and thread look-up calls, 9 language, memory, Xapi, IPTV and LZX decompression calls, 24 cryptography and key calls, 14 Win32 forms, 19 XAM information calls, 11 kernel calls, 16 guide and Kinect calls and 17 profile calls done), 255 debug only, 1,799 never seen |
| 13 | Any360's own host: XEX loader, address space, threads, guest dispatch, MMIO, devices | not started |
| 14 | the platform layer: window, input, audio, presenter on Windows and Linux (Steam Deck) | partial: SDL3 audio output only |
| 15 | graphics through `any360::gfx` only, no `rexgpu-xenos` | partial: three titles draw through `any360::gfx`, the GPU session's plan in [docs/GFX.md](https://github.com/GaetanVigner/Any360/blob/main/docs/GFX.md) |
| 16 | porting a new title: a converter served from GitHub (as AnyPS5) and built into the cross-platform launcher, from a XEX to a running build with no title-specific code in Any360 | not started |

## 4. Library and middleware code

SDK code linked into the executable is not decompiled: Any360 provides the same service natively and the whole range goes.

| Library range | Functions | Instructions | Replaced | Verified in the sandbox | Left |
|---|---|---|---|---|---|
| XDK D3DX and XGraphics (shader compiler) | 1,116 | 108,845 | 2 | 0 | 1,114 |
| XDK audio (XAudio, XMA) | 505 | 41,685 | 8 | 0 | 497 |
| C runtime (CRT) | 564 | 33,784 | 20 | 0 | 544 |
| XDK D3D runtime | 571 | 31,111 | 136 | 0 | 435 |
| XDK Xbox Live and voice (XOnline, XHV) | 373 | 20,604 | 0 | 0 | 373 |
| XAPI (Win32 layer over the kernel and XAM) | 225 | 13,092 | 4 | 0 | 221 |
| zlib 1.2.3 | 30 | 5,342 | 0 | 0 | 30 |

Third-party middleware the game links (physics, AI, scripting, video and the like) is neither the game's own code nor something Any360 provides. It is not rewritten function by function: it stays recompiled, or is replaced by the vendor's library for the target platform (or an open implementation) once the game's code around it is portable.

| Middleware | Functions | Instructions |
|---|---|---|
| FMOD Ex and FMOD event system (version not established) | 1,263 | 84,851 |
| MGS XTS title-server client (Xts.WebServices, ShipSpring07) | 2,536 | 83,709 |
| Lua 5.1.1 | 475 | 23,417 |
| Bink video | 133 | 16,748 |

## 5. Game code as portable C++

42,620 of 42,620 game functions are still recompiled PowerPC. The list, function by function, is [functions.csv](functions.csv) (state `recompiled` or `verified`). By module, largest first:

| Module | Functions left | Instructions left | Rewritten | Verified |
|---|---|---|---|---|
| code 828xxxxx | 15,787 | 242,383 | 0 | 0 |
| code 822xxxxx | 5,695 | 258,769 | 0 | 0 |
| code 825xxxxx | 4,597 | 253,776 | 0 | 0 |
| code 829xxxxx | 4,538 | 76,121 | 0 | 0 |
| code 824xxxxx | 3,870 | 185,477 | 0 | 0 |
| code 826xxxxx | 2,931 | 172,976 | 0 | 0 |
| code 827xxxxx | 2,223 | 144,084 | 0 | 0 |
| code 823xxxxx | 2,193 | 106,478 | 0 | 0 |
| code 821xxxxx | 786 | 48,729 | 0 | 0 |

Order of work: symbol recovery and library recognition first (they shrink this list), then leaf functions (no calls: each is checked alone), then their callers, module by module; every rewrite is bound over the recompiled function and proven equal in the guest sandbox before it replaces it (Any360's `pipeline/any360.py <title> select | decompile | bind | verify`).

## 6. This title

- A build on Any360 0.1.1439 or later: the half-float resolves to k_2_10_10_10 run on the GPU there (since 0.1.1413)
- A career race driven to its end (the input replay only knows the oval; on the Test Track it stops at the first barrier)
- Force feedback felt on a real controller (none is plugged into this machine)

## Known problems

- A race is played to its end on Any360 0.1.887 (Nissan Speedway, 2 laps, results screen; driven by an input replay, 26 min with no fault), but at about 16 frames a second: the HDR scene's two tiles (1280x512, 1280x208) are resolved to k_2_10_10_10 on the renderer's CPU path every frame (a flush and a wait each); menus run at 60. The same on 0.1.1391 (about 17); with the GPU resolves of 0.1.1413 added to it, about 78 on an RTX (2 + 2 launches, scale 1, uncapped)
- The race's colours are right on 0.1.904: no blue cast and no stripes, with the C runtime natives on (--any360_xdk_unchecked=true); frames were checked by screenshot only, not each one
- The library natives verified in game on 0.1.1391 (--any360_xdk_verify=true, menus and a race): 173,000,000 calls, 0 different; the D3D, C runtime and XAudio self-test: 149 cases, 0 different
- Audio plays in a race: the process's output peak averages 0.13 in the race against 0.01 to 0.04 in menus (Windows session meter; not listened to)
- Saves are written and read back: a new career (Europe, VW Golf GTI Mk2, 2,000 CR) saved on creation comes back after a restart, straight to the career's main menu
- A career event starts and runs: European Open on the Test Track, 12 minutes with no fault; not finished, the scripted driving stays against a tyre barrier
- Force feedback: Forza calls XamInputSetState, which Any360 passes to the host controller; not felt, no physical controller here
