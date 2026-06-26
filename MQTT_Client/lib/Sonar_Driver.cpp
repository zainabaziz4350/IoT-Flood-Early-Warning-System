#include "Sonar_Driver.h"

Sonar_Driver::Sonar_Driver(String sensorName, uint8_t sensorPowerPin, uint32_t sensorBaudRate, uint8_t sensorRXPin,
                           uint8_t sensorTXPin)
    : _sensorPowerPin(sensorPowerPin),
      _sensorBaudRate(sensorBaudRate),
      _sensorRXPin(sensorRXPin),
      _sensorTXPin(sensorTXPin),
      _sensorName(sensorName) {}

Sonar_Driver::~Sonar_Driver() {}

bool Sonar_Driver::begin()
{
    Sonar_Driver::powerOn();
    return true;
}

void Sonar_Driver::powerOn()
{
    pinMode(_sensorPowerPin, OUTPUT);
    digitalWrite(_sensorPowerPin, HIGH);
    delay(500);
}

int Sonar_Driver::readValue()
{
    HardwareSerial &sonarUART = Hardware_Serial_Instance::getInstance();
    sonarUART.begin(_sensorBaudRate, SERIAL_8N1, _sensorRXPin, _sensorTXPin);

    int rangeValue = -1;
    bool dataReceived = false;

    unsigned long startTime = millis();
    const unsigned long timeout = 10000;

    Serial.println("Reading Ultrasonic Sensor...");

    while (millis() - startTime < timeout)
    {
        String sensorData = "";
        unsigned long readStart = millis();

        while (sonarUART.available() == 0 && (millis() - readStart < 2000))
        {
            delay(10);
        }

        while (sonarUART.available() == 0)
        {
            if (millis() - startTime >= timeout)
            {
                Serial.println("Sensor not responding");
                Sonar_Driver::powerOff();
                return -1;
            }
            delay(10);
        }

        dataReceived = true;

        while (sonarUART.available())
        {
            char incomingChar = sonarUART.read();
            if (incomingChar == '\r')
                break;
            sensorData += incomingChar;
        }

        Serial.print("Raw Data: ");
        Serial.println(sensorData);

        if (sensorData.startsWith("R") && sensorData.length() == 5)
        {
            String rangeStr = sensorData.substring(1);
            rangeValue = rangeStr.toInt();

           // MB7380 specific filters
        if (rangeValue < 500)               // anything under 500mm is dead zone
       {
            Serial.println("Dead zone (<500mm)");
            continue;
       }
        if (rangeValue == 5000 || rangeValue == 9999)  // out of range
       {
             Serial.println("Out of range");
             continue;
        }

            if (rangeValue != 0)
            {
                Sonar_Driver::powerOff();
                sonarUART.end();
                return rangeValue;
            }
        }

        delay(100);
    }

    Sonar_Driver::powerOff();
    sonarUART.end();

    if (!dataReceived)
    {
        Serial.println("Sonar not connected");
        return -1;
    }
    else
    {
        Serial.println("Timeout, returning last value");
        return rangeValue;
    }
}

String Sonar_Driver::getName() const
{
    return _sensorName;
}

void Sonar_Driver::powerOff()
{
    digitalWrite(_sensorPowerPin, LOW);
}

