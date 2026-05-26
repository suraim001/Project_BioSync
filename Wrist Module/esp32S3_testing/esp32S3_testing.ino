#include <Adafruit_NeoPixel.h>

#define RGB_PIN 48
#define NUMPIXELS 1

Adafruit_NeoPixel pixel(NUMPIXELS, RGB_PIN, NEO_GRB + NEO_KHZ800);

void setup() {
  pixel.begin();
}

void loop() {
  pixel.setPixelColor(0, pixel.Color(100, 255, 50));
  pixel.show();
  delay(1000);

  pixel.clear();
  pixel.show();
  delay(1000);
}