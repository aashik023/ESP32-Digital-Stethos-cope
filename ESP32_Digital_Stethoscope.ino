#include <SPI.h>
#include <SD.h>

// Pin Definitions
#define SD_CS_PIN    5    // microSD CS pin (VSPI default)
#define MIC_PIN      34   // MAX9814 OUT pin (ADC1_CH6)
#define LED_PIN      2    // Status LED pin (built-in or external via 220Ω resistor)

// Recording Settings
const char* WAV_FILENAME = "/heartbeat.wav";
const uint32_t SAMPLE_RATE = 8000;          // 8 kHz (ideal for heart sounds)
const uint32_t RECORD_DURATION_SEC = 30;    // Auto-record for first 30 seconds
const uint32_t TOTAL_SAMPLES = SAMPLE_RATE * RECORD_DURATION_SEC;

File audioFile;

// Writes the standard 44-byte WAV file header
void writeWavHeader(File &file, uint32_t sampleRate, uint32_t dataSize) {
  uint32_t fileSize = dataSize + 36;
  uint16_t audioFormat = 1;      // PCM
  uint16_t numChannels = 1;      // Mono
  uint16_t bitsPerSample = 16;   // 16-bit
  uint32_t byteRate = sampleRate * numChannels * (bitsPerSample / 8);
  uint16_t blockAlign = numChannels * (bitsPerSample / 8);

  byte header[44] = {
    'R','I','F','F',
    (byte)(fileSize & 0xFF), (byte)((fileSize >> 8) & 0xFF), (byte)((fileSize >> 16) & 0xFF), (byte)((fileSize >> 24) & 0xFF),
    'W','A','V','E',
    'f','m','t',' ',
    16, 0, 0, 0,
    (byte)(audioFormat & 0xFF), (byte)((audioFormat >> 8) & 0xFF),
    (byte)(numChannels & 0xFF), (byte)((numChannels >> 8) & 0xFF),
    (byte)(sampleRate & 0xFF), (byte)((sampleRate >> 8) & 0xFF), (byte)((sampleRate >> 16) & 0xFF), (byte)((sampleRate >> 24) & 0xFF),
    (byte)(byteRate & 0xFF), (byte)((byteRate >> 8) & 0xFF), (byte)((byteRate >> 16) & 0xFF), (byte)((byteRate >> 24) & 0xFF),
    (byte)(blockAlign & 0xFF), (byte)((blockAlign >> 8) & 0xFF),
    (byte)(bitsPerSample & 0xFF), (byte)((bitsPerSample >> 8) & 0xFF),
    'd','a','t','a',
    (byte)(dataSize & 0xFF), (byte)((dataSize >> 8) & 0xFF), (byte)((dataSize >> 16) & 0xFF), (byte)((dataSize >> 24) & 0xFF)
  };

  file.seek(0);
  file.write(header, 44);
}

void blinkError() {
  while (true) {
    digitalWrite(LED_PIN, HIGH);
    delay(200);
    digitalWrite(LED_PIN, LOW);
    delay(200);
  }
}

void setup() {
  Serial.begin(115200);
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);

  delay(1000);
  Serial.println("Initializing microSD card...");

  if (!SD.begin(SD_CS_PIN)) {
    Serial.println("ERROR: SD Card initialization failed! Check wiring and FAT32 format.");
    blinkError();
  }

  // Quick 2-blink confirmation for SD ready
  for (int i = 0; i < 2; i++) {
    digitalWrite(LED_PIN, HIGH);
    delay(150);
    digitalWrite(LED_PIN, LOW);
    delay(150);
  }

  if (SD.exists(WAV_FILENAME)) {
    SD.remove(WAV_FILENAME);
  }

  audioFile = SD.open(WAV_FILENAME, FILE_WRITE);
  if (!audioFile) {
    Serial.println("ERROR: Could not create WAV file.");
    blinkError();
  }

  // Placeholder header (updated after recording finishes)
  uint32_t dataSize = TOTAL_SAMPLES * 2;
  writeWavHeader(audioFile, SAMPLE_RATE, dataSize);

  Serial.println("Recording started (30 seconds)...");
  digitalWrite(LED_PIN, HIGH); // Solid ON while recording

  uint32_t sampleIntervalUs = 1000000 / SAMPLE_RATE;
  uint32_t nextSampleTime = micros();

  for (uint32_t i = 0; i < TOTAL_SAMPLES; i++) {
    while ((int32_t)(micros() - nextSampleTime) < 0) {
      // Wait for exact sample timing
    }
    nextSampleTime += sampleIntervalUs;

    // Read 12-bit ADC (0–4095), center around 0, scale to signed 16-bit PCM
    int16_t raw = analogRead(MIC_PIN);
    int16_t sample = (raw - 2048) * 16;

    audioFile.write((uint8_t*)&sample, 2);
  }

  digitalWrite(LED_PIN, LOW); // Recording finished
  audioFile.close();
  Serial.println("Recording complete! Saved to /heartbeat.wav");
}

void loop() {
  // Nothing to repeat; reset or power-cycle ESP32 to record a new 30s sample
}
