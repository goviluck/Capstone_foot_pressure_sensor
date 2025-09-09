#include "BLE_handler.h"

BLECharacteristic *pCharacteristic;
bool is_streaming = false;
BLEServer *pServer; // Global pointer for BLE server

// BLE Server Callbacks
class MyServerCallbacks : public BLEServerCallbacks {
  void onConnect(BLEServer* pServer) override {
    Serial.println("Client connected.");
  }

  void onDisconnect(BLEServer* pServer) override {
    Serial.println("Client disconnected. Restarting advertising...");
    // Reset streaming state when client disconnects
    is_streaming = false;

    // Restart BLE advertising
    BLEAdvertising *pAdvertising = BLEDevice::getAdvertising();
    pAdvertising->start();
  }
};

// BLE Write Callback
class MyCallbacks : public BLECharacteristicCallbacks {
    void onWrite(BLECharacteristic *pCharacteristic) override {
        String value = pCharacteristic->getValue();
        if (value.length() > 0) {
            delay(10);
            Serial.print("Received value: ");
            Serial.println(value);
            is_streaming = (value == "1");
            Serial.println(is_streaming ? "Streaming started." : "Streaming stopped.");
        }
    }
};

void setupBLE() {
    BLEDevice::init("BLE_runsync");
    pServer = BLEDevice::createServer();
    pServer->setCallbacks(new MyServerCallbacks()); // Set up the new disconnect feature

    BLEService *pService = pServer->createService(SERVICE_UUID);

    pCharacteristic = pService->createCharacteristic(
        CHARACTERISTIC_UUID,
        BLECharacteristic::PROPERTY_READ | BLECharacteristic::PROPERTY_NOTIFY | BLECharacteristic::PROPERTY_WRITE
    );

    pCharacteristic->setCallbacks(new MyCallbacks());
    pService->start();
    BLEAdvertising *pAdvertising = BLEDevice::getAdvertising();
    pAdvertising->start();

    Serial.println("BLE device is now advertising.");
}

void sendBLEData(uint8_t *data, size_t length) {
  if (pCharacteristic != nullptr) {  // Check if characteristic is valid
    pCharacteristic->setValue(data, length);
    pCharacteristic->notify();
  }
}
