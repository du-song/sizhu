# Felucca adapter

[eng_sizhu.c](eng_sizhu.c) exposes `ENG_SIZHU` to a Felucca host. It binds the shared [synthesis code](../../src/synthesis.inc) to the host's voices, fixed-point DSP helpers, preset format and track memory. The host provides the envelope and effects. The adapter requires 44.1 kHz and 32 frames per block.

For a new host, start with [the standalone API](../../include/sizhu.h) and [minimal example](../../examples/minimal.c).

## Test and export

Run these commands from the repository root.

```sh
make test-adapter
python3 tools/export.py --felucca build/fm1
python3 tools/check.py --felucca build/fm1
```

The export puts five files under `firmware/src/`. Include that copy of `eng_sizhu.c` in the host's engine translation unit after its DSP, voice and track definitions. It embeds the shared renderer, state definition and preset rows. The separate `sizhu-engine/` directory contains their sources and generators. Keep the license files with the export.

The same export supports both banks. Run `make BANK=core test-adapter` in the checkout to test the 24-sound adapter. Define `SIZHU_BANK_CORE` when compiling a host that supports compact slots. Resolve permanent IDs against the selected `sz_ids` table and use `ENG_SIZHU.npresets` for the menu size. Hosts that index artwork, projects or arrangements by Full slots need to map those indices before switching banks.

The check compares the five firmware files byte for byte. Hosts with a pinned source manifest also need their import paths and pin updated when adopting this layout.

## FM-1 display and project IDs

[profile.json](profile.json) holds the engine number, control revisions and display name overrides. Other names come from the [instrument registry](../../registry/instruments.csv). After changing the registry, regenerate the sound bank with `python3 tools/sizhu_index.py` and the display index with `python3 adapters/felucca/fm1_profile.py`. For glyph changes, use [gen_sizhu_labels.py](gen_sizhu_labels.py) with Noto Sans SC, Pillow and fontTools.

The [test host](host/) uses the [MIT-licensed Felucca Engines files](../../LICENSES/MIT-Felucca-Engines.txt). The display glyphs use [Noto Sans SC under the SIL OFL](../../LICENSES/OFL-NotoSansSC.txt).
