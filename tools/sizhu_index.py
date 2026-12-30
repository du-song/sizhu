# SPDX-License-Identifier: AGPL-3.0-only
"""Regenerate the FM-1 slot map after intentional registry changes."""
import sizhu_registry as reg

if __name__ == '__main__':
    reg.validate()
    reg.check_models()
    (reg.ROOT/'firmware/src/sizhu_index.h').write_text(reg.make_header(), encoding='utf8')
