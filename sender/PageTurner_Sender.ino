#include <BLEDevice.h>
#include <BLEUtils.h>
#include <BLEScan.h>
#include <BLEClient.h>

#define BUTTON_PIN D2

#define SERVICE_UUID        "4fafc201-1fb5-459e-8fcc-c5c9c331914b"
#define CHARACTERISTIC_UUID "beb5483e-36e1-4688-b7f5-ea07361b26a8"

void setup() {
  Serial.begin(115200);

  pinMode(BUTTON_PIN, INPUT_PULLUP);

  BLEDevice::init("PageTurner_Sender");

  Serial.println("BLE Sender ready!");
}

void loop() {

  if (digitalRead(BUTTON_PIN) == LOW) {

    Serial.println("Button pressed!");

    BLEScan *pScan = BLEDevice::getScan();

    pScan->setActiveScan(true);

    Serial.println("Scanning...");

    BLEScanResults *results = pScan->start(5, false);

    for (int i = 0; i < results->getCount(); i++) {

      BLEAdvertisedDevice device =
        results->getDevice(i);

      if (device.haveServiceUUID() &&
          device.isAdvertisingService(
            BLEUUID(SERVICE_UUID))) {

        Serial.println("Receiver found!");

        BLEClient *pClient =
          BLEDevice::createClient();

        if (pClient->connect(&device)) {

          Serial.println("Connected!");

          BLERemoteService *pRemoteService =
            pClient->getService(
              BLEUUID(SERVICE_UUID));

          if (pRemoteService != nullptr) {

            BLERemoteCharacteristic *pRemoteCharacteristic =
              pRemoteService->getCharacteristic(
                BLEUUID(CHARACTERISTIC_UUID));

            if (pRemoteCharacteristic != nullptr) {

              pRemoteCharacteristic->writeValue(
                (uint8_t *)"TURN", 4, false);

              Serial.println("TURN sent!");
            }
          }

          pClient->disconnect();

        } else {

          Serial.println("Connection failed!");
        }

        break;
      }
    }

    pScan->clearResults();

    delay(500);
  }
}
