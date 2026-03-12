#include <Arduino.h>
#include "CapOneButton.h"

#define touch_pin 13
#define touch_threshold 30000

CapOneButton button1(touch_pin, touch_threshold);

void click1() { Serial.println("Button 1 click."); }
void doubleclick1() { Serial.println("Button 1 doubleclick."); }
void longPressStart1() { Serial.println("Button 1 longPress start"); }
void longPress1() { Serial.println("Button 1 longPress..."); }
void longPressStop1() { Serial.println("Button 1 longPress stop"); }

void setup()
{

  Serial.begin(115200);
  Serial.println("Starting CapOneButton...");

  button1.attachClick(click1);
  button1.attachDoubleClick(doubleclick1);
  button1.attachLongPressStart(longPressStart1);
  button1.attachLongPressStop(longPressStop1);
  button1.attachDuringLongPress(longPress1);

} // setup

void loop()
{

  button1.tick();
  delay(10);
}
