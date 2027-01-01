/* SPDX-License-Identifier: MPL-2.0
 * Copyright (C) 2026 Song Du */
#include "sizhu.h"
#include "sizhu_zh.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

static void check_text(const char *text)
{
    assert(text && *text);
#ifdef TEST_GLYPHS
    /* Each character in the current registry is a three-byte UTF-8 sequence. */
    const unsigned char *p = (const unsigned char *)text;
    while (*p) {
        assert((*p & 0xf0) == 0xe0 && (p[1] & 0xc0) == 0x80 && (p[2] & 0xc0) == 0x80);
        unsigned cp = ((p[0] & 15) << 12) | ((p[1] & 63) << 6) | (p[2] & 63);
        const uint8_t *tile = sizhu_zh_glyph(cp);
        assert(tile);
        unsigned ink = 0;
        for (unsigned i = 0; i < SIZHU_ZH_TILE_BYTES; i++) ink |= tile[i];
        assert(ink);
        p += 3;
    }
#endif
}

int main(void)
{
    unsigned count = 0;
    for (uint32_t id = 0; id <= UINT16_MAX; id++) {
        sizhu_preset preset;
        if (!sizhu_load_preset(&preset, id)) {
            assert(!sizhu_zh_name(id) && !sizhu_zh_technique(id, 1));
            continue;
        }
        count++;
        check_text(sizhu_zh_name(id));
        for (unsigned k = 1; k <= 4; k++) check_text(sizhu_zh_technique(id, k));
    }
    assert(count == sizhu_preset_count() + 4);
    assert(!strcmp(sizhu_zh_name(33), "二胡"));
#ifdef SIZHU_BANK_CORE
    assert(!sizhu_zh_name(25));
#else
    assert(!strcmp(sizhu_zh_name(25), "民间热瓦普"));
#endif
    assert(!strcmp(sizhu_zh_name(99), "曲笛"));
    assert(!strcmp(sizhu_zh_technique(33, 3), "弓压"));
    assert(!strcmp(sizhu_zh_technique(99, 3), "花舌"));
    assert(!sizhu_zh_technique(33, 0) && !sizhu_zh_technique(33, 5));
#ifdef TEST_GLYPHS
#ifdef SIZHU_BANK_CORE
    assert(!sizhu_zh_glyph(0x4e09)); /* 三 in 三弦 is Full-only. */
#else
    assert(sizhu_zh_glyph(0x4e09));
#endif
    assert(!sizhu_zh_glyph(0) && !sizhu_zh_glyph(0x14e8c));
    assert(sizhu_zh_glyph(0x4e8c)); /* 二 */
    puts("Bitmap coverage passed");
#endif
    printf("Chinese labels: %u playable IDs and K1-K4 passed\n", count);
    return 0;
}
