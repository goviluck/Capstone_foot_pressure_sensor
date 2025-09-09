#include "BLE_handler.h"
#include "sensor_handler.h"

// for main
#define WAIT_TIME 1

// ** Variables for PPS Calculation **
unsigned long last_second_time = 0;  // Track time for 1-second intervals
uint32_t packets_sent_count = 0;     // Count packets sent in the last second

uint8_t ble_ana[21];
uint8_t ble_imu[18];

void setup() {
    Serial.begin(115200);
    delay(1000);
    // scan for senser, reset, and set params
    initSensor();
    // start advertising BLE
    setupBLE();
}

void printHexData(const uint8_t *data, size_t length);

void loop() {
  while (is_streaming) {
    // delay(1000); // for testing

    // // for how often to send imu data
    static unsigned long last_imu_send_time = 0;
    
    // ** Count Packets per Second **
    if (millis() - last_second_time >= 1000) {  // Every 1 second
        Serial.println("-------------------------------");
        Serial.print("Packets Sent Per Second: ");
        Serial.println(packets_sent_count);
        Serial.println("-------------------------------");
        packets_sent_count = 0;         // Reset packet count
        last_second_time = millis();    // Reset timer
    }

    // Send Analog Sensor Data
    readAnalogSensors();
    uint32_t curr_time = millis(); // record time

    // Pack ADC data
    uint16_t header = HEADER_ADC; // DEAD
    memcpy(&ble_ana[0], &header, 2);
    uint16_t ana_data[8];
    packADCValues(&ana_data[0], adc_values);  // Pack ADC values into 15 bytes
    memcpy(&ble_ana[2], ana_data, 16);
    memcpy(&ble_ana[17], &curr_time, 4);


    // send data
    sendBLEData(ble_ana, sizeof(ble_ana));

    // Print Data in Two-Byte Pairs
    printHexData(ble_ana, sizeof(ble_ana));
    packets_sent_count++;  // Increment packet count
    
    Serial.print("Header: 0x");
    Serial.print(header, HEX);
    Serial.print(" Meas: ");
    for (int i = 0; i < 10; i++){
        Serial.print(adc_values[i] / 4095.0 * 3.3, 3);
        Serial.print(", "); // V
    }
    Serial.print("time: ");
    Serial.println(curr_time / 1000.0);

    Serial.print("ADC HEX VALUES: ");
    for (size_t i = 0; i < 10; i ++) {
        Serial.print("0x");
        Serial.print(adc_values[i], HEX);
        Serial.print(" ");
    }
    Serial.println();

    // Send IMU data if it's time
    if (millis() - last_imu_send_time >= WAIT_TIME) {
      while (readRegister16(0x02) & 0xFF != 0x00) {} // wait until data ready
      readIMUData();
      curr_time = millis(); // record time

      // Pack IMU data
      uint16_t header = HEADER_IMU; //BEEF
      memcpy(&ble_imu[0], &header, 2);
      memcpy(&ble_imu[2], data_imu, 12);
      memcpy(&ble_imu[14], &curr_time, 4);

      // send data
      sendBLEData(ble_imu, sizeof(ble_imu));
    //   Serial.print("curr_time (hex): 0x");
    //   Serial.println(curr_time, HEX);
      // Print Data in Two-Byte Pairs
      printHexData(ble_imu, sizeof(ble_imu));
      packets_sent_count++;  // Increment packet count

      Serial.print("Header: 0x");
      Serial.print(header, HEX);
      Serial.print(", Meas: ");
      for (int i = 0; i < 3; i++) {
        float accel = (int16_t)data_imu[i] / (16.38 * 1000);  // Convert mg to g
        Serial.print(accel, 2);
        Serial.print(", ");
      }
      for (int i = 3; i < 6; i++) {
        float gyro = (int16_t)data_imu[i] / 216.144;  // Convert to deg/s
        Serial.print(gyro, 2);
        Serial.print(", ");
      }
      Serial.print("time: ");
      Serial.println(curr_time / 1000.0);

    //   Serial.print("IMU HEX VALUES: ");
    //   for (size_t i = 0; i < 6; i ++) {
    //       Serial.print("0x");
    //       Serial.print(data_imu[i], HEX);
    //       Serial.print(" ");
    //   }
    //   Serial.println();

      last_imu_send_time = millis(); // reset last send time
    }
  }
}


inline void printHexData(const uint8_t *data, size_t length) {
    Serial.print("BLE Data Sent: ");
    Serial.print("0x");
    // for (size_t i = 0; i < length; i += 2) {
    for (size_t i = 0; i < length; i += 1) {
        // uint16_t word_send = (data[i] << 8) | data[i + 1];  // Combine two bytes
        // Serial.print(word_send, HEX);
        Serial.print(data[i], HEX);
    }
    Serial.println();
}

