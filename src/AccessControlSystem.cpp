#include "AccessControlSystem.h"

AccessControlSystem::AccessControlSystem() {
    database = new Database();
    doorModule = nullptr;
    entryModule = nullptr;
    exitModule = nullptr;
}

AccessControlSystem::~AccessControlSystem() {
    delete database;
    delete doorModule;
    delete entryModule;
    delete exitModule;
}

void AccessControlSystem::begin() {
    Serial.begin(115200);
    delay(1000);
    
    Serial.println("\n=== ACCESS CONTROL SYSTEM ===");
    
    // Инициализация базы данных
    database->begin();
    
    // Добавляем тестовых пользователей
    database->addUser("A1B2C3D4", "1234", "Admin User");
    database->addUser("E5F6G7H8", "5678", "Test User");
    database->addUser("TEST1234", "0000", "Guest");
    
    // Создание модулей с НОВЫМ конструктором (5 параметров)
    entryModule = new IdentificationModule(5, 4, 22, 21, true);   // ssPin, rstPin, sdaPin, sclPin, isEntry
    exitModule = new IdentificationModule(15, 2, 26, 25, false);  // ssPin, rstPin, sdaPin, sclPin, isEntry
    
    // Door module (buzzer, redLed, greenLed, servoPin)
    doorModule = new DoorModule(25, 27, 26, 13);
    
    // Инициализация модулей
    entryModule->begin();
    exitModule->begin();
    doorModule->begin();
    
    // Настройка callback'ов
    setupCallbacks();
    
    Serial.println("System initialized successfully!");
    Serial.println("Ready to accept cards...");
}

void AccessControlSystem::loop() {
    entryModule->loop();
    exitModule->loop();
    doorModule->loop();
}

void AccessControlSystem::setupCallbacks() {
    // Callback для входа
    entryModule->setOnCardReadCallback([this](String cardId, bool isEntry) {
        handleCardRead(cardId, isEntry);
    });
    
    entryModule->setOnPasswordEnteredCallback([this](String password, bool isEntry) {
        handlePasswordEntered(password, isEntry);
    });
    
    // Callback для выхода
    exitModule->setOnCardReadCallback([this](String cardId, bool isEntry) {
        handleCardRead(cardId, isEntry);
    });
    
    exitModule->setOnPasswordEnteredCallback([this](String password, bool isEntry) {
        handlePasswordEntered(password, isEntry);
    });
}

void AccessControlSystem::handleCardRead(String cardId, bool isEntry) {
    Serial.print("Card read from ");
    Serial.println(isEntry ? "ENTRY" : "EXIT");
    Serial.print("Card ID: ");
    Serial.println(cardId);
    
    User* user = database->getUserByCardId(cardId);
    
    if (user != nullptr) {
        if (user->isBlocked) {
            Serial.println("User is BLOCKED!");
            doorModule->triggerAlarm();
            
            if (isEntry) {
                entryModule->displayAccessDenied();
            } else {
                exitModule->displayAccessDenied();
            }
            return;
        }
        
        // Проверяем статус пользователя
        bool isInside = database->isUserInside(cardId);
        
        if (isEntry) {
            // Вход
            if (!isInside) {
                // Пользователь снаружи - разрешаем вход
                database->setUserInside(cardId, true);
                doorModule->unlockDoor();
                entryModule->displayAccessGranted();
                entryModule->displayInsideStatus(true);
                
                Serial.print("Access GRANTED for: ");
                Serial.println(user->name);
                Serial.println("User entered the building");
            } else {
                // Пользователь уже внутри
                Serial.print("User ");
                Serial.print(user->name);
                Serial.println(" is already INSIDE");
                
                entryModule->displayStatus("Already inside");
            }
        } else {
            // Выход
            if (isInside) {
                // Пользователь внутри - разрешаем выход
                database->setUserInside(cardId, false);
                doorModule->unlockDoor();
                exitModule->displayAccessGranted();
                exitModule->displayInsideStatus(false);
                
                Serial.print("Access GRANTED for: ");
                Serial.println(user->name);
                Serial.println("User exited the building");
            } else {
                // Пользователь снаружи
                Serial.print("User ");
                Serial.print(user->name);
                Serial.println(" is already OUTSIDE");
                
                exitModule->displayStatus("Already outside");
            }
        }
    } else {
        // Карта не найдена
        Serial.println("Card NOT FOUND in database!");
        doorModule->triggerAlarm();
        
        if (isEntry) {
            entryModule->displayAccessDenied();
        } else {
            exitModule->displayAccessDenied();
        }
    }
    
    delay(1000);
    doorModule->lockDoor();
}

void AccessControlSystem::handlePasswordEntered(String password, bool isEntry) {
    Serial.print("Password entered from ");
    Serial.println(isEntry ? "ENTRY" : "EXIT");
    Serial.print("Password: ");
    Serial.println(password);
    
    User* user = database->getUserByPassword(password);
    
    if (user != nullptr) {
        if (user->isBlocked) {
            Serial.println("User is BLOCKED!");
            doorModule->triggerAlarm();
            
            if (isEntry) {
                entryModule->displayAccessDenied();
            } else {
                exitModule->displayAccessDenied();
            }
            return;
        }
        
        bool isInside = database->isUserInsideByPassword(password);
        
        if (isEntry) {
            if (!isInside) {
                database->setUserInsideByPassword(password, true);
                doorModule->unlockDoor();
                entryModule->displayAccessGranted();
                entryModule->displayInsideStatus(true);
                
                Serial.print("Access GRANTED for: ");
                Serial.println(user->name);
            } else {
                Serial.print("User ");
                Serial.print(user->name);
                Serial.println(" is already INSIDE");
                entryModule->displayStatus("Already inside");
            }
        } else {
            if (isInside) {
                database->setUserInsideByPassword(password, false);
                doorModule->unlockDoor();
                exitModule->displayAccessGranted();
                exitModule->displayInsideStatus(false);
                
                Serial.print("Access GRANTED for: ");
                Serial.println(user->name);
            } else {
                Serial.print("User ");
                Serial.print(user->name);
                Serial.println(" is already OUTSIDE");
                exitModule->displayStatus("Already outside");
            }
        }
    } else {
        Serial.println("Invalid password!");
        doorModule->triggerAlarm();
        
        if (isEntry) {
            entryModule->displayAccessDenied();
        } else {
            exitModule->displayAccessDenied();
        }
    }
    
    delay(1000);
    doorModule->lockDoor();
}

void AccessControlSystem::printSystemStatus() {
    Serial.println("\n=== SYSTEM STATUS ===");
    database->printDebug();
    Serial.println("=====================\n");
}