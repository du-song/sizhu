# SPDX-License-Identifier: MPL-2.0
# Copyright (C) 2026 Song Du
"""Regenerate preset and ID tables after intentional registry edits."""
from sizhu_registry import ROOT, generated, validate

if __name__ == '__main__':
    validate()
    for path, text in generated().items():
        (ROOT/path).write_text(text, encoding='utf8')
