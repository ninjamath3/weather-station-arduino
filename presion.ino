#include <HP20x_dev.h>


HP20x_dev HP206C = HP20x_dev();
float pression = 0;

void setup() {
  Serial.begin(9600);
  HP206C.begin();


}

void loop() {
  pression=HP206C.ReadPressure();
  Serial.println(pression);
  delay(1000);
}
