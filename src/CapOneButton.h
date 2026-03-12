#pragma once
#include <Arduino.h>
#include <OneButton.h>

#define debounceMs 50 // 去抖时间 (ms)
#define clickMs 150   // 单击时间 (ms)
#define pressMs 300   // 长按时间 (ms)

class CapOneButton : public OneButton
{

private:
    int _pin;            // hardware pin number.
    uint32_t _threshold; // 触发阈值
public:
    CapOneButton(int pin, uint32_t threshold, const boolean activeLow = false) : OneButton(pin), _pin(pin), _threshold(threshold)
    {

        setDebounceMs(debounceMs);
        setClickMs(clickMs);
        setPressMs(pressMs);
    }

    // 重载父类触发函数
    void tick(void)
    {
        if (_pin >= 0)
            OneButton::tick(touchRead(_pin) > _threshold ? true : false);
    }
};
