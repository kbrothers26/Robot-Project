
#define leftDistanceSensor D2
#define rightDistanceSensor D4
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
  int distanceValLeft = (analogRead(leftDistanceSensor));
  int distanceValRight = (analogRead(rightDistanceSensor));
 
  
    if (distanceValLeft == 4095 && distanceValRight < 4095 ) 
    {
      Serial.println("LEFT");
      Serial.println(distanceValLeft);
      Serial.println(distanceValRight);
     analogWrite(Wheel1pin1, LOW);
     analogWrite(Wheel1pin2, 35);
     analogWrite(Wheel2pin1, LOW);
     analogWrite(Wheel2pin2, 85);
     delay(10);
    }
    else if (distanceValRight == 4095 && distanceValLeft < 4095) //|| distanceValRight && distanceValLeft < 4095)
    {
      Serial.println("RIGHT");
      Serial.println(distanceValLeft);
      Serial.println(distanceValRight);
      analogWrite(Wheel1pin1, LOW);
      analogWrite(Wheel1pin2, 90);
      analogWrite(Wheel2pin1, LOW); 
      analogWrite(Wheel2pin2, 35);
      delay(10);
    }
    else
    {
      Serial.println("STRAIGHT");
      Serial.println(distanceValLeft);
      Serial.println(distanceValRight);
      analogWrite(Wheel1pin1, LOW);
      analogWrite(Wheel1pin2, 85);
      analogWrite(Wheel2pin1, LOW);
      analogWrite(Wheel2pin2, 95);
      delay(10);
    }
    delay(5);
  
}
