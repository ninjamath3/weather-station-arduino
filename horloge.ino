#include <SPI.h>

volatile byte postscaler=0;
volatile byte postscaler2=0;
const byte LCD_CMD=0xF8;
const byte LCD_DATA=0xFA;  
int seconde=0;
int minute=0;
int heure=0;
bool blinkstate=false;
int var_etat=0;

void setup() {
  
  //Ecran
  Serial.begin(9600);
  SPI.begin();
  setupLCD();
  delay(5000);

  //Timer
  Serial.begin(9600);
  pinMode(2,INPUT_PULLUP); //INT0
  pinMode(3,INPUT_PULLUP); //INT
  attachInterrupt(digitalPinToInterrupt(2), interrupt0, FALLING);
  attachInterrupt(digitalPinToInterrupt(3), interrupt1, FALLING);
  noInterrupts();
  TCCR2A &= 0b11111100;
  TCCR2B &= 0b11101111;
  TCCR2B |= 0b00000111;
  TIMSK2 |= 0b00000001; 
  interrupts();
}

//Timer fonctions
ISR(TIMER2_OVF_vect) {
  TCNT2 = 131;
  if (postscaler<125) {
    postscaler++;
    }
  else {
    postscaler = 0;
    seconde+=1;
    if (seconde>=60){
      seconde=0;
      minute+=1;
      if (minute>=60){
        minute=0;
        heure+=1;
        if (heure>=24){
          heure=0;
          minute=0;
          seconde=0;
        }
      }
    }
  }
  if (postscaler2<125){
    postscaler2+=2;
  }
  else {
    postscaler2=0;
    blinkstate=!blinkstate;
    
  }
}


void interrupt0(){
  if (var_etat==1){
    seconde+=1;
    if (seconde>=60){
      seconde=0;
    }
  }
   if (var_etat==2){
    minute+=1;
    if (minute>=60){
      minute=0;
    }
  }
   if (var_etat==3){
    heure+=1;
    if (heure>=24){
      heure=0;
    }
  }
}


void interrupt1(){
  var_etat+=1;
  if (var_etat==4) var_etat=0;
  Serial.println(var_etat);

}

//Ecran fonctions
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

void afficheTime(int h,int m,int s,bool blinkstate){
  char time[9];
  switch(var_etat){
    case 1:
      if (!blinkstate) sprintf(time, "%02d:%02d:  ", h,m);
      else sprintf(time, "%02d:%02d:%02d", h, m,s);
      break;
    case 2:
      if (!blinkstate) sprintf(time, "%02d:  :%02d", h,s);
      else sprintf(time, "%02d:%02d:%02d", h, m,s);
      break;
    case 3:
      if (!blinkstate) sprintf(time, "  :%02d:%02d", m,s);
      else sprintf(time, "%02d:%02d:%02d", h, m,s);
      break;
    case 0: sprintf(time, "%02d:%02d:%02d", h, m,s);
      break;
  }
  
  writeString(time);
}


void loop() {
  setLCDposition(2,7);
  afficheTime(heure,minute,seconde,blinkstate);
}
