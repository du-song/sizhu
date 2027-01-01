# SiZhu Engine · 丝竹声音引擎

SiZhu is a C11 library that synthesizes 54 sounds in real time, from guzheng and erhu to percussion and overtone singing. It uses fixed-point arithmetic and runs without a floating-point unit, heap, operating system or sample library.

[Public API](include/sizhu.h) · [Minimal example](examples/minimal.c) · [Instrument IDs](registry/instruments.csv) · [Listen in Studio][demo] · [简体中文](#简体中文)

## Render one erhu note

From the repository root, use GNU Make and a C11 compiler to build the library and [example](examples/minimal.c).

```sh
make
./build/minimal > build/erhu.s16le
```

The output is 44.1 kHz mono PCM, signed 16-bit little-endian. To play it in a standard audio player, convert it to WAV with FFmpeg.

```sh
ffmpeg -f s16le -ar 44100 -ac 1 -i build/erhu.s16le build/erhu.wav
```

## Choose a sound bank

| Bank | Base sounds | Build | Static library |
| --- | ---: | --- | --- |
| Full (default) | 54 | `make BANK=full` | `build/libsizhu.a` |
| Core | 24 | `make BANK=core` | `build/core/libsizhu.a` |

[Core](registry/README.md) includes the 22 sounds in LiuShang’s instrument menu, plus suona and the 12-pad percussion kit. It omits unused waveforms, presets and instrument-specific code at compile time. In the LiuShang LS10 firmware for FM-1, Core saved about 17.6 KiB of flash compared with Full. Both builds use the same C API and can coexist. When compiling directly, define `SIZHU_BANK_CORE` for the engine and any optional display sources to select Core.

## Use the C API

Add `include/` to the header search path and link the selected static library, or compile [src/sizhu.c](src/sizhu.c) directly into your project. It includes the lookup tables and needs no math library.

<details>
<summary>First audio block in C</summary>

```c
#include "sizhu.h"

sizhu_voice voice;
sizhu_preset preset;
int32_t mix[SIZHU_BLOCK_FRAMES] = {0};

void start_erhu(void)
{
    if (!sizhu_load_preset(&preset, 33)) return;
    preset.params[SIZHU_K3] = 96;  // Bow pressure
    sizhu_init(&voice);
    sizhu_note_on(&voice, &preset, 60, 104);
    sizhu_render(&voice, &preset, mix, 24000);
}
```

An instrument ID selects a sound. A `sizhu_preset` holds the instrument ID and its settings. In the example above, `sizhu_load_preset` loads the [factory settings](registry/presets.csv) for erhu, then the host changes the bow pressure.

</details>

- Allocate one `sizhu_voice` per simultaneous note. Initialize it once with `sizhu_init`. Voices with the same settings can share a `sizhu_preset`.
- Clear the mix buffer once per **32 frames**. Call `sizhu_render` for each active voice. Each call adds to the buffer and ramps to the requested level (0–32767). Clip or convert the result after mixing.
- Call `sizhu_note_off` to release the gate. Continue rendering as you lower the level, ending with a block at zero. The host handles the envelope and audio output.

At 44.1 kHz, each block represents about **0.73 ms of audio**. The host must keep up with that rate across all voices.

Use `sizhu_preset_count` and `sizhu_preset_id` to enumerate the base sounds in the selected bank. Slots are zero-based and can change. Save the [permanent ID](registry/README.md) in projects. For example, erhu has ID 33 and currently occupies slot 1.

`sizhu_load_preset` accepts 58 IDs in Full and 28 in Core. It returns 0 for an unavailable ID. Four IDs are shortcuts to the ends of the K4 range on two instruments. On the FM-1, turn the fourth knob on HOME or PLAY to blend from zhongruan to daruan, or from bangdi to qudi. See the [ID and K4 table](registry/README.md).

## Playing techniques

**[Hear one phrase on three instruments][demo]** · [All 54 sounds](https://sizhu.org/instruments/)

Press **Play** in Studio to hear the guzheng, erhu and dizi in turn. Select the erhu track, choose **Track defaults** in the technique controls, and raise **K3 (bow pressure)**. Play the phrase again and listen to how the bow grips the string. You can try this without an FM-1.

Each instrument has four technique controls (K1–K4). On guzheng, set K1 to about 70% and sustain a note to hear repeated plucks. On erhu, K1 controls bow tremolo.

| Instrument | K1 | K2 | K3 | K4 |
| --- | --- | --- | --- | --- |
| Guzheng 古筝 | Repeated plucks | Vibrato | String sweep | Harmonics |
| Erhu 二胡 | Bow tremolo | Vibrato | Bow pressure | Slide |
| Dizi 竹笛 | Tonguing | Breath vibrato | Flutter tonguing | Bangdi to qudi |

The [engine](src/synthesis.inc) combines synthesized waveforms, noise and resonances to model how an instrument responds to the player. On erhu, the bow can change direction while the left hand continues a slide. On guqin, the same finger movement shapes both the pitch and the scrape against the string.

The [playing guide](registry/play.csv) lists the four technique controls for each of the 54 instrument sounds and explains what to listen for.

[SiZhu Firmware](https://github.com/du-song/fm1-sizhu) and [LiuShang](https://github.com/du-song/liushang) both use this engine.

## Optional Chinese labels

The default library contains only audio code and its data. Hosts can link [UTF-8 names and K1–K4 labels](display/README.md) with `make zh`. For a display without Chinese fonts, `make glyphs` builds a separate set of 14×14 tiles. Use `python3 tools/export.py --glyphs build/display` to include the tiles and OFL notice in a source package.

## Source layout and tests

| Directory | Contents |
| --- | --- |
| [include/](include/) and [src/](src/) | Public headers, shared synthesis code and generated tables |
| [registry/](registry/README.md) and [tools/](tools/) | Instrument IDs, playing techniques, factory settings and generators |
| [examples/](examples/) and [tests/](tests/) | A standalone renderer and C tests |
| [display/](display/) | Optional Chinese labels and bitmap glyphs |
| [adapters/felucca/](adapters/felucca/) | FM-1 integration and a test host |

The tests and export tools use Python 3 (3.12 in CI). Only wavetable regeneration needs NumPy.

- `make test-core` validates the registry and tests the selected bank, K1, variants, mixing and release.
- `make test` also checks Chinese labels, any included bitmaps and the Felucca adapter when present.
- `make BANK=core test` runs the same suite for Core. In the full checkout, `make test-banks` compares sample output by ID and checks that Core rejects Full-only IDs.
- `make tables` regenerates the wavetables in a temporary directory and compares them with the checked-in data.

Export to a **new directory**. The standalone package builds with the same commands as the repository. For FM-1 integration see the [Felucca adapter guide](adapters/felucca/README.md).

```sh
python3 tools/export.py build/standalone
make -C build/standalone test
python3 tools/export.py --felucca build/fm1
python3 tools/check.py --felucca build/fm1
```

## License and credits

Copyright (C) 2026 Song Du

SiZhu’s original code and instrument registry are licensed under the [Mozilla Public License 2.0 (MPL-2.0)](LICENSE).

- The [Felucca Engines interface, DSP helpers and table generator](adapters/felucca/host/) by Leo Kuroshita of Hügelton Instruments are [MIT-licensed](LICENSES/MIT-Felucca-Engines.txt).
- The LCD glyphs come from Noto Sans SC under the [SIL Open Font License 1.1](LICENSES/OFL-NotoSansSC.txt).
- [CCMusic CTIS](https://huggingface.co/datasets/ccmusic-database/CTIS) served as an acoustic reference for tuning the instrument models. The dataset is separately licensed under CC BY-NC-ND 4.0. No recordings or CTIS catalog are bundled with the engine.

## 简体中文

丝竹声音引擎是面向低功耗处理器的 C11 库，能实时合成古筝、二胡、竹笛、打击乐组和呼麦等 54 种音色。引擎使用定点运算，无需硬件浮点单元、堆内存、操作系统或采样库。

[公共接口](include/sizhu.h) · [最小示例](examples/minimal.c) · [乐器编号](registry/instruments.csv) · [在编曲室试听][demo-zh]

### 合成一个二胡音

在仓库根目录用 GNU Make 和 C11 编译器构建库和示例。示例输出 44.1 kHz 单声道、16 位有符号小端 PCM 数据。

```sh
make
./build/minimal > build/erhu.s16le
```

用 FFmpeg 转成播放器可以直接打开的 WAV 文件。

```sh
ffmpeg -f s16le -ar 44100 -ac 1 -i build/erhu.s16le build/erhu.wav
```

### 选择音色集

| 音色集 | 基础音色 | 编译命令 | 静态库 |
| --- | ---: | --- | --- |
| Full（默认） | 54 | `make BANK=full` | `build/libsizhu.a` |
| Core | 24 | `make BANK=core` | `build/core/libsizhu.a` |

[Core](registry/README.md) 包含流觞菜单中的 22 种音色，另加唢呐和含 12 个打击乐音的打击乐组。编译时会裁掉不用的波表、预设和部分乐器专用代码。在 FM-1 的流觞 LS10 固件中，Core 比 Full 节省了约 17.6 KiB 的闪存空间。两版使用同一套 C 接口，编译结果可以共存。直接编译源码时，给引擎和可选显示模块同时加上 `-DSIZHU_BANK_CORE` 即可选用 Core。

### 接入 C API

把 `include/` 加入头文件搜索路径，链接所选音色集的静态库，或直接把 [src/sizhu.c](src/sizhu.c) 编入项目。引擎自带查找表，无需数学库。[C 示例](#use-the-c-api)展示了如何合成第一个音频块。

- 每个同时发声的音需要一个 `sizhu_voice`，首次使用前初始化一次。参数相同的声部可以共用预设。
- 每 **32 帧**清空一次混音缓冲区，对每个发声单元调用 `sizhu_render`。引擎将音量平滑过渡到指定电平（0–32767），并将声音累加到缓冲区。全部声部混合后再限幅或转换格式。
- 调用 `sizhu_note_off` 松键后，继续合成并逐步降低电平，最后以零电平合成一块。宿主负责音量包络和音频输出。

采样率为 44.1 kHz 时，每块 32 帧对应约 **0.73 毫秒的音频**。实时播放时，宿主需要按这个速度完成全部声部的合成与混音。

乐器 ID 决定使用哪种音色。预设（`sizhu_preset`）保存乐器 ID 和参数值。上例先用 `sizhu_load_preset` 载入二胡的[出厂参数](registry/presets.csv)，再调整弓压。

用 `sizhu_preset_count` 和 `sizhu_preset_id` 遍历当前音色集的基础音色。槽位从 0 开始，顺序可能变化，保存工程时请使用[永久 ID](registry/README.md)。例如二胡的永久 ID 是 33，当前槽位是 1。

`sizhu_load_preset` 在 Full 中接受 58 个 ID，在 Core 中接受 28 个 ID。遇到当前音色集没有的编号时返回 0。两版都提供 4 个可直接选取阮和竹笛 K4 两端的 ID。在 FM-1 的 HOME 或 PLAY 页转动第 4 个旋钮，阮可以从中阮过渡到大阮，竹笛可以从梆笛过渡到曲笛。详见 [ID 与 K4 对照表](registry/README.md)。

### 演奏技法

**[在编曲室听三种乐器演奏同一句旋律][demo-zh]** · [试听全部 54 种音色](https://sizhu.org/zh-hans/instruments/)

在编曲室点「试听」，依次听古筝、二胡和竹笛。选中二胡轨，在技法设置中选择「整轨默认值」，调高 **K3（弓压）** 再听一遍，留意弓毛与琴弦摩擦的声音。无需连接 FM-1。

每种乐器都有四个技法参数（K1–K4）。用古筝音色时，把 K1 设为约 70%，奏一个长音，就能听到连续的摇指。换成二胡，K1 则控制颤弓。

| 乐器 | K1 | K2 | K3 | K4 |
| --- | --- | --- | --- | --- |
| 古筝 | 摇指 | 揉弦 | 刮奏 | 泛音 |
| 二胡 | 颤弓 | 揉弦 | 弓压 | 滑音 |
| 竹笛 | 吐音 | 气震音 | 花舌 | 笛型（梆笛到曲笛） |

[声音引擎](src/synthesis.inc)把合成波形、噪声和共振结合起来，模拟演奏时的细节。比如二胡换弓时，左手的滑音可以继续。古琴滑音时，音高的变化和手指擦过琴弦的声音取决于同一个滑指动作。

[演奏技法表](registry/play.csv)列出了全部 54 种音色的技法参数和试听提示。

[丝竹固件](https://github.com/du-song/fm1-sizhu)和[流觞](https://github.com/du-song/liushang)都使用这套引擎。

### 可选中文速查表

默认音频库不编入中文速查表或字形。宿主可用 `make zh` 单独构建[中文名称和 K1–K4 技法表](display/README.md)，按永久乐器 ID 查询。没有中文字库的设备还可用 `make glyphs` 构建独立的 14×14 点阵。运行 `python3 tools/export.py --glyphs build/display` 导出含点阵和 OFL 许可的源码包。

### 构建与测试

测试和导出工具使用 Python 3，持续集成使用 3.12。`make test-core` 核对注册表，测试当前音色集、K1 控制、变体、混音和松键。`make test` 还会检查中文标签，以及源码包中包含的点阵和 Felucca 适配器。用 `make BANK=core test` 测试 Core。在完整仓库中运行 `make test-banks`，可逐采样比对两版的共用音色，并验证 Core 会拒绝未收录的 ID。重建波表时需要 NumPy，运行 `make tables` 可在临时目录重建并与仓库中的波表比对。

导出时请指定尚不存在的目录。运行 `python3 tools/export.py build/standalone` 导出独立源码包，再用 `make -C build/standalone test` 验证。接入 FM-1 固件时，运行 `python3 tools/export.py --felucca build/fm1`。详见[目录与导出命令](#source-layout-and-tests)和 [Felucca 适配器说明](adapters/felucca/README.md)。

### 许可与致谢

Copyright (C) 2026 Song Du

丝竹原创代码和乐器注册表按 [Mozilla 公共许可证 2.0（MPL-2.0）](LICENSE) 授权。

- Hügelton Instruments 的 Leo Kuroshita 编写的 [Felucca Engines 接口、DSP 函数和查找表生成器](adapters/felucca/host/)沿用 [MIT 许可](LICENSES/MIT-Felucca-Engines.txt)。
- LCD 字形来自 Noto Sans SC，遵循 [SIL OFL 1.1](LICENSES/OFL-NotoSansSC.txt)。
- 调校乐器模型时参考了 [CCMusic CTIS](https://huggingface.co/datasets/ccmusic-database/CTIS) 的声学特征。该数据集单独按 CC BY-NC-ND 4.0 授权。引擎不附带录音或 CTIS 目录。

[demo]: https://sizhu.org/studio/#score=name=THREE&bpm=80&div=1/8&t=2:D5,-,E5,A4,B4,-,-,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0&t=33:0,0,0,0,0,0,0,0,D5,-,E5,A4,B4,-,-,0,0,0,0,0,0,0,0,0&t=97:0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,D5,-,E5,A4,B4,-,-,0
[demo-zh]: https://sizhu.org/zh-hans/studio/#score=name=THREE&bpm=80&div=1/8&t=2:D5,-,E5,A4,B4,-,-,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0&t=33:0,0,0,0,0,0,0,0,D5,-,E5,A4,B4,-,-,0,0,0,0,0,0,0,0,0&t=97:0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,D5,-,E5,A4,B4,-,-,0
