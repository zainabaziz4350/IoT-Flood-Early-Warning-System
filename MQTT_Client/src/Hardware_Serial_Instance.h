#ifndef HARDWARE_SERIAL_INSTANCE_H
#define HARDWARE_SERIAL_INSTANCE_H

#include <HardwareSerial.h>

class Hardware_Serial_Instance
{
public:
    static HardwareSerial &getInstance()
    {
        static HardwareSerial mySerial(2); // Ultrasonic UART
        return mySerial;
    }

private:
    Hardware_Serial_Instance() = default; // Private constructor
    ~Hardware_Serial_Instance() = default;
    Hardware_Serial_Instance(const Hardware_Serial_Instance &) = delete;
    Hardware_Serial_Instance &operator=(const Hardware_Serial_Instance &) = delete;
};

#endif // HARDWARE_SERIAL_INSTANCE_H