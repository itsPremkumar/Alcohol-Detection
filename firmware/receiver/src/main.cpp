#include <ESP8266WiFi.h>
#include <espnow.h>
#include <user_interface.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// -------------------- OLED SETUP --------------------
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

// -------------------- PINS --------------------
#define RELAY_PIN D5

// Many relay modules are ACTIVE LOW
#define RELAY_ACTIVE_LOW true

typedef struct struct_message {
  int helmetWorn;
  int alcoholRaw;
  int alcoholDetected;
  int allowMotor;
} struct_message;

struct_message receivedData;
bool newData = false;
unsigned long lastReceiveTime = 0;

void setRelay(bool motorOn) {
  if (RELAY_ACTIVE_LOW) {
    digitalWrite(RELAY_PIN, motorOn ? LOW : HIGH);
  } else {
    digitalWrite(RELAY_PIN, motorOn ? HIGH : LOW);
  }
}

void drawStatus() {
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);

  display.setCursor(0, 0);
  display.println("Helmet Alcohol Lock");

  display.setCursor(0, 14);
  display.print("Helmet: ");
  display.println(receivedData.helmetWorn ? "WORN" : "NOT WORN");

  display.setCursor(0, 24);
  display.print("Alcohol: ");
  display.println(receivedData.alcoholDetected ? "DETECTED" : "SAFE");

  display.setCursor(0, 34);
  display.print("MQ Raw: ");
  display.println(receivedData.alcoholRaw);

  display.setCursor(0, 44);
  display.print("Motor: ");
  display.println(receivedData.allowMotor ? "ON" : "OFF");

  display.setCursor(0, 54);
  display.println(receivedData.allowMotor ? "Relay Enabled" : "Relay Disabled");

  display.display();
}

void onDataRecv(uint8_t *mac, uint8_t *incomingData, uint8_t len) {
  if (len == sizeof(receivedData)) {
    memcpy(&receivedData, incomingData, sizeof(receivedData));
    newData = true;
    lastReceiveTime = millis();

    Serial.println("----- RECEIVER DATA -----");
    Serial.print("Helmet Worn: ");
    Serial.println(receivedData.helmetWorn ? "YES" : "NO");

    Serial.print("MQ Raw: ");
    Serial.println(receivedData.alcoholRaw);

    Serial.print("Alcohol Detected: ");
    Serial.println(receivedData.alcoholDetected ? "YES" : "NO");

    Serial.print("Motor Allowed: ");
    Serial.println(receivedData.allowMotor ? "YES" : "NO");
    Serial.println("-------------------------");
  }
}

void setup() {
  Serial.begin(115200);
  delay(500);

  Serial.println();
  Serial.println("Receiver NodeMCU Started");

  pinMode(RELAY_PIN, OUTPUT);
  setRelay(false);   // Start motor OFF

  Wire.begin(D2, D1); // SDA, SCL

  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("OLED init failed");
    while (true) {
      delay(100);
    }
  }

  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0, 0);
  display.println("Receiver Ready");
  display.display();

  WiFi.mode(WIFI_STA);
  WiFi.disconnect();
  wifi_set_channel(1);   // Must match sender

  if (esp_now_init() != 0) {
    Serial.println("ESP-NOW Init Failed");
    while (true) {
      delay(100);
    }
  }

  esp_now_set_self_role(ESP_NOW_ROLE_SLAVE);
  esp_now_register_recv_cb(onDataRecv);

  Serial.println("ESP-NOW Ready");
}

void loop() {
  // Safety timeout: if sender stops sending, motor turns OFF
  if (millis() - lastReceiveTime > 2000) {
    receivedData.allowMotor = 0;
    receivedData.helmetWorn = 0;
    receivedData.alcoholDetected = 0;
    receivedData.alcoholRaw = 0;
    setRelay(false);
    drawStatus();
    delay(300);
    return;
  }

  if (newData) {
    newData = false;

    // Motor ON only if helmet is worn and no alcohol is detected
    setRelay(receivedData.allowMotor == 1);

    drawStatus();
  }

  delay(100);
}