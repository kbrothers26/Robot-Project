

#define leftDistanceSensor D8
#define rightDistanceSensor D4
#define Wheel1pin1 A0
#define Wheel1pin2 A1
#define Wheel2pin1 A3
#define Wheel2pin2 A2
//BRIDGE
#define edgeSensor D3
//DISTANCE
#include <Wire.h>
#include "Adafruit_VL6180X.h"
Adafruit_VL6180X vl = Adafruit_VL6180X();
//MAGNET
//const int mag = D6;
volatile int count = 0;
int reading = 0;
//BUTTON
const int button = D11;
const int button2 = D10;
bool latchbutt = false;
volatile bool button2pressed = false;
const int light = D9;

void setup() {

  //LINE FOLLOWING
  pinMode(Wheel1pin1, OUTPUT);
  pinMode(Wheel1pin2, OUTPUT);
  pinMode(Wheel2pin1, OUTPUT);
  pinMode(Wheel2pin2, OUTPUT);
  Serial.begin(9600); 
  attachInterrupt(digitalPinToInterrupt(D10), button2Act, FALLING);
  //DISTANCE
   while (!Serial) {
    delay(1);
  }
  
  Serial.println("Adafruit VL6180x test!");
  if (! vl.begin()) {
    Serial.println("Failed to find sensor");
    while (1);
  }
  Serial.println("Sensor found!");

  //BUTTON
  pinMode(button,INPUT_PULLUP);
 // pinMode(mag,INPUT);
  pinMode(light,OUTPUT);
  pinMode(button2, INPUT_PULLUP);
  
  
  }

void loop() {
  //BUTTON 2
  static unsigned long lastPressTime = 0;
  if(button2pressed){
    button2pressed = false;
    if(millis() - lastPressTime > 250){
      count++;
      lastPressTime = millis();
    }
  }

  //BUTTON
  int buttread = digitalRead(button);
  int buttread2 = digitalRead(button2);
   Serial.println(buttread);
   Serial.println(buttread2);
  if(buttread ==LOW)
  {
    latchbutt=true;
  }
  if(latchbutt==true)
  {
    digitalWrite(light,HIGH);
  }
  else
  {
    digitalWrite(light,LOW);
  }

  //MAGNET
  // reading = digitalRead(button2);
  // Serial.println(reading);
  
  // if(button2==LOW)
  // {
  //   count++;
  // }
  Serial.print("Count: ");
  Serial.println(count);
  delay(5);

  //LINE FOLLOWING
  int distanceValLeft = (analogRead(leftDistanceSensor));
  int distanceValRight = (analogRead(rightDistanceSensor));
 
  //BUTTON CONDITION
 if(latchbutt==true)
 {
  if(count==0)
  {
  if (distanceValLeft == 4095 && distanceValRight < 4095) 
  {
   Serial.println("LEFT");
   Serial.println(distanceValLeft);
   Serial.println(distanceValRight);
   analogWrite(Wheel1pin1, 70);
   analogWrite(Wheel1pin2, LOW);
   analogWrite(Wheel2pin1, LOW);
   analogWrite(Wheel2pin2, 105);
   delay(5);
  }
  else if (distanceValRight == 4095 && distanceValLeft < 4095)
  {
    Serial.println("RIGHT");
    Serial.println(distanceValLeft);
    Serial.println(distanceValRight);
    analogWrite(Wheel1pin1, LOW);
    analogWrite(Wheel1pin2, 95);
    analogWrite(Wheel2pin1, 80); 
    analogWrite(Wheel2pin2, LOW);
    delay(5);
  }
  else
  {
    Serial.println("STRAIGHT");
    Serial.println(distanceValLeft);
    Serial.println(distanceValRight);
    analogWrite(Wheel1pin1, LOW);
    analogWrite(Wheel1pin2, 95);
    analogWrite(Wheel2pin1, LOW);
    analogWrite(Wheel2pin2, 110);
    delay(5);
  }
  }

  //BRIDGE
  int edgeSensorVal = (analogRead(edgeSensor));
  if(count==1)
  {
  if(edgeSensorVal == 4095){
    Serial.println("TURN");
    Serial.println(edgeSensorVal);
    analogWrite(Wheel1pin1, LOW);
    analogWrite(Wheel1pin2, 120);
    analogWrite(Wheel2pin1, LOW);
    analogWrite(Wheel2pin2, 50);
    delay(5);
  }
  else{
    Serial.println("STRAIGHT");
    Serial.println(edgeSensorVal);
    analogWrite(Wheel1pin1, LOW);
    analogWrite(Wheel1pin2, 85);
    analogWrite(Wheel2pin1, LOW);
    analogWrite(Wheel2pin2, 140);
    delay(5);
  }
  }

  //DISTNACE
  float lux = vl.readLux(VL6180X_ALS_GAIN_5);
  uint8_t range = vl.readRange();
  uint8_t status = vl.readRangeStatus();

  if(count==2)
  {

  if (status == VL6180X_ERROR_NONE) {
    //Serial.print("Range: "); Serial.println(range);
  }

  if(range<=200)
  {
    //Serial.println("STRAIGHT");
    
    analogWrite(Wheel1pin1, LOW);
    analogWrite(Wheel1pin2, 140);
    analogWrite(Wheel2pin1, LOW);
    analogWrite(Wheel2pin2, 150);
    delay(1);
  }

  // Some error occurred, print it out!
  
  if  ((status >= VL6180X_ERROR_SYSERR_1) && (status <= VL6180X_ERROR_SYSERR_5)) {
    //Serial.println("System error");
  }
  else if (status == VL6180X_ERROR_ECEFAIL) {
    //Serial.println("ECE failure");
  }
  else if (status == VL6180X_ERROR_NOCONVERGE) {
    //Serial.println("No convergence");
    Serial.println("RIGHT");
      
    analogWrite(Wheel1pin1, LOW);
    analogWrite(Wheel1pin2, 165);
    analogWrite(Wheel2pin1, LOW);
    analogWrite(Wheel2pin2, 50);
    delay(5);
   

  }
  else if (status == VL6180X_ERROR_RANGEIGNORE) {
    //Serial.println("Ignoring range");
    analogWrite(Wheel1pin1,LOW);
    analogWrite(Wheel1pin2, LOW);
    analogWrite(Wheel2pin1, LOW);
    analogWrite(Wheel2pin2, LOW);
    delay(5);
  }
  else if (status == VL6180X_ERROR_SNR) {
    //Serial.println("Signal/Noise error");
    analogWrite(Wheel1pin1,LOW);
    analogWrite(Wheel1pin2, LOW);
    analogWrite(Wheel2pin1, LOW);
    analogWrite(Wheel2pin2, LOW);
    delay(5);
  }
  else if (status == VL6180X_ERROR_RAWUFLOW) {
    //Serial.println("Raw reading underflow");
    analogWrite(Wheel1pin1,LOW);
    analogWrite(Wheel1pin2, LOW);
    analogWrite(Wheel2pin1, LOW);
    analogWrite(Wheel2pin2, LOW);
    delay(5);
  }
  else if (status == VL6180X_ERROR_RAWOFLOW) {
    //Serial.println("Raw reading overflow");
    analogWrite(Wheel1pin1,LOW);
   // analogWrite(Wheel1pin1 reading underflow");
    analogWrite(Wheel1pin1,LOW);
    analogWrite(Wheel1pin2, LOW);
    analogWrite(Wheel2pin1, LOW);
    analogWrite(Wheel2pin2, LOW);
    delay(5);
  }
  else if (status == VL6180X_ERROR_RANGEOFLOW) {
    //Serial.println("Range reading overflow");
    analogWrite(Wheel1pin1,LOW);
    analogWrite(Wheel1pin2, LOW);
    analogWrite(Wheel2pin1, LOW);
    analogWrite(Wheel2pin2, LOW);
    delay(5);
  }
  }

  //DANCE
  if(count==3)
  {
   pinMode(Wheel1pin1, OUTPUT);
   pinMode(Wheel1pin2, OUTPUT);
   pinMode(Wheel2pin1, OUTPUT);
   pinMode(Wheel2pin2, OUTPUT);
   Serial.begin(9600);

   analogWrite(Wheel1pin1, 0);
   analogWrite(Wheel1pin2, 100);
   analogWrite(Wheel2pin1, 0);
   analogWrite(Wheel2pin2, 0);

   delay(4500);

   analogWrite(Wheel1pin1, 0);
   analogWrite(Wheel1pin2, 0);
   analogWrite(Wheel2pin1, 0);
   analogWrite(Wheel2pin2, 125);

   delay(4500);

   analogWrite(Wheel1pin1, 0);
   analogWrite(Wheel1pin2, 0);
   analogWrite(Wheel2pin1, 0);
   analogWrite(Wheel2pin2, 0);
   count++;
  }

  //END
  if(count>=4)
  {
    analogWrite(Wheel1pin1,LOW);
    analogWrite(Wheel1pin2, LOW);
    analogWrite(Wheel2pin1, LOW);
    analogWrite(Wheel2pin2, LOW);
    
  }
 }  
}

void button2Act(){
  button2pressed = true;
}