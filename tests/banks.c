// SPDX-License-Identifier: MPL-2.0
// Copyright (C) 2027 Song Du
// Render identical inputs in either bank. Write unclipped samples for comparison.
#include <stdio.h>
#include <stdlib.h>
#include "sizhu.h"

int main(int argc, char **argv)
{
    if (argc == 1) {
        for (unsigned i = 0; i < sizhu_preset_count(); ++i)
            printf("%u\n", (unsigned)sizhu_preset_id(i));
        return 0;
    }
    sizhu_preset preset;
    if (!sizhu_load_preset(&preset, (uint16_t)atoi(argv[1]))) return 2;
    for (int key = 0; key < 12; ++key) {
        sizhu_voice voice;
        sizhu_init(&voice);
        sizhu_preset p = preset;
        // Cover a range of registers and all twelve drum pads.
        int note = 36 + 12 * (key % 5) + key;
        sizhu_note_on(&voice, &p, note, 50 + 7 * key);
        for (int b = 0; b < 360; ++b) {
            if (b == 80 || b == 180)
                for (int k = 0; k < 4; ++k)
                    p.params[SIZHU_K1 + k] = (key * 29 + k * 47 + b) % 128;
            if (b == 150) sizhu_note_on(&voice, &p, note, 110);
            if (b == 300) sizhu_note_off(&voice);
            int32_t mix[SIZHU_BLOCK_FRAMES] = {0};
            sizhu_render(&voice, &p, mix, b < 300 ? 24000 : (359 - b) * 400);
            if (fwrite(mix, sizeof mix, 1, stdout) != 1) return 1;
        }
    }
    return fflush(stdout) != 0;
}
