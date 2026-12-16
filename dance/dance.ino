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
  if(buttread == LOW){ //when the button is pressed latchbutt will go true
    latchbutt = true;
  }
  if(latchbutt == true){    // after the button is pressed the robot will pinn in one direction for 2.5 seconds
  analogWrite(Wheel1pin1, 0);
  analogWrite(Wheel1pin2, 200);
  analogWrite(Wheel2pin1, 0);
  analogWrite(Wheel2pin2, 0);
  delay(2500);
  analogWrite(Wheel1pin1, 200); // after 2.5 seconds pass the robot will spin the other way for 2.5 seconds
  analogWrite(Wheel1pin2, 0);
  analogWrite(Wheel2pin1, 0);
  analogWrite(Wheel2pin2, 0);
  delay(2500);
  analogWrite(Wheel1pin1, 0);   // the robot will then stop for 3 seconds
  analogWrite(Wheel1pin2, 0);
  analogWrite(Wheel2pin1, 0);
  analogWrite(Wheel2pin2, 0);
  delay(3000);
  }
  

}
