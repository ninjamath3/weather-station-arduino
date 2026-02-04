#include <SPI.h>

const byte LCD_CMD=0xF8;
const byte LCD_DATA=0xFA;  

void setup() {
  // put your setup code here, to run once:
  Serial.begin(9600);
  SPI.begin();
  setupLCD();
  setLCDposition(2,5);
  writeString("May the force");
  setLCDposition(3,7);
  writeString("be with you...");
  delay(5000);
}

byte inverse(byte cmd) {
  byte a= cmd & 0b00001000;
  a=a>>3;
  byte b= cmd & 0b00000100;
  b=b>>1;
  byte c= cmd & 0b00000010;
  c=c<<1;
  byte d= cmd & 0b00000001;
  d=d<<3;
  return(a|b|c|d);
}

void sendLCDCommand(byte cmd){
  SPI.transfer(LCD_CMD);
  byte b=cmd & 0b00001111;
  b=inverse(b);
  b=b<<4;
  SPI.transfer(b);

  byte a= cmd & 0b11110000;
  a=a>>4;
  a=inverse(a);
  a=a<<4;
  SPI.transfer(a);
}

void sendLCDData(byte data){
SPI.transfer(LCD_DATA);
byte b=data & 0b00001111;
b=inverse(b);
b=b<<4;
SPI.transfer(b);

byte a= data & 0b11110000;
a=a>>4;
a=inverse(a);
a=a<<4;
SPI.transfer(a);
}

void setupLCD(){
  delay(40);
  //eteins l'écran
  sendLCDCommand(0x08);
  //entrer en mode regsiter RE=1
  sendLCDCommand(0b00100010);
  //nbre de caractères par lignes NW=1
  sendLCDCommand(0b00001001);
  //BDC à 1 et BDS à 0
  sendLCDCommand(0b00000110);
  //nbre de lignes à afficher et sortie
  sendLCDCommand(0b00111000);
  //allumage de l'écran
  sendLCDCommand(0x0C);
  sendLCDCommand(0b00000001);
  //delay

}


void setLCDposition(byte line, byte column) {
  byte adress;
  switch(line) {
    case 1: adress=0x00;
      break;
    case 2: adress=0x20; 
      break;
    case 3: adress=0x40;
      break;
    case 4: adress=0x60;
      break;
}
adress+=(column-1);
sendLCDCommand(adress| 0b10000000);
}

void writeString (const char *str) {
  while (*str) { 
    sendLCDData(*str++);
  }
}

void loop() {
}
