#define edgeSensor D3
#define Wheel1pin1 A0
#define Wheel1pin2 A1
#define Wheel2pin1 A3
#define Wheel2pin2 A2
const int button = D11;
bool latchbutt = false;
void setup() {
  pinMode(Wheel1pin1, OUTPUT);
  pinMode(Wheel1pin2, OUTPUT);
  pinMode(Wheel2pin1, OUTPUT);
  pinMode(Wheel2pin2, OUTPUT);
  pinMode(button, INPUT_PULLUP);
  Serial.begin(9600); 
}

void loop() {
  int edgeSensorVal = (analogRead(edgeSensor));
  int buttread = digitalRead(button);
  if(buttread == LOW){
    latchbutt = true;
  }
  if(latchbutt == true){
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
  delay(5);
  }
}
