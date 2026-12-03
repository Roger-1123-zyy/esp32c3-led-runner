# 测试与编译记录

记录每一次改动是怎么验证的，只写实际跑过的结果，没跑的就写“未验证”。

## v0.1.0 · 六路流水灯

| 日期 | 提交 | 检查项 | 方法 | 结果 |
| --- | --- | --- | --- | --- |
| 2026-12-03 | 4775c30 | 引脚冲突 | 对照 docs/wiring.md 与芯片引脚，确认 GPIO3/4/5/6/7/10 均非启动引脚、非 Flash 引脚 | 通过 |
| 2026-12-03 | 4775c30 | 时序计算 | `STEP_MS = 6000 / 6 = 1000`，一圈 6 s | 通过 |
| 2026-12-03 | 4775c30 | LED 互斥 | 走查 `showOnly()`：同一时刻只有 `i == index` 输出高电平 | 通过 |
| 2026-12-03 | a151608 | 编译 | PlatformIO 6.2.0 + espressif32 6.5.0 + Arduino-ESP32 2.0.14，`pio run -e esp32c3` | 通过，ELF/BIN 均生成 |

## v0.2.0 · 按键调速与串口日志

| 日期 | 提交 | 检查项 | 方法 | 结果 |
| --- | --- | --- | --- | --- |
| 2026-12-03 | 263e823 | 编译 | 同上工具链，`pio run -e esp32c3` | 通过：`[SUCCESS]`，RAM 13972 B（4.3%），Flash 256526 B（19.6%） |
| 2026-12-03 | 263e823 | 三档循环 | 走查 `speedIndex = (speedIndex + 1) % SPEED_COUNT`，档位序列 0→1→2→0 | 通过 |
| 2026-12-03 | 263e823 | 每次按键只触发一次 | 走查 `pollKey()`：原始电平变化先重置计时，仅当电平稳定 30 ms 且由高变低时才调用 `nextSpeed()` | 通过 |
| 2026-12-03 | 263e823 | 切换时不断灯 | 走查 `showOnly()` 在每次换档后仍全量刷新六路；`nextSpeed()` 只重置节拍不清引脚 | 通过 |
| 2026-12-03 | 263e823 | 档位时序 | 6 s/6=1000 ms、3 s/6=500 ms、1.5 s/6=250 ms，`stepIntervalMs()` 取当前档位计算 | 通过 |
| 待实机 | — | 烧录与串口 | 需接 ESP32-C3 实物：按 README 烧录，串口 115200 观察 `[KEY ]` 行 | 未验证（本机无硬件） |

### 本机编译命令

仓库按 Arduino IDE / arduino-cli 组织；本机校验时把 `firmware/led_runner` 作为 PlatformIO 的 `src_dir`：

```ini
[platformio]
src_dir = firmware/led_runner

[env:esp32c3]
platform = espressif32
board = esp32-c3-devkitm-1
framework = arduino
```

```powershell
pio run -e esp32c3
```

实机烧录后请把串口输出的前三行和烧录结果补到上表“待实机”一行。
