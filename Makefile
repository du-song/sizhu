# SPDX-License-Identifier: MPL-2.0
# Copyright (C) 2026 Song Du
BANK ?= full
ifeq ($(BANK),core)
OUT := build/core
BANK_FLAGS := -DSIZHU_BANK_CORE
else ifeq ($(BANK),full)
OUT := build
else
$(error Unknown BANK '$(BANK)'. Choose core or full)
endif

PYTHON ?= python3
CFLAGS ?= -O2
C11 = -std=c11 $(CFLAGS) $(BANK_FLAGS) -Wall -UNDEBUG
CORE = include/sizhu_state.h src/synthesis.inc src/sizhu_waves.h src/presets.inc

.PHONY: all test test-core tables zh test-zh glyphs test-glyphs
all: $(OUT)/libsizhu.a $(OUT)/minimal

test: test-core

-include adapters/*/test.mk

test-core: $(OUT)/render $(OUT)/minimal
	$(PYTHON) tools/check.py
	./$(OUT)/render

tables:
	$(PYTHON) tools/check.py --generated

$(OUT):
	mkdir -p $@

$(OUT)/sizhu.o: src/sizhu.c include/sizhu.h $(CORE) src/endpoints.inc src/tables.h | $(OUT)
	$(CC) $(C11) -Iinclude -c $< -o $@

$(OUT)/libsizhu.a: $(OUT)/sizhu.o
	$(AR) rcs $@ $<

$(OUT)/minimal: examples/minimal.c $(OUT)/libsizhu.a
	$(CC) $(C11) -Iinclude $^ -o $@

$(OUT)/render: tests/render.c $(OUT)/libsizhu.a
	$(CC) $(C11) -Iinclude $^ -o $@

ifneq ($(wildcard tests/banks.py),)
.PHONY: test-banks
test-banks:
	$(MAKE) BANK=full build/banks
	$(MAKE) BANK=core build/core/banks
	$(PYTHON) tests/banks.py

$(OUT)/banks: tests/banks.c $(OUT)/libsizhu.a
	$(CC) $(C11) -Iinclude $^ -o $@
endif

# Optional host objects. Never add these to libsizhu.a.
zh: $(OUT)/sizhu_zh.o

$(OUT)/sizhu_zh.o: display/sizhu_zh.c display/zh_labels.inc include/sizhu_zh.h | $(OUT)
	$(CC) $(C11) -Iinclude -c $< -o $@

test: test-zh
test-zh: $(OUT)/test-zh
	./$(OUT)/test-zh

$(OUT)/test-zh: tests/zh.c $(OUT)/sizhu_zh.o $(OUT)/libsizhu.a
	$(CC) $(C11) -Iinclude $^ -o $@

ifneq ($(wildcard display/zh_glyphs.inc),)
glyphs: $(OUT)/sizhu_glyphs.o

$(OUT)/sizhu_glyphs.o: display/sizhu_glyphs.c display/zh_glyphs.inc include/sizhu_zh.h | $(OUT)
	$(CC) $(C11) -Iinclude -c $< -o $@

test: test-glyphs
test-glyphs: $(OUT)/test-glyphs
	./$(OUT)/test-glyphs

$(OUT)/test-glyphs: tests/zh.c $(OUT)/sizhu_zh.o $(OUT)/sizhu_glyphs.o $(OUT)/libsizhu.a
	$(CC) $(C11) -DTEST_GLYPHS -Iinclude $^ -o $@
else
glyphs test-glyphs:
	@echo "Export with --glyphs for the optional bitmaps." >&2
	@exit 1
endif
