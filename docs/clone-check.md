# 新目录复现记录

- 时间：2026-12-03 11:12
- 目录：`D:\dsh-tmp\clone-check-20261203`（`git clone` 出来的全新目录，没有复制旧目录里任何未提交文件）
- 起点提交：`d93a126`（默认分支 `main`）

## 步骤与结果

1. `git clone https://github.com/Roger-1123-zyy/esp32c3-led-runner.git` → **成功**（第 3 次重试才连上，前两次连接被重置）；
2. 按 README「方式一 Arduino IDE」检查：本机没有安装 Arduino IDE，**无法执行**；
3. 按 README「方式二 arduino-cli」检查：本机没有 arduino-cli，尝试从 GitHub Release 下载，连续 4 次超时 / 连接重置，**失败**；
4. 按 README「方式三 PlatformIO」执行 `pio run -e esp32c3`（PlatformIO Core 6.2.0，espressif32 6.5.0，Arduino-ESP32 2.0.14）：
   - `Building .pio/build/esp32c3/firmware.bin`
   - `Successfully created esp32c3 image.`
   - `[SUCCESS] Took 6.40 seconds`
   - **成功**；
5. 烧录与串口验证：本机没有 ESP32-C3 实物，**未执行**，留给组员按 README 第 7 节补测。

## 发现的问题与修复

- **问题**：第一次克隆时 README 只写了 Arduino IDE 与 arduino-cli 两种编译方式。在没有 IDE、又下载不了 arduino-cli 的机器上，README 的编译步骤跑不通——这是“换一台机器复现”才会暴露的遗漏。
- **修复**：在主分支补了 `platformio.ini`（`src_dir = firmware/led_runner`），README 增加「方式三 PlatformIO」，`.gitignore` 忽略 `.pio/`。修复提交：`d93a126`。
- **复验**：在同一个克隆目录 `git pull` 到 `d93a126` 后重新 `pio run -e esp32c3`，编译通过（上面的第 4 步）。

## 结论

按当前 README，可以从零克隆并编译出 `firmware.bin`；烧录与串口输出需要实物，尚未验证，未在本记录中虚构。
