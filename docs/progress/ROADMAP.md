# Forza Motorsport 2: roadmap

Generated on 2026-12-18 with [PROGRESS.md](PROGRESS.md). The rewrite is done when nothing of the Xbox 360 or of ReXGlue's runtime is left under the game: every system call on `any360::sys`, graphics on `any360::gfx`, Any360 as the host, and the game's code as portable C++. Steps are in working order; each lists what it still needs.

## 1. System calls on any360::sys

All 265 imports run on `any360::sys` (all eight groups, by default (`--any360_sys_groups=none` for ReXGlue's kernel)).

## 2. Graphics on any360::gfx

The title draws through `any360::gfx`: by default (`--any360_gpu=false` for ReXGlue's GPU).

GPU features `any360::gfx` does not handle yet (0 of 285; none stops this title today, each is one a title may need):

| Family | Features |
|---|---|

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

No library range is named yet for this title (titles/forza2/modules.json in Any360): the first step is recognising the SDK code (D3D runtime, CRT, audio and video middleware) so it is not decompiled as game code.

## 5. Game code as portable C++

50,411 of 50,411 game functions are still recompiled PowerPC. The list, function by function, is [functions.csv](functions.csv) (state `recompiled` or `verified`). By module, largest first:

| Module | Functions left | Instructions left | Rewritten | Verified |
|---|---|---|---|---|
| code 828xxxxx | 15,830 | 246,281 | 0 | 0 |
| code 822xxxxx | 5,695 | 258,769 | 0 | 0 |
| code 827xxxxx | 5,314 | 259,027 | 0 | 0 |
| code 824xxxxx | 5,072 | 267,173 | 0 | 0 |
| code 825xxxxx | 4,746 | 259,817 | 0 | 0 |
| code 829xxxxx | 4,671 | 92,869 | 0 | 0 |
| code 826xxxxx | 4,194 | 257,827 | 0 | 0 |
| code 823xxxxx | 4,103 | 261,489 | 0 | 0 |
| code 821xxxxx | 786 | 48,729 | 0 | 0 |

Order of work: symbol recovery and library recognition first (they shrink this list), then leaf functions (no calls: each is checked alone), then their callers, module by module; every rewrite is bound over the recompiled function and proven equal in the guest sandbox before it replaces it (Any360's `pipeline/any360.py <title> select | decompile | bind | verify`).

## 6. This title

- Resolves of half-float targets to k_2_10_10_10 on the GPU (a conversion pass, as Fixed16OnGpu does for k_16_16_16_16)
- The scene's colours against the reference runtime's (--any360_gpu=false)

## Known problems

- A race is played to its end on Any360 0.1.887 (Nissan Speedway, 2 laps, results screen; driven by an input replay, 26 min with no fault), but at about 16 frames a second: the HDR scene's two tiles (1280x512, 1280x208) are resolved to k_2_10_10_10 on the renderer's CPU path every frame (a flush and a wait each); menus run at 60
- The race draws its scene with a blue cast and vertical stripes, and some frames black (a k_2_10_10_10_AS_16_16_16_16 texture read over a resolve kept on the GPU and not written back is the lead; the CPU conversions match the reference's resolve shaders)
- Not checked yet: force feedback, audio in a race, saving, a career event
