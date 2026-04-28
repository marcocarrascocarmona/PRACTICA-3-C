// =====================================================
// PRACTICA 3C - Servidor BLE Fase 1 (VERSIÓN ESTABLE - Arduino IDE)
// Basado en Random Nerd Tutorials + requisitos de la UPC
// =====================================================
#include <Arduino.h>
#include <BLEDevice.h>
#include <BLEUtils.h>
#include <BLEServer.h>
#include <BLE2902.h>

static const int LED_PIN = 2;
static const int ADC_PIN = 4;

#define SERVICE_UUID   "4fafc201-1fb5-459e-8fcc-c5c9c331914b"
#define ADC_CHAR_UUID  "beb5483e-36e1-4688-b7f5-ea07361b26a8"
#define LED_CHAR_UUID  "7a1c2b10-6f91-4f4e-9a2b-1234567890ab"
#define JSON_CHAR_UUID "9f4b2c88-2d3a-4f7b-8a11-abcdef123456"

BLECharacteristic* pAdcCharacteristic = nullptr;
BLECharacteristic* pLedCharacteristic = nullptr;
BLECharacteristic* pJsonCharacteristic = nullptr;

bool deviceConnected = false;
bool oldDeviceConnected = false;
bool ledState = false;
unsigned long lastNotifyTime = 0;

class MyServerCallbacks : public BLEServerCallbacks {
  void onConnect(BLEServer* pServer) override {
    deviceConnected = true;
    Serial.println("[BLE] Cliente conectado");
  }

  void onDisconnect(BLEServer* pServer) override {
    deviceConnected = false;
    Serial.println("[BLE] Cliente desconectado");
  }
};

class LedCharacteristicCallbacks : public BLECharacteristicCallbacks {
  void onWrite(BLECharacteristic* pCharacteristic) override {
    std::string value = pCharacteristic->getValue();

    if (!value.empty()) {
      uint8_t received = (uint8_t)value[0];

      if (received == 0x01) {
        ledState = true;
        digitalWrite(LED_PIN, HIGH);
        Serial.println("[BLE] LED encendido");
      } else if (received == 0x00) {
        ledState = false;
        digitalWrite(LED_PIN, LOW);
        Serial.println("[BLE] LED apagado");
      } else {
        Serial.print("[BLE] Valor no valido: ");
        Serial.println(received);
      }

      uint8_t ledValue = ledState ? 1 : 0;
      pLedCharacteristic->setValue(&ledValue, 1);
    }
  }
};

uint16_t readADCValue() {
  return analogRead(ADC_PIN);
}

String buildJsonString() {
  String json = "{";
  json += "\"adc\":";
  json += String(readADCValue());
  json += ",\"led\":";
  json += (ledState ? "true" : "false");
  json += ",\"uptime\":";
  json += String(millis() / 1000);
  json += "}";
  return json;
}

void setup() {
  Serial.begin(115200);
  delay(2000);

  Serial.println();
  Serial.println("===== INICIO PROGRAMA =====");
  Serial.println("ESP32-S3 BLE practica 3C");

  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);

  analogReadResolution(12);

  Serial.println("[SETUP] Antes de iniciar BLE");

  BLEDevice::init("ESP32-BLE-Lab3");

  BLEServer* pServer = BLEDevice::createServer();
  pServer->setCallbacks(new MyServerCallbacks());

  BLEService* pService = pServer->createService(SERVICE_UUID);

  pAdcCharacteristic = pService->createCharacteristic(
    ADC_CHAR_UUID,
    BLECharacteristic::PROPERTY_READ | BLECharacteristic::PROPERTY_NOTIFY
  );
  pAdcCharacteristic->addDescriptor(new BLE2902());

  pLedCharacteristic = pService->createCharacteristic(
    LED_CHAR_UUID,
    BLECharacteristic::PROPERTY_READ | BLECharacteristic::PROPERTY_WRITE
  );
  pLedCharacteristic->setCallbacks(new LedCharacteristicCallbacks());

  pJsonCharacteristic = pService->createCharacteristic(
    JSON_CHAR_UUID,
    BLECharacteristic::PROPERTY_READ
  );

  String adcStr = String(readADCValue());
  pAdcCharacteristic->setValue(adcStr.c_str());

  uint8_t ledValue = 0;
  pLedCharacteristic->setValue(&ledValue, 1);

  String json = buildJsonString();
  pJsonCharacteristic->setValue(json.c_str());

  pService->start();

  BLEAdvertising* pAdvertising = BLEDevice::getAdvertising();
  pAdvertising->addServiceUUID(SERVICE_UUID);
  pAdvertising->setScanResponse(true);
  BLEDevice::startAdvertising();

  Serial.println("[SETUP] BLE iniciado correctamente");
  Serial.println("[SETUP] Esperando conexiones...");
}

void loop() {
  String adcStr = String(readADCValue());
  pAdcCharacteristic->setValue(adcStr.c_str());

  String json = buildJsonString();
  pJsonCharacteristic->setValue(json.c_str());

  if (deviceConnected && millis() - lastNotifyTime >= 1000) {
    lastNotifyTime = millis();
    pAdcCharacteristic->notify();
    Serial.print("[BLE] Notify ADC: ");
    Serial.println(adcStr);
  }

  if (!deviceConnected && oldDeviceConnected) {
    delay(300);
    BLEDevice::startAdvertising();
    Serial.println("[BLE] Reiniciando advertising...");
    oldDeviceConnected = deviceConnected;
  }

  if (deviceConnected && !oldDeviceConnected) {
    oldDeviceConnected = deviceConnected;
  }

  delay(100);
}