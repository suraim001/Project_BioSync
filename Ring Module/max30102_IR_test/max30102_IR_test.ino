#include <Wire.h>
#include "MAX30105.h"

MAX30105 particleSe/*  */nsor;

void setup()
{
  Serial.begin(115200);

  Wire.begin(21, 22);

  Serial.println("Initializing MAX30102...");

  if (!particleSensor.begin(Wire))
  {
    Serial.println("MAX30102 not found!");
    while (1);
  }

  particleSensor.setup();

  Serial.println("MAX30102 detected!");
}

void loop()
{
  long irValue = particleSensor.getIR();

  Serial.print("IR Value: ");
  Serial.println(irValue);

  delay(100);
}