#ifndef BLE_HANDLER_H
#define BLE_HANDLER_H

#include <BLEDevice.h>
#include <BLEUtils.h>
#include <BLEServer.h>
#include "config.h"

extern BLECharacteristic *pCharacteristic;
extern BLEServer *pServer; // Global pointer for BLE server
extern bool is_streaming;

void setupBLE();
void sendBLEData(uint8_t *data, size_t length);

#endif  // BLE_HANDLER_H
