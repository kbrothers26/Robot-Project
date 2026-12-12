#define edgeSensor D3
#define Wheel1pin1 A0
#define Wheel1pin2 A1
#define Wheel2pin1 A3
#define Wheel2pin2 A6
void setup() {
  pinMode(Wheel1pin1, OUTPUT);
  pinMode(Wheel1pin2, OUTPUT);
  pinMode(Wheel2pin1, OUTPUT);
  pinMode(Wheel2pin2, OUTPUT);
  Serial.begin(9600); 
}

void loop() {
  int edgeSensorVal = (analogRead(edgeSensor));
  if(edgeSensorVal == 4095){
    Serial.println("TURN");
    Serial.println(edgeSensorVal);
    analogWrite(Wheel1pin1, LOW);
    analogWrite(Wheel1pin2, 150);
    analogWrite(Wheel2pin1, LOW);
    analogWrite(Wheel2pin2, 90);
    delay(10);
  }
  else{
    Serial.println("STRAIGHT");
    Serial.println(edgeSensorVal);
    analogWrite(Wheel1pin1, LOW);
    analogWrite(Wheel1pin2, 115);
    analogWrite(Wheel2pin1, LOW);
    analogWrite(Wheel2pin2, 140);
    delay(10);
  }
  delay(10);
}
