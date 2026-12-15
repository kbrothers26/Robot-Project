/*

	Example of use of the FFT library to compute FFT for a signal sampled through the ADC.
  
  Copyright (C) 2018 Enrique Condés and Ragnar Ranøyen Homb
  Copyright (C) 2020 Bim Overbohm (template, speed improvements)

	This program is free software: you can redistribute it and/or modify
	it under the terms of the GNU General Public License as published by
	the Free Software Foundation, either version 3 of the License, or
	(at your option) any later version.

	This program is distributed in the hope that it will be useful,
	but WITHOUT ANY WARRANTY; without even the implied warranty of
	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
	GNU General Public License for more details.

	You should have received a copy of the GNU General Public License
	along with this program.  If not, see <http://www.gnu.org/licenses/>.

*/

#include "arduinoFFT.h"

/*
These values can be changed in order to evaluate the functions
*/
#define CHANNEL A7
#define light D9
const uint16_t samples = 256; //This value MUST ALWAYS be a power of 2
const double samplingFrequency = 16000; //Hz, must be less than 10000 due to ADC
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
  if (x >= 5000 && x <= 5600)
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
    Serial.println("4482 Hz DETECTED!");
    digitalWrite(light,HIGH);
    // Your Arduino functionality here
}