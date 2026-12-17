#pragma once

#include <Arduino.h>
#include <Wire.h>

class SCD40 {
public:
    bool begin(TwoWire &wirePort = Wire, uint8_t i2cAddress = 0x62) {
        (void)wirePort;
        (void)i2cAddress;
        return true;
    }

    bool startPeriodicMeasurement() { return true; }
    bool stopPeriodicMeasurement() { return true; }

    bool readMeasurement(uint16_t &co2, float &temperature, float &humidity) {
        co2 = 400;
        temperature = 25.0f;
        humidity = 50.0f;
        return true;
    }

    bool getDataReadyStatus(bool &dataReady) {
        dataReady = true;
        return true;
    }
};
