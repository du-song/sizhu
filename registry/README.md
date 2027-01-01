# Instrument IDs · 乐器编号

Save the permanent `id` from [instruments.csv](instruments.csv) in a project. The registry assigns 250 IDs, of which `sizhu_load_preset` accepts 58 in Full and 28 in Core. A named entry can still be reserved. ID 0 is invalid.

保存工程时，请使用 [instruments.csv](instruments.csv) 的永久编号 `id`。注册表已分配 250 个编号，其中 Full 可加载 58 个，Core 可加载 28 个。有名称的条目也可能是预留项。编号 0 无效。

## Core and Full · 音色集

[engine.json](engine.json) lists permanent IDs in bank order. `slots` defines Full (54) and `core` selects 24 of them. The same sound may have a different slot in each build. Konghou (ID 9), for example, occupies slot 10 in Full and slot 7 in Core.

[engine.json](engine.json) 的 `slots` 列出 Full 的 54 个永久 ID，`core` 按相同顺序选取以下 24 个。两版的槽位可能不同，例如箜篌（ID 9）在 Full 中是槽位 10，在 Core 中是槽位 7。

| Group · 类别 | Core sounds · 核心音色（ID） |
| --- | --- |
| Plucked · 弹拨 | Guzheng 古筝 (2), Guqin 古琴 (1), Pipa 琵琶 (12), Ruan 阮 (16), Konghou 箜篌 (9), Bass rawap 低音热瓦普 (26) |
| Bowed · 拉弦 | Erhu 二胡 (33), Zhonghu 中胡 (37), Morin khuur 马头琴 (47) |
| Struck strings · 击弦 | Yangqin 扬琴 (95) |
| Winds · 吹奏 | Dizi 竹笛 (97), Dongxiao 洞箫 (109), Xun 埙 (115), Sheng 笙 (117), Suona 唢呐 (129), Bass sheng 低音笙 (121), Lusheng 芦笙 (123) |
| Percussion · 打击 | Percussion kit 打击乐组 (248), Bronze bells 编钟 (151), Large drum 大鼓 (162), Wooden fish 木鱼 (225), Tanggu 堂鼓 (163) |
| Mouth harp and voice · 口弦与人声 | Kouxian 口弦 (249), Khoomei 呼麦 (250) |

## Base sounds and variants · 基础音色与变体

Bank slots start at zero. Use `sizhu_preset_id` to look up the permanent ID. For example, slot 1 holds erhu (ID 33). A variant has its own name and ID but uses its parent’s model and factory settings with K4 set to one end of its range.

用 `sizhu_preset_id` 从槽位查询永久 ID。槽位从 0 开始，例如槽位 1 对应二胡（ID 33）。变体有独立的名称和编号，加载时沿用基础音色的模型和出厂参数，只把 K4 设到一端。这里的“变体”指预设的实现方式。

| Base sound · 基础音色 | K4 | K4 = 0 | K4 = 127 |
| --- | --- | --- | --- |
| Ruan 阮 (16) | 琴型 | Zhongruan 中阮 (17) | Daruan 大阮 (18) |
| Dizi 竹笛 (97) | 笛型 | Bangdi 梆笛 (98) | Qudi 曲笛 (99) |

Both base presets start at K4 = 0. Ruan and zhongruan therefore sound identical at their factory settings, as do dizi and bangdi. For example, `"99": [97, 127]` in `endpoints` loads dizi with K4 at 127 and returns the name QUDI and ID 99. You can still adjust K4. To recall an edited sound, save its settings along with its ID.

阮和竹笛的出厂 K4 均为 0，所以默认的阮与中阮听起来一样，默认的竹笛与梆笛也一样。例如，`endpoints` 中的 `"99": [97, 127]` 表示载入竹笛预设，把 K4 设为 127。返回的预设保留曲笛的名称 QUDI 和 ID 99，仍可调节 K4。要还原调过的音色，请同时保存 ID 和参数值。

## Editing the bank · 维护音色库

- [instruments.csv](instruments.csv) assigns stable IDs and keys. [initial-ids.csv](initial-ids.csv) preserves the first 248 assignments for validation. Never use `draft_id` for playback or storage.
- [presets.csv](presets.csv) holds the parameter defaults. [play.csv](play.csv) names the four controls and gives listening cues. Both files follow the order of `slots`.
- Run `python3 tools/sizhu_index.py` from the repository root to regenerate presets, variants and Chinese labels. Follow the [display](../display/README.md) and [FM-1](../adapters/felucca/README.md) instructions for changes to glyphs or the slot map. Run `make test` afterward.

保留已分配的 ID 和键名。`initial-ids.csv` 用于核对最初的 248 项，`draft_id` 只供历史查询。`presets.csv` 保存出厂参数，`play.csv` 列出技法和试听提示，两者按 `slots` 排列。在仓库根目录运行 `python3 tools/sizhu_index.py` 更新预设、变体和中文标签。字形或槽位有变化时，按[显示模块](../display/README.md)和 [FM-1 适配器](../adapters/felucca/README.md)的说明更新相关文件，最后运行 `make test`。

After changing `core`, regenerate the bank tables and both sets of labels in the full checkout. Regenerating the glyphs requires the [pinned font](../display/README.md), Pillow and fontTools. NumPy is needed for the wavetables.

修改 `core` 后，在完整仓库中运行以下命令。波表需要 NumPy，点阵需要[指定的字体文件](../display/README.md)、Pillow 和 fontTools。

```sh
python3 tools/sizhu_index.py
python3 tools/gen_sizhu.py
python3 adapters/felucca/gen_sizhu_labels.py --labels-only
python3 adapters/felucca/fm1_profile.py
python3 tools/gen_glyphs.py FONT
make test
make BANK=core test
make test-banks
```
