# SPDX-License-Identifier: GPL-3.0-only
"""Export a verified overlay for a Felucca host, without changing its checkout."""
import argparse
from pathlib import Path
from shutil import copyfile

from check import ROOT, SHARED, check, compare

if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('output', type=Path, help='New directory for the source overlay')
    out = parser.parse_args().output
    check()
    out.mkdir(parents=True, exist_ok=False)
    for name in SHARED + ('LICENSES/OFL-NotoSansSC.txt',):
        target = out/name
        target.parent.mkdir(parents=True, exist_ok=True)
        copyfile(ROOT/name, target)
    compare(out, SHARED)
    # Keep the full license texts in the exported source as well.
    copyfile(ROOT/'LICENSES/GPL-3.0-only.txt', out/'LICENSES/GPL-3.0-only.txt')
    copyfile(ROOT/'LICENSE', out/'LICENSES/AGPL-3.0-only.txt')
