#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <LiquidCrystal.h>
#include <WiFi.h>
#include <ArduinoMqttClient.h>

// ---------- WiFi & MQTT config ----------
const char* WIFI_SSID   = "Wokwi-GUEST";
const char* WIFI_PASS   = "";
const char* MQTT_BROKER = "broker.hivemq.com";
const int   MQTT_PORT   = 1883;
const char* MQTT_TOPIC  = "ecg/bpm";
// ----------------------------------------

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);
LiquidCrystal lcd(12, 11, 5, 4, 3, 2);

WiFiClient wifiClient;
MqttClient mqtt(wifiClient);

const int ecgWave[] = {
  0,0,0,2,4,6,4,2,0,0,
  0,0,0,0,0,0,0,0,0,0,
  -4,-8,30,60,30,-8,-4,0,
  0,0,0,0,0,0,
  2,6,10,12,10,6,2,0,
  0,0,0,0,0,0,0,0,0,0,
  0,0,0,0,0,0,0,0
};

const int waveLen = 58;
int waveIndex = 0;
int buffer[SCREEN_WIDTH];
int bufIndex = 0;
int bpm = 72;
unsigned long lastBeat    = 0;
unsigned long lastPublish = 0;
bool peaked = false;

// ---- WiFi ----
void connectWiFi() {
  lcd.clear();
  lcd.print("Connecting WiFi");
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  int attempts = 0;
  while (WiFi.status() != WL_CONNECTED && attempts < 20) {
    delay(500);
    attempts++;
  }
  lcd.clear();
  if (WiFi.status() == WL_CONNECTED) {
    lcd.print("WiFi OK");
    lcd.setCursor(0, 1);
    lcd.print(WiFi.localIP());
    delay(1500);
  } else {
    lcd.print("WiFi FAILED");
    delay(1500);
  }
}

// ---- MQTT ----
void connectMQTT() {
  lcd.clear();
  lcd.print("Connecting MQTT");
  while (!mqtt.connect(MQTT_BROKER, MQTT_PORT)) {
    delay(1000);
  }
  lcd.clear();
  lcd.print("MQTT OK");
  delay(1000);
}

void ensureConnected() {
  if (WiFi.status() != WL_CONNECTED) connectWiFi();
  if (!mqtt.connected())             connectMQTT();
}

void setup() {
  Wire.begin();
  display.begin(SSD1306_SWITCHCAPVCC, 0x3C);
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  for (int i = 0; i < SCREEN_WIDTH; i++) buffer[i] = 38;
  display.display();

  lcd.begin(16, 2);

  connectWiFi();
  connectMQTT();

  lcd.clear();
  lcd.print("ECG Monitor");
  lcd.setCursor(0, 1);
  lcd.print("BPM: 72");
}

void loop() {
  mqtt.poll();

  int raw = ecgWave[waveIndex];
  waveIndex = (waveIndex + 1) % waveLen;

  int y = 38 - raw;
  if (y < 10) y = 10;
  if (y > 58) y = 58;

  unsigned long now = millis();
  if (raw > 25 && !peaked) {
    peaked = true;
    if (lastBeat != 0) {
      unsigned long interval = now - lastBeat;
      if (interval > 200 && interval < 2000) bpm = 60000 / interval;
    }
    lastBeat = now;
  }
  if (raw < 5) peaked = false;

  // Publish BPM every 5 seconds
  if (now - lastPublish >= 5000) {
    ensureConnected();
    mqtt.beginMessage(MQTT_TOPIC);
    mqtt.print(bpm);
    mqtt.endMessage();
    lastPublish = now;
  }

  buffer[bufIndex] = y;
  bufIndex = (bufIndex + 1) % SCREEN_WIDTH;

  display.clearDisplay();
  display.setTextSize(1);
  display.setCursor(0, 0);
  display.print("ECG Monitor");
  display.setCursor(80, 0);
  display.print("BPM:");
  display.print(bpm);
  display.drawLine(0, 9, 127, 9, SSD1306_WHITE);

  for (int x = 0; x < SCREEN_WIDTH - 1; x++) {
    int i1 = (bufIndex + x) % SCREEN_WIDTH;
    int i2 = (bufIndex + x + 1) % SCREEN_WIDTH;
    display.drawLine(x, buffer[i1], x + 1, buffer[i2], SSD1306_WHITE);
  }

  if (raw > 20) display.fillCircle(120, 5, 3, SSD1306_WHITE);
  display.display();

  lcd.setCursor(0, 1);
  lcd.print("BPM: ");
  lcd.print(bpm);
  lcd.print("   ");

  delay(35);
}