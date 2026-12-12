const int sampleWindow = 50;  // Sample window width in mS (50 mS = 20Hz)
int const AMP_PIN = A4;       // Preamp output pin connected to A0
int sample;
const int Light = D3;
const int button = A7;

void setup()
{
  Serial.begin(115200);
  pinMode(Light,OUTPUT);
  pinMode(button,INPUT);
}

void loop()
{
  long startMillis = millis(); // Start of sample window
  int peakToPeak = 0;   // peak-to-peak level

  int signalMax = 0;
  unsigned int signalMin = 1024;

  // collect data for 50 mS and then plot data
  while (millis() - startMillis < sampleWindow)
  {
    sample = analogRead(AMP_PIN);
    if (sample < 1024)  // toss out spurious readings
    {
      if (sample > signalMax)
      {
        signalMax = sample;  // save just the max levels
      }
      else if (sample < signalMin)
      {
        signalMin = sample;  // save just the min levels
      }
    }
  }
  peakToPeak = signalMax - signalMin;  // max - min = peak-peak amplitude
  Serial.println(peakToPeak);

  int buttread = analogRead(button);
 
 if(peakToPeak>=1020)
 {
    digitalWrite(Light,HIGH);
 }
 else if(buttread==0)
 {
    digitalWrite(Light,HIGH);
 }
 else
 {
  digitalWrite(Light,LOW);
 }
}
