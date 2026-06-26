// #include "Sonar_Driver.h"

// // UART2 to forward data to Heltec
// // LilyGO TX=14 → Heltec RX=48
// // LilyGO RX=15 ← Heltec TX=47
// static HardwareSerial HeltecUART(2);
// #define HELTEC_TX_PIN 14
// #define HELTEC_RX_PIN 15
// #define HELTEC_BAUD   115200

// Sonar_Driver::Sonar_Driver(String sensorName, uint8_t sensorPowerPin, uint32_t sensorBaudRate, uint8_t sensorRXPin,
//                            uint8_t sensorTXPin)
//     : _sensorPowerPin(sensorPowerPin),
//       _sensorBaudRate(sensorBaudRate),
//       _sensorRXPin(sensorRXPin),
//       _sensorTXPin(sensorTXPin),
//       _sensorName(sensorName) {}

// Sonar_Driver::~Sonar_Driver() {}

// bool Sonar_Driver::begin()
// {
//     // Init UART2 for Heltec
//     HeltecUART.begin(HELTEC_BAUD, SERIAL_8N1, HELTEC_RX_PIN, HELTEC_TX_PIN);
//     Serial.println("Heltec UART2 ready on TX=14 RX=15");

//     Sonar_Driver::powerOn();
//     return true;
// }

// void Sonar_Driver::powerOn()
// {
//     pinMode(_sensorPowerPin, OUTPUT);
//     digitalWrite(_sensorPowerPin, HIGH);
//     delay(500);
// }

// int Sonar_Driver::readValue()
// {
//     HardwareSerial &sonarUART = Hardware_Serial_Instance::getInstance();
//     sonarUART.begin(_sensorBaudRate, SERIAL_8N1, _sensorRXPin, _sensorTXPin);

//     int rangeValue = -1;
//     bool dataReceived = false;

//     unsigned long startTime = millis();
//     const unsigned long timeout = 10000;

//     Serial.println("Reading Ultrasonic Sensor...");

//     while (millis() - startTime < timeout)
//     {
//         String sensorData = "";
//         unsigned long readStart = millis();

//         while (sonarUART.available() == 0 && (millis() - readStart < 2000))
//             delay(10);

//         while (sonarUART.available() == 0)
//         {
//             if (millis() - startTime >= timeout)
//             {
//                 Serial.println("Sensor not responding");
//                 Sonar_Driver::powerOff();
//                 return -1;
//             }
//             delay(10);
//         }

//         dataReceived = true;

//         while (sonarUART.available())
//         {
//             char incomingChar = sonarUART.read();
//             if (incomingChar == '\r') break;
//             sensorData += incomingChar;
//         }

//         Serial.print("Raw Data: ");
//         Serial.println(sensorData);

//         if (sensorData.startsWith("R") && sensorData.length() == 5)
//         {
//             String rangeStr = sensorData.substring(1);
//             rangeValue = rangeStr.toInt();

//             if (rangeValue == 300 || rangeValue == 500) continue;
//             if (rangeValue == 5000 || rangeValue == 9999) continue;

//             if (rangeValue != 0)
//             {
//                 // ← Forward valid reading to Heltec
//                 String msg = "DISTANCE:" + String(rangeValue) + "mm";
//                 HeltecUART.println(msg);
//                 Serial.print("Forwarded to Heltec: ");
//                 Serial.println(msg);

//                 Sonar_Driver::powerOff();
//                 sonarUART.end();
//                 return rangeValue;
//             }
//         }

//         delay(100);
//     }

//     Sonar_Driver::powerOff();
//     sonarUART.end();

//     if (!dataReceived)
//     {
//         Serial.println("Sonar not connected");
//         return -1;
//     }
//     else
//     {
//         Serial.println("Timeout, returning last value");
//         return rangeValue;
//     }
// }

// String Sonar_Driver::getName() const
// {
//     return _sensorName;
// }

// void Sonar_Driver::powerOff()
// {
//     digitalWrite(_sensorPowerPin, LOW);
// }

#include "Sonar_Driver.h"

// Serial2 used for both sonar (RX=39) and LoRa forwarding (TX=14)
// A7670E TX=14 → T3 LoRa RX=34
// A7670E RX=15 ← T3 LoRa TX=12
static HardwareSerial LoRaUART(2);
#define LORA_TX_PIN 14
#define LORA_RX_PIN 15
#define LORA_BAUD   115200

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
    // Init Serial2 for LoRa forwarding (TX=14, RX=15)
    LoRaUART.begin(LORA_BAUD, SERIAL_8N1, LORA_RX_PIN, LORA_TX_PIN);
    Serial.println("LoRa UART2 ready on TX=14 RX=15");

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
    // Reconfigure Serial2 for sonar reading (RX=39)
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
            delay(10);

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
            if (incomingChar == '\r') break;
            sensorData += incomingChar;
        }

        Serial.print("Raw Data: ");
        Serial.println(sensorData);

        if (sensorData.startsWith("R") && sensorData.length() == 5)
        {
            String rangeStr = sensorData.substring(1);
            rangeValue = rangeStr.toInt();

            if (rangeValue == 300 || rangeValue == 500) continue;
            if (rangeValue == 5000 || rangeValue == 9999) continue;

            if (rangeValue != 0)
            {
                Sonar_Driver::powerOff();
                sonarUART.end();

                // Reconfigure Serial2 for LoRa TX
                LoRaUART.begin(LORA_BAUD, SERIAL_8N1, LORA_RX_PIN, LORA_TX_PIN);
                return rangeValue;
            }
        }

        delay(100);
    }

    Sonar_Driver::powerOff();
    sonarUART.end();

    // Reconfigure Serial2 for LoRa TX after done
    LoRaUART.begin(LORA_BAUD, SERIAL_8N1, LORA_RX_PIN, LORA_TX_PIN);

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

void Sonar_Driver::forwardToLoRa(String json)
{
    LoRaUART.println(json);
    Serial.print("Forwarded to T3 LoRa: ");
    Serial.println(json);
}

String Sonar_Driver::getName() const
{
    return _sensorName;
}

void Sonar_Driver::powerOff()
{
    digitalWrite(_sensorPowerPin, LOW);
}
