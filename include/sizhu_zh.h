/* SPDX-License-Identifier: MPL-2.0
 * Copyright (C) 2026 Song Du */
#ifndef SIZHU_ZH_H
#define SIZHU_ZH_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* display/sizhu_zh.c: UTF-8 strings with static lifetime. Use permanent
 * instrument IDs, including variants. Unknown IDs and knobs return NULL. */
const char *sizhu_zh_name(uint16_t id);
const char *sizhu_zh_technique(uint16_t id, unsigned knob); /* K1..K4 = 1..4 */

/* display/sizhu_glyphs.c: optional Noto Sans SC tiles (SIL OFL 1.1).
 * Pass a Unicode code point, not a UTF-8 byte. NULL if unavailable.
 * Each tile has 14x14 pixels in row-major order, four 2-bit pixels per
 * byte, most significant first, no row padding. 0 is clear, 3 is solid. */
enum { SIZHU_ZH_TILE_SIZE = 14, SIZHU_ZH_TILE_BYTES = 49 };
const uint8_t *sizhu_zh_glyph(uint32_t codepoint);

#ifdef __cplusplus
}
#endif
#endif
