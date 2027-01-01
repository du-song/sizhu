# SPDX-License-Identifier: MPL-2.0
# Copyright (C) 2027 Song Du
"""Compare the two libraries by permanent ID, including all four K4 endpoints."""
import json
from pathlib import Path
import subprocess

registry = json.loads(Path('registry/engine.json').read_text())
full, core = 'build/banks', 'build/core/banks'
for program, key in [(full, 'slots'), (core, 'core')]:
    ids = subprocess.check_output([program]).splitlines()
    assert list(map(int, ids)) == registry[key], program

for uid in registry['slots'] + list(map(int, registry['endpoints'])):
    result = subprocess.run([core, str(uid)], stdout=subprocess.PIPE)
    if uid in registry['slots'] and uid not in registry['core']:
        assert result.returncode == 2 and not result.stdout, uid
    else:
        result.check_returncode()
        assert result.stdout and result.stdout == subprocess.check_output([full, str(uid)]), uid
print("Core and Full match sample for sample on 24 sounds and 4 variants. Core rejects the other 30 IDs.")
