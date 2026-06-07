#include "DoorModule.h"

DoorModule::DoorModule(uint8_t buzzerPin, uint8_t ledRedPin, 
                       uint8_t ledGreenPin, uint8_t servoPin)
    : buzzerPin(buzzerPin), ledRedPin(ledRedPin), 
      ledGreenPin(ledGreenPin), servoPin(servoPin) {
    isLocked = true;
}

DoorModule::~DoorModule() {
}

void DoorModule::begin() {
    pinMode(buzzerPin, OUTPUT);
    pinMode(ledRedPin, OUTPUT);
    pinMode(ledGreenPin, OUTPUT);
    
    digitalWrite(buzzerPin, LOW);
    digitalWrite(ledRedPin, LOW);
    digitalWrite(ledGreenPin, LOW);
    
    doorServo.attach(servoPin);
    lockDoor();
    
    Serial.println("[DOOR] Initialized");
}

void DoorModule::loop() {
    // Можно добавить автоблокировку по таймеру
}

void DoorModule::lockDoor() {
    doorServo.write(0);
    isLocked = true;
    digitalWrite(ledGreenPin, LOW);
    digitalWrite(ledRedPin, HIGH);
    Serial.println("[DOOR] Locked");
}

void DoorModule::unlockDoor() {
    doorServo.write(90);
    isLocked = false;
    digitalWrite(ledRedPin, LOW);
    digitalWrite(ledGreenPin, HIGH);
    Serial.println("[DOOR] Unlocked");
    
    // Автоблокировка через 3 секунды
    delay(3000);
    lockDoor();
}

void DoorModule::triggerAlarm() {
    Serial.println("[DOOR] ALARM!");
    digitalWrite(ledRedPin, HIGH);
    
    for (int i = 0; i < 3; i++) {
        tone(buzzerPin, 1000, 200);
        delay(300);
    }
    
    noTone(buzzerPin);
    digitalWrite(ledRedPin, LOW);
}