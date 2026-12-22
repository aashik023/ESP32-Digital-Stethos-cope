# ESP32 Digital Stethoscope 🩺

An ESP32-based prototype designed to automatically capture and record heart sounds as WAV audio files onto a microSD card for later review and analysis.

## Hardware Components
* **Microcontroller:** ESP32 Dev Module
* **Microphone:** MAX9814 Electret Microphone Amplifier
* **Storage:** microSD Card Module (FAT32 formatted)
* **Feedback:** Status LED + 220Ω resistor
* **Connections:** Jumper wires (Male-to-Female / Male-to-Male)

## How It Works
1. Power on the ESP32 prototype.
2. The system initializes the FAT32 microSD card and signals readiness via the status LED.
3. Upon power-up, the ESP32 automatically records 30 seconds of heart sound audio from the MAX9814 module directly onto the microSD card as a `.wav` file.
4. 
