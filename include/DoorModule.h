#ifndef DOOR_MODULE_H
#define DOOR_MODULE_H

#include <Arduino.h>
#include <ESP32Servo.h>

class DoorModule {
private:
    uint8_t buzzerPin;
    uint8_t ledRedPin;
    uint8_t ledGreenPin;
    uint8_t servoPin;
    
    Servo doorServo;
    bool isLocked;
    
public:
    DoorModule(uint8_t buzzerPin, uint8_t ledRedPin, 
               uint8_t ledGreenPin, uint8_t servoPin);
    ~DoorModule();
    
    void begin();
    void loop();
    
    void lockDoor();
    void unlockDoor();
    void triggerAlarm();
    
    bool getIsLocked() { return isLocked; }
};

#endif