# Wiring Guide — ESP32 Digital Stethoscope

## Component Connections

### 1. microSD Card Module (SPI)
| microSD Pin | ESP32 Pin |
| :--- | :--- |
| VCC | 5V / VIN (or 3.3V depending on module) |
| GND | GND |
| CS | GPIO 5 |
| SCK | GPIO 18 |
| MOSI | GPIO 23 |
| MISO | GPIO 19 |

### 2. MAX9814 Microphone Amplifier
| MAX9814 Pin | ESP32 Pin |
| :--- | :--- |
| VDD | 3.3V |
| GND | GND |
| OUT | GPIO 34 (ADC1_CH6) |
| GAIN | Unconnected (default 60 dB) or GND (40 dB) |

### 3. Status LED
| LED Pin | Connection |
| :--- | :--- |
| Anode (+) | GPIO 2 through a 220Ω resistor |
| Cathode (-) | GND |

## LED Status Indicators
* **2 Quick Blinks:** microSD card initialized and ready.
* **Solid ON (30s):** Actively recording heart sounds to `/heartbeat.wav`.
* **OFF:** Recording complete and file safely closed.
* **Continuous Fast Blinking:** microSD card failed to initialize (check wiring or FAT32 formatting).
