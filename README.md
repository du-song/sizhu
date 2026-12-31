# SiZhu Engine · 丝竹声音引擎

SiZhu is a C11 library for synthesizing 54 Chinese instrument sounds in real time. It uses fixed-point arithmetic and runs without a floating-point unit, heap, operating system or sample library.

[Public API](include/sizhu.h) · [Minimal example](examples/minimal.c) · [Instrument IDs](registry/instruments.csv) · [Listen in Studio][demo] · [简体中文](#简体中文)

## Render one erhu note

From the repository root, compile the [example](examples/minimal.c) and write the audio to a file.

```sh
cc -std=c11 -O2 -Iinclude src/sizhu.c examples/minimal.c -o minimal
./minimal > erhu.s16le
```

The output is 44.1 kHz mono PCM, signed 16-bit little-endian. To play it in a standard audio player, convert it to WAV with FFmpeg.

```sh
ffmpeg -f s16le -ar 44100 -ac 1 -i erhu.s16le erhu.wav
```

## Use the C API

Compile [src/sizhu.c](src/sizhu.c) with `include/` on the header search path. The source includes all lookup tables and needs no math library.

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

Enumerate the bank with `sizhu_preset_count` and `sizhu_preset_id`. Save the [permanent instrument ID](registry/instruments.csv) in projects. The [bank order](registry/engine.json) can change. For example, erhu has ID 33 and currently occupies slot 1.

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

## Build and test

`make` builds `build/libsizhu.a` and `build/minimal`. With Python 3 installed, `make test-core` checks the registry and exercises all 54 instrument sounds, technique controls, variants, mixing and release. `make test` also runs the [Felucca adapter](adapters/felucca/) tests. With NumPy, `make tables` regenerates the wavetables in a temporary directory and compares them with the checked-in files.

Use `python3 tools/export.py build/standalone` for a standalone source package. For FM-1 firmware, use `python3 tools/export.py --felucca build/fm1`. The adapter handles track storage, effects settings, preset mapping and display labels.

## License and credits

SiZhu’s original code and instrument registry are licensed under the [Mozilla Public License 2.0 (MPL-2.0)](LICENSE).

- The [Felucca Engines interface, DSP helpers and table generator](adapters/felucca/host/) by Leo Kuroshita of Hügelton Instruments are [MIT-licensed](LICENSES/MIT-Felucca-Engines.txt).
- The LCD glyphs come from Noto Sans SC under the [SIL Open Font License 1.1](LICENSES/OFL-NotoSansSC.txt).
- [CCMusic CTIS](https://huggingface.co/datasets/ccmusic-database/CTIS) served as an acoustic reference for tuning the instrument models. The dataset is separately licensed under CC BY-NC-ND 4.0. No recordings or CTIS catalog are bundled with the engine.

## 简体中文

丝竹声音引擎是面向低功耗处理器的 C11 库，能实时合成古筝、二胡、竹笛、打击乐组和呼麦等 54 种音色。引擎使用定点运算，无需硬件浮点单元、堆内存、操作系统或采样库。

[公共接口](include/sizhu.h) · [最小示例](examples/minimal.c) · [乐器编号](registry/instruments.csv) · [在编曲室试听][demo-zh]

### 合成一个二胡音

在仓库根目录编译并运行示例，输出 44.1 kHz 单声道、16 位有符号小端 PCM 数据。

```sh
cc -std=c11 -O2 -Iinclude src/sizhu.c examples/minimal.c -o minimal
./minimal > erhu.s16le
```

用 FFmpeg 转成播放器可以直接打开的 WAV 文件。

```sh
ffmpeg -f s16le -ar 44100 -ac 1 -i erhu.s16le erhu.wav
```

### 接入 C API

把 `include/` 加入头文件搜索路径，按 C11 编译 [src/sizhu.c](src/sizhu.c)。引擎自带查找表，无需数学库。[C 示例](#use-the-c-api)展示了如何合成第一个音频块。

- 每个同时发声的音需要一个 `sizhu_voice`，首次使用前初始化一次。参数相同的声部可以共用预设。
- 每 **32 帧**清空一次混音缓冲区，对每个发声单元调用 `sizhu_render`。引擎将音量平滑过渡到指定电平（0–32767），并将声音累加到缓冲区。全部声部混合后再限幅或转换格式。
- 调用 `sizhu_note_off` 松键后，继续合成并逐步降低电平，最后以零电平合成一块。宿主负责音量包络和音频输出。

采样率为 44.1 kHz 时，每块 32 帧对应约 **0.73 毫秒的音频**。实时播放时，宿主需要按这个速度完成全部声部的合成与混音。

乐器 ID 决定使用哪种音色。预设（`sizhu_preset`）保存乐器 ID 和参数值。上例先用 `sizhu_load_preset` 载入二胡的[出厂参数](registry/presets.csv)，再调整弓压。

用 `sizhu_preset_count` 和 `sizhu_preset_id` 遍历音色库。保存工程时使用[乐器永久 ID](registry/instruments.csv)。[音色顺序](registry/engine.json)可能变化，例如二胡的永久 ID 是 33，当前槽位是 1。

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

运行 `make` 构建 `build/libsizhu.a` 和 `build/minimal`。安装 Python 3 后，运行 `make test-core` 核对乐器注册表，测试全部 54 种音色、技法参数、变体、混音和松键。运行 `make test` 还会测试 [Felucca 适配器](adapters/felucca/)。安装 NumPy 后，可运行 `make tables` 在临时目录重建波表，与仓库中的文件比对。

运行 `python3 tools/export.py build/standalone` 导出独立源码包。接入 FM-1 固件时，运行 `python3 tools/export.py --felucca build/fm1`。适配器负责轨道存储、效果设置、预设映射和显示标签。

### 许可与致谢

丝竹原创代码和乐器注册表按 [Mozilla 公共许可证 2.0（MPL-2.0）](LICENSE) 授权。

- Hügelton Instruments 的 Leo Kuroshita 编写的 [Felucca Engines 接口、DSP 函数和查找表生成器](adapters/felucca/host/)沿用 [MIT 许可](LICENSES/MIT-Felucca-Engines.txt)。
- LCD 字形来自 Noto Sans SC，遵循 [SIL OFL 1.1](LICENSES/OFL-NotoSansSC.txt)。
- 调校乐器模型时参考了 [CCMusic CTIS](https://huggingface.co/datasets/ccmusic-database/CTIS) 的声学特征。该数据集单独按 CC BY-NC-ND 4.0 授权。引擎不附带录音或 CTIS 目录。

[demo]: https://sizhu.org/studio/#score=name=THREE&bpm=80&div=1/8&t=2:D5,-,E5,A4,B4,-,-,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0&t=33:0,0,0,0,0,0,0,0,D5,-,E5,A4,B4,-,-,0,0,0,0,0,0,0,0,0&t=97:0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,D5,-,E5,A4,B4,-,-,0
[demo-zh]: https://sizhu.org/zh-hans/studio/#score=name=THREE&bpm=80&div=1/8&t=2:D5,-,E5,A4,B4,-,-,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0&t=33:0,0,0,0,0,0,0,0,D5,-,E5,A4,B4,-,-,0,0,0,0,0,0,0,0,0&t=97:0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,D5,-,E5,A4,B4,-,-,0
