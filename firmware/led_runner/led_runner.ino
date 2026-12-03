// 六路 LED 流水灯：上电即运行，6 秒一圈，每颗灯点亮 1 秒。
// 开发板：ESP32C3 Dev Module    板卡支持包：esp32 by Espressif 3.x
// 接线见 docs/wiring.md

#include <Arduino.h>

namespace {

// 六颗 LED 依次接在这几个引脚上，每颗串联 220Ω 电阻到 GND。
constexpr uint8_t LED_PINS[] = {3, 4, 5, 6, 7, 10};
constexpr uint8_t LED_COUNT = sizeof(LED_PINS) / sizeof(LED_PINS[0]);

constexpr uint32_t CYCLE_MS = 6000;                     // 一圈 6 秒
constexpr uint32_t STEP_MS = CYCLE_MS / LED_COUNT;     // 每颗灯 1 秒

uint8_t activeLed = 0;      // 当前点亮的灯序号
uint32_t lastStepMs = 0;    // 上一次换灯的 millis 时间

// 只点亮第 index 颗，其余熄灭。
void showOnly(uint8_t index) {
  for (uint8_t i = 0; i < LED_COUNT; ++i) {
    digitalWrite(LED_PINS[i], (i == index) ? HIGH : LOW);
  }
}

}  // namespace

void setup() {
  for (uint8_t i = 0; i < LED_COUNT; ++i) {
    pinMode(LED_PINS[i], OUTPUT);
    digitalWrite(LED_PINS[i], LOW);
  }

  showOnly(activeLed);
  lastStepMs = millis();
}

void loop() {
  // 用 millis() 判断节拍，不用 delay()，保证周期稳定、以后好加按键。
  if (millis() - lastStepMs >= STEP_MS) {
    lastStepMs += STEP_MS;                    // 累加而不是取当前值，减少累积误差
    activeLed = static_cast<uint8_t>((activeLed + 1) % LED_COUNT);
    showOnly(activeLed);
  }
}
