# SPDX-License-Identifier: MPL-2.0
# Copyright (C) 2026 Song Du
"""Export a standalone source package or an overlay for a Felucca host."""
import argparse
from pathlib import Path

from check import ROOT, CORE, DATA, TOOLS, GLYPHS, check, compare, felucca

if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('output', type=Path, help='New directory for the source package')
    parser.add_argument('--glyphs', action='store_true', help='Include optional Unicode tiles and the OFL notice')
    parser.add_argument('--felucca', action='store_true', help='Export the single-translation-unit adapter')
    args = parser.parse_args()
    check()
    names = CORE + DATA + TOOLS + ('tools/check.py', 'tools/export.py', 'LICENSE',
                                   'Makefile', 'tests/render.c', 'tests/zh.c', 'examples/minimal.c',
                                   'display/README.md')
    if args.glyphs:
        if not all((ROOT/name).is_file() for name in GLYPHS):
            parser.error('Use the full engine checkout to export bitmaps.')
        names += GLYPHS
    files = {f: (ROOT/f).read_bytes() for f in names}
    if args.felucca:
        files = felucca().package(files)
    args.output.mkdir(parents=True, exist_ok=False)
    for name, data in files.items():
        target = args.output/name
        target.parent.mkdir(parents=True, exist_ok=True)
        target.write_bytes(data)
    compare(args.output, files)
