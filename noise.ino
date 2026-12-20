const int SOUND_PIN = A0;
const int GREEN_LED = 8;
const int RED_LED = 9;

// Adjust NOISE_THRESHOLD after testing via Serial Monitor
const int NOISE_THRESHOLD = 20; 
const unsigned int SAMPLE_WINDOW = 50; // Sample window width in ms (50 ms = 20Hz)

void setup() {
  pinMode(GREEN_LED, OUTPUT);
  pinMode(RED_LED, OUTPUT);
  
  // Set initial state
  digitalWrite(GREEN_LED, HIGH);
  digitalWrite(RED_LED, LOW);
  
  Serial.begin(9600);
}

void loop() {
  unsigned long startMillis = millis();
  unsigned int peakToPeak = 0;

  unsigned int signalMax = 0;
  unsigned int signalMin = 1024;

  // Collect data for 50ms to measure sound wave amplitude
  while (millis() - startMillis < SAMPLE_WINDOW) {
    int sample = analogRead(SOUND_PIN);
    if (sample < 1024) {
      if (sample > signalMax) {
        signalMax = sample; // Record maximum wave height
      }
      if (sample < signalMin) {
        signalMin = sample; // Record minimum wave height
      }
    }
  }

  peakToPeak = signalMax - signalMin; // Amplitude = Max - Min

  // Display raw sound intensity to the Serial Monitor
  Serial.print("Sound Amplitude: ");
  Serial.println(peakToPeak);

  // Trigger visual threshold alerts
  if (peakToPeak > NOISE_THRESHOLD) {
    digitalWrite(GREEN_LED, LOW);
    digitalWrite(RED_LED, HIGH);  // Noise threshold exceeded
  } else {
    digitalWrite(GREEN_LED, HIGH); // Quiet/acceptable office noise
    digitalWrite(RED_LED, LOW);
  }
}
