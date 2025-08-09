#include <PDM.h>

// default number of output channels
static const char channels = 1;

// default PCM output frequency
static const int frequency = 62500;

// Buffer to read samples into, each sample is 16-bits
short sampleBuffer[62500];

// Number of audio samples read
volatile int samplesRead;

// Variables for timing
unsigned long previousMillis = 0;
const long interval = 200;  // Interval at which to print (milliseconds)

// High-pass filter variables
float previousSample = 0;
float filteredSample = 0;
const float alpha = 0.33;  // Calculated alpha value for 20 kHz cutoff

void setup() {
  Serial.begin(115200);  // Set baud rate to 115200

  // Configure the data receive callback
  PDM.onReceive(onPDMdata);

  // Initialize PDM with:
  // - one channel (mono mode)
  // - a 62.5 kHz sample rate for the Arduino Nano 33 BLE Sense
  if (!PDM.begin(channels, frequency)) {
    while (1);
  }
  // Optionally set the gain, defaults to 20
  PDM.setGain(127);
}

void loop() {
  // Get the current time
  unsigned long currentMillis = millis();

  // Check if 200 milliseconds have passed
  if (currentMillis - previousMillis >= interval) {
    // Save the last time you printed
    previousMillis = currentMillis;

    // Print the RMS value of the high-pass filtered signal
    float rms = calculateRMS();
    Serial.println(rms);
  }
}

/**
 * Callback function to process the data from the PDM microphone.
 * NOTE: This callback is executed as part of an ISR.
 * Therefore using `Serial` to print messages inside this function isn't supported.
 */
void onPDMdata() {
  // Query the number of available bytes
  int bytesAvailable = PDM.available();

  // Read into the sample buffer
  PDM.read(sampleBuffer, bytesAvailable);

  // 16-bit, 2 bytes per sample
  samplesRead = bytesAvailable / 2;
}

/**
 * Function to calculate the RMS value of the high-pass filtered samples.
 */
float calculateRMS() {
  float rms = 0;
  for (int i = 0; i < samplesRead; i++) {
    // Apply high-pass filter
    filteredSample = alpha * (filteredSample + sampleBuffer[i] - previousSample);
    previousSample = sampleBuffer[i];

    // Accumulate the squared value of the filtered sample
    rms += filteredSample * filteredSample;
  }
  rms = sqrt(rms / samplesRead);
  return rms;
}