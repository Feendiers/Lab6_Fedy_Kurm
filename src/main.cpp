#include <Arduino.h>
#include <BLEDevice.h>
#include <BLEServer.h>
#include <BLEUtils.h>
#include <BLE2902.h>

// UUID BlE-сервиса
char SERVICE_UUID[] = "a879b364-4f89-4875-980c-ed5bd59bcb1e";
char READ_UUID[] = "8f9b0319-4008-4424-ae56-f49517f69e59";
char WRITE_UUID[] = "83a38421-5b0f-4787-ba43-7a2d365b41fe";
char NOTIFY_UUID[] = "d99f817c-d9cf-4c22-b7f0-223039edb560";

// Глобальные переменные 3-x характеристик сервера 
BLECharacteristic *pCharacteristicRead;
BLECharacteristic *pCharacteristicWrite;
BLECharacteristic *pCharacteristicNotify;

bool deviceConnected = false;

// Класс с перегрузкой для пункта 4
class BLESC_new : public BLEServerCallbacks{
    public:

    // Перегрузка функции при подключении
    void onConnect(BLEServer* pServer){
        deviceConnected = true;
        Serial.println("Connected");
    }

    // Перегрузка функции при отключении
    void onDisconnect(BLEServer* pServer){
        deviceConnected = false;
        Serial.println("Disconnected");
        pServer->getAdvertising()->start();
    }

};

// Класс с перегрузкой для пункта 5
class BLECC_new : public BLECharacteristicCallbacks{
    public:

    // Перегрузка метода для чтения
    void onRead(BLECharacteristic* pCharacteristic){
        std::string value = pCharacteristic->getValue();
        Serial.printf("Read: %s\n", value.c_str());
    }

    // Перегрузка метода для записи
    void onWrite(BLECharacteristic* pCharacteristic){
        std::string value = pCharacteristic->getValue();
        Serial.printf("Write: %s\n", value.c_str());
    }

};

// Счетчик
int counter = 0;

void setup() {
    // Инициализация последовательного порта
    Serial.begin(115200);
    // Инициализация BLE-устройства
    BLEDevice::init("Fedyantsev_Kurmaeva_30301");

    // Создание сервера
    BLEServer *pServer = BLEDevice::createServer();
    pServer->setCallbacks(new BLESC_new());

    // Создание сервиса
    BLEService *pService = pServer->createService(SERVICE_UUID);

    // Создание характеристик

    // Read
    pCharacteristicRead = pService->createCharacteristic(
                            READ_UUID,
                            BLECharacteristic::PROPERTY_READ
                        );
    pCharacteristicRead->setValue("Hello from ESP32");

    // Write
    pCharacteristicWrite = pService->createCharacteristic(
                            WRITE_UUID,
                            BLECharacteristic::PROPERTY_WRITE
                            );

    // Notify
    pCharacteristicNotify = pService->createCharacteristic(
                            NOTIFY_UUID,
                            BLECharacteristic::PROPERTY_NOTIFY
                            );

    pCharacteristicNotify->addDescriptor(new BLE2902());

    // callback'и
    pCharacteristicRead->setCallbacks(new BLECC_new());
    pCharacteristicWrite->setCallbacks(new BLECC_new());

    // Запуск сервиса
    pService->start();

    // ===== Advertising =====
    BLEAdvertising *pAdvertising = BLEDevice::getAdvertising();
    pAdvertising->addServiceUUID(SERVICE_UUID);
    pAdvertising->setScanResponse(true);
    pAdvertising->start();

    Serial.println("BLE started");

}

void loop() {
    counter++;

    // обновляем значение Notify
    if (deviceConnected) {
        pCharacteristicNotify->setValue(counter);
        pCharacteristicNotify->notify();
    }

    Serial.println("Notify send");
    Serial.println(counter);

    delay(1000);
}

