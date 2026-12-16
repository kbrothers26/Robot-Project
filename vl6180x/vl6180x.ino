#define Wheel1pin1 A0
#define Wheel1pin2 A1
#define Wheel2pin1 A3
#define Wheel2pin2 A2
#include <Wire.h>
#include "Adafruit_VL6180X.h"

Adafruit_VL6180X vl = Adafruit_VL6180X(); 

void setup() {
  Serial.begin(115200);
 pinMode(Wheel1pin1, OUTPUT);
  pinMode(Wheel1pin2, OUTPUT);
  pinMode(Wheel2pin1, OUTPUT);
  pinMode(Wheel2pin2, OUTPUT);
  // wait for serial port to open on native usb devices
  while (!Serial) {
    delay(1);
  }
  
  Serial.println("Adafruit VL6180x test!"); //built in function from libary to find the sensor
  if (! vl.begin()) {
    Serial.println("Failed to find sensor");
    while (1);
  }
  Serial.println("Sensor found!");
}

void loop() {
  float lux = vl.readLux(VL6180X_ALS_GAIN_5);

  
  uint8_t range = vl.readRange(); //reading the distnace range from the sensor
  uint8_t status = vl.readRangeStatus();

  if (status == VL6180X_ERROR_NONE) {
    Serial.print("Range: "); Serial.println(range);
  }

  if(range<=200) // when the sensor could see something from it, the robot will move straight continously
  {
    Serial.println("STRAIGHT"); 
    
    analogWrite(Wheel1pin1, LOW);
    analogWrite(Wheel1pin2, 140);
    analogWrite(Wheel2pin1, LOW);
    analogWrite(Wheel2pin2, 150);
    delay(10);
  }

  // Some error occurred, print it out!
  
  if  ((status >= VL6180X_ERROR_SYSERR_1) && (status <= VL6180X_ERROR_SYSERR_5)) {
    Serial.println("System error");
  }
  else if (status == VL6180X_ERROR_ECEFAIL) {
    Serial.println("ECE failure");
  }
  else if (status == VL6180X_ERROR_NOCONVERGE) { //when the "No convergence" error comes out of the sensor, this is where the robot will turn 90 degrees to go through the hidden door
    Serial.println("No convergence");  //other errors just leave the robot unmoving
   Serial.println("RIGHT");
      
    analogWrite(Wheel1pin1, LOW);
    analogWrite(Wheel1pin2, 165);
    analogWrite(Wheel2pin1, LOW);
    analogWrite(Wheel2pin2, 50);
    delay(900);

    Serial.println("STRAIGHT");
    
    analogWrite(Wheel1pin1, LOW);
    analogWrite(Wheel1pin2, 140);
    analogWrite(Wheel2pin1, LOW);
    analogWrite(Wheel2pin2, 150);
    delay(1000);

  analogWrite(Wheel1pin1, 0);
  analogWrite(Wheel1pin2, 200);
  analogWrite(Wheel2pin1, 0);
  analogWrite(Wheel2pin2, 0);
  delay(2500);
  analogWrite(Wheel1pin1, 200);
  analogWrite(Wheel1pin2, 0);
  analogWrite(Wheel2pin1, 0);
  analogWrite(Wheel2pin2, 0);
  delay(2500);
  analogWrite(Wheel1pin1, 0);
  analogWrite(Wheel1pin2, 0);
  analogWrite(Wheel2pin1, 0);
  analogWrite(Wheel2pin2, 0);
  delay(3000);
   

  }
  else if (status == VL6180X_ERROR_RANGEIGNORE) {
    Serial.println("Ignoring range");
    analogWrite(Wheel1pin1,LOW);
    analogWrite(Wheel1pin2, LOW);
    analogWrite(Wheel2pin1, LOW);
    analogWrite(Wheel2pin2, LOW);
    delay(10);
  }
  else if (status == VL6180X_ERROR_SNR) {
    Serial.println("Signal/Noise error");
    analogWrite(Wheel1pin1,LOW);
    analogWrite(Wheel1pin2, LOW);
    analogWrite(Wheel2pin1, LOW);
    analogWrite(Wheel2pin2, LOW);
    delay(10);
  }
  else if (status == VL6180X_ERROR_RAWUFLOW) {
    Serial.println("Raw reading underflow");
    analogWrite(Wheel1pin1,LOW);
    analogWrite(Wheel1pin2, LOW);
    analogWrite(Wheel2pin1, LOW);
    analogWrite(Wheel2pin2, LOW);
    delay(10);
  }
  else if (status == VL6180X_ERROR_RAWOFLOW) {
    Serial.println("Raw reading overflow");
   analogWrite(Wheel1pin1,LOW);
    analogWrite(Wheel1pin2, LOW);
    analogWrite(Wheel2pin1, LOW);
    analogWrite(Wheel2pin2, LOW);
    delay(10);
  }
  else if (status == VL6180X_ERROR_RANGEUFLOW) {
    Serial.println("Range reading underflow");
    analogWrite(Wheel1pin1,LOW);
    analogWrite(Wheel1pin2, LOW);
    analogWrite(Wheel2pin1, LOW);
    analogWrite(Wheel2pin2, LOW);
    delay(10);
  }
  else if (status == VL6180X_ERROR_RANGEOFLOW) {
    Serial.println("Range reading overflow");
    analogWrite(Wheel1pin1,LOW);
    analogWrite(Wheel1pin2, LOW);
    analogWrite(Wheel2pin1, LOW);
    analogWrite(Wheel2pin2, LOW);
    delay(10);
  }

  delay(500);
}
