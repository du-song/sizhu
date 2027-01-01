# Optional Chinese labels · 可选中文速查表

Include `sizhu_zh.h` from the engine’s `include/` directory. Compile each optional file once and link its object into the host. The default `make` and `src/sizhu.c` include neither table.

宿主引入 `include/sizhu_zh.h`，只链接需要的目标文件。默认运行 `make` 或直接编译 `src/sizhu.c` 都不会带入速查表和字形。

| Host / 宿主 | Source / 源码 | Build / 构建 | Link / 链接 |
| --- | --- | --- | --- |
| UTF-8 text / 自带字体 | `display/sizhu_zh.c` | `make zh` | `build/sizhu_zh.o` |
| Optional tiles / 另需点阵 | `display/sizhu_glyphs.c` | `make glyphs` | `build/sizhu_glyphs.o` |

For Core, add `BANK=core` to the build commands and link objects from `build/core/`. The lookup tables and glyphs follow the selected bank.

Core 版的构建命令需加 `BANK=core`，链接 `build/core/` 中的目标文件。标签和字形会随音色集一起裁剪。

```c
#include <stdio.h>
#include "sizhu_zh.h"

int main(void)
{
    const char *name = sizhu_zh_name(33);
    const char *label = sizhu_zh_technique(33, 3);
    if (!name || !label) return 1;
    printf("%s K3 %s\n", name, label);  /* 二胡 K3 弓压 */
    return 0;
}
```

Use a permanent instrument ID and a knob number from 1 to 4. Variants have their own names and inherit their parent’s controls. The pointers refer to static UTF-8 strings. Unknown IDs, reserved IDs and invalid knobs return NULL.

用永久乐器 ID 和 1 至 4 的旋钮编号查询。变体使用自己的名称，沿用基础音色的技法。返回值为静态 UTF-8 字符串，未知编号、保留编号和无效旋钮返回空指针。

## Bitmap hosts · 点阵屏

The full checkout and `python3 tools/export.py --glyphs build/display` include the optional tiles. Keep `LICENSES/OFL-NotoSansSC.txt` when distributing these Noto Sans SC glyphs. Decode UTF-8 before looking up each code point. A missing tile returns a null pointer. Each pixel occupies two bits, from 0 (clear) to 3 (solid), with no padding between rows.

完整仓库和带 `--glyphs` 导出的源码包提供可选点阵。分发 Noto Sans SC 点阵时保留 `LICENSES/OFL-NotoSansSC.txt`。将 UTF-8 解码为 Unicode 码点后逐字查询，缺字时返回空指针。像素从左到右、从上到下连续排列，行末没有填充。0 表示透明，3 表示最深。

```c
#include "sizhu_zh.h"

/* One decoded Unicode code point. Coordinates range from 0 to 13. */
unsigned coverage(uint32_t codepoint, unsigned x, unsigned y)
{
    const uint8_t *tile = sizhu_zh_glyph(codepoint);
    if (!tile || x >= SIZHU_ZH_TILE_SIZE || y >= SIZHU_ZH_TILE_SIZE) return 0;
    unsigned i = y * SIZHU_ZH_TILE_SIZE + x;
    return (tile[i / 4] >> (6 - 2 * (i % 4))) & 3;
}
```

## Regeneration · 重新生成

Edit `registry/instruments.csv` and `registry/play.csv`, then run `python3 tools/sizhu_index.py`. If the character set changes, regenerate the tiles in the full checkout with `python3 tools/gen_glyphs.py FONT`. Replace `FONT` with the path to [NotoSansSC[wght].ttf](https://github.com/google/fonts/tree/main/ofl/notosanssc). The generator checks the font digest and requires Pillow and fontTools. Run `python3 tools/check.py --font FONT` to verify both sets of glyphs and the wavetables (requires NumPy). Run `make test` to check all playable IDs and any included bitmaps.

名称和技法只在上述注册表中维护。运行 `python3 tools/sizhu_index.py` 更新速查表。增减汉字时，把 `FONT` 换成字体文件路径，用 Pillow 和 fontTools 重建字形。完整校验还会重建波表，需要 NumPy。正常构建无需字体文件和 Python 图像库。
