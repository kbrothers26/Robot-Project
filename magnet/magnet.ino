const int mag = A6;
int reading = 0;
int count = 0;
void setup() {
  // put your setup code here, to run once:
  Serial.begin(115200);
}

void loop() {
  // put your main code here, to run repeatedly:
  reading = analogRead(mag);
  Serial.println(reading);
  
  if(reading<=1800&&reading>=1100)
  {
    count++;
  }
  Serial.print("Count: ");
  Serial.println(count);
  
  delay(500);
}
