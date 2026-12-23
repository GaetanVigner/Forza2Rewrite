// Forza Motorsport 2's pad prompts drawn with Any360's glyph sets (Any360 docs/GLYPHS.md, section 4: this title's
// adapter).
//
// The game draws its pad prompts two ways, both as texels of its own textures:
//  - in text, as characters of one font, ForzaSymbolsFont (Media\UI\Fonts.zip, Sym_24.dt): its strings switch font
//    around a letter ("Press {font='ForzaSymbolsFont , 24'}Y{font_pop}"), the font's 'A', 'B', 'X', 'Y', '!' (LB) and
//    '@' (RB) are cells of its one 512x149 page (k_8_8_8_8);
//  - in the help bars (HelpButtons.lua: A_Green, B_Red, X_Blue, Y_Yellow), as whole textures of their own,
//    UI\Textures\P_Map\P_OPT\P_Button_A..Y (32x32, k_DXT4_5).
// Each is redrawn, at 4x, with the glyph of what the control is bound to on the pad in the player's hands
// (any360::gfx::GlyphPages, through texture patches: guest memory is not written).
//
// No texture hash and no poll: the title's own code that loads and frees these objects is bound here
// (docs/GLYPH_ADAPTER_NOTES.md), the objects it loads are recorded, and the pages are set again on each change.
//  - The fonts: sub_825BCA40 (name, out) gets a font, loading it when needed, and gives its bfont object (vtable
//    0x82156970) through `out`; the bfont's deleting destructor is sub_827B99E8, the font's (vtable 0x8210846C, the
//    bfont at +0x1C) sub_825AC938. The bfont keeps its file's "bfont" record (+0x1C) at +0xC; the same file holds the
//    font's texture as a record "texture\0" "04.05.05.0032" (format +0x18, width and height +0x24, its D3D texture
//    +0x34, set up by sub_8272AB90): in Sym_24.dt 0xC00 past the bfont record. Sym_24.dt is the game's only such font,
//    its page the only 512x149 one.
//  - The UI textures, of the class whose vtable is 0x82107168 (sub_825A04E0): its path (the scene's
//    "GAME:\media\UI\Textures\...\P_Button_A.TGA", a std::string) at +0x6C, its loaded resource at +0xAC (vtable
//    0x821082E8), whose D3D texture is at +4. The resource is made by sub_825A06A8 (a texture made in place) or
//    sub_8259ED40 (a file's bytes arrived), freed by sub_8259F3C8; the object's deleting destructor is sub_825A0540.
// A D3D texture's fetch constant is at +0x1C.
#include "glyph_adapter.h"

#include <algorithm>
#include <bit>
#include <condition_variable>
#include <cstring>
#include <mutex>
#include <set>
#include <string>
#include <string_view>
#include <thread>
#include <vector>

#include <rex/logging.h>
#include <rex/runtime.h>

#include "any360/gfx/glyph_pages.h"
#include "any360/host/rexglue.h"

#ifdef _WIN32
#include <windows.h>
#endif

namespace forza2 {
namespace {

// This executable (default.xex of the disc's game data, image base 0x82000000).
constexpr uint32_t kFontBfont = 0x1C;
constexpr uint32_t kBfontVtable = 0x82156970, kBfontData = 0xC, kBfontDataOffset = 0x1C;
constexpr uint32_t kFontFileWindow = 0x4000;  // how far past its bfont record a font's texture record is looked for
constexpr uint32_t kUiTextureVtable = 0x82107168;
constexpr uint32_t kUiTexturePath = 0x6C, kUiTextureResource = 0xAC;
constexpr uint32_t kResourceVtable = 0x821082E8, kResourceTexture = 4;
constexpr uint32_t kFetch = 0x1C;
constexpr char kTextureRecord[] = "texture\0" "04.05.05.0032";  // and the NUL after it
constexpr uint32_t kRecordFormat = 0x18, kRecordSize = 0x24, kRecordTexture = 0x34;
constexpr uint32_t kFontFormat = 0x1A200186, kFontWidth = 512, kFontHeight = 149;
constexpr uint32_t kGpu8888 = 0x06, kGpuDxt45 = 0x14;

uint8_t* g_base = nullptr;

bool Readable(uint32_t address, uint32_t size) {
  if (!address || uint64_t(address) + size > 0x100000000ull) return false;
#ifdef _WIN32
  static thread_local uintptr_t ok_begin = 0, ok_end = 0;
  const uintptr_t p = reinterpret_cast<uintptr_t>(g_base + address);
  if (p >= ok_begin && p + size <= ok_end) return true;
  MEMORY_BASIC_INFORMATION info;
  if (!VirtualQuery(reinterpret_cast<void*>(p), &info, sizeof(info)) || info.State != MEM_COMMIT ||
      (info.Protect & (PAGE_NOACCESS | PAGE_GUARD)) || !info.Protect) {
    return false;
  }
  ok_begin = reinterpret_cast<uintptr_t>(info.BaseAddress);
  ok_end = ok_begin + info.RegionSize;
  return p + size <= ok_end;
#else
  return true;
#endif
}

uint32_t U32(uint32_t address) {
  if (!Readable(address, 4)) return 0;
  uint32_t v;
  std::memcpy(&v, g_base + address, 4);
  return std::byteswap(v);
}

uint16_t U16(uint32_t address) {
  if (!Readable(address, 2)) return 0;
  return uint16_t(g_base[address] << 8 | g_base[address + 1]);
}

struct Texture {
  uint32_t base = 0, width = 0, height = 0;
};

// A D3D texture's base address and size, from its fetch constant, when it is of `format`.
bool TextureOf(uint32_t d3d, uint32_t format, Texture& texture) {
  if (!d3d || !Readable(d3d + kFetch, 24)) return false;
  const uint32_t word1 = U32(d3d + kFetch + 4), word2 = U32(d3d + kFetch + 8);
  if ((word1 & 0x3F) != format) return false;
  texture.base = word1 & 0xFFFFF000u;
  texture.width = (word2 & 0x1FFF) + 1;
  texture.height = ((word2 >> 13) & 0x1FFF) + 1;
  return texture.base != 0;
}

using any360::sys::XboxControl;
using Form = any360::gfx::GlyphCell::Form;

// ForzaSymbolsFont's button characters: their cells on its page (Sym_24.dt's glyph records, in texels).
struct FontCell {
  uint32_t x, y, width, height;
  XboxControl control;
};
constexpr FontCell kFontCells[] = {
    {468, 31, 30, 30, XboxControl::kA},  {408, 32, 30, 30, XboxControl::kB},  {438, 32, 30, 30, XboxControl::kX},
    {378, 34, 30, 30, XboxControl::kY},  {226, 36, 76, 31, XboxControl::kLb},  // '!'
    {302, 36, 76, 31, XboxControl::kRb},                                       // '@'
};

// The help bars' button textures: the file each is loaded from, what it shows.
struct ButtonTexture {
  std::string_view stem;
  XboxControl control;
};
constexpr ButtonTexture kButtonTextures[] = {
    {"p_button_a", XboxControl::kA},
    {"p_button_b", XboxControl::kB},
    {"p_button_x", XboxControl::kX},
    {"p_button_y", XboxControl::kY},
};

// The font's page, from a texture record at `record`.
bool FontPage(uint32_t record, any360::gfx::GlyphPage& page) {
  if (!Readable(record, kRecordTexture + 4) || std::memcmp(g_base + record, kTextureRecord, sizeof(kTextureRecord)))
    return false;
  if (U32(record + kRecordFormat) != kFontFormat || U16(record + kRecordSize) != kFontWidth ||
      U16(record + kRecordSize + 2) != kFontHeight) {
    return false;
  }
  // Fixed up to an address once loaded; an offset from the record in the file as read.
  uint32_t d3d = U32(record + kRecordTexture);
  if (d3d && d3d < 0x10000) d3d += record;
  Texture texture;
  if (!TextureOf(d3d, kGpu8888, texture) || texture.width != kFontWidth || texture.height != kFontHeight) return false;
  page = {texture.base, texture.width, texture.height, {}};
  for (const FontCell& c : kFontCells) page.cells.push_back({c.x, c.y, c.width, c.height, 0, c.control, Form::kAsBound});
  return true;
}

// The control a UI texture object at `object` shows, and its page; false when it is not one of the button textures.
bool ButtonPage(uint32_t object, any360::gfx::GlyphPage& page) {
  if (U32(object) != kUiTextureVtable) return false;
  // The path: an MSVC std::string (its text inline below 16 bytes of capacity, else a pointer), size +0x14,
  // capacity +0x18.
  const uint32_t size = U32(object + kUiTexturePath + 0x14), capacity = U32(object + kUiTexturePath + 0x18);
  if (size == 0 || size > 260 || capacity < size) return false;
  const uint32_t text = capacity < 16 ? object + kUiTexturePath + 4 : U32(object + kUiTexturePath + 4);
  if (!Readable(text, size)) return false;
  std::string path(reinterpret_cast<const char*>(g_base + text), size);
  std::transform(path.begin(), path.end(), path.begin(), [](char c) { return char(c >= 'A' && c <= 'Z' ? c + 32 : c); });
  const size_t slash = path.find_last_of("\\/"), dot = path.find_last_of('.');
  const std::string_view stem =
      std::string_view(path).substr(slash == std::string::npos ? 0 : slash + 1,
                                    dot == std::string::npos || (slash != std::string::npos && dot < slash)
                                        ? std::string::npos
                                        : dot - (slash == std::string::npos ? 0 : slash + 1));
  const ButtonTexture* button = nullptr;
  for (const ButtonTexture& b : kButtonTextures)
    if (stem == b.stem) button = &b;
  if (!button) return false;
  const uint32_t resource = U32(object + kUiTextureResource);
  if (!resource || U32(resource) != kResourceVtable) return false;
  Texture texture;
  if (!TextureOf(U32(resource + kResourceTexture), kGpuDxt45, texture)) return false;
  page = {texture.base, texture.width, texture.height, {{0, 0, texture.width, texture.height, 0, button->control,
                                                         Form::kAsBound}}};
  return true;
}

// A bfont object's "bfont" record, or 0.
uint32_t BfontRecord(uint32_t bfont) {
  if (!bfont || U32(bfont) != kBfontVtable) return 0;
  const uint32_t data = U32(bfont + kBfontData);
  if (data < kBfontDataOffset) return 0;
  const uint32_t record = data - kBfontDataOffset;
  return Readable(record, 6) && !std::memcmp(g_base + record, "bfont", 6) ? record : 0;
}

// The font's page, looked for in the file a bfont record is part of.
bool FontPageNear(uint32_t bfont_record, any360::gfx::GlyphPage& page) {
  for (uint32_t at = bfont_record; at < bfont_record + kFontFileWindow; at += 4) {
    if (!Readable(at, sizeof(kTextureRecord))) return false;
    if (!std::memcmp(g_base + at, kTextureRecord, sizeof(kTextureRecord))) return FontPage(at, page);
  }
  return false;
}

std::mutex g_mutex;
std::condition_variable g_wake;
std::set<uint32_t> g_fonts;     // bfont objects got and not destroyed
std::set<uint32_t> g_textures;  // UI texture objects with a resource
bool g_changed = false, g_stop = false;
std::thread g_thread;

std::vector<any360::gfx::GlyphPage> Pages(const std::set<uint32_t>& fonts, const std::set<uint32_t>& textures) {
  std::vector<any360::gfx::GlyphPage> pages;
  auto add = [&](any360::gfx::GlyphPage&& page) {
    for (const auto& p : pages)
      if (p.base == page.base) return;
    pages.push_back(std::move(page));
  };
  any360::gfx::GlyphPage page;
  for (uint32_t bfont : fonts)
    if (const uint32_t record = BfontRecord(bfont); record && FontPageNear(record, page)) add(std::move(page));
  for (uint32_t object : textures)
    if (ButtonPage(object, page)) add(std::move(page));
  std::sort(pages.begin(), pages.end(), [](const auto& a, const auto& b) { return a.base < b.base; });
  return pages;
}

bool SamePages(const std::vector<any360::gfx::GlyphPage>& a, const std::vector<any360::gfx::GlyphPage>& b) {
  if (a.size() != b.size()) return false;
  for (size_t i = 0; i < a.size(); ++i) {
    if (a[i].base != b[i].base || a[i].width != b[i].width || a[i].height != b[i].height || a[i].cells.size() != b[i].cells.size())
      return false;
    for (size_t j = 0; j < a[i].cells.size(); ++j) {
      const auto &x = a[i].cells[j], &y = b[i].cells[j];
      if (x.x != y.x || x.y != y.y || x.width != y.width || x.height != y.height || x.control != y.control || x.form != y.form)
        return false;
    }
  }
  return true;
}

void Run() {
  std::vector<any360::gfx::GlyphPage> shown;
  std::unique_lock lock(g_mutex);
  while (true) {
    g_wake.wait(lock, [] { return g_changed || g_stop; });
    if (g_stop) break;
    g_changed = false;
    const std::set<uint32_t> fonts = g_fonts, textures = g_textures;
    lock.unlock();
    std::vector<any360::gfx::GlyphPage> pages = Pages(fonts, textures);
    if (!SamePages(pages, shown)) {
      size_t cells = 0;
      for (const auto& p : pages) cells += p.cells.size();
      REXLOG_INFO("Forza 2 glyphs: {} cells on {} pages ({} fonts, {} UI textures)", cells, pages.size(), fonts.size(),
                  textures.size());
      shown = pages;
      any360::host::rexglue::SetGlyphPages(std::move(pages));
    }
    lock.lock();
  }
}

// Called from the title's threads: records the change, the adapter's thread reads the objects.
void Record(std::set<uint32_t>& set, uint32_t object, bool add) {
  if (!object) return;
  {
    std::lock_guard lock(g_mutex);
    if (add ? !set.insert(object).second : !set.erase(object)) return;
    g_changed = true;
  }
  g_wake.notify_all();
}

}  // namespace

void StartGlyphAdapter() {
  rex::Runtime* runtime = rex::Runtime::instance();
  if (!runtime || !runtime->memory() || g_thread.joinable()) return;
  g_base = runtime->memory()->virtual_membase();
  {
    std::lock_guard lock(g_mutex);
    g_stop = false;
    g_changed = !g_fonts.empty() || !g_textures.empty();
  }
  g_thread = std::thread(Run);
}

void StopGlyphAdapter() {
  {
    std::lock_guard lock(g_mutex);
    g_stop = true;
  }
  g_wake.notify_all();
  if (g_thread.joinable()) g_thread.join();
}

}  // namespace forza2

// The title's code, bound: each runs the title's own function, then records what it loaded or frees.
#define FORZA2_GUEST(name) \
  extern "C" void __imp__##name(PPCContext& __restrict ctx, uint8_t* base); \
  extern "C" void name(PPCContext& __restrict ctx, uint8_t* base)

// A font got by name (name, out): its bfont object through `out`.
FORZA2_GUEST(sub_825BCA40) {
  const uint32_t out = ctx.r4.u32;
  __imp__sub_825BCA40(ctx, base);
  if (out) forza2::Record(forza2::g_fonts, forza2::U32(out), true);
}

// The bfont's deleting destructor (this, flags).
FORZA2_GUEST(sub_827B99E8) {
  forza2::Record(forza2::g_fonts, ctx.r3.u32, false);
  __imp__sub_827B99E8(ctx, base);
}

// The font's deleting destructor (this, flags): its bfont goes with it.
FORZA2_GUEST(sub_825AC938) {
  forza2::Record(forza2::g_fonts, forza2::U32(ctx.r3.u32 + forza2::kFontBfont), false);
  __imp__sub_825AC938(ctx, base);
}

// A UI texture's resource made in place (this).
FORZA2_GUEST(sub_825A06A8) {
  const uint32_t object = ctx.r3.u32;
  __imp__sub_825A06A8(ctx, base);
  if (forza2::U32(object + forza2::kUiTextureResource)) forza2::Record(forza2::g_textures, object, true);
}

// A UI texture's resource made from its file's bytes (this).
FORZA2_GUEST(sub_8259ED40) {
  const uint32_t object = ctx.r3.u32;
  __imp__sub_8259ED40(ctx, base);
  if (forza2::U32(object + forza2::kUiTextureResource)) forza2::Record(forza2::g_textures, object, true);
}

// A UI texture's resource freed (this; 1 when freed).
FORZA2_GUEST(sub_8259F3C8) {
  const uint32_t object = ctx.r3.u32;
  __imp__sub_8259F3C8(ctx, base);
  if (!forza2::U32(object + forza2::kUiTextureResource)) forza2::Record(forza2::g_textures, object, false);
}

// A UI texture's deleting destructor (this, flags).
FORZA2_GUEST(sub_825A0540) {
  forza2::Record(forza2::g_textures, ctx.r3.u32, false);
  __imp__sub_825A0540(ctx, base);
}
