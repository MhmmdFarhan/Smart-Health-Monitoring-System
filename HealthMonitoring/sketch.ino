#include <WiFi.h>
#include <Wire.h>
#include <PubSubClient.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <ArduinoJson.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64

Adafruit_SSD1306 display(
  SCREEN_WIDTH,
  SCREEN_HEIGHT,
  &Wire,
  -1
);

// ===== WiFi =====
const char* ssid = "Wokwi-GUEST";
const char* password = "";

// ===== ThingsBoard =====
const char* mqttServer = "mqtt.thingsboard.cloud";
const int mqttPort = 1883;
const char* token = "QVQcCQHpVHpc4nyi1Jy7";

WiFiClient espClient;
PubSubClient client(espClient);

// ===== Sensor Simulation =====
void initSensor() {
}

int getHeartRate() {
  return random(70,130);
}

int getSpO2() {
  return random(90, 100);
}

int getSteps() {

  static int step = 0;
  step++;
  return step;
}

String getActivity(int steps) {

  if (steps < 20)
    return "Idle";

  if (steps < 80)
    return "Walking";

  return "Running";
}

// ===== OLED =====
void initDisplay() {

  Wire.begin(21,22);

  if(!display.begin(SSD1306_SWITCHCAPVCC,0x3C)){
      Serial.println("OLED gagal!");
      while(true);
  }

  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);

  display.setCursor(0,0);
  display.println("Wearable Health");
  display.println("Monitor");

  display.display();

  delay(2000);
}

void updateDisplay(int bpm,int spo2,int steps){

    display.clearDisplay();

    display.setCursor(0,0);
    display.print("BPM : ");
    display.println(bpm);

    display.print("SpO2: ");
    display.println(spo2);

    display.print("Step: ");
    display.println(steps);

    display.display();
}

void connectWiFi() {

  Serial.print("Connecting to WiFi");

  WiFi.begin("Wokwi-GUEST", "", 6);

  while (WiFi.status() != WL_CONNECTED) {
    delay(250);
    Serial.print(".");
  }

  Serial.println();
  Serial.println("WiFi Connected!");

}

void connectMQTT() {

  client.setServer(mqttServer, mqttPort);

  while (!client.connected()) {

    Serial.print("Menghubungkan ke ThingsBoard...");

    if (client.connect("ESP32_Client", token, NULL)) {

      Serial.println("Berhasil");

    } else {

      Serial.print("Gagal, rc=");
      Serial.println(client.state());

      delay(2000);

    }

  }

}

void publishTelemetry(int bpm, int spo2, int steps, String activity) {

  StaticJsonDocument<200> doc;

  doc["bpm"] = bpm;
  doc["spo2"] = spo2;
  doc["steps"] = steps;
  doc["activity"] = activity;

  char payload[200];

  serializeJson(doc, payload);

  client.publish("v1/devices/me/telemetry", payload);

  Serial.print("Data Terkirim: ");
  Serial.println(payload);

}

// ===== MAIN =====

void setup() {

  Serial.begin(115200);

  connectWiFi();
  connectMQTT();

  Serial.println("Program Start");

  initDisplay();

  Serial.println("Display OK");

  initSensor();

  Serial.println("Sensor OK");

}

void loop() {

  int bpm = getHeartRate();
  int spo2 = getSpO2();
  int steps = getSteps();

  String activity = getActivity(steps);

  updateDisplay(bpm, spo2, steps);

  publishTelemetry(bpm, spo2, steps, activity);

  client.loop();

  delay(1000);

}