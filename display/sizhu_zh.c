/* SPDX-License-Identifier: MPL-2.0
 * Copyright (C) 2026 Song Du */
#include "sizhu_zh.h"
#include "zh_labels.inc"

static const zh_label *lookup(uint16_t id)
{
    unsigned lo = 0, hi = sizeof labels / sizeof labels[0];
    while (lo < hi) {
        unsigned mid = lo + (hi - lo) / 2;
        if (labels[mid].id == id) return &labels[mid];
        if (labels[mid].id < id) lo = mid + 1;
        else hi = mid;
    }
    return 0;
}

const char *sizhu_zh_name(uint16_t id)
{
    const zh_label *entry = lookup(id);
    return entry ? entry->name : 0;
}

const char *sizhu_zh_technique(uint16_t id, unsigned knob)
{
    if (knob < 1 || knob > 4) return 0;
    const zh_label *entry = lookup(id);
    return entry ? techniques[entry->knobs[knob - 1]] : 0;
}
