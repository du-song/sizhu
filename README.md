# SiZhu Engine · 丝竹声音引擎

SiZhu is a real-time synthesis engine for Chinese instruments, designed for low-power 32-bit processors. Its 54 sounds range from plucked strings and bamboo flutes to gongs and overtone singing.

The engine is written in C and uses fixed-point arithmetic. It needs no floating-point unit or sample library. The [M-VAVE FM-1 firmware](https://github.com/du-song/fm1-sizhu) and SiZhu Studio in the browser are two examples of hosts that use it.

**[Hear one phrase on three instruments][demo]** · [Explore all 54 sounds](https://sizhu.rollingcode.org/instruments/) · [简体中文](#简体中文)

Press **Play** in Studio to hear the guzheng, erhu and dizi in turn. Select the erhu track, choose **Track defaults** in the technique controls, and raise **K3 (bow pressure)**. Play the phrase again and listen to how the bow grips the string. You can try this without an FM-1.

## Playing techniques

The four knobs follow the instrument. Hold a note on the guzheng and turn K1 up to about 70% to hear a steady stream of plucks. Switch to the erhu and K1 controls the back-and-forth motion of the bow.

| Instrument | K1 | K2 | K3 | K4 |
| --- | --- | --- | --- | --- |
| Guzheng 古筝 | Repeated plucks | Vibrato | String sweep | Harmonics |
| Erhu 二胡 | Bow tremolo | Vibrato | Bow pressure | Slide |
| Dizi 竹笛 | Tonguing | Breath vibrato | Flutter tonguing | Bangdi to qudi |

The [engine](firmware/src/eng_sizhu.c) combines synthesized waveforms, noise and resonances to model how an instrument responds to the player. On erhu, the bow can change direction while the left hand continues a slide. On guqin, the same finger movement shapes both the pitch and the scrape against the string.

See the [playing guide](registry/play.csv) for all 54 presets, their four controls and what to listen for.

## Build and test

Run `make test` with Python 3, Make and a GCC-compatible C11 compiler. The tests validate the instrument registry and render each preset on two parts to check for silence, consistent output levels and a response to K1. With NumPy installed, `make tables` regenerates the wavetables in a temporary directory and compares them with the checked-in files.

## Use the engine in a host

The [minimal C host](tests/render.c) shows how to load a preset, start a note and call `ENG_SIZHU.render` at 44.1 kHz in blocks of 32 frames. The host handles voice allocation, sequencing, mixing and audio output.

The renderer uses no dynamic memory allocation during playback. The host supplies `ENG_SIZHU.mem` bytes of state per part. In the test build that works out to 124 bytes per voice, or 992 bytes for eight voices, excluding the host’s own state, buffers, stack and shared tables. Measure how many voices your processor can render within one block (about 0.73 ms at 44.1 kHz).

Save the permanent ID from [instruments.csv](registry/instruments.csv) in project files. Use the `slots` array in [engine.json](registry/engine.json) to find the preset at runtime. For example, erhu has ID `33` and occupies slot `1` in the current bank, counting from zero.

Run `python3 tools/export.py build/overlay` to copy the source, registry, generators and licenses into a new directory. After importing the files, run `python3 tools/check.py PATH_TO_HOST_SRC` to compare the host’s copy with this checkout.

## License and credits

SiZhu’s original code and registry are licensed under [AGPL-3.0-only](LICENSE).

- The [Felucca Engines interface, DSP helpers and table generator](tests/host/) by Leo Kuroshita of Hügelton Instruments are [MIT-licensed](LICENSES/MIT-Felucca-Engines.txt).
- The LCD glyphs come from Noto Sans SC under the [SIL Open Font License 1.1](LICENSES/OFL-NotoSansSC.txt).
- [CCMusic CTIS](https://huggingface.co/datasets/ccmusic-database/CTIS) served as an acoustic reference for tuning the instrument models. The dataset is separately licensed under CC BY-NC-ND 4.0. No recordings or CTIS catalog are bundled with the engine.

## 简体中文

丝竹是一款面向低功耗 32 位处理器的中国民族乐器实时合成引擎，能合成古筝、竹笛、锣、呼麦等 54 种音色。

引擎用 C 语言编写，采用定点运算，无需硬件浮点单元或采样库。[M-VAVE FM-1 丝竹固件](https://github.com/du-song/fm1-sizhu)和浏览器里的丝竹编曲室都使用这套引擎。

**[在编曲室听三种乐器演奏同一句旋律][demo-zh]** · [试听全部 54 种音色](https://sizhu.rollingcode.org/zh-hans/instruments/)

在编曲室点「试听」，依次听古筝、二胡和竹笛。选中二胡轨，在技法设置中选择「整轨默认值」，调高 **K3（弓压）** 再听一遍，留意弓毛与琴弦摩擦的声音。无需连接 FM-1。

### 演奏技法

四个旋钮的作用随乐器而变。用古筝按住一个音，把 K1 调到约 70%，就能听到连续的摇指。换成二胡，K1 控制的就是颤弓。

| 乐器 | K1 | K2 | K3 | K4 |
| --- | --- | --- | --- | --- |
| 古筝 | 摇指 | 揉弦 | 刮奏 | 泛音 |
| 二胡 | 颤弓 | 揉弦 | 弓压 | 滑音 |
| 竹笛 | 吐音 | 气震音 | 花舌 | 笛型（梆笛到曲笛） |

[声音引擎](firmware/src/eng_sizhu.c)把合成波形、噪声和共振结合起来，模拟演奏时的细节。比如二胡换弓时，左手的滑音可以继续。古琴滑音时，音高的变化和手指擦过琴弦的声音取决于同一个滑指动作。

[演奏技法表](registry/play.csv)列出了全部 54 种音色的旋钮功能和试听提示。

### 构建与测试

安装 Python 3、Make 和兼容 GCC 的 C11 编译器后，运行 `make test`。测试会核对乐器注册表，并在两条轨道上逐个合成全部音色，检查是否出声、两轨输出电平是否一致，以及调节 K1 后电平是否变化。安装 NumPy 后，可运行 `make tables` 在临时目录重建波表，与仓库中的文件比对。

### 接入宿主

[最小 C 宿主](tests/render.c)演示如何加载预设、触发音符，并以 44.1 kHz 的采样率每次调用 `ENG_SIZHU.render` 合成 32 帧。宿主负责分配声部、编排音序、混音和音频输出。

引擎在播放过程中不动态分配内存。宿主为每条轨道预留 `ENG_SIZHU.mem` 字节的状态空间。在测试构建中，每个发声单元占 124 字节，8 复音共占 992 字节，另需考虑宿主状态、缓冲区、栈和共享查找表。移植时，可实测目标处理器在一个音频块的时间内（44.1 kHz 下约 0.73 毫秒）能同时合成多少个音。

保存工程时，使用 [instruments.csv](registry/instruments.csv) 中的永久 ID。运行时，通过 [engine.json](registry/engine.json) 的 `slots` 数组查找预设位置。例如，二胡的永久 ID 是 `33`，当前预设槽位是 `1`（从 0 开始计数）。

运行 `python3 tools/export.py build/overlay`，将源码、注册表、生成工具和许可文本导出到新目录。宿主导入后，运行 `python3 tools/check.py 宿主源码目录` 比对共享文件。

### 许可与致谢

丝竹原创代码和乐器注册表按 [AGPL-3.0-only](LICENSE) 授权。

- Hügelton Instruments 的 Leo Kuroshita 编写的 [Felucca Engines 接口、DSP 函数和查找表生成器](tests/host/)沿用 [MIT 许可](LICENSES/MIT-Felucca-Engines.txt)。
- LCD 字形来自 Noto Sans SC，遵循 [SIL OFL 1.1](LICENSES/OFL-NotoSansSC.txt)。
- 调校乐器模型时参考了 [CCMusic CTIS](https://huggingface.co/datasets/ccmusic-database/CTIS) 的声学特征。该数据集单独按 CC BY-NC-ND 4.0 授权。引擎不附带录音或 CTIS 目录。

[demo]: https://sizhu.rollingcode.org/studio/#score=name=THREE&bpm=80&div=1/8&t=2:D5,-,E5,A4,B4,-,-,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0&t=33:0,0,0,0,0,0,0,0,D5,-,E5,A4,B4,-,-,0,0,0,0,0,0,0,0,0&t=97:0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,D5,-,E5,A4,B4,-,-,0
[demo-zh]: https://sizhu.rollingcode.org/zh-hans/studio/#score=name=THREE&bpm=80&div=1/8&t=2:D5,-,E5,A4,B4,-,-,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0&t=33:0,0,0,0,0,0,0,0,D5,-,E5,A4,B4,-,-,0,0,0,0,0,0,0,0,0&t=97:0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,D5,-,E5,A4,B4,-,-,0
