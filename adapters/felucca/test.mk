# SPDX-License-Identifier: MPL-2.0
# Copyright (C) 2026 Song Du
ADAPTER = adapters/felucca
.PHONY: test-adapter
test: test-adapter

test-adapter: $(OUT)/adapter
	$(PYTHON) tools/check.py --felucca
	./$(OUT)/adapter

$(OUT)/fe_tables.h: $(ADAPTER)/host/gen_engine_tables.py | $(OUT)
	$(PYTHON) $< $@

$(OUT)/adapter: $(ADAPTER)/test.c $(ADAPTER)/host/dsp.c $(ADAPTER)/host/felucca_engine.h \
               $(ADAPTER)/eng_sizhu.c $(ADAPTER)/sizhu_labels.h $(ADAPTER)/sizhu_index.h $(OUT)/fe_tables.h $(CORE)
	$(CC) $(C11) -Wno-unused-function -I$(OUT) $< -o $@
