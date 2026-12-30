# SPDX-License-Identifier: AGPL-3.0-only
ADAPTER = adapters/felucca
.PHONY: test-adapter
test: test-adapter

test-adapter: build/adapter
	$(PYTHON) tools/check.py --felucca
	./build/adapter

build/fe_tables.h: $(ADAPTER)/host/gen_engine_tables.py | build
	$(PYTHON) $< $@

build/adapter: $(ADAPTER)/test.c $(ADAPTER)/host/dsp.c $(ADAPTER)/host/felucca_engine.h \
               $(ADAPTER)/eng_sizhu.c $(ADAPTER)/sizhu_labels.h build/fe_tables.h $(CORE)
	$(CC) $(C11) -Wno-unused-function -Ibuild $< -o $@
