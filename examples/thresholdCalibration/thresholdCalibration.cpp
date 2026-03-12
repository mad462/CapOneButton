/**
 * 电容触摸阈值校准示例
 *
 * 用于观察 touchRead() 原始数值，便于为 CapOneButton 选择合适的 threshold。
 * 打开串口监视器（115200），分别观察「未触摸」和「触摸」时的数值，
 * 阈值应取在两者之间。库内以 value > threshold 视为按下（activeLow=false 时），
 * 若你发现触摸时数值反而变小，可在构造时使用 activeLow=true。
 */

#include <Arduino.h>

#ifndef TOUCH_PIN
#define TOUCH_PIN 13 // 使用 ESP32 电容触摸引脚，可改为你的引脚
#endif

#define PRINT_INTERVAL_MS 200 // 每 200ms 打印一次

uint32_t lastPrint = 0;
uint32_t minVal = UINT32_MAX;
uint32_t maxVal = 0;

void setup()
{
  Serial.begin(115200);
  delay(500);
  Serial.println(F("========================================"));
  Serial.println(F("  CapOneButton 电容阈值校准"));
  Serial.println(F("========================================"));
  Serial.print(F("触摸引脚: GPIO"));
  Serial.println(TOUCH_PIN);
  Serial.println(F("请先不要触摸，观察「未触摸」时的数值；"));
  Serial.println(F("再用手触摸引脚/焊盘，观察「触摸」时的数值。"));
  Serial.println(F("阈值建议取两者之间，使触摸/未触摸能明显区分。"));
  Serial.println(F("库内: value > threshold 视为按下 (activeLow=false)。"));
  Serial.println(F("----------------------------------------"));
}

void loop()
{
  uint32_t raw = touchRead(TOUCH_PIN);
  uint32_t now = millis();

  if (raw < minVal)
    minVal = raw;
  if (raw > maxVal)
    maxVal = raw;

  if (now - lastPrint >= PRINT_INTERVAL_MS)
  {
    lastPrint = now;
    Serial.print(F("当前: "));
    Serial.print(raw);
    Serial.print(F("  最小: "));
    Serial.print(minVal == UINT32_MAX ? (uint32_t)0 : minVal);
    Serial.print(F("  最大: "));
    Serial.println(maxVal);
  }

  delay(10);
}
