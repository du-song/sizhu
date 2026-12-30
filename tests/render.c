// SPDX-License-Identifier: GPL-3.0-only
// A minimal Felucca voice host. No sequencer, effects, UI or board support.
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include "fe_tables.h"
#define NVOICE 8
#define NPART 4
#include "host/felucca_engine.h"
enum { P_E0, P_E1, P_E2, P_E3, P_E4, P_E5, P_E6, P_E7 };
typedef struct track { int16_t p[8]; voice_t v[NVOICE]; } track_t;
static track_t trk[NPART];
#include "host/dsp.c"
#define ENG_MEM_PART 12888u
static union { uint64_t align; uint8_t b[ENG_MEM_PART]; } mem[NPART];
#define ENG_MEM(p) ((void *)mem[p].b)
#define ENG_MEM_FITS(name, size) _Static_assert((size) <= ENG_MEM_PART, name " voice memory")
#include "eng_sizhu.c"

static uint64_t render(unsigned part, unsigned id, int gesture)
{
    track_t *t = trk + part;
    memset(t, 0, sizeof *t);
    memset(&mem[part], 0, sizeof mem[part]);
    const preset_t *p = &ENG_SIZHU.presets[id];
    for (int i = 0; i < 8; i++) t->p[i] = p->e[i];
    assert(t->p[P_E0] == (int)id);
    if (gesture) t->p[P_E4] = 96;
    voice_t *v = &t->v[0];
    v->note = 60;
    v->gate = 1;
    v->vel = 104;
    vmod_t mod = {.pitch16 = 60 * 16, .amp1 = 24000, .envq15 = 32767};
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

int main(void)
{
    assert(ENG_SIZHU.npresets == NELEM(sz_bodies));
    unsigned changes = 0;
    for (unsigned i = 0; i < ENG_SIZHU.npresets; i++) {
        uint64_t a = render(0, i, 0);
        assert(a == render(1, i, 0));
        uint64_t b = render(1, i, 1);
        changes += a != b;
    }
    assert(changes == ENG_SIZHU.npresets);
    printf("%d presets, %u K1 responses at %d Hz\n", ENG_SIZHU.npresets, changes, FS);
}
