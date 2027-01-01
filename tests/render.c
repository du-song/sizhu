// SPDX-License-Identifier: MPL-2.0
// Copyright (C) 2026 Song Du
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "sizhu.h"

static uint64_t render(const sizhu_preset *preset, sizhu_voice *voice)
{
    sizhu_init(voice);
    sizhu_note_on(voice, preset, 60, 104);
    uint64_t energy = 0;
    for (int b = 0; b < 280; b++) {
        int32_t out[SIZHU_BLOCK_FRAMES] = {0};
        if (b == 200) sizhu_note_off(voice);
        sizhu_render(voice, preset, out, 24000);
        for (unsigned j = 0; j < SIZHU_BLOCK_FRAMES; j++)
            energy += out[j] < 0 ? -(int64_t)out[j] : out[j];
    }
    assert(energy > 0);
    return energy;
}

#ifndef SIZHU_BANK_CORE
static void jinghu_release(void)
{
    sizhu_preset p;
    assert(sizhu_load_preset(&p, 42));
    for (int delay = 0; delay < 8; ++delay) {
        sizhu_voice v;
        sizhu_init(&v);
        sizhu_note_on(&v, &p, 72, 110);
        for (int i = 0; i < 200; ++i)
            sizhu_render(&v, &p, (int32_t[SIZHU_BLOCK_FRAMES]){0}, 30000);
        sizhu_note_on(&v, &p, 72, 110);
        for (int i = 0; i < delay; ++i)
            sizhu_render(&v, &p, (int32_t[SIZHU_BLOCK_FRAMES]){0}, 8000);
        sizhu_note_off(&v);
        sizhu_render(&v, &p, (int32_t[SIZHU_BLOCK_FRAMES]){0}, 0);
        int32_t mix[SIZHU_BLOCK_FRAMES] = {0};
        sizhu_render(&v, &p, mix, 0);
        for (unsigned i = 0; i < SIZHU_BLOCK_FRAMES; ++i) assert(mix[i] == 0);
    }
}
#endif

int main(void)
{
#ifdef SIZHU_BANK_CORE
    const unsigned count = 24;
#else
    const unsigned count = 54;
    jinghu_release();
#endif
    sizhu_preset p;
    sizhu_voice a, b;
    assert(sizhu_preset_count() == count);
    assert(!sizhu_preset_id(count));
    assert(!sizhu_load_preset(&p, 0));
    assert(!sizhu_load_preset(&p, 4));  // Reserved.
    assert(!sizhu_load_preset(&p, UINT16_MAX));
    for (unsigned i = 0; i < sizhu_preset_count(); i++) {
        assert(sizhu_load_preset(&p, sizhu_preset_id(i)));
        assert(p.params[SIZHU_MODEL] == (int)i);
        uint64_t normal = render(&p, &a);
        assert(normal == render(&p, &b));
        p.params[SIZHU_K1] = 96;
        assert(normal != render(&p, &b));
    }
    const int variants[][3] = {{98, 97, 0}, {99, 97, 127}, {17, 16, 0}, {18, 16, 127}};
    for (unsigned i = 0; i < 4; ++i) {
        sizhu_preset base;
        assert(sizhu_load_preset(&p, variants[i][0]));
        assert(sizhu_load_preset(&base, variants[i][1]));
        assert(p.id == variants[i][0] && p.params[SIZHU_MODEL] == base.params[SIZHU_MODEL]);
        assert(strcmp(p.name, base.name) != 0);
        assert(p.params[SIZHU_K4] == variants[i][2]);
        /* A named endpoint is the same sound as turning the fourth knob. */
        base.params[SIZHU_K4] = variants[i][2];
        assert(memcmp(p.params, base.params, sizeof p.params) == 0);
        assert(p.attack == base.attack && p.release == base.release);
        assert(render(&p, &a) == render(&base, &b));
    }

    // An existing mix must survive rendering and a zero-gain voice must add silence.
    assert(sizhu_load_preset(&p, 33));
    sizhu_init(&a);
    sizhu_note_on(&a, &p, 64, 96);
    b = a;
    for (int block = 0; block < 16; ++block) {
        int32_t mono[SIZHU_BLOCK_FRAMES] = {0}, mix[SIZHU_BLOCK_FRAMES];
        for (int i = 0; i < SIZHU_BLOCK_FRAMES; ++i) mix[i] = 17;
        if (block == 12) {
            sizhu_note_off(&a);
            sizhu_note_off(&b);
        }
        int level = block >= 12 ? 0 : 24000;
        sizhu_render(&a, &p, mono, level);
        sizhu_render(&b, &p, mix, level);
        for (int i = 0; i < SIZHU_BLOCK_FRAMES; ++i) {
            assert(mix[i] == mono[i] + 17);
            if (block > 12) assert(!mono[i]);
        }
    }
    printf("Standalone: %u presets, variants, mixing and release passed at %d Hz\n",
           sizhu_preset_count(), SIZHU_SAMPLE_RATE);
}
