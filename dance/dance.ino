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
  
}

void loop() {

  

}
