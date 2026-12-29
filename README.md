# ESP32-C3 Gas & Smoke Detector (AirGuard-ESP32)

A real-time gas and smoke detection system built using the **ESP32-C3** microcontroller and **MQ-2 Gas Sensor**. The project started as a physical breadboard prototype and was later upgraded with visual (LED) and audio (buzzer) alerts in **Wokwi** for interactive virtual testing.

---

## Features
- Detects flammable gases and smoke using the **MQ-2 sensor** (`DO` digital output).
- Instant **visual alert (LED)** and **audio alert (Buzzer)** when gas concentration crosses the threshold (~363 ppm in Wokwi simulation).
- Live status logs on the **Serial Monitor** (`"The gas is not present"` / `"ALERT: The gas is present!"`).
- Verified on both **physical hardware** and an **interactive Wokwi simulation**.

---

## Components Used
- **Microcontroller:** ESP32-C3
- **Sensor:** MQ-2 Gas & Smoke Sensor
- **Indicators (Upgraded Simulation):**
  - 1× LED
  - 1× Resistor (220 Ω / 1 kΩ)
  - 1× Piezoelectric Buzzer
- **Prototyping:** Breadboard, Jumper Wires, 10 kΩ & 1 kΩ resistors (hardware setup)

---

## Pin Connections (Wokwi Simulation)

| Component | Pin | ESP32-C3 Pin |
| :--- | :--- | :--- |
| MQ-2 Gas Sensor | `VCC` | `5V` (`5V.1`) |
| MQ-2 Gas Sensor | `GND` | `GND` |
| MQ-2 Gas Sensor | `DO` | `GPIO 4` |
| LED (via Resistor) | `Anode (+)` | `GPIO 5` |
| LED | `Cathode (-)` | `GND` |
| Buzzer | `bz1:2` | `GPIO 6` |
| Buzzer | `bz1:1` | `GND` |

---

## How It Works
1. On startup, the MQ-2 sensor warms up for **2 seconds** (`delay(2000)`).
2. The ESP32-C3 continuously reads the digital output (`DO_PIN 4`).
3. **Safe State (`HIGH`):** LED stays OFF, buzzer stays silent, and Serial Monitor prints `"The gas is not present"`.
4. **Alert State (`LOW`):** When gas/smoke exceeds **~363 ppm**, the LED turns ON, the buzzer sounds at 1000 Hz, and Serial Monitor prints `"ALERT: The gas is present!"`.

---

## Code (`sketch.ino`)
```cpp
#define DO_PIN 4      // MQ-2 DO connected to GPIO 4
#define LED_PIN 5     // LED connected to GPIO 5
#define BUZZER_PIN 6  // Buzzer connected to GPIO 6

void setup() {
  Serial.begin(115200);
  pinMode(DO_PIN, INPUT);
  pinMode(LED_PIN, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);

  Serial.println("Warming up the MQ2 sensor...");
  delay(2000);
}

void loop() {
  int gasState = digitalRead(DO_PIN);

  if (gasState == HIGH) {
    digitalWrite(LED_PIN, LOW);
    noTone(BUZZER_PIN);
    Serial.println("The gas is not present");
  } else {
    digitalWrite(LED_PIN, HIGH);
    tone(BUZZER_PIN, 1000);
    Serial.println("ALERT: The gas is present!");
  }

  delay(500);
}
```

---
## Live Wokwi Simulation
- **Try it live:** [Run Gas Detector Simulation on Wokwi](https://wokwi.com/projects/484464566597206017)
- **How to test:** Click **Start Simulation**, click the **MQ-2 sensor**, and drag the slider above **363 ppm** to trigger the LED and buzzer.

---

## Project Demo
- **Hardware Prototype (Agarbatti Test):** https://drive.google.com/file/d/1Zratw_O0SXFullB-25_jIUwgFQMJ-56q/view?usp=drive_link
- **Wokwi Simulation Recording:** https://drive.google.com/file/d/1sbbNSwDKkX8k5jKttmy1wBhCY1uACVkT/view?usp=drive_link

 ---
  
## Future Scope
- Send real-time mobile alerts using **ESP32-C3 Wi-Fi** (Telegram Bot / Blynk).
- Build a web dashboard using HTML/CSS to display live gas status (`Safe` / `Danger`).
- Switch from digital (`DO`) to analog (`AO`) reading for customizable ppm thresholds and calibration.
