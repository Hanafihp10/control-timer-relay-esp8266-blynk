// ESP8266 + Blynk + Countdown Timer + Manual ON/OFF + LCD 16x2 I2C
// - V0: Mode Auto(1)/Manual(0)
// - V1: Input durasi countdown (menit)
// - V2: Tombol Start Timer
// - V3: Switch Manual Relay ON/OFF
// LCD menampilkan waktu, mode, dan status relay

#define BLYNK_PRINT Serial

#include <ESP8266WiFi.h>
#include <BlynkSimpleEsp8266.h>
#include <TimeLib.h>
#include <WidgetRTC.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// ====== KONFIGURASI WIFI & BLYNK ======
char auth[] = "RpL5UAwwp1_LANMHa-UFFR0z1vxzGpKH";
char ssid[] = "GALAXY KOST A";
char pass[] = "@CyberOne001";

// ====== PIN RELAY ======
const uint8_t RELAY_PIN = D6; // Relay pin (GPIO12 pada ESP8266)

// ====== LCD I2C ======
LiquidCrystal_I2C lcd(0x27, 16, 2);

BlynkTimer timer;
WidgetRTC rtc;

// ====== STATE ======
bool isAutoMode = true;             // V0: Auto/Manual
bool manualRelayState = false;      // V3: state dari switch manual
bool timerActive = false;           // apakah countdown sedang berjalan
unsigned long countdownSeconds = 0; // sisa waktu countdown dalam detik

// ====== UTIL ======
void setRelay(bool on)
{
  digitalWrite(RELAY_PIN, on ? LOW : HIGH); // relay aktif LOW
}

bool getRelay()
{
  return digitalRead(RELAY_PIN) == LOW;
}

String twoDigits(int v)
{
  if (v < 10)
    return "0" + String(v);
  return String(v);
}

void updateLCD()
{
  lcd.clear();

  // Baris 1: Mode + Relay
  lcd.setCursor(0, 0);
  lcd.print("Mode:");
  lcd.print(isAutoMode ? "A" : "M");
  lcd.setCursor(10, 0);
  lcd.print("Relay:");
  lcd.print(getRelay() ? "ON" : "OFF");

  // Baris 2: Countdown
  lcd.setCursor(0, 1);
  if (isAutoMode && timerActive)
  {
    int m = countdownSeconds / 60;
    int s = countdownSeconds % 60;
    lcd.print("Tmr ");
    lcd.print(twoDigits(m));
    lcd.print(":");
    lcd.print(twoDigits(s));
  }
  else
  {
    lcd.print("Idle");
  }
}

void applyControlLogic()
{
  if (isAutoMode)
  {
    if (timerActive)
    {
      if (countdownSeconds > 0)
      {
        countdownSeconds--;
        setRelay(true);
      }
      else
      {
        setRelay(false);
        timerActive = false;
      }
    }
    else
    {
      setRelay(false);
    }
  }
  else
  {
    setRelay(manualRelayState);
  }
}

// ====== BLYNK HANDLERS ======
BLYNK_CONNECTED()
{
  rtc.begin();
  Blynk.syncAll();
}

// V0: Mode Auto/Manual
BLYNK_WRITE(V0)
{
  isAutoMode = param.asInt() == 1;
}

// V1: Input durasi countdown (menit)
BLYNK_WRITE(V1)
{
  int minutes = param.asInt();
  countdownSeconds = (unsigned long)minutes * 60;
}

// V2: Tombol Start Timer
BLYNK_WRITE(V2)
{
  if (param.asInt() == 1 && isAutoMode)
  {
    if (countdownSeconds > 0)
    {
      timerActive = true;
    }
  }
}

// V3: Manual ON/OFF
BLYNK_WRITE(V3)
{
  manualRelayState = param.asInt() == 1;
}

// ====== SETUP & LOOP ======
void setup()
{
  Serial.begin(115200);
  delay(100);

  pinMode(RELAY_PIN, OUTPUT);
  setRelay(false);

  Wire.begin();
  lcd.init();
  lcd.backlight();
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Init...");

  Blynk.begin(auth, ssid, pass, "blynk.my.id", 8182);

  timer.setInterval(1000L, []()
                    {
    applyControlLogic();
    updateLCD(); });
}

void loop()
{
  Blynk.run();
  timer.run();
}
