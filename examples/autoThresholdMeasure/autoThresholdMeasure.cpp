/**
 * 电容触摸阈值自动测量示例
 *
 * 按提示先「不触摸」再「触摸」各采集 10 次，自动计算建议阈值，
 * 并判断触摸时数值是变大还是变小（即是否需要 activeLow）。
 * 之后持续显示当前 raw 值与判定状态（按下/释放），便于验证。
 */

#include <Arduino.h>

#ifndef TOUCH_PIN
#define TOUCH_PIN 13
#endif

#define SAMPLE_COUNT 10
#define SAMPLE_INTERVAL_MS 80
#define COUNTDOWN_SEC 3
#define REPORT_INTERVAL_MS 200

static uint32_t suggestedThreshold = 0;
static bool activeLow = false; // 触摸时数值更小则为 true
static bool calibrationDone = false;

static uint32_t released[SAMPLE_COUNT];
static uint32_t pressed[SAMPLE_COUNT];
static uint32_t lastReport = 0;

static void collectSamples(uint32_t *buf)
{
  for (int i = 0; i < SAMPLE_COUNT; i++)
  {
    buf[i] = touchRead(TOUCH_PIN);
    if (i < SAMPLE_COUNT - 1)
      delay(SAMPLE_INTERVAL_MS);
  }
}

static uint32_t arrayMean(uint32_t *buf, int n)
{
  uint32_t sum = 0;
  for (int i = 0; i < n; i++)
    sum += buf[i];
  return sum / (uint32_t)n;
}

static uint32_t arrayMin(uint32_t *buf, int n)
{
  uint32_t m = buf[0];
  for (int i = 1; i < n; i++)
    if (buf[i] < m)
      m = buf[i];
  return m;
}

static uint32_t arrayMax(uint32_t *buf, int n)
{
  uint32_t m = buf[0];
  for (int i = 1; i < n; i++)
    if (buf[i] > m)
      m = buf[i];
  return m;
}

void setup()
{
  Serial.begin(115200);
  delay(800);

  Serial.println(F("========================================"));
  Serial.println(F("  CapOneButton 自动阈值测量"));
  Serial.println(F("========================================"));
  Serial.print(F("触摸引脚: GPIO"));
  Serial.println(TOUCH_PIN);
  Serial.println();

  // ---------- 阶段 1：采集「未触摸」----------
  Serial.println(F(">> 阶段 1：采集「未触摸」状态"));
  Serial.print(F("    请勿触摸引脚，"));
  Serial.print(COUNTDOWN_SEC);
  Serial.println(F(" 秒后开始采集 10 次..."));
  for (int t = COUNTDOWN_SEC; t >= 1; t--)
  {
    Serial.println(t);
    delay(1000);
  }
  Serial.println(F("    采集中..."));
  collectSamples(released);
  Serial.println(F("    未触摸采集完成。"));
  Serial.println();

  // ---------- 阶段 2：采集「触摸」----------
  Serial.println(F(">> 阶段 2：采集「触摸」状态"));
  Serial.print(F("    请触摸并保持，"));
  Serial.print(COUNTDOWN_SEC);
  Serial.println(F(" 秒后开始采集 10 次..."));
  for (int t = COUNTDOWN_SEC; t >= 1; t--)
  {
    Serial.println(t);
    delay(1000);
  }
  Serial.println(F("    采集中..."));
  collectSamples(pressed);
  Serial.println(F("    触摸采集完成。"));
  Serial.println();

  // ---------- 统计与建议 ----------
  uint32_t releasedMin = arrayMin(released, SAMPLE_COUNT);
  uint32_t releasedMax = arrayMax(released, SAMPLE_COUNT);
  uint32_t releasedMean = arrayMean(released, SAMPLE_COUNT);
  uint32_t pressedMin = arrayMin(pressed, SAMPLE_COUNT);
  uint32_t pressedMax = arrayMax(pressed, SAMPLE_COUNT);
  uint32_t pressedMean = arrayMean(pressed, SAMPLE_COUNT);

  Serial.println(F("----------------------------------------"));
  Serial.println(F("  测量结果（10 次）"));
  Serial.println(F("----------------------------------------"));
  Serial.print(F("  未触摸: 平均 = "));
  Serial.print(releasedMean);
  Serial.print(F("  最小 = "));
  Serial.print(releasedMin);
  Serial.print(F("  最大 = "));
  Serial.println(releasedMax);
  Serial.print(F("  触摸:   平均 = "));
  Serial.print(pressedMean);
  Serial.print(F("  最小 = "));
  Serial.print(pressedMin);
  Serial.print(F("  最大 = "));
  Serial.println(pressedMax);
  Serial.println();

  // 触摸时数值更小 -> 需要 activeLow（库内 value > threshold = 按下，所以 value 小=按下 要 activeLow）
  activeLow = (pressedMean < releasedMean);
  suggestedThreshold = (releasedMean + pressedMean) / 2;
  // 若两者太接近，给一点余量
  if (releasedMean >= pressedMean && releasedMean - pressedMean < 5)
    suggestedThreshold = pressedMean + 2;
  else if (pressedMean > releasedMean && pressedMean - releasedMean < 5)
    suggestedThreshold = releasedMean + 2;

  Serial.println(F("  建议参数"));
  Serial.println(F("----------------------------------------"));
  Serial.print(F("  threshold = "));
  Serial.println(suggestedThreshold);
  Serial.print(F("  activeLow = "));
  Serial.println(activeLow ? F("true  （触摸时数值更小）") : F("false （触摸时数值更大）"));
  Serial.println();
  Serial.print(F("  CapOneButton button(GPIO"));
  Serial.print(TOUCH_PIN);
  Serial.print(F(", "));
  Serial.print(suggestedThreshold);
  Serial.print(F(", "));
  Serial.print(activeLow ? F("true") : F("false"));
  Serial.println(F(");"));
  Serial.println(F("----------------------------------------"));
  Serial.println(F("下方将持续显示当前值与状态，用于验证。"));
  Serial.println();

  calibrationDone = true;
}

void loop()
{
  if (!calibrationDone)
    return;

  uint32_t raw = touchRead(TOUCH_PIN);
  bool isPressed = activeLow ? (raw < suggestedThreshold) : (raw > suggestedThreshold);

  uint32_t now = millis();
  if (now - lastReport >= REPORT_INTERVAL_MS)
  {
    lastReport = now;
    Serial.print(F("当前: "));
    Serial.print(raw);
    Serial.print(F("  阈值: "));
    Serial.print(suggestedThreshold);
    Serial.print(F("  状态: "));
    Serial.println(isPressed ? F("按下") : F("释放"));
  }
  delay(10);
}
