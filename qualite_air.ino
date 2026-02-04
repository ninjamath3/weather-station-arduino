
 int valeur_capteur = 0;
 float tension = 0;

void setup() {
  Serial.begin(9600);

}

void loop() {
  qualité_air = analogRead(A0);
  Serial.println(qualité_air);
  delay(1000);
}
