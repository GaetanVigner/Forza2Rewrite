// Forza Motorsport 2's pad prompts on Any360's glyph sets (glyph_adapter.cpp): a thread that finds the button art and
// hands its cells to Any360's glyph pages. Started once the graphics are bound, stopped before the runtime shuts down.
#pragma once

namespace forza2 {

void StartGlyphAdapter();
void StopGlyphAdapter();

}  // namespace forza2
