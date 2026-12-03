// 六路 LED 流水灯 + 按键调速
// 开发板：ESP32C3 Dev Module    板卡支持包：esp32 by Espressif 3.x
// 接线见 docs/wiring.md

#include <Arduino.h>

namespace {

// 六颗 LED 依次接在这几个引脚上，每颗串联 220Ω 电阻到 GND。
constexpr uint8_t LED_PINS[] = {3, 4, 5, 6, 7, 10};
constexpr uint8_t LED_COUNT = sizeof(LED_PINS) / sizeof(LED_PINS[0]);

// 按键接在 GPIO2 与 GND 之间，使用内部上拉，按下为低电平。
constexpr uint8_t KEY_SPEED_PIN = 2;
constexpr uint32_t DEBOUNCE_MS = 30;

// 三档周期，按一下切到下一档，循环。
constexpr uint32_t CYCLE_MS[] = {6000, 3000, 1500};
constexpr uint8_t SPEED_COUNT = sizeof(CYCLE_MS) / sizeof(CYCLE_MS[0]);

uint8_t speedIndex = 0;       // 当前档位 0..SPEED_COUNT-1
uint8_t activeLed = 0;        // 当前点亮的灯
uint32_t lastStepMs = 0;      // 上一次换灯的时间

bool keyStable = false;       // 消抖后的按键状态，true = 按下
bool keyLastRead = false;     // 上一次原始读数
uint32_t keyChangedMs = 0;    // 原始读数最后一次变化的时间
uint32_t keyPresses = 0;      // 累计有效按键次数

// 当前档位下每颗灯亮多久。
uint32_t stepIntervalMs() {
  return CYCLE_MS[speedIndex] / LED_COUNT;
}

// 只点亮第 index 颗，其余熄灭。
void showOnly(uint8_t index) {
  for (uint8_t i = 0; i < LED_COUNT; ++i) {
    digitalWrite(LED_PINS[i], (i == index) ? HIGH : LOW);
  }
}

// 切到下一档：清空当前节拍，让新一轮从这颗灯开始计时。
void nextSpeed() {
  ++keyPresses;
  speedIndex = static_cast<uint8_t>((speedIndex + 1) % SPEED_COUNT);
  lastStepMs = millis();
  Serial.printf("[KEY ] speed=%u cycle=%lums presses=%lu\n",
                static_cast<unsigned>(speedIndex + 1),
                static_cast<unsigned long>(CYCLE_MS[speedIndex]),
                static_cast<unsigned long>(keyPresses));
}

// 非阻塞消抖：只在“按下”的瞬间触发一次，长按不会连续切档。
void pollKey(uint32_t now) {
  const bool raw = (digitalRead(KEY_SPEED_PIN) == LOW);  // 按下为低

  if (raw != keyLastRead) {          // 电平变了，重新计时
    keyLastRead = raw;
    keyChangedMs = now;
    return;
  }
  if (now - keyChangedMs < DEBOUNCE_MS) return;  // 还在抖动窗口内
  if (keyStable == raw) return;                  // 状态没变，不重复触发

  keyStable = raw;
  if (keyStable) nextSpeed();
}

}  // namespace

void setup() {
  Serial.begin(115200);

  for (uint8_t i = 0; i < LED_COUNT; ++i) {
    pinMode(LED_PINS[i], OUTPUT);
    digitalWrite(LED_PINS[i], LOW);
  }
  pinMode(KEY_SPEED_PIN, INPUT_PULLUP);

  showOnly(activeLed);
  lastStepMs = millis();

  Serial.printf("[INFO] boot: leds=%u cycle=%lums speed=1\n",
                static_cast<unsigned>(LED_COUNT),
                static_cast<unsigned long>(CYCLE_MS[speedIndex]));
}

void loop() {
  const uint32_t now = millis();
  pollKey(now);

  // 用 millis() 判断节拍，不用 delay()，按键处理不会拖慢流水。
  const uint32_t interval = stepIntervalMs();
  if (now - lastStepMs >= interval) {
    lastStepMs += interval;                    // 累加而不是取当前值，减少累积误差
    activeLed = static_cast<uint8_t>((activeLed + 1) % LED_COUNT);
    showOnly(activeLed);
  }
}
