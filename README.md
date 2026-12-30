# SiZhu Engine · 丝竹声音引擎

SiZhu synthesizes 54 instrument sounds for the M-VAVE FM-1. Each voice has independent controls for timbre, dynamics, and playing technique. The host provides the performance interface, sequencer, mixer, and device drivers.

[简体中文](#简体中文)

## Run the tests

With Python 3, Make, and a C11 compiler installed, run `make test`. The test checks for silence, compares two parts, and verifies that every preset responds to K1.

It also compares the SHA-256 digest of 29,030,400 rendered samples with the [original engine at 16abe5c](https://github.com/du-song/sizhu-engine/commit/16abe5cdb89dedcf0f558cde934a5fab227c293b). Each preset is tested at 12 pitches with its default settings and with K1 through K4 set to 96 one at a time.

With NumPy installed, run `make tables` to regenerate the wavetables in a temporary directory and compare them with the checked-in files.

## Integrate with a host

The [minimal test host](tests/render.c) shows how to use Felucca’s `ENG_SIZHU` interface at 44.1 kHz with 32 frames per block. Save the stable instrument IDs from the [registry](registry/engine.json) in projects and map them to preset slots at runtime.

For Liushang, run `make prepare` in the host checkout first to unpack its offline source. Then run these commands from the engine repository.

```sh
# Compare the engine with the copies pinned by both hosts.
python3 tools/check.py ../fm1-sizhu/src ../fm1-liushang/upstream/src

# Export the shared files and licenses to a new directory for review.
python3 tools/export.py build/overlay
```

Hosts upgrading from `16abe5c` must drop `registry/ctis.csv` from their engine import lists. Keep any CTIS lookup data in a separate catalog. Remove dependencies on the old `ctis` column before importing the new registry.

When updating a host, record the engine commit in the host repository, review the diff, and rerun the host tests. Firmware builds work offline.

## License and attribution

The original SiZhu engine, tools, tests, and registry are licensed under [AGPL-3.0-only](LICENSE) starting with this revision. This standalone engine was extracted from [fm1-sizhu at bccd19e](https://github.com/du-song/fm1-sizhu/commit/bccd19ed2dda517adee1818afbab6907506a03724c6a491e71ef0b1d40ea476e). Earlier releases and host firmware retain their existing licenses.

- The [Felucca Engines interface, DSP helpers, and table generator](tests/host/) by Leo Kuroshita, Hügelton Instruments, retain their [MIT license](LICENSES/MIT-Felucca-Engines.txt).
- The LCD glyphs use Noto Sans SC under the [SIL Open Font License 1.1](LICENSES/OFL-NotoSansSC.txt).

### CTIS reference data

[CCMusic CTIS](https://huggingface.co/datasets/ccmusic-database/CTIS) was an acoustic reference for some of the hand-tuned synthesis parameters. The dataset is licensed separately under CC BY-NC-ND 4.0. The engine builds offline without the recordings or the [legacy code and label mapping](https://github.com/du-song/sizhu-engine/tree/16abe5cdb89dedcf0f558cde934a5fab227c293b/registry).

All 250 SiZhu IDs and keys remain stable. The [registry](registry/instruments.csv) keeps the names of all playable instruments. For 165 reserved entries whose display names came from CTIS, use the stable key or join a separate catalog by ID.

## 简体中文

丝竹为 M-VAVE FM-1 合成 54 种音色。每个声部可独立控制音色、力度和演奏技法。演奏界面、编曲、混音与设备驱动由宿主提供。

### 验证

安装 Python 3、Make 和 C11 编译器后，运行 `make test`。测试逐个检查每种音色是否出声、两轨输出电平是否一致，以及调节 K1 后电平是否变化。

测试还将 29,030,400 个输出采样值的 SHA-256 摘要与[原版引擎 16abe5c](https://github.com/du-song/sizhu-engine/commit/16abe5cdb89dedcf0f558cde934a5fab227c293b) 的基准摘要比对。每种音色测试 12 个音高，每个音高先使用默认设置，再逐一将 K1 至 K4 中的一个旋钮调至 96。

安装 NumPy 后，运行 `make tables`，在临时目录中重建波表并与仓库中的文件比对。

### 接入

[最小测试宿主](tests/render.c) 演示如何使用 Felucca 的 `ENG_SIZHU` 接口。采样率为 44.1 kHz，每块 32 帧。保存工程时使用[乐器注册表](registry/engine.json)中的稳定 ID，运行时再映射到预设槽位。

使用流觞时，先在宿主仓库运行 `make prepare` 解开离线源码。然后在声音引擎仓库运行以下命令。

```sh
# 对照两个宿主已固定的引擎副本
python3 tools/check.py ../fm1-sizhu/src ../fm1-liushang/upstream/src

# 将共享文件和许可文本导出到新目录，供宿主审查和更新
python3 tools/export.py build/overlay
```

从 `16abe5c` 升级时，宿主需要从引擎导入清单中移除 `registry/ctis.csv`，将 CTIS 对照数据单独保存，并在导入新注册表前解除对原 `ctis` 列的依赖。

更新时在宿主仓库中记录采用的引擎提交，核对差异并重跑宿主测试。固件构建无需联网。

### 许可与署名

自本次修订起，丝竹原创的声音引擎、工具、测试和注册表按 [AGPL-3.0-only](LICENSE) 授权。独立引擎提取自 [fm1-sizhu 的 bccd19e 版本](https://github.com/du-song/fm1-sizhu/commit/bccd19ed2dda517adee1818afbab6907506a03724c6a491e71ef0b1d40ea476e)。此前发布的版本和宿主固件沿用各自的许可。

- Hügelton Instruments 的 Leo Kuroshita 编写的 [Felucca Engines 接口、DSP 函数及查找表生成器](tests/host/)沿用 [MIT 许可](LICENSES/MIT-Felucca-Engines.txt)。
- LCD 字形来自 Noto Sans SC，遵循 [SIL OFL 1.1](LICENSES/OFL-NotoSansSC.txt)。

#### CTIS 参考数据

部分合成参数在人工调校时参考了 [CCMusic CTIS](https://huggingface.co/datasets/ccmusic-database/CTIS) 的声学特征。该数据集单独按 CC BY-NC-ND 4.0 授权。引擎可离线构建，无需录音或[旧版编码与标签对照表](https://github.com/du-song/sizhu-engine/tree/16abe5cdb89dedcf0f558cde934a5fab227c293b/registry)。

全部 250 个丝竹 ID 和键名保持不变。[注册表](registry/instruments.csv)保留了所有可演奏乐器的名称。原先使用 CTIS 名称的 165 个预留条目可直接显示稳定键名，也可按 ID 关联独立目录。
