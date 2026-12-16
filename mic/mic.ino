

#include "arduinoFFT.h"

/*
These values can be changed in order to evaluate the functions
*/
#define CHANNEL A7
#define light D9
const uint16_t samples = 256; 
const double samplingFrequency = 16000; 
unsigned int sampling_period_us;
unsigned long microseconds;

/*
These are the input and output vectors
Input vectors receive computed results from FFT
*/
double vReal[samples];
double vImag[samples];

/* Create FFT object */
ArduinoFFT<double> FFT = ArduinoFFT<double>(vReal, vImag, samples, samplingFrequency);

#define SCL_INDEX 0x00
#define SCL_TIME 0x01
#define SCL_FREQUENCY 0x02
#define SCL_PLOT 0x03

void setup()
{
  sampling_period_us = round(1000000*(1.0/samplingFrequency));
  Serial.begin(115200);
  while(!Serial);
  Serial.println("Ready");
  pinMode(light,OUTPUT);
}
void loop()
{
  // SAMPLING
  microseconds = micros();

  for(int i = 0; i < samples; i++)
  {
    vReal[i] = analogRead(CHANNEL);
    vImag[i] = 0;

    while(micros() - microseconds < sampling_period_us)
    {
    }

    microseconds += sampling_period_us;
  }

  // FFT PROCESSING
  FFT.windowing(FFTWindow::Hamming, FFTDirection::Forward);
  FFT.compute(FFTDirection::Forward);
  FFT.complexToMagnitude();

  // FIND DOMINANT FREQUENCY
  double x = FFT.majorPeak();

  Serial.println(x);

  // DETECT TARGET FREQUENCY
  if (x >= 5000 && x <= 5600) // when the frequency from the sound is found, it will activate the Arduino functionality
  {
    activateFunction();
  }
  else
  {
    digitalWrite(light, LOW);
  }
}

void activateFunction()
{
    Serial.println("DETECTED!");
    digitalWrite(light,HIGH);
    // Arduino functionality here
}
