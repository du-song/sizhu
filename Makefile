# SPDX-License-Identifier: MPL-2.0
PYTHON ?= python3
CFLAGS ?= -O2
C11 = -std=c11 $(CFLAGS) -Wall -UNDEBUG
CORE = include/sizhu_state.h src/synthesis.inc src/sizhu_waves.h src/presets.inc

.PHONY: all test test-core tables zh test-zh glyphs test-glyphs
all: build/libsizhu.a build/minimal

test: test-core

-include adapters/*/test.mk

test-core: build/render build/minimal
	$(PYTHON) tools/check.py
	./build/render

tables:
	$(PYTHON) tools/check.py --generated

build:
	mkdir -p $@

build/sizhu.o: src/sizhu.c include/sizhu.h $(CORE) src/endpoints.inc src/tables.h | build
	$(CC) $(C11) -Iinclude -c $< -o $@

build/libsizhu.a: build/sizhu.o
	$(AR) rcs $@ $<

build/minimal: examples/minimal.c build/libsizhu.a
	$(CC) $(C11) -Iinclude $^ -o $@

build/render: tests/render.c build/libsizhu.a
	$(CC) $(C11) -Iinclude $^ -o $@

# Optional host objects. Never add these to libsizhu.a.
zh: build/sizhu_zh.o

build/sizhu_zh.o: display/sizhu_zh.c display/zh_labels.inc include/sizhu_zh.h | build
	$(CC) $(C11) -Iinclude -c $< -o $@

test: test-zh
test-zh: build/test-zh
	./build/test-zh

build/test-zh: tests/zh.c build/sizhu_zh.o build/libsizhu.a
	$(CC) $(C11) -Iinclude $^ -o $@

ifneq ($(wildcard display/zh_glyphs.inc),)
glyphs: build/sizhu_glyphs.o

build/sizhu_glyphs.o: display/sizhu_glyphs.c display/zh_glyphs.inc include/sizhu_zh.h | build
	$(CC) $(C11) -Iinclude -c $< -o $@

test: test-glyphs
test-glyphs: build/test-glyphs
	./build/test-glyphs

build/test-glyphs: tests/zh.c build/sizhu_zh.o build/sizhu_glyphs.o build/libsizhu.a
	$(CC) $(C11) -DTEST_GLYPHS -Iinclude $^ -o $@
else
glyphs test-glyphs:
	@echo "Export with --glyphs for the optional bitmaps." >&2
	@exit 1
endif
