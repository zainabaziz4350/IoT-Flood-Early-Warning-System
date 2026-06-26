// #ifndef SONAR_DRIVER_H
// #define SONAR_DRIVER_H

// #include "Hardware_Serial_Instance.h"
// #include "log.h"

// class Sonar_Driver
// {
// private:
//     uint8_t _sensorPowerPin;
//     uint32_t _sensorBaudRate;
//     uint8_t _sensorRXPin;
//     uint8_t _sensorTXPin;
//     String _sensorName;

// public:
//     Sonar_Driver(String sensorName, uint8_t sensorPowerPin, uint32_t sensorBaudRate, uint8_t sensorRXPin,
//                  uint8_t sensorTXPin);
//     ~Sonar_Driver();
//     bool begin();
//     void powerOn();
//     void powerOff();
//     int readValue();
//     String getName() const;
//     bool isInitialized() const;
// };

// #endif // HAL_SONAR_H
#ifndef SONAR_DRIVER_H
#define SONAR_DRIVER_H

#include "Hardware_Serial_Instance.h"
#include "log.h"

class Sonar_Driver
{
private:
    uint8_t _sensorPowerPin;
    uint32_t _sensorBaudRate;
    uint8_t _sensorRXPin;
    uint8_t _sensorTXPin;
    String _sensorName;

public:
    Sonar_Driver(String sensorName, uint8_t sensorPowerPin, uint32_t sensorBaudRate,
                 uint8_t sensorRXPin, uint8_t sensorTXPin);
    ~Sonar_Driver();
    bool begin();
    void powerOn();
    void powerOff();
    int readValue();
    void forwardToLoRa(String json);  // NEW: forward JSON to T3
    String getName() const;
    bool isInitialized() const;
};

#endif // SONAR_DRIVER_H
