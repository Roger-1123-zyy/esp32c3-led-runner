# ESP32-C3 六路 LED 流水灯

基于 ESP32-C3 的六路 LED 流水灯：上电自动运行，6 秒一圈，每颗灯点亮 1 秒；后续版本加入按键调速与串口日志。

- 仓库地址：https://github.com/Roger-1123-zyy/esp32c3-led-runner
- 方向：硬件（电控 / 嵌入式）
- 主控：ESP32-C3（ESP32C3 Dev Module，4 MB Flash）

## 1. 项目目标

用一块 ESP32-C3、六颗 LED 和两个 6×6×5 轻触按键，做一台“接手即跑”的流水灯：

- 上电后不需要任何操作，自动开始流水；
- 亮灯顺序固定、周期稳定，不因串口打印或按键处理产生肉眼可见的抖动；
- 代码结构清晰，后续可以只改一处就调整速度档位。

## 2. 功能范围

| 版本 | 功能 |
| --- | --- |
| v0.1.0（默认分支） | 六路流水，6 s 一圈，每颗灯亮 1 s |
| v0.2.0（本次） | 按键调速：6 s → 3 s → 1.5 s → 6 s 循环，串口打印当前档位与按键次数 |

## 3. 目录结构

```
esp32c3-led-runner/
├─ README.md              # 本文件：目标、环境、编译与烧录步骤
├─ .gitignore             # 忽略构建产物和本地配置
├─ firmware/
│  └─ led_runner/
│     └─ led_runner.ino   # Arduino 草图（文件夹名必须与 .ino 同名）
├─ docs/
│  ├─ requirements.md     # 需求与验收条件
│  ├─ wiring.md           # 接线表与注意事项
│  ├─ git-basics.md       # Git 基础说明（约 150 字）
│  └─ test-log.md         # 编译与运行记录
└─ assets/                # 接线照片、运行视频等素材
```

## 4. 硬件与接线

物料：ESP32-C3 开发板 ×1、面包板 ×1、LED ×6、220 Ω 电阻 ×6、6×6×5 轻触按键 ×2、杜邦线若干。

接线细节、引脚分配和上电注意事项见 [docs/wiring.md](docs/wiring.md)。

## 5. 环境版本

| 项 | 版本 / 取值 |
| --- | --- |
| 开发板 | ESP32C3 Dev Module（4 MB Flash） |
| Arduino IDE | 2.3.x（本文按 2.3.4 验证） |
| 命令行工具 | arduino-cli 1.x |
| 板卡支持包 | esp32 by Espressif（2.0.14 已编译验证，3.x 兼容） |
| 串口监视器 | 115200 bps |

## 6. 安装与编译

### 方式一：Arduino IDE

1. 安装 Arduino IDE 2.3.x；
2. 打开“文件 → 首选项”，在“附加开发板管理器网址”中加入：
   `https://espressif.github.io/arduino-esp32/package_esp32_index.json`
3. 打开“工具 → 开发板 → 开发板管理器”，搜索 `esp32`，安装 **esp32 by Espressif Systems**；
4. 打开 `firmware/led_runner/led_runner.ino`；
5. 开发板选择 **ESP32C3 Dev Module**，端口选择实际串口。

### 方式二：arduino-cli

```powershell
arduino-cli core update-index
arduino-cli core install esp32:esp32
arduino-cli compile --fqbn esp32:esp32:esp32c3 firmware/led_runner
```

### 方式三：PlatformIO（可选，适合没有装 IDE 的机器）

仓库根目录已带 `platformio.ini`，装好 PlatformIO Core 后一条命令即可编译：

```powershell
pio run -e esp32c3              # 编译
pio run -e esp32c3 -t upload    # 烧录（需接板子）
```

首次运行会自动下载 espressif32 平台与工具链，构建目录 `.pio/` 已加入 `.gitignore`。

## 7. 烧录与运行

1. 用 USB-C 线连接开发板与电脑，确认设备管理器中出现串口；
2. Arduino IDE 中点击“上传”（arduino-cli 用 `arduino-cli upload -p COMx --fqbn esp32:esp32:esp32c3 firmware/led_runner`）；
3. 若提示连接失败：按住 **BOOT** 键，点一下 **RST**，松开 BOOT，再重新上传；
4. 烧录完成后板子自动复位，六颗 LED 依次点亮，6 秒完成一轮；
5. 打开串口监视器（115200 bps）可看到启动日志。

> **串口没有输出时**：Arduino IDE 中把开发板设置里的 **USB CDC On Boot** 改为 **Enabled** 再重新上传；arduino-cli 上传时加
> `--board-options CDCOnBoot=cdc`。默认设置下 `Serial` 走的是 GPIO20 / GPIO21 的 UART0，不会从 USB-C 口输出。

### 串口日志示例

```
[INFO] boot: leds=6 cycle=6000ms speed=1
[KEY ] speed=2 cycle=3000ms presses=1
[KEY ] speed=3 cycle=1500ms presses=2
[KEY ] speed=1 cycle=6000ms presses=3
```

按一次键切换一档，`presses` 随有效按键累加；按住不放只算一次。

## 8. Git 与 GitHub

- **Git**：安装在本地、负责记录文件每一次变化的版本控制工具，离线可用；
- **GitHub**：托管 Git 仓库的在线平台，用来备份代码、协作与评阅；
- **工作区**：当前正在编辑的文件，改动最先出现在这里；
- **提交（commit）**：把选中的改动连同说明固化进本地历史，形成可回退的节点；
- **远程仓库**：GitHub 上的仓库副本，`push` 上传、`pull` 下载，用于备份和协作。

日常流程：改文件 → `git add` 暂存 → `git commit` 记录 → `git push` 同步。更完整的说明见 [docs/git-basics.md](docs/git-basics.md)。

## 9. 已知限制

- 第二个按键（KEY2）尚未启用，留给 v0.3.0 做暂停 / 复位；
- 只支持固定六路，路数写死在 `LED_PINS` 数组里，改路数需重新编译；
- 未包含外壳与电源管理，长时间运行建议用 5 V 稳压电源供电。
