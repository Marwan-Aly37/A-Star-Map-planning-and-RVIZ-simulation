#include "tof.h"

Adafruit_VL6180X tof_sensor1;
// Adafruit_VL6180X tof_sensor2;
VL53L0X tof_sensor2;
VL53L1X frontal_sensor;

float distance_1 = 0.0;
float distance_2 = 0.0;
float frontal_distance = 0.0;
uint8_t status_1;
uint8_t status_2;

void i2cScanner() {
  byte error, address;
  int nDevices = 0;

  Serial.println("Scanning I2C bus...");

  for (address = 1; address < 127; address++) {
    Wire.beginTransmission(address);
    error = Wire.endTransmission();

    if (error == 0) {
      Serial.print("I2C device found at 0x");
      if (address < 16) Serial.print("0");
      Serial.println(address, HEX);
      nDevices++;
    } else if (error == 4) {
      Serial.print("Unknown error at 0x");
      if (address < 16) Serial.print("0");
      Serial.println(address, HEX);
    }
  }

  if (nDevices == 0) {
    Serial.println("No I2C devices found.");
  } else {
    Serial.print("Scan complete. Found ");
    Serial.print(nDevices);
    Serial.println(" device(s).");
  }
}

bool i2c_device_present(uint8_t addr) {
  Wire.beginTransmission(addr);
  return (Wire.endTransmission() == 0);
}

void tof_init() {
    Serial.println("Initializing TOF sensors...");

    Serial.println("Initializing multiple TOF sensors...");

    // Reset controllable sensors
    pinMode(SHUT_PIN_3, OUTPUT);
    pinMode(SHUT_PIN_1, OUTPUT);
    digitalWrite(SHUT_PIN_3, LOW); // VL53L1X off
    digitalWrite(SHUT_PIN_1, LOW); // VL6180X off
    delay(10);

    // --- Step 1: Init VL53L0X (always on)
    if (i2c_device_present(0x32)){
        Serial.println("VL53L0X already set to 0x32");
        tof_sensor2.setAddress(0x32);
    }else{
        if (!tof_sensor2.init()) {
            Serial.println("❌ VL53L0X not found at 0x29");
            while (1);
        }
        tof_sensor2.setAddress(0x32);
        Serial.println("VL53L0X readdressed to 0x32");
    }

    // --- Step 2: Init VL53L1X ---
    digitalWrite(SHUT_PIN_3, HIGH);
    delay(100);
    if (i2c_device_present(0x30)){
        Serial.println("VL53L1X already at 0x30");
        frontal_sensor.setAddress(0x30); // bind object
    }else{
        if (!frontal_sensor.init()) {
            Serial.println("❌ VL53L1X not found at 0x29");
            while (1);
        }
        frontal_sensor.setAddress(0x30);
        Serial.println("VL53L1X readdressed to 0x30");
    }

    // --- Step 3: Init VL6180X ---
    digitalWrite(SHUT_PIN_1, HIGH);
    delay(100);
    if (!tof_sensor1.begin()) {
        Serial.println("❌ VL6180X not found at 0x29");
        while (1);
    }
    tof_sensor1.setAddress(0x31);
    Serial.println("VL6180X readdressed to 0x31");

    Serial.println("✅ All sensors initialized with unique addresses!");
}


float tof_reading(int i)
{
    if(i == 0)
    {
        distance_1 = tof_sensor1.readRange();
        uint8_t status_1 = tof_sensor1.readRangeStatus();
        delay(10);

        if (status_1 == 0) 
            {
                return distance_1;
            }
    
        else if (status_1 == 7)
            {
                Serial.println("Sensor_1: Out of range");
                return -1.0;
            }

        else
            {
                Serial.print("status error: ");
                Serial.println(status_1);
                return -1.0;
            }
    }

    else if(i == 1)
    {
        // distance_2 = tof_sensor2.readRange();
        // uint8_t status_2 = tof_sensor2.readRangeStatus();
        // delay(10);

        // if (status_2 == 0) 
        //     {
        //         return distance_2;
        //     }
    
        // else if (status_2 == 7)
        //     {
        //         Serial.println("Sensor_2: Out of range");
        //         return -1.0;
        //     }

        // else
        //     {
        //         Serial.print("status error: ");
        //         Serial.println(status_2);
        //         return -1.0;
        //     }
        return 10;
    }
    
    else
    {
        Serial.println("Invalid sensor index");
        return -1.0;
    }
}

float frontal_tof_reading()
{
    frontal_distance = frontal_sensor.read();  // Distance in mm

    if (frontal_distance == -1)
    {
        Serial.println("Measurement failed");
        return -1;
    }

    else
    {
        return frontal_distance;
    }

}