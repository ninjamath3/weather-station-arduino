#include <Adafruit_VEML7700.h>


Adafruit_VEML7700 veml = Adafruit_VEML7700();
float lux = 0;

void setup() {
  Serial.begin(9600);

  veml.begin();

}

void loop() {
  lux=veml.readLux();
  Serial.println(lux);
  delay(1000);

}
