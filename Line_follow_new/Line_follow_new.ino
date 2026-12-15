#define leftDistanceSensor D8
#define rightDistanceSensor D4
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
  int distanceValLeft = (analogRead(leftDistanceSensor));
  int distanceValRight = (analogRead(rightDistanceSensor));
  int buttread = digitalRead(button);
  if(buttread == LOW){
    latchbutt = true;
  }
  if(latchbutt == true){        // the robot will start when the button is pressed 
    if (distanceValLeft == 4095 && distanceValRight < 4095) // if the left distance sensor hits the tape the robot will correct and turn left 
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
    else if (distanceValRight == 4095 && distanceValLeft < 4095) // if the right distance sensor hits the tape the robot will correct and turn right 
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
    else  // if both distance sensors are off the tape or on the tape the robot will go straight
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
    delay(5);
  }
}
