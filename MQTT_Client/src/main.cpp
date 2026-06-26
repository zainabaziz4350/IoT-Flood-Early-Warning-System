

#include <Arduino.h>
#define TINY_GSM_MODEM_A7670
#include "utilities.h"
#include "Sonar_Driver.h"
#include "Hardware_Serial_Instance.h"

#define SerialMon Serial
#define SerialAT Serial1

#define TINY_GSM_DEBUG SerialMon
#define TINY_GSM_USE_GPRS true
#define TINY_GSM_USE_WIFI false

#define GSM_PIN ""

const char apn[] = "connect.mobilinkworld.com";
const char gprsUser[] = "";
const char gprsPass[] = "";

const char wifiSSID[] = "YourSSID";
const char wifiPass[] = "YourWiFiPass";

const char *broker = "mqtt.thingsboard.cloud";
const char *topicTelemetry = "v1/devices/me/telemetry";
const char *topicClientAttributes = "v1/devices/me/attributes";
const char *accessToken = "devacc";

#include <TinyGsmClient.h>
#include <PubSubClient.h>
#include <Ticker.h>

#if TINY_GSM_USE_GPRS && not defined TINY_GSM_MODEM_HAS_GPRS
#undef TINY_GSM_USE_GPRS
#undef TINY_GSM_USE_WIFI
#define TINY_GSM_USE_GPRS false
#define TINY_GSM_USE_WIFI true
#endif

#if TINY_GSM_USE_WIFI && not defined TINY_GSM_MODEM_HAS_WIFI
#undef TINY_GSM_USE_GPRS
#undef TINY_GSM_USE_WIFI
#define TINY_GSM_USE_GPRS true
#define TINY_GSM_USE_WIFI false
#endif

#ifdef DUMP_AT_COMMANDS
#include <StreamDebugger.h>
StreamDebugger debugger(SerialAT, SerialMon);
TinyGsm modem(debugger);
#else
TinyGsm modem(SerialAT);
#endif

TinyGsmClient client(modem);
PubSubClient mqtt(client);


int ledStatus = LOW;
uint32_t lastReconnectAttempt = 0;
uint32_t lastTelemetrySent = 0;

const int TANK_HEIGHT_MM = 780;
const int SENSOR_OFFSET_MM = 40;
int lastValidDistance = -1;

HardwareSerial &HeltecUART = Hardware_Serial_Instance::getInstance();

void sendToHeltec(String json)
{
    HeltecUART.println(json);
    Serial.println("Sent to Heltec: " + json);
}

void mqttCallback(char *topic, byte *payload, unsigned int len)
{
    SerialMon.print("Message arrived [");
    SerialMon.print(topic);
    SerialMon.print("]: ");
    SerialMon.write(payload, len);
    SerialMon.println();
}

void querySharedAttributes()
{
    Serial.println("Querying shared attributes...");
    if (mqtt.publish("v1/devices/me/attributes/request/1", "{\"sharedKeys\":\"inter,sendSmsTo,resetFunc,gpsFunctionality,smsFunctionality\"}"))
    {
        Serial.println("Shared attributes query sent.");
        mqtt.loop();
    }
    else
    {
        Serial.println("Failed to send shared attributes query.");
    }
}

boolean mqttConnect()
{
    SerialMon.print("Connecting to ");
    SerialMon.print(broker);

    boolean status = mqtt.connect("esp32Client", accessToken, NULL);

    if (status == false)
    {
        SerialMon.println(" fail");
        return false;
    }

    SerialMon.println(" success");

    String payload = "{\"IMEI\":862771072417481}";
    mqtt.publish(topicClientAttributes, payload.c_str());
    querySharedAttributes();

    return mqtt.connected();
}

void setup()
{
    Serial.begin(115200);
    delay(1000);

    HeltecUART.begin(115200, SERIAL_8N1, 15, 14);
    Serial.println("UART to Heltec started on RX=15 TX=14");


#ifdef BOARD_POWERON_PIN
    pinMode(BOARD_POWERON_PIN, OUTPUT);
    digitalWrite(BOARD_POWERON_PIN, HIGH);
#endif

#ifdef MODEM_RESET_PIN
    pinMode(MODEM_RESET_PIN, OUTPUT);
    digitalWrite(MODEM_RESET_PIN, !MODEM_RESET_LEVEL);
    delay(100);
    digitalWrite(MODEM_RESET_PIN, MODEM_RESET_LEVEL);
    delay(2600);
    digitalWrite(MODEM_RESET_PIN, !MODEM_RESET_LEVEL);
#endif

    pinMode(BOARD_PWRKEY_PIN, OUTPUT);
    digitalWrite(BOARD_PWRKEY_PIN, LOW);
    delay(100);
    digitalWrite(BOARD_PWRKEY_PIN, HIGH);
    delay(1000);
    digitalWrite(BOARD_PWRKEY_PIN, LOW);

    SerialAT.begin(115200, SERIAL_8N1, MODEM_RX_PIN, MODEM_TX_PIN);

    Serial.println("Start modem...");
    delay(3000);

    DBG("Initializing modem...");
    if (!modem.init())
    {
        DBG("Failed to restart modem, delaying 10s and retrying");
        return;
    }

    String name = modem.getModemName();
    DBG("Modem Name:", name);

    String modemInfo = modem.getModemInfo();
    DBG("Modem Info:", modemInfo);

#if TINY_GSM_USE_GPRS
    if (GSM_PIN && modem.getSimStatus() != 3)
    {
        modem.simUnlock(GSM_PIN);
    }
#endif

#if TINY_GSM_USE_WIFI
    SerialMon.print(F("Setting SSID/password..."));
    if (!modem.networkConnect(wifiSSID, wifiPass))
    {
        SerialMon.println(" fail");
        delay(10000);
        return;
    }
    SerialMon.println(" success");
#endif

#if TINY_GSM_USE_GPRS && defined TINY_GSM_MODEM_XBEE
    modem.gprsConnect(apn, gprsUser, gprsPass);
#endif

    SerialMon.print("Waiting for network...");
    if (!modem.waitForNetwork())
    {
        SerialMon.println(" fail");
        delay(10000);
        return;
    }

    SerialMon.println(" success");

    if (modem.isNetworkConnected())
    {
        SerialMon.println("Network connected");
    }

#if TINY_GSM_USE_GPRS
    SerialMon.print(F("Connecting to "));
    SerialMon.print(apn);
    if (!modem.gprsConnect(apn, gprsUser, gprsPass))
    {
        SerialMon.println(" fail");
        delay(10000);
        return;
    }

    SerialMon.println(" success");

    if (modem.isGprsConnected())
    {
        SerialMon.println("GPRS connected");
    }
#endif

    mqtt.setServer(broker, 1883);
    mqtt.setCallback(mqttCallback);
}

void loop()
{
    if (!modem.isNetworkConnected())
    {
        SerialMon.println("Network disconnected");

        if (!modem.waitForNetwork(180000L, true))
        {
            SerialMon.println(" fail");
            delay(10000);
            return;
        }

        if (modem.isNetworkConnected())
        {
            SerialMon.println("Network re-connected");
        }

#if TINY_GSM_USE_GPRS
        if (!modem.isGprsConnected())
        {
            SerialMon.println("GPRS disconnected!");
            SerialMon.print(F("Connecting to "));
            SerialMon.print(apn);

            if (!modem.gprsConnect(apn, gprsUser, gprsPass))
            {
                SerialMon.println(" fail");
                delay(10000);
                return;
            }

            if (modem.isGprsConnected())
            {
                SerialMon.println("GPRS reconnected");
            }
        }
#endif
    }

    if (!mqtt.connected())
    {
        SerialMon.println("=== MQTT NOT CONNECTED ===");

        uint32_t t = millis();

        if (t - lastReconnectAttempt > 10000L)
        {
            lastReconnectAttempt = t;

            if (mqttConnect())
            {
                lastReconnectAttempt = 0;
            }
        }

        delay(100);
        return;
    }

    mqtt.loop();

    if (millis() - lastTelemetrySent > 2000)
    {
        lastTelemetrySent = millis();
        Sonar_Driver sonar("distance1_mm", 2, 9600, 39, 5);
        sonar.begin();

        int distance = sonar.readValue();
        sonar.~Sonar_Driver();

        if (distance == -1)
        {
            delay(100);
            distance = sonar.readValue();
                    sonar.~Sonar_Driver();

        }

        if (distance != -1)
        {
            lastValidDistance = distance;
        }
        else
        {
            distance = lastValidDistance;
        }

        if (distance != -1)
        {
            int correctedDistance = distance - SENSOR_OFFSET_MM;

            if (correctedDistance < 0)
            {
                correctedDistance = 0;
            }

            int waterLevel = TANK_HEIGHT_MM - correctedDistance;

            if (waterLevel < 0)
            {
                waterLevel = 0;
            }

            if (waterLevel > TANK_HEIGHT_MM)
            {
                waterLevel = TANK_HEIGHT_MM;
            }

            int percentage = (waterLevel * 100) / TANK_HEIGHT_MM;

            Serial.printf("Raw: %d mm | Corrected: %d mm | Water Level: %d mm | %d%%\n",
                          distance, correctedDistance, waterLevel, percentage);

            String payload = "{";
            payload += "\"distance_mm\":" + String(correctedDistance) + ",";
            payload += "\"water_level_mm\":" + String(waterLevel) + ",";
            payload += "\"water_level_percent\":" + String(percentage);
            payload += "}";

            
            

            

            if(mqtt.publish(topicTelemetry, payload.c_str()))
            {
                Serial.print("Message published successfully");
                mqtt.loop();
                mqtt.disconnect();
             

            }
            else
            {
                Serial.print("Failed to published message");
            }

                

            sendToHeltec(payload);
        }
    }

}

#ifndef TINY_GSM_FORK_LIBRARY
#error "No correct definition detected, Please copy all the [lib directories](https://github.com/Xinyuan-LilyGO/LilyGO-T-A76XX/tree/main/lib) to the arduino libraries directory , See README"
#endif