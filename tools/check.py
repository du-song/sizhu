# SPDX-License-Identifier: GPL-3.0-only
"""Check the SiZhu source tree and compare any number of firmware checkouts."""
import argparse
import csv
from pathlib import Path
from tempfile import TemporaryDirectory
import shutil
import subprocess
import sys

import sizhu_registry as reg

ROOT = Path(__file__).resolve().parents[1]
CORE = tuple('firmware/src/' + f for f in (
    'eng_sizhu.c', 'sizhu_waves.h', 'sizhu_labels.h', 'sizhu_glyphs.h', 'sizhu_index.h'))
DATA = tuple('registry/' + f for f in (
    'engine.json', 'play.csv', 'instruments.csv', 'initial-ids.csv', 'ctis.csv'))
GENERATORS = tuple('tools/' + f for f in (
    'gen_sizhu.py', 'gen_sizhu_labels.py', 'sizhu_registry.py', 'family.py'))
SHARED = CORE + DATA + GENERATORS


def check():
    reg.validate()
    reg.check_models()
    with (ROOT / 'registry/play.csv').open(encoding='utf8') as stream:
        play = list(csv.DictReader(stream))
    if [int(row['id']) for row in play] != reg.slots:
        raise SystemExit('play.csv order must agree with the engine slots')
    if (ROOT / 'firmware/src/sizhu_index.h').read_text() != reg.make_header():
        raise SystemExit('Stale instrument map. Run python3 tools/sizhu_index.py')
    print(f'{len(reg.slots)} models, {len(reg.names)} instrument IDs')


def compare(directory, files):
    changed = [name for name in files if not (directory/name).is_file()
               or (directory/name).read_bytes() != (ROOT/name).read_bytes()]
    if changed:
        raise SystemExit(f'{directory} differs in ' + ', '.join(changed))
    print(f'{directory} matches all {len(files)} files')


def generated(font):
    with TemporaryDirectory() as tmp:
        work = Path(tmp)
        for name in GENERATORS + DATA:
            (work/name).parent.mkdir(parents=True, exist_ok=True)
            shutil.copyfile(ROOT/name, work/name)
        (work/'firmware/src').mkdir(parents=True)
        subprocess.run([sys.executable, work/'tools/gen_sizhu.py'], check=True)
        compare(work, ['firmware/src/sizhu_waves.h'])
        if font:
            subprocess.run([sys.executable, work/'tools/gen_sizhu_labels.py', font], check=True)
            compare(work, ['firmware/src/sizhu_glyphs.h', 'firmware/src/sizhu_labels.h'])


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('directories', type=Path, nargs='*', help='Host src directory')
    parser.add_argument('--generated', action='store_true', help='Rebuild wave tables in a temporary folder')
    parser.add_argument('--font', type=Path, help='Also regenerate LCD labels and glyphs with Noto Sans SC')
    args = parser.parse_args()
    check()
    if args.generated or args.font:
        generated(args.font)
    for directory in args.directories:
        compare(directory, SHARED)
