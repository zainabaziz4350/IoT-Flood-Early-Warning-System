// // #include <Arduino.h>
// // #include <SPI.h>
// // #include <RadioLib.h>

// // // ==========================================
// // // 1. LILYGO UART SETTINGS
// // // ==========================================
// // #define LILYGO_RX_PIN  48
// // #define LILYGO_TX_PIN  47
// // #define BAUD_RATE      115200
// // HardwareSerial LilyGoUART(1);

// // // ==========================================
// // // 2. HELTEC V3 LORA PINS & SPI
// // // ==========================================
// // #define RADIO_SCLK_PIN 9
// // #define RADIO_MISO_PIN 11
// // #define RADIO_MOSI_PIN 10
// // #define RADIO_CS_PIN   8
// // #define RADIO_DIO1_PIN 14
// // #define RADIO_RST_PIN  12
// // #define RADIO_BUSY_PIN 13

// // SX1262 radio = new Module(RADIO_CS_PIN, RADIO_DIO1_PIN, RADIO_RST_PIN, RADIO_BUSY_PIN);

// // // ==========================================
// // // 3. LORAWAN SETTINGS & KEYS (TTN)
// // // ==========================================
// // LoRaWANNode node(&radio, &AU915, 2);

// // uint64_t joinEUI = 0x0000000000000000;
// // uint64_t devEUI  = 0x70B3D57ED007737A;
// // uint8_t appKey[] = { 0x2A, 0xD5, 0xE2, 0x30, 0x97, 0xF5, 0x42, 0x30,
// //                      0xD9, 0xBF, 0x3C, 0x6B, 0xC3, 0x3D, 0xBD, 0x02 };
// // uint8_t nwkKey[] = { 0x2A, 0xD5, 0xE2, 0x30, 0x97, 0xF5, 0x42, 0x30,
// //                      0xD9, 0xBF, 0x3C, 0x6B, 0xC3, 0x3D, 0xBD, 0x02 };

// // // Buffer declared globally so loop() can accumulate strings
// // String uartBuffer = "";

// // void setup() {
// //     Serial.begin(115200);
// //     while (!Serial) delay(10);
// //     delay(2000);

// //     Serial.println("=== HELTEC LORAWAN NODE STARTED ===");

// //     LilyGoUART.begin(BAUD_RATE, SERIAL_8N1, LILYGO_RX_PIN, LILYGO_TX_PIN);
// //     Serial.println("UART connected to LilyGo.");

// //     SPI.begin(RADIO_SCLK_PIN, RADIO_MISO_PIN, RADIO_MOSI_PIN, RADIO_CS_PIN);

// //     Serial.print("Initializing radio... ");
// //     int state = radio.begin();
// //     if (state != RADIOLIB_ERR_NONE) {
// //         Serial.print("FAILED: "); Serial.println(state);
// //         while (true);
// //     }
// //     Serial.println("OK");

// //     // 🔥 THE FIX: Tell the radio to forget the broken session
// //     node.clearSession(); 

// //     // Retry join up to 5 times
// //     int joinAttempts = 0;
// //     int joinState = -1;
// //     while (joinAttempts < 5 && joinState != RADIOLIB_ERR_NONE) {
// //         joinAttempts++;
// //         Serial.print("Join attempt ");
// //         Serial.print(joinAttempts);
// //         Serial.println("/5...");

// //         joinState = node.beginOTAA(joinEUI, devEUI, nwkKey, appKey);

// //         if (joinState == RADIOLIB_ERR_NONE) {
// //             Serial.println(">>> JOINED TTN SUCCESSFULLY! <<<");
// //         } else {
// //             Serial.print("Failed, code: ");
// //             Serial.println(joinState);
// //             Serial.println("Waiting 10s before retry...");
// //             delay(10000);
// //         }
// //     }

// //     if (joinState != RADIOLIB_ERR_NONE) {
// //         Serial.println("All join attempts failed. Check AppKey and gateway.");
// //         while (true);
// //     }
// // }

// // void loop() {
// //     // 1. Accumulate incoming UART bytes into buffer and ECHO them to the screen
// //     while (LilyGoUART.available()) {
// //         char c = LilyGoUART.read();
// //         Serial.print(c); 
// //         uartBuffer += c;
// //     }

// //     // 2. Find the first opening bracket '{'
// //     int start = uartBuffer.indexOf('{');
    
// //     // If we found an opening bracket, but there is garbage before it, delete the garbage
// //     if (start > 0) {
// //         uartBuffer = uartBuffer.substring(start);
// //         start = 0; // The '{' is now cleanly at the very beginning (index 0)
// //     }

// //     // 3. If there is no '{' at all and the buffer is huge, clear it out
// //     if (start == -1 && uartBuffer.length() > 100) {
// //         uartBuffer = "";
// //     }

// //     // 4. Now process the complete JSON object
// //     if (start != -1) {
// //         int end = uartBuffer.indexOf('}');

// //         if (end != -1 && end > start) {
// //             // Extract the perfect JSON string
// //             String jsonMsg = uartBuffer.substring(start, end + 1);
// //             uartBuffer = uartBuffer.substring(end + 1); // Keep any remainder for the next loop

// //             Serial.println(); // Add a line break for neatness
// //             Serial.print("[CAUGHT JSON] ");
// //             Serial.println(jsonMsg);
// //             Serial.println("Transmitting to TTN...");

// //             // Send to TTN
// //             int state = node.sendReceive((uint8_t*)jsonMsg.c_str(), jsonMsg.length());

// //             if (state == RADIOLIB_ERR_NONE) {
// //                 Serial.println("Sent successfully!");
// //             } else if (state == RADIOLIB_ERR_NETWORK_NOT_JOINED) {
// //                 Serial.println("Session lost, rejoining TTN...");
// //                 node.clearSession(); 
// //                 node.beginOTAA(joinEUI, devEUI, nwkKey, appKey);
// //             } else {
// //                 Serial.print("Send failed, code: ");
// //                 Serial.println(state);
// //             }

// //             // TTN fair use policy
// //             Serial.println("Waiting 30s (TTN fair use policy)...");
// //             delay(30000);
// //         }
// //     }

// //     delay(10);
// // } 
// #include <Arduino.h>
// #include <SPI.h>
// #include <RadioLib.h>

// // ==========================================
// // 1. LILYGO UART SETTINGS
// // ==========================================
// #define LILYGO_RX_PIN  48
// #define LILYGO_TX_PIN  47
// #define BAUD_RATE      115200
// HardwareSerial LilyGoUART(1);

// // ==========================================
// // 2. HELTEC V3 LORA PINS & SPI
// // ==========================================
// #define RADIO_SCLK_PIN 9
// #define RADIO_MISO_PIN 11
// #define RADIO_MOSI_PIN 10
// #define RADIO_CS_PIN   8
// #define RADIO_DIO1_PIN 14
// #define RADIO_RST_PIN  12
// #define RADIO_BUSY_PIN 13

// SX1262 radio = new Module(RADIO_CS_PIN, RADIO_DIO1_PIN, RADIO_RST_PIN, RADIO_BUSY_PIN);

// // ==========================================
// // 3. LORAWAN SETTINGS (TTN - FIXED)
// // ==========================================
// LoRaWANNode node(&radio, &AU915, 2);

// // ✅ FROM TTN (MATCHED EXACTLY)
// uint64_t joinEUI = 0x0000000000000000;
// uint64_t devEUI  = 0x70B3D57ED00773C6;

// uint8_t appKey[] = { 
//   0xCF, 0x2C, 0x8D, 0x84,
//   0xF9, 0x37, 0x94, 0xC7,
//   0x5D, 0x6F, 0xE6, 0x3C,
//   0x0A, 0xC8, 0xD6, 0x07
// };

// // TTN v3 requires both keys same
// uint8_t nwkKey[] = { 
//   0xCF, 0x2C, 0x8D, 0x84,
//   0xF9, 0x37, 0x94, 0xC7,
//   0x5D, 0x6F, 0xE6, 0x3C,
//   0x0A, 0xC8, 0xD6, 0x07
// };

// // ==========================================
// String uartBuffer = "";

// // ==========================================
// void setup() {
//     Serial.begin(115200);
//     while (!Serial) delay(10);
//     delay(2000);

//     Serial.println("=== HELTEC LORAWAN NODE STARTED ===");

//     LilyGoUART.begin(BAUD_RATE, SERIAL_8N1, LILYGO_RX_PIN, LILYGO_TX_PIN);
//     Serial.println("UART connected to LilyGo.");

//     SPI.begin(RADIO_SCLK_PIN, RADIO_MISO_PIN, RADIO_MOSI_PIN, RADIO_CS_PIN);

//     Serial.print("Initializing radio... ");
//     int state = radio.begin();
//     if (state != RADIOLIB_ERR_NONE) {
//         Serial.print("FAILED: "); Serial.println(state);
//         while (true);
//     }
//     Serial.println("OK");

//     // 🔥 Clear old broken session
//     node.clearSession();

//     // ==========================================
//     // JOIN TTN (RETRY LOGIC)
//     // ==========================================
//     int joinAttempts = 0;
//     int joinState = -1;

//     while (joinAttempts < 5 && joinState != RADIOLIB_ERR_NONE) {
//         joinAttempts++;

//         Serial.print("Join attempt ");
//         Serial.print(joinAttempts);
//         Serial.println("/5...");

//         joinState = node.beginOTAA(joinEUI, devEUI, nwkKey, appKey);

//         if (joinState == RADIOLIB_ERR_NONE) {
//             Serial.println(">>> JOINED TTN SUCCESSFULLY! <<<");
//         } else {
//             Serial.print("Join failed, code: ");
//             Serial.println(joinState);
//             Serial.println("Retrying in 10s...");
//             delay(10000);
//         }
//     }

//     if (joinState != RADIOLIB_ERR_NONE) {
//         Serial.println("❌ ALL JOIN ATTEMPTS FAILED");
//         while (true);
//     }
// }

// // ==========================================
// void loop() {

//     // READ UART FROM LILYGO
//     while (LilyGoUART.available()) {
//         char c = LilyGoUART.read();
//         Serial.print(c);
//         uartBuffer += c;
//     }

//     int start = uartBuffer.indexOf('{');

//     // Remove garbage before JSON
//     if (start > 0) {
//         uartBuffer = uartBuffer.substring(start);
//         start = 0;
//     }

//     // Prevent overflow
//     if (start == -1 && uartBuffer.length() > 100) {
//         uartBuffer = "";
//     }

//     // PROCESS JSON
//     if (start != -1) {
//         int end = uartBuffer.indexOf('}');

//         if (end != -1 && end > start) {

//             String jsonMsg = uartBuffer.substring(start, end + 1);
//             uartBuffer = uartBuffer.substring(end + 1);

//             Serial.println();
//             Serial.print("[CAUGHT JSON] ");
//             Serial.println(jsonMsg);

//             Serial.println("Transmitting to TTN...");

//             int state = node.sendReceive((uint8_t*)jsonMsg.c_str(), jsonMsg.length());

//             if (state == RADIOLIB_ERR_NONE) {
//                 Serial.println("✅ SENT SUCCESSFULLY!");
//             } 
//             else if (state == RADIOLIB_ERR_NETWORK_NOT_JOINED) {
//                 Serial.println("⚠️ Session lost, rejoining...");

//                 node.clearSession();
//                 node.beginOTAA(joinEUI, devEUI, nwkKey, appKey);
//             } 
//             else {
//                 Serial.print("❌ Send failed, code: ");
//                 Serial.println(state);
//             }

//             // TTN Fair Use Policy
//             Serial.println("⏳ Waiting 30s...");
//             delay(30000);
//         }
//     }

//     delay(10);
// }
#include "Arduino.h"
#include "LoRaWan_APP.h"

uint8_t devEui[] = { 0x70, 0xB3, 0xD5, 0x7E, 0xD0, 0x06, 0x53, 0xC8 };
uint8_t appEui[] = { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 };
uint8_t appKey[] = { 
  0x74, 0xD6, 0x6E, 0x63, 0x45, 0x82, 0x48, 0x27,
  0xFE, 0xC5, 0xB7, 0x70, 0xBA, 0x2B, 0x50, 0x45 
};

uint8_t nwkSKey[] = { 
  0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
  0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00 
};

uint8_t appSKey[] = { 
  0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
  0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00 
};

uint32_t devAddr = (uint32_t)0x007e6ae1;

uint16_t userChannelsMask[6] = { 0xFF00,0x0000,0x0000,0x0000,0x0000,0x0000 };

LoRaMacRegion_t loraWanRegion = LORAMAC_REGION_AU915;
DeviceClass_t loraWanClass = CLASS_A;

uint32_t appTxDutyCycle = 15000;
bool overTheAirActivation = true;
bool loraWanAdr = true;
bool isTxConfirmed = false;
uint8_t appPort = 2;
uint8_t confirmedNbTrials = 4;

static void prepareTxFrame(uint8_t port) {
  const char *message = "hello";

  appDataSize = strlen(message);

  for (uint8_t i = 0; i < appDataSize; i++) {
    appData[i] = message[i];
  }

  Serial.print("[LoRa] Sending: ");
  Serial.println(message);
}

void setup() {
  Serial.begin(115200);
  Mcu.begin(0, 0);

  deviceState = DEVICE_STATE_INIT;

  Serial.println("[Boot] Heltec LoRaWAN hello sender ready");
}

void loop() {
  switch (deviceState) {
    case DEVICE_STATE_INIT:
      LoRaWAN.init(loraWanClass, loraWanRegion);
      LoRaWAN.setDefaultDR(3);
      deviceState = DEVICE_STATE_JOIN;
      break;

    case DEVICE_STATE_JOIN:
      LoRaWAN.join();
      break;

    case DEVICE_STATE_SEND:
      prepareTxFrame(appPort);
      LoRaWAN.send();
      deviceState = DEVICE_STATE_CYCLE;
      break;

    case DEVICE_STATE_CYCLE:
      txDutyCycleTime = appTxDutyCycle + randr(-APP_TX_DUTYCYCLE_RND, APP_TX_DUTYCYCLE_RND);
      LoRaWAN.cycle(txDutyCycleTime);
      deviceState = DEVICE_STATE_SLEEP;
      break;

    case DEVICE_STATE_SLEEP:
      LoRaWAN.sleep(loraWanClass);
      break;

    default:
      deviceState = DEVICE_STATE_INIT;
      break;
  }
}
// #include <Arduino.h>
// #include <SPI.h>
// #include <RadioLib.h>

// // ==========================================
// // 1. LILYGO UART SETTINGS
// // ==========================================
// #define LILYGO_RX_PIN  48
// #define LILYGO_TX_PIN  47
// #define BAUD_RATE      115200
// HardwareSerial LilyGoUART(1);

// // ==========================================
// // 2. HELTEC V3 LORA PINS & SPI
// // ==========================================
// #define RADIO_SCLK_PIN 9
// #define RADIO_MISO_PIN 11
// #define RADIO_MOSI_PIN 10
// #define RADIO_CS_PIN   8
// #define RADIO_DIO1_PIN 14
// #define RADIO_RST_PIN  12
// #define RADIO_BUSY_PIN 13

// SX1262 radio = new Module(RADIO_CS_PIN, RADIO_DIO1_PIN, RADIO_RST_PIN, RADIO_BUSY_PIN);

// // ==========================================
// // 3. LORAWAN SETTINGS (AS923)
// // ==========================================
// LoRaWANNode node(&radio, &AS923, 2);

// // ==========================================
// // 4. TTN KEYS
// // ==========================================
// uint64_t joinEUI = 0x0000000000000000;
// uint64_t devEUI  = 0x70B3D57ED00773C8;

// uint8_t appKey[] = {
//   0x12, 0xA4, 0xEB, 0xB1,
//   0x40, 0x25, 0x31, 0x89,
//   0xB5, 0x88, 0xC5, 0xA1,
//   0xA5, 0xC8, 0x8A, 0xBC
// };

// uint8_t nwkKey[] = {
//   0x12, 0xA4, 0xEB, 0xB1,
//   0x40, 0x25, 0x31, 0x89,
//   0xB5, 0x88, 0xC5, 0xA1,
//   0xA5, 0xC8, 0x8A, 0xBC
// };

// String uartBuffer = "";

// void setup() {
//     Serial.begin(115200);
//     delay(2000);

//     Serial.println("=== HELTEC LORAWAN NODE STARTED ===");

//     LilyGoUART.begin(BAUD_RATE, SERIAL_8N1, LILYGO_RX_PIN, LILYGO_TX_PIN);
//     SPI.begin(RADIO_SCLK_PIN, RADIO_MISO_PIN, RADIO_MOSI_PIN, RADIO_CS_PIN);

//     Serial.print("Initializing radio... ");
//     int state = radio.begin();
//     if (state != RADIOLIB_ERR_NONE) {
//         Serial.print("FAILED: ");
//         Serial.println(state);
//         while (true);
//     }
//     Serial.println("OK");

//     node.clearSession();

//     // ==========================================
//     // JOIN TTN (OTAA)
//     // ==========================================
//     Serial.println("Attempting Join...");
    
//     // 🔥 FOLLOWING THE COMPILER NOTE: Only 4 arguments allowed.
//     // The library will handle the frequency scanning automatically.
//     int joinState = node.beginOTAA(joinEUI, devEUI, nwkKey, appKey);

//     if (joinState == RADIOLIB_ERR_NONE) {
//         Serial.println(">>> JOINED TTN SUCCESSFULLY! <<<");
//     } else {
//         Serial.print("Join failed: ");
//         Serial.println(joinState);
//         // If this still gives -1101, move the node further away from gateway
//         while (true); 
//     }
// }

// void loop() {
//     while (LilyGoUART.available()) {
//         char c = LilyGoUART.read();
//         Serial.print(c);
//         uartBuffer += c;
//     }

//     int start = uartBuffer.indexOf('{');
//     if (start > 0) {
//         uartBuffer = uartBuffer.substring(start);
//         start = 0;
//     }
//     if (start == -1 && uartBuffer.length() > 100) {
//         uartBuffer = "";
//     }

//     if (start != -1) {
//         int end = uartBuffer.indexOf('}');
//         if (end != -1 && end > start) {
//             String jsonMsg = uartBuffer.substring(start, end + 1);
//             uartBuffer = uartBuffer.substring(end + 1);

//             Serial.println();
//             Serial.print("[CAUGHT JSON] ");
//             Serial.println(jsonMsg);
//             Serial.println("Transmitting...");

//             // sendReceive(data, length, port, isACK)
//             int state = node.sendReceive((uint8_t*)jsonMsg.c_str(), jsonMsg.length(), 1, false);

//             if (state == RADIOLIB_ERR_NONE) {
//                 Serial.println("✅ SENT SUCCESSFULLY!");
//             } else {
//                 Serial.print("❌ Send failed: ");
//                 Serial.println(state);
//             }

//             Serial.println("⏳ Waiting 30s...");
//             delay(30000);
//         }
//     }
//     delay(10);
// }