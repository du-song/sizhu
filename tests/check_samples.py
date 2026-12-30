# SPDX-License-Identifier: AGPL-3.0-only
"""Check the complete little-endian int32 output against the engine at 16abe5c."""
import hashlib
import subprocess
import sys

# 54 presets × 12 notes × (default + K1..K4) × 280 blocks × 32 samples.
SAMPLES = 54 * 12 * 5 * 280 * 32
REFERENCE = "1521bd9685a6baf27ed6a6cceab237a16066101283f5db8e45636e33ef5b4fc5"


def verify(renderer):
    digest = hashlib.sha256()
    size = 0
    with subprocess.Popen([renderer, "--samples"], stdout=subprocess.PIPE) as proc:
        for chunk in iter(lambda: proc.stdout.read(65536), b""):
            digest.update(chunk)
            size += len(chunk)
        if proc.wait():
            raise SystemExit("Sample rendering failed")
    if size != SAMPLES * 4 or digest.hexdigest() != REFERENCE:
        raise SystemExit(f"Output differs from 16abe5c ({size} bytes, SHA-256 {digest.hexdigest()})")
    print(f"All {SAMPLES:,} samples match 16abe5c")


if __name__ == "__main__":
    verify(sys.argv[1])
