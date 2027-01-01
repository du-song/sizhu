// SPDX-License-Identifier: MPL-2.0
// Copyright (C) 2026 Song Du
// Minimal host for the MIT Felucca Engines interface.
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "fe_tables.h"
#define NVOICE 8
#define NPART 2
#include "host/felucca_engine.h"
enum { P_E0, P_E1, P_E2, P_E3, P_E4, P_E5, P_E6, P_E7 };
typedef struct track { int16_t p[8]; voice_t v[NVOICE]; } track_t;
static track_t trk[NPART];
#include "host/dsp.c"

// Each test part gets exactly the storage advertised by the engine.
static void *state[NPART];
#define ENG_MEM(part) state[part]
#define ENG_MEM_FITS(name, bytes) _Static_assert((bytes) <= UINT16_MAX, name " exceeds engine_t.mem")
#include "eng_sizhu.c"
enum { ENGI_SIZHU = 15, NENGINES = 16 };
#include "sizhu_index.h"

static uint64_t render(unsigned part, unsigned id, int use_k1)
{
    track_t *t = trk + part;
    memset(t, 0, sizeof *t);
    memset(state[part], 0, ENG_SIZHU.mem);
    const preset_t *p = &ENG_SIZHU.presets[id];
    for (int i = 0; i < 8; i++) t->p[i] = p->e[i];
    assert(t->p[P_E0] == (int)id);
    if (use_k1) t->p[ENG_SIZHU.knob[0]] = 96;
    voice_t *v = &t->v[0];
    v->note = 60;
    v->gate = 1;
    v->vel = 104;
    vmod_t mod = {.pitch16 = v->note * 16, .amp1 = 24000, .envq15 = 32767};
    mod.inc = pitch_inc(mod.pitch16);
    ENG_SIZHU.note_on(t, v);
    uint64_t energy = 0;
    for (int k = 0; k < 280; k++) {
        int32_t out[CTL] = {0};
        if (k == 200) v->gate = 0;
        ENG_SIZHU.render(t, v, out, CTL, &mod);
        for (unsigned j = 0; j < CTL; j++)
            energy += out[j] < 0 ? -(int64_t)out[j] : out[j];
        v->age += CTL;
        mod.amp0 = mod.amp1;
    }
    if (!energy) fprintf(stderr, "Silent preset %s\n", p->name);
    assert(energy > 0);
    return energy;
}

#ifndef SIZHU_BANK_CORE
static void jinghu_release(void)
{
    track_t *t = &trk[0];
    render(0, 17, 0);
    voice_t *v = &t->v[0];
    v->gate = 1;
    v->env_out = 24000;
    vmod_t m = {.pitch16 = 60 * 16, .amp0 = 24000, .amp1 = 8000, .envq15 = 32767};
    m.inc = pitch_inc(m.pitch16);
    ENG_SIZHU.note_on(t, v);
    ENG_SIZHU.render(t, v, (int32_t[CTL]){0}, CTL, &m);
    v->gate = 0;
    m.amp0 = m.amp1;
    m.amp1 = 0;
    ENG_SIZHU.render(t, v, (int32_t[CTL]){0}, CTL, &m);
    int32_t mix[CTL] = {0};
    m.amp0 = 0;
    ENG_SIZHU.render(t, v, mix, CTL, &m);
    for (unsigned i = 0; i < CTL; ++i) assert(mix[i] == 0);
}
#endif

int main(void)
{
    assert(ENG_SIZHU.npresets == NELEM(sz_ids));
    for (unsigned part = 0; part < NPART; part++) {
        state[part] = malloc(ENG_SIZHU.mem);
        if (!state[part]) return EXIT_FAILURE;
    }
#ifdef SIZHU_BANK_CORE
    assert(ENG_SIZHU.npresets == 24);
#else
    assert(ENG_SIZHU.npresets == 54);
    jinghu_release();
#endif
    for (unsigned i = 0; i < ENG_SIZHU.npresets; i++) {
        uint64_t a = render(0, i, 0);
        assert(sz_ids[i] != 0);
        assert(sz_active_name(&trk[0]) && sz_wide_name(&trk[0]));
        if (sz_ids[i] == 26) {
            assert(!strcmp(sz_names[i], "BRAWAP"));
            assert(sz_wide_name(&trk[0]) != sz_active_name(&trk[0]));
        }
        for (int k = P_E4; k <= P_E7; k++) assert(sz_desc(&trk[0], k));
        assert(a == render(1, i, 0));
        assert(a != render(1, i, 1));
    }
    for (unsigned part = 0; part < NPART; part++) free(state[part]);
    printf("%d presets passed at %d Hz\n", ENG_SIZHU.npresets, FS);
    return EXIT_SUCCESS;
}
