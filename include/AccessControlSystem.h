#ifndef ACCESS_CONTROL_SYSTEM_H
#define ACCESS_CONTROL_SYSTEM_H

#include <Arduino.h>
#include <ESP32Servo.h>
#include "IdentificationModule.h"
#include "DoorModule.h"
#include "Database.h"

class AccessControlSystem {
private:
    Database* database;
    IdentificationModule* entryModule;
    IdentificationModule* exitModule;
    DoorModule* doorModule;
    
    void handleCardRead(String cardId, bool isEntry);
    void handlePasswordEntered(String password, bool isEntry);
    void setupCallbacks(); 
    
public:
    AccessControlSystem();
    ~AccessControlSystem();
    
    void begin();
    void loop();
    void printSystemStatus();
};

#endif