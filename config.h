#ifndef CONFIG_H
#define CONFIG_H

#include <Arduino.h>

// BLE UUIDs
#define SERVICE_UUID "12345678-1234-1234-1234-123456789012"
#define CHARACTERISTIC_UUID "87654321-4321-4321-4321-210987654321"

// I2C Sensor Addresses and Registers
#define INC_ADDRESS 0x69
#define ACC_CONF  0x20
#define GYR_CONF  0x21
#define CMD       0x7E 

// Analog Pins
// const int ANA_PINS[10] = {34, 35, 32, 33, 25, 26, 27, 14, 12, 13}; // 27 we dont use
const int ANA_PINS[10] = {32, 33, 34, 25, 35, 13, 12, 26, 14 ,27}; // 27 we dont use
const int ANA_PINS[10] = {33, 2 , 3, 4, 5, 6, 7, 8, 35, 10}; // 3 9 10



// Header & Checksum Values
#define HEADER_ADC  0xDEAD
#define HEADER_IMU  0xBEEF

#endif  // CONFIG_H
