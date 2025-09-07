# ESP8266 + Blynk + Countdown Timer + Manual ON/OFF + LCD 16x2 I2C

This project uses **ESP8266 (on Mega+WiFi R3 board)** integrated with **Blynk** to control a **relay**.  
The main feature is a **countdown timer** (e.g., 120 minutes) with **manual mode override**.  

## ✨ Features
- **Auto mode (Countdown Timer)** and **Manual mode (ON/OFF)**
- Set countdown duration from Blynk (in minutes)
- Start Timer button from Blynk
- Manual relay ON/OFF from Blynk
- LCD 16x2 I2C display:
  - Mode (A=Auto, M=Manual)
  - Relay status (ON/OFF)
  - Remaining countdown time (minutes:seconds)

## ⚙️ Hardware
- Board: **MEGA+WiFi R3 ATmega2560 + ESP8266**
- Relay module (active LOW)
- LCD 16x2 I2C (default address `0x27`)
- WiFi connection

## 🛠️ Wiring
- Relay → D1 (GPIO5)
- LCD SDA/SCL → SDA/SCL pins of the board
- LCD VCC → 5V, GND → GND
- Relay VCC → 5V, GND → GND

## 📱 Blynk Configuration
Virtual Pins:
- **V0** → Mode Auto(1) / Manual(0) (Switch)
- **V1** → Countdown duration input (Number Input / Slider in minutes)
- **V2** → Start Timer (Button)
- **V3** → Manual Relay ON/OFF (Switch)

## ▶️ How It Works
1. Select mode:
   - **Auto**: Enter countdown duration in V1 (e.g., 120 minutes), then press the Start button (V2).
   - **Manual**: Use switch (V3) to turn relay ON/OFF.
2. During countdown → relay stays ON.
3. When countdown reaches zero → relay turns OFF automatically.
4. LCD displays real-time status.

## 📂 Required Libraries
- [Blynk](https://github.com/blynkkk/blynk-library)
- [TimeLib](https://github.com/PaulStoffregen/Time)
- [LiquidCrystal_I2C](https://github.com/johnrickman/LiquidCrystal_I2C)

## 🚀 Setup
1. Install Arduino IDE + the required libraries.
2. Enter your Blynk token (`auth[]`), WiFi SSID, and password in the code.
3. Upload the code to your board.
4. Configure the Blynk app according to the virtual pins above.

---

📌 **Notes:**  
- ESP8266 on the Mega+WiFi R3 board runs at **3.3V**. Do not connect it directly to 5V.  
- Make sure the DIP switches on the board are set correctly for ESP communication or USB flashing.  

