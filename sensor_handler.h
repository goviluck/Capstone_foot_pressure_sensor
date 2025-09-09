#ifndef SENSOR_HANDLER_H
#define SENSOR_HANDLER_H

#include <Wire.h>
#include "config.h"

// Sensor Data Variables
extern uint16_t adc_values[10]; // Analog sensor values
extern uint16_t data_imu[6]; // IMU values

void initSensor();
void readAnalogSensors();
void packADCValues(uint16_t *packed, uint16_t *values);
void readIMUData();
void writeRegister16(uint16_t reg, uint16_t value);
uint16_t readRegister16(uint8_t reg);
void softReset();

#endif  // SENSOR_HANDLER_H
