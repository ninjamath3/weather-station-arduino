#include <Wire.h>
#include <DHT.h>


#define DHTPIN 2
#define DHTTYPE DHT22

DHT dht(DHTPIN, DHTTYPE);

float t =0;
float h=0;

void setup() {
  Serial.begin(9600);
  dht.begin();

}

void loop() {
  h=dht.readHumidity();
  t=dht.readTemperature();

  Serial.print(t);
  Serial.print("  ");
  Serial.println(h);
  delay(1000);

}
