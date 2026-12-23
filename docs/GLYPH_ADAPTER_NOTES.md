# Glyph adapter notes (src/glyph_adapter.cpp)

These notes say why the adapter is built the way it is. What the code does is said in the code.

## Mechanism

The adapter uses Any360's mechanism A: glyph pages by texture address. Forza draws a pad prompt in one of two ways:

1. **In text.** The prompt is a character of ForzaSymbolsFont (`Sym_24.dt`), for example
   `Press {font='ForzaSymbolsFont , 24'}Y{font_pop}`. The characters 'A', 'B', 'X', 'Y', '!' (LB) and '@' (RB) are
   cells of the font's one 512x149 page.
2. **In the help bars.** HelpButtons.lua's A_Green, B_Red, X_Blue and Y_Yellow are the whole textures
   `P_Map/P_OPT/P_Button_A..Y` (32x32, DXT5).

Mechanism C (swapping the character the title picks) is not needed: a cell redrawn with the bound control's glyph
already shows a swapped binding right, and it covers the other pad families too.

## Event-driven, no poll

The title's own load and free code is bound, so the pages are set again only when one of these objects changes:

- **Fonts.**
  - sub_825BCA40 gets a font by name, loading it when needed. It hands back the bfont object.
  - The bfont is freed through its deleting destructor sub_827B99E8, or with its font through the font's own,
    sub_825AC938.
- **UI textures.**
  - A texture's resource (+0xAC) is made by sub_825A06A8 (made in place) or sub_8259ED40 (the file's bytes arrived,
    which is the async .xds path).
  - The resource is freed by sub_8259F3C8. The object goes with its deleting destructor sub_825A0540.

The first draft re-read two globals every 500 ms: the font map at 0x82A025D0 and the UI texture vector at
0x82A00EE0. It was dropped for two reasons:

- it cost a read pass forever;
- it could miss a free and reload between two reads, and keep a stale base address.

## Read at the build slot

These come from the static reading only:

- resource+4 is the D3D texture. sub_825A25F8 hands resource+4 to sub_823883C0 as its out pointer, and
  sub_823883C0 was not decompiled.
- The D3D texture is complete when sub_825A06A8 and sub_8259ED40 return, because sub_823883C0 runs synchronously
  inside them. If the log shows a P_Button texture recorded but no page for it, this is the assumption to check.
- record+0x34 is an address once the font is loaded. An offset below 0x10000 is also handled.
- The bfont record is 4-byte aligned in memory: the texture record is searched on 4-byte steps.
- Freeing removes the page on the adapter's thread, just after the guest call. For that short while a patch can still
  name a base address that was just freed.

The log line is `Forza 2 glyphs: N cells on M pages (F fonts, T UI textures)`.
