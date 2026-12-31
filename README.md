# SiZhu Engine · 丝竹声音引擎

SiZhu is a real-time synthesis engine for Chinese instruments, designed for low-power processors. Its 54 instrument sounds include guzheng, dizi, a percussion kit and Khoomei throat singing.

The engine is written in C and uses fixed-point arithmetic. It needs no floating-point unit or sample library. The [M-VAVE FM-1 firmware](https://github.com/du-song/fm1-sizhu) and SiZhu Studio in the browser are two examples of hosts that use it.

**[Hear one phrase on three instruments][demo]** · [Explore all 54 instrument sounds](https://sizhu.org/instruments/) · [简体中文](#简体中文)

Press **Play** in Studio to hear the guzheng, erhu and dizi in turn. Select the erhu track, choose **Track defaults** in the technique controls, and raise **K3 (bow pressure)**. Play the phrase again and listen to how the bow grips the string. You can try this without an FM-1.

## Playing techniques

Each instrument has four technique controls (K1–K4). On guzheng, set K1 to about 70% and sustain a note to hear repeated plucks. On erhu, K1 controls bow tremolo.

| Instrument | K1 | K2 | K3 | K4 |
| --- | --- | --- | --- | --- |
| Guzheng 古筝 | Repeated plucks | Vibrato | String sweep | Harmonics |
| Erhu 二胡 | Bow tremolo | Vibrato | Bow pressure | Slide |
| Dizi 竹笛 | Tonguing | Breath vibrato | Flutter tonguing | Bangdi to qudi |

The [engine](src/synthesis.inc) combines synthesized waveforms, noise and resonances to model how an instrument responds to the player. On erhu, the bow can change direction while the left hand continues a slide. On guqin, the same finger movement shapes both the pitch and the scrape against the string.

The [playing guide](registry/play.csv) lists the four technique controls for each of the 54 instrument sounds and explains what to listen for.

## Use the C API

Compile [src/sizhu.c](src/sizhu.c) as C11 with `include/` on the header search path. All tables are included. The library needs no heap, operating system or math library.

```sh
cc -std=c11 -O2 -Iinclude src/sizhu.c examples/minimal.c -o minimal
./minimal > erhu.s16le
```

The [example](examples/minimal.c) writes one erhu note as raw little-endian signed 16-bit mono audio at **44.1 kHz**. Here is the first block using the [public API](include/sizhu.h).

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

- Allocate one `sizhu_voice` per simultaneous note. Initialize it once. A preset can be shared by voices that use the same settings.
- Clear the mix buffer once per **32 frames** and call `sizhu_render` for each active voice. Each call adds to the buffer and ramps to the requested level (0–32767). Clip or convert the result after mixing. Each block gives the host about 0.73 ms to finish all voices.
- Call `sizhu_note_off` to release the gate. Continue rendering as you lower the level, ending with a block at zero. The host chooses the envelope and handles audio output.

An instrument ID selects a sound. A `sizhu_preset` holds the instrument ID and its settings. In the example above, `sizhu_load_preset` loads the [factory settings](registry/presets.csv) for erhu, then the host changes the bow pressure.

Enumerate the bank with `sizhu_preset_count` and `sizhu_preset_id`. Save the [permanent instrument ID](registry/instruments.csv) in projects. The [bank order](registry/engine.json) can change. For example, erhu has ID 33 and currently occupies slot 1.

## Build and test

`make` builds `build/libsizhu.a` and `build/minimal`. With Python 3 installed, `make test-core` checks the registry and exercises all 54 instrument sounds, technique controls, variants, mixing and release. `make test` also runs the [Felucca adapter](adapters/felucca/) tests. With NumPy, `make tables` regenerates the wavetables in a temporary directory and compares them with the checked-in files.

Use `python3 tools/export.py build/standalone` for a standalone source package. For FM-1 firmware, use `python3 tools/export.py --felucca build/fm1`. The adapter handles track storage, effects settings, preset mapping and display labels.

## License and credits

SiZhu’s original code and registry are licensed under [AGPL-3.0-only](LICENSE).

- The [Felucca Engines interface, DSP helpers and table generator](adapters/felucca/host/) by Leo Kuroshita of Hügelton Instruments are [MIT-licensed](LICENSES/MIT-Felucca-Engines.txt).
- The LCD glyphs come from Noto Sans SC under the [SIL Open Font License 1.1](LICENSES/OFL-NotoSansSC.txt).
- [CCMusic CTIS](https://huggingface.co/datasets/ccmusic-database/CTIS) served as an acoustic reference for tuning the instrument models. The dataset is separately licensed under CC BY-NC-ND 4.0. No recordings or CTIS catalog are bundled with the engine.

## 简体中文

丝竹是一款面向低功耗处理器的中国民族乐器实时合成引擎，能合成古筝、竹笛、打击乐组、呼麦等 54 种音色。

引擎用 C 语言编写，采用定点运算，无需硬件浮点单元或采样库。[M-VAVE FM-1 丝竹固件](https://github.com/du-song/fm1-sizhu)和浏览器里的丝竹编曲室都使用这套引擎。

**[在编曲室听三种乐器演奏同一句旋律][demo-zh]** · [试听全部 54 种音色](https://sizhu.org/zh-hans/instruments/)

在编曲室点「试听」，依次听古筝、二胡和竹笛。选中二胡轨，在技法设置中选择「整轨默认值」，调高 **K3（弓压）** 再听一遍，留意弓毛与琴弦摩擦的声音。无需连接 FM-1。

### 演奏技法

每种乐器都有四个技法参数（K1–K4）。用古筝音色时，把 K1 设为约 70%，奏一个长音，就能听到连续的摇指。换成二胡，K1 则控制颤弓。

| 乐器 | K1 | K2 | K3 | K4 |
| --- | --- | --- | --- | --- |
| 古筝 | 摇指 | 揉弦 | 刮奏 | 泛音 |
| 二胡 | 颤弓 | 揉弦 | 弓压 | 滑音 |
| 竹笛 | 吐音 | 气震音 | 花舌 | 笛型（梆笛到曲笛） |

[声音引擎](src/synthesis.inc)把合成波形、噪声和共振结合起来，模拟演奏时的细节。比如二胡换弓时，左手的滑音可以继续。古琴滑音时，音高的变化和手指擦过琴弦的声音取决于同一个滑指动作。

[演奏技法表](registry/play.csv)列出了全部 54 种音色的技法参数和试听提示。

### 接入 C API

按 C11 编译 [src/sizhu.c](src/sizhu.c)，把 `include/` 加入头文件搜索路径。引擎自带查找表，无需堆内存、操作系统或数学库。

```sh
cc -std=c11 -O2 -Iinclude src/sizhu.c examples/minimal.c -o minimal
./minimal > erhu.s16le
```

[最小示例](examples/minimal.c)用二胡拉出一个音，输出 **44.1 kHz** 单声道有符号 16 位小端 PCM 裸数据。上方的 [C 示例](#use-the-c-api)演示如何通过[公共接口](include/sizhu.h)合成第一个音频块。

- 每个同时发声的音需要一个 `sizhu_voice`，首次使用前初始化一次。参数相同的声部可以共用预设。
- 每 **32 帧**清空一次混音缓冲区，对每个发声单元调用 `sizhu_render`。引擎将音量平滑过渡到指定电平（0–32767），并将声音累加到缓冲区。全部声部混合后再限幅或转换格式。每块的总处理时间约为 0.73 毫秒。
- 调用 `sizhu_note_off` 松键后，继续合成并逐步降低电平，最后以零电平合成一块。宿主负责音量包络和音频输出。

乐器 ID 决定使用哪种音色。预设（`sizhu_preset`）保存乐器 ID 和参数值。上例先用 `sizhu_load_preset` 载入二胡的[出厂参数](registry/presets.csv)，再调整弓压。

用 `sizhu_preset_count` 和 `sizhu_preset_id` 遍历音色库。保存工程时使用[乐器永久 ID](registry/instruments.csv)。[音色顺序](registry/engine.json)可能变化，例如二胡的永久 ID 是 33，当前槽位是 1。

### 构建与测试

运行 `make` 构建 `build/libsizhu.a` 和 `build/minimal`。安装 Python 3 后，运行 `make test-core` 核对乐器注册表，测试全部 54 种音色、技法参数、变体、混音和松键。运行 `make test` 还会测试 [Felucca 适配器](adapters/felucca/)。安装 NumPy 后，可运行 `make tables` 在临时目录重建波表，与仓库中的文件比对。

运行 `python3 tools/export.py build/standalone` 导出独立源码包。接入 FM-1 固件时，运行 `python3 tools/export.py --felucca build/fm1`。适配器负责轨道存储、效果设置、预设映射和显示标签。

### 许可与致谢

丝竹原创代码和乐器注册表按 [AGPL-3.0-only](LICENSE) 授权。

- Hügelton Instruments 的 Leo Kuroshita 编写的 [Felucca Engines 接口、DSP 函数和查找表生成器](adapters/felucca/host/)沿用 [MIT 许可](LICENSES/MIT-Felucca-Engines.txt)。
- LCD 字形来自 Noto Sans SC，遵循 [SIL OFL 1.1](LICENSES/OFL-NotoSansSC.txt)。
- 调校乐器模型时参考了 [CCMusic CTIS](https://huggingface.co/datasets/ccmusic-database/CTIS) 的声学特征。该数据集单独按 CC BY-NC-ND 4.0 授权。引擎不附带录音或 CTIS 目录。

[demo]: https://sizhu.org/studio/#score=name=THREE&bpm=80&div=1/8&t=2:D5,-,E5,A4,B4,-,-,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0&t=33:0,0,0,0,0,0,0,0,D5,-,E5,A4,B4,-,-,0,0,0,0,0,0,0,0,0&t=97:0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,D5,-,E5,A4,B4,-,-,0
[demo-zh]: https://sizhu.org/zh-hans/studio/#score=name=THREE&bpm=80&div=1/8&t=2:D5,-,E5,A4,B4,-,-,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0&t=33:0,0,0,0,0,0,0,0,D5,-,E5,A4,B4,-,-,0,0,0,0,0,0,0,0,0&t=97:0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,D5,-,E5,A4,B4,-,-,0
