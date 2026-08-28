// BLYNK CONFIGURATION
#define BLYNK_TEMPLATE_ID   "TMPL3uDZj2Ig4"
#define BLYNK_TEMPLATE_NAME "Smart StreetLight IoT"
#define BLYNK_AUTH_TOKEN    "8jqrL9wFisifcaavR22uFiZhtZwVd5Iv"
#define BLYNK_PRINT Serial
#include <WiFi.h>
#include <BlynkSimpleEsp32.h>
#include <DHT.h>
// WI-FI CREDENTIALS
char ssid[] = "Bigyan";  
char pass[] = "Bigyan18";
#define LDR_PIN       34    // LDR Analog Out (ADC1_CH6)
#define MQ135_PIN     35    // MQ-135 Gas Analog Out (ADC1_CH7)
#define PIR_PIN       27    // PIR Motion Sensor (GPIO 27)
#define DHT_PIN       4     // DHT11 Data Pin (GPIO 4)
#define LED_PIN       18    // Streetlight LED PWM Output (GPIO 18)
#define DHTTYPE       DHT11
DHT dht(DHT_PIN, DHTTYPE);
const int LDR_DARK_THRESHOLD = 2000;
const int PWM_OFF  = 0;     // 0%   - Daytime (Off)
const int PWM_DIM  = 77;    // ~30% - Night + Eco Mode
const int PWM_FULL = 255;   // 100% - Night + Active Mode
const int PWM_FREQ = 5000;  // 5 kHz frequency
const int PWM_RES  = 8;     // 8-bit resolution

const unsigned long MOTION_HOLD_TIME = 20000; // 20 seconds in milliseconds
unsigned long lastMotionTime = 0;
BlynkTimer timer;
void sendTelemetry() {
  // 1. Read Sensors
  int ldrValue   = analogRead(LDR_PIN);
  int mq135Value = analogRead(MQ135_PIN);
  int motion     = digitalRead(PIR_PIN);
  float temp     = dht.readTemperature();
  float hum      = dht.readHumidity();
  if (motion == HIGH) {
    lastMotionTime = millis(); // Reset 20-second timer whenever motion is active
  }
  bool isNight = (ldrValue > LDR_DARK_THRESHOLD);
  bool isWithinHoldTime = (millis() - lastMotionTime < MOTION_HOLD_TIME);
  int ledBrightness = PWM_OFF;
  int brightnessPercent = 0;
  String motionDisplay = "NO MOTION";
  if (isNight) {
    if (isWithinHoldTime) {
      ledBrightness = PWM_FULL;
      brightnessPercent = 100;
      motionDisplay = (motion == HIGH) ? "MOTION DETECTED" : "HOLDING (20s)";
    } else {
      ledBrightness = PWM_DIM;
      brightnessPercent = 30;
      motionDisplay = "NO MOTION";
    }
  } else {
    ledBrightness = PWM_OFF;
    brightnessPercent = 0;
    motionDisplay = (motion == HIGH) ? "MOTION DETECTED" : "NO MOTION";
  }
  ledcWrite(LED_PIN, ledBrightness);
  if (!isnan(temp)) Blynk.virtualWrite(V0, temp);
  if (!isnan(hum))  Blynk.virtualWrite(V1, hum);
  Blynk.virtualWrite(V2, mq135Value);
  Blynk.virtualWrite(V3, brightnessPercent);
  Blynk.virtualWrite(V4, motionDisplay);
  Blynk.virtualWrite(V5, isNight ? "NIGHT" : "DAY");
  Serial.printf("Env: %-5s | Motion: %-15s | LED: %3d%% | Temp: %4.1f C | Hum: %4.1f %% | MQ135: %4d\n",
                isNight ? "NIGHT" : "DAY",
                motionDisplay.c_str(),
                brightnessPercent,
                isnan(temp) ? 0.0 : temp,
                isnan(hum) ? 0.0 : hum,
                mq135Value);
}
void setup() {
  Serial.begin(115200);
  delay(1000);
  Serial.println("\n--- ESP32 Smart Streetlight (20s Timer Enabled) ---");
  pinMode(PIR_PIN, INPUT);
  ledcAttach(LED_PIN, PWM_FREQ, PWM_RES);
  ledcWrite(LED_PIN, PWM_OFF);
  dht.begin();
  analogReadResolution(12);
  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass, "blr1.blynk.cloud", 80);
  timer.setInterval(1000L, sendTelemetry);
}
void loop() {
  Blynk.run();
  timer.run();
}