// UKMARSbot V1.1 + Basic C. Passive bench check, no drive commands.
#include <Arduino.h>
#include <util/atomic.h>
volatile long counts[2]={0,0};
volatile byte previous[2];
byte readAB(byte i) {
  byte b=digitalRead(4+i);
  return ((digitalRead(2+i)^b)<<1)|b; // CLK is hardware XOR
}
void tick(byte i) {
  byte old=previous[i], now=readAB(i);
  counts[i]+=((old>>1)^(now&1))-((now>>1)^(old&1));
  previous[i]=now;
}
void leftTick(){tick(0);}
void rightTick(){tick(1);}
void setup(){
  for(byte pin=7;pin<=12;pin++){digitalWrite(pin,LOW);pinMode(pin,OUTPUT);}
  for(byte pin=2;pin<=5;pin++)pinMode(pin,INPUT);
  previous[0]=readAB(0);previous[1]=readAB(1);
  attachInterrupt(digitalPinToInterrupt(2),leftTick,CHANGE);
  attachInterrupt(digitalPinToInterrupt(3),rightTick,CHANGE);
  Serial.begin(115200);
  Serial.println(F("rawL,rawR,IR_R,IR_F,IR_L,DIP,batt_adc"));
}
void loop(){
  if(Serial.read()=='z'){ATOMIC_BLOCK(ATOMIC_RESTORESTATE){counts[0]=counts[1]=0;}}
  long l,r;
  ATOMIC_BLOCK(ATOMIC_RESTORESTATE){l=counts[0];r=counts[1];}
  Serial.print(l);Serial.print(',');Serial.print(r);
  for(byte i=0;i<3;i++){
    analogRead(i);
    int dark=analogRead(i);
    digitalWrite(12,HIGH);delayMicroseconds(40);
    int lit=analogRead(i);digitalWrite(12,LOW);
    Serial.print(',');Serial.print(lit-dark);delay(2);
  }
  Serial.print(',');Serial.print(analogRead(A6));Serial.print(',');Serial.println(analogRead(A7));
  delay(110);
}
