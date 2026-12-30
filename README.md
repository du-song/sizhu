# SiZhu Engine · 丝竹声音引擎

为 FM-1 合成 54 个丝竹音色。每个声部可独立控制音色、力度和演奏技法。演奏界面、编曲、混音与设备驱动由宿主提供。

## 验证

安装 Python 3、Make 和 C11 编译器，运行 `make test`。测试用两个声部逐个合成全部音色，检查非静音、声部一致性和技法响应。安装 NumPy 后可用 `make tables` 重建并比对波表。

## 接入

[最小宿主](tests/render.c) 演示 Felucca 的 `ENG_SIZHU` 接口。采样率为 44.1 kHz，每块 32 帧。保存音色时用 [registry](registry/engine.json) 中的稳定 ID，运行时再映射到预设槽位。

```sh
# 对照宿主已固定的引擎副本
python3 tools/check.py ../fm1-sizhu/src ../fm1-liushang/upstream/src

# 导出到新目录，供宿主审查和更新
python3 tools/export.py build/overlay
```

流觞先运行 `make prepare` 解开离线源码。更新时在宿主中记录采用的引擎提交，核对差异并重跑宿主测试。固件构建无需联网。

## 许可

基线为 [fm1-sizhu bccd19e](https://github.com/du-song/fm1-sizhu/commit/bccd19ed2dda517adee1818afbab6907506a03724c6a491e71ef0b1d40ea476e)。声音引擎和标记的工具沿用 [GPL-3.0-only](LICENSES/GPL-3.0-only.txt)，其余原创部分按 [AGPL-3.0-only](LICENSE) 授权。测试宿主使用 Hügelton Instruments 的 [Felucca Engines](LICENSES/MIT-Felucca-Engines.txt) 接口及 DSP，LCD 字形遵循 [SIL OFL 1.1](LICENSES/OFL-NotoSansSC.txt)。
