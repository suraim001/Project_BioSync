#include <Wire.h>
#include "MAX30105.h"

MAX30105 particleSensor;

void setup()
{
  Serial.begin(115200);

  Wire.begin(21,22);

  if (!particleSensor.begin(Wire))
  {
    Serial.println("MAX30102 not found!");
    while (1);
  }

  particleSensor.setup();

  Serial.println("Ready");
}

void loop()
{
  long irValue = particleSensor.getIR();

  if (irValue > 50000)
  {
    Serial.println("Finger detected");
  }
  else
  {
    Serial.println("No finger");
  }

  delay(250);
}