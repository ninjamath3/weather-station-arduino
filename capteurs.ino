#include <HP20x_dev.h>
#include <Adafruit_VEML7700.h>
#include <Wire.h>
#include <DHT.h>

#define DHTPIN 2
#define DHTTYPE DHT22

DHT dht(DHTPIN, DHTTYPE);
float t =0;
float h=0;

Adafruit_VEML7700 veml = Adafruit_VEML7700();
float lux = 0;

HP20x_dev HP206C = HP20x_dev();
float pression = 0;

int  QualiteAir = 0;
 float tension = 0;


void setup() {
  Serial.begin(9600);
  dht.begin();
  veml.begin();
  HP206C.begin();
}

void loop() {

if (Serial.available()>0) {
  char input = Serial.read();

  if (input=='T'){
    t=dht.readTemperature();
      Serial.print("Temperature: ");
      Serial.print(t);
      Serial.println("C");
  }

  else if (input=='H'){
    h=dht.readHumidity();
    Serial.print("  ");
    Serial.print("Humidité: ");
    Serial.println(h);
    Serial.print("%");
  }

  else if (input=='L'){
    lux=veml.readLux();
    Serial.print("luminosité :");
    Serial.print(lux);
    Serial.println("lux");
  }

  else if (input=='P'){
    pression=HP206C.ReadPressure();
    Serial.print("pression: ");
    Serial.print(pression);
    Serial.println("Pa");
  }

  else if (input=='Q'){
    QualiteAir = analogRead(A0);
    Serial.print("Qualité_air: ");
    Serial.println(QualiteAir);

  }
}
delay(1000);
}