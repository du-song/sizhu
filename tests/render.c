// SPDX-License-Identifier: AGPL-3.0-only
// Minimal host for the MIT Felucca Engines interface.
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#ifdef _WIN32
#include <fcntl.h>
#include <io.h>
#endif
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

static void write_block(const int32_t *out)
{
    // One canonical byte order for regression tests on all hosts.
    uint8_t bytes[CTL * 4];
    for (unsigned i = 0; i < CTL; i++)
        for (unsigned j = 0; j < 4; j++)
            bytes[4*i+j] = (uint32_t)out[i] >> (8*j);
    if (fwrite(bytes, 1, sizeof bytes, stdout) != sizeof bytes) exit(EXIT_FAILURE);
}

static uint64_t render(unsigned part, unsigned id, int note, int velocity, int knob, int capture)
{
    track_t *t = trk + part;
    memset(t, 0, sizeof *t);
    memset(state[part], 0, ENG_SIZHU.mem);
    const preset_t *p = &ENG_SIZHU.presets[id];
    for (int i = 0; i < 8; i++) t->p[i] = p->e[i];
    assert(t->p[P_E0] == (int)id);
    if (knob) t->p[ENG_SIZHU.knob[knob-1]] = 96;
    voice_t *v = &t->v[0];
    v->note = note;
    v->gate = 1;
    v->vel = velocity;
    vmod_t mod = {.pitch16 = note * 16, .amp1 = 24000, .envq15 = 32767};
    mod.inc = pitch_inc(mod.pitch16);
    ENG_SIZHU.note_on(t, v);
    uint64_t energy = 0;
    for (int k = 0; k < 280; k++) {
        int32_t out[CTL] = {0};
        if (k == 200) v->gate = 0;
        ENG_SIZHU.render(t, v, out, CTL, &mod);
        if (capture) write_block(out);
        for (unsigned j = 0; j < CTL; j++)
            energy += out[j] < 0 ? -(int64_t)out[j] : out[j];
        v->age += CTL;
        mod.amp0 = mod.amp1;
    }
    if (!energy) fprintf(stderr, "Silent preset %s\n", p->name);
    assert(energy > 0);
    return energy;
}

int main(int argc, char **argv)
{
    int capture = argc == 2 && strcmp(argv[1], "--samples") == 0;
    if (argc != 1 && !capture) return EXIT_FAILURE;
#ifdef _WIN32
    if (capture && _setmode(_fileno(stdout), _O_BINARY) == -1) return EXIT_FAILURE;
#endif
    assert(ENG_SIZHU.npresets == NELEM(sz_bodies));
    for (unsigned part = 0; part < NPART; part++) {
        state[part] = malloc(ENG_SIZHU.mem);
        if (!state[part]) return EXIT_FAILURE;
    }
    for (unsigned i = 0; i < ENG_SIZHU.npresets; i++) {
        if (capture) {
            // Cover all 12 kit pads, four octaves, five velocities and K1–K4.
            for (int key = 0; key < 12; key++)
                for (int knob = 0; knob <= 4; knob++)
                    render(0, i, 36 + key + 12*(key%4), 40 + 21*(key%5), knob, 1);
        } else {
            uint64_t a = render(0, i, 60, 104, 0, 0);
            assert(a == render(1, i, 60, 104, 0, 0));
            assert(a != render(1, i, 60, 104, 1, 0));
        }
    }
    for (unsigned part = 0; part < NPART; part++) free(state[part]);
    if (!capture) printf("%d presets passed at %d Hz\n", ENG_SIZHU.npresets, FS);
    return fflush(stdout) == 0 ? EXIT_SUCCESS : EXIT_FAILURE;
}
