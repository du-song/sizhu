/* SPDX-License-Identifier: MPL-2.0
 * Copyright (C) 2026 Song Du */
#include "sizhu_zh.h"
#include "zh_glyphs.inc"

const uint8_t *sizhu_zh_glyph(uint32_t codepoint)
{
    unsigned lo = 0, hi = sizeof glyphs / sizeof glyphs[0];
    while (lo < hi) {
        unsigned mid = lo + (hi - lo) / 2;
        if (glyphs[mid].codepoint == codepoint) return glyphs[mid].ink;
        if (glyphs[mid].codepoint < codepoint) lo = mid + 1;
        else hi = mid;
    }
    return 0;
}
