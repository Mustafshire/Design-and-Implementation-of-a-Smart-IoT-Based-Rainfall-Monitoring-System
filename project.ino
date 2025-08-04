#define BLYNK_TEMPLATE_ID "TMPL2jmESPyIr"
#define BLYNK_TEMPLATE_NAME "IoT Rainfall Monitoring System"
#define BLYNK_AUTH_TOKEN "2bqLvNo6H8aABjzV_3dokbSDBslaw5nL"
#define BLYNK_PRINT Serial


#include <WiFi.h>
#include <BlynkSimpleEsp32.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <DHT.h>

// === Pin Definitions ===
#define DHTPIN 4
#define DHTTYPE DHT11

#define RAIN_SENSOR_PIN 34
#define BUZZER_PIN 25
#define LED_PIN 26

// === Init Objects ===
DHT dht(DHTPIN, DHTTYPE);
LiquidCrystal_I2C lcd(0x27, 16, 2);

char auth[] = BLYNK_AUTH_TOKEN;
char ssid[] = "Tahqiiq System";
char pass[] = "614444259";

// === Track last rain state to prevent email spamming ===
bool lastRainState = false;

void setup() {
  Serial.begin(115200);

  Blynk.begin(auth, ssid, pass);

  dht.begin();
  lcd.init();
  lcd.backlight();

  pinMode(RAIN_SENSOR_PIN, INPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(LED_PIN, OUTPUT);

  lcd.setCursor(0, 0);
  lcd.print("Smart Rain System");
  delay(2000);
  lcd.clear();
}

void loop() {
  Blynk.run();

  // Read sensors
  float temp = dht.readTemperature();
  float hum = dht.readHumidity();
  bool isRaining = digitalRead(RAIN_SENSOR_PIN) == LOW;

  // LCD Output
  lcd.setCursor(0, 0);
  lcd.print("T:");
  lcd.print(temp, 0);
  lcd.print("C H:");
  lcd.print(hum, 0);

  lcd.setCursor(0, 1);
  if (isRaining) {
    lcd.print("Rain Detected!   ");
    digitalWrite(BUZZER_PIN, HIGH);
    digitalWrite(LED_PIN, LOW);
  } else {
    lcd.print("Rain: Clear   ");
    digitalWrite(BUZZER_PIN, LOW);
    digitalWrite(LED_PIN, HIGH);
  }

  // Blynk Virtual Labels
  Blynk.virtualWrite(V0, String(temp) + " °C");
  Blynk.virtualWrite(V1, String(hum) + " %");
  Blynk.virtualWrite(V2, isRaining ? "🌧️ Rain Detected" : "☀️ Clear");

  // Send email ONCE when rain starts
  if (isRaining && !lastRainState) {
    Blynk.logEvent("rain_alert", "🌧️ Rain has started!");
    lastRainState = true;
  } else if (!isRaining && lastRainState) {
    lastRainState = false; // reset state
  }

  // Debug
  Serial.print("Temp: ");
  Serial.print(temp);
  Serial.print(" C, Hum: ");
  Serial.print(hum);
  Serial.print(" %, Rain: ");
  Serial.println(isRaining ? "YES" : "NO");

  delay(2000);
}
