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
int buttread = digitalRead(button);
  if(buttread == LOW){
    latchbutt = true;
  }
  if(latchbutt == true){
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
  

}
