const int mag = D6;
const int li = D9;
int reading = 0;
int count = 0;
void setup() {
  // put your setup code here, to run once:
  Serial.begin(9600);
  pinMode(mag,INPUT);
  pinMode(button,INPUT_PULLUP);
  pinMode(li,OUTPUT);
}

void loop() {
  // put your main code here, to run repeatedly:
  reading = digitalRead(mag);
  Serial.println(reading);
  
  if(reading==0)
  {
    count++;
  }
  Serial.print("Count: ");
  Serial.println(count);

 if(count==1)
 {
  digitalWrite(li,HIGH);
 }
 else
 {
  digitalWrite(li,LOW);
 }
  
  delay(500);
}
