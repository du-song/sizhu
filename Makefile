# SPDX-License-Identifier: AGPL-3.0-only
PYTHON ?= python3
CFLAGS ?= -O2
.PHONY: test tables
test: build/render
	$(PYTHON) tools/check.py
	./build/render
	$(PYTHON) tests/check_samples.py ./build/render

tables:
	$(PYTHON) tools/check.py --generated

build/fe_tables.h: tests/host/gen_engine_tables.py
	mkdir -p build
	$(PYTHON) $< $@

build/render: tests/render.c tests/host/dsp.c tests/host/felucca_engine.h build/fe_tables.h firmware/src/eng_sizhu.c firmware/src/sizhu_waves.h firmware/src/sizhu_labels.h
	$(CC) -std=c11 $(CFLAGS) -Wall -Wno-unused-function -UNDEBUG -Ibuild -Ifirmware/src $< -o $@
