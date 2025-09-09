#include "Sensor_Handler.h"

uint16_t adc_values[10] = {0};  
uint16_t data_imu[6] = {0};  

void initSensor() {
    Wire.begin();
    Wire.setClock(400000UL);
    Serial.println("Scanning...");
    
    for (byte address = 1; address < 127; address++) {
        Wire.beginTransmission(address);
        if (Wire.endTransmission() == 0) {
            Serial.print("Found device at 0x");
            Serial.println(address, HEX);
            delay(500);
        }
    }

    Serial.println("Scan complete.");
    delay(2000);
    softReset();

   /* 
   * Acc_Conf P.91
   * mode:        0x7000  -> High - CHNAGE battery life
   * average:     0x0000  -> No - CHANGE
   * filtering:   0x0080  -> ODR/4
   * range:       0x0000  -> 2G
   * ODR:         0x000B  -> 800Hz - CHANGE
   * Total:       0x708B
   */
  writeRegister16(ACC_CONF,0x708B);//Setting accelerometer  
  /*
  * Gyr_Conf P.93
  * mode:        0x7000  -> High - CHANGE battery life
  * average:     0x0000  -> No - CHANGE 
  * filtering:   0x0080  -> ODR/4
  * range:       0x0000  -> 125kdps
  * ODR:         0x000B  -> 800Hz - CHANGE
  * Total:       0x708B
  */
  writeRegister16(GYR_CONF,0x708B);//Setting gyroscope    
}

void readAnalogSensors() {
    for (int i = 0; i < 10; i++) {
        adc_values[i] = analogRead(ANA_PINS[i]);
    }
}

void packADCValues(uint16_t *packed, uint16_t *values) {
  int idx = 0;  // Byte index in buffer
  int nib_pos = 0;   // Bit position tracking

  for (int i = 0; i < 10; i++) {
    uint16_t temp = values[i] & 0x0FFF; // Mask to keep only 12 bits

    switch (nib_pos) {
      case 0: 
        packed[idx] = temp << 4;  // Store first 12-bit value shifted into high nibble
        break;
      case 1:
        packed[idx] |= temp;      // Store lower 12-bit value
        idx++;                    // Move to next index
        break;
      case 2:
        packed[idx] |= temp >> 4;  // Store upper 8 bits
        idx++;
        packed[idx] = (temp & 0x0F) << 12; // Store lower 4 bits in next index
        break;
      case 3:
        packed[idx] |= temp >> 8;  // Store upper 4 bits
        idx++;
        packed[idx] = (temp & 0xFF) << 8; // Store lower 8 bits in new index
        break;
    }
    nib_pos = (nib_pos + 3) % 4;  // Move nibble position forward
  }
}

void readIMUData() {
    Wire.beginTransmission(INC_ADDRESS); // i2c address
    Wire.write(0x03); // reg address
    int error = Wire.endTransmission();
    if (error != 0) {
        Serial.println("IMU read error!");
        return;
    }

    int n = Wire.requestFrom(INC_ADDRESS, 16);
    if (n != 16) {
        Serial.println("IMU data not available!");
        return;
    }

    Wire.read(); Wire.read(); // skip dummy bytes
    for (int i = 0; i < 6; i++) {
        data_imu[i] = Wire.read() | (Wire.read() << 8);
    }

}

void softReset() {
    writeRegister16(CMD, 0xDEAF);
    delay(50);
}

void writeRegister16(uint16_t reg, uint16_t value) {
    Wire.beginTransmission(INC_ADDRESS);
    Wire.write(reg);
    Wire.write(value & 0xFF);
    Wire.write(value >> 8);
    Wire.endTransmission();
}

uint16_t readRegister16(uint8_t reg) {
    Wire.beginTransmission(INC_ADDRESS);
    Wire.write(reg);
    Wire.endTransmission(false);
    int n = Wire.requestFrom(INC_ADDRESS, 4);
    Wire.read(); Wire.read();
    return (Wire.read() | (Wire.read() << 8));
}
