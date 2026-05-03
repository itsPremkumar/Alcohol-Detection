#include <ESP8266WiFi.h>
#include <espnow.h>
#include <user_interface.h>

// -------------------- PIN SETUP --------------------
#define IR_SENSOR_PIN D5     // Digital output from IR sensor
#define MQ_SENSOR_PIN A0      // Analog output from MQ alcohol sensor

// -------------------- SENSOR LOGIC --------------------
// Change this if your IR sensor gives HIGH when helmet is worn
#define HELMET_DETECTED_STATE LOW

// Adjust this after testing your MQ sensor readings
// #define ALCOHOL_THRESHOLD 350
#define ALCOHOL_THRESHOLD 150

// -------------------- ESP-NOW BROADCAST --------------------
uint8_t broadcastAddress[] = {0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF};

typedef struct struct_message {
  int helmetWorn;       // 1 = helmet detected
  int alcoholRaw;       // MQ analog reading
  int alcoholDetected;   // 1 = alcohol detected
  int allowMotor;       // 1 = motor allowed to run
} struct_message;

struct_message sendData;

void onDataSent(uint8_t *mac_addr, uint8_t sendStatus) {
  Serial.print("Send Status: ");
  if (sendStatus == 0) {
    Serial.println("Success");
  } else {
    Serial.println("Fail");
  }
}

void setup() {
  Serial.begin(115200);
  delay(500);

  pinMode(IR_SENSOR_PIN, INPUT_PULLUP);

  Serial.println();
  Serial.println("Sender NodeMCU Started");

  WiFi.mode(WIFI_STA);
  WiFi.disconnect();
  wifi_set_channel(1);   // Same channel must be used by both boards

  if (esp_now_init() != 0) {
    Serial.println("ESP-NOW Init Failed");
    return;
  }

  esp_now_set_self_role(ESP_NOW_ROLE_COMBO);
  esp_now_register_send_cb(onDataSent);

  esp_now_add_peer(broadcastAddress, ESP_NOW_ROLE_COMBO, 1, NULL, 0);
  Serial.println("ESP-NOW Ready");
}

void loop() {
  int irValue = digitalRead(IR_SENSOR_PIN);
  int mqValue = analogRead(MQ_SENSOR_PIN);

  sendData.helmetWorn = (irValue == HELMET_DETECTED_STATE) ? 1 : 0;
  sendData.alcoholRaw = mqValue;
  sendData.alcoholDetected = (mqValue >= ALCOHOL_THRESHOLD) ? 1 : 0;
  sendData.allowMotor = (sendData.helmetWorn == 1 && sendData.alcoholDetected == 0) ? 1 : 0;

  Serial.println("----- SENDER DATA -----");
  Serial.print("IR Value: ");
  Serial.println(irValue);

  Serial.print("Helmet Worn: ");
  Serial.println(sendData.helmetWorn ? "YES" : "NO");

  Serial.print("MQ Raw: ");
  Serial.println(sendData.alcoholRaw);

  Serial.print("Alcohol Detected: ");
  Serial.println(sendData.alcoholDetected ? "YES" : "NO");

  Serial.print("Motor Allowed: ");
  Serial.println(sendData.allowMotor ? "YES" : "NO");
  Serial.println("-----------------------");

  esp_now_send(broadcastAddress, (uint8_t *)&sendData, sizeof(sendData));

  delay(300);
}