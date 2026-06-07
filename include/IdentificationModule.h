#ifndef IDENTIFICATION_MODULE_H
#define IDENTIFICATION_MODULE_H

#include <Arduino.h>
#include <SPI.h>
#include <MFRC522.h>
#include <Keypad.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <functional>  // Для std::function

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 32
#define OLED_RESET    -1
#define SCREEN_ADDRESS 0x3C

class IdentificationModule {
private:
    uint8_t ssPin;
    uint8_t rstPin;
    MFRC522* rfid;
    
    static const uint8_t NUM_ROWS = 4;
    static const uint8_t NUM_COLS = 4;
    
    byte rowPins[NUM_ROWS];
    byte colPins[NUM_COLS];
    char keys[NUM_ROWS][NUM_COLS];
    
    Keypad* keypad;
    Adafruit_SSD1306* display;
    bool isEntrySide;
    
    std::function<void(String, bool)> onCardRead;
    std::function<void(String, bool)> onPasswordEntered;
    std::function<void(String, bool)> onStatusUpdate;
    
public:
    IdentificationModule(uint8_t ssPin, uint8_t rstPin,
                        uint8_t sdaPin, uint8_t sclPin,
                        bool isEntrySide);
    
    ~IdentificationModule();
    
    void begin();
    void loop();
    
    String readCard();
    bool isCardPresent();
    String getCardUID();
    
    char getKey();
    String readPassword(int length = 4);
    
    void displayStatus(String message);
    void displayWelcome();
    void displayPromptPassword();
    void displayAccessGranted();
    void displayAccessDenied();
    void displayInsideStatus(bool isInside);
    
    void setOnCardReadCallback(std::function<void(String, bool)> callback);
    void setOnPasswordEnteredCallback(std::function<void(String, bool)> callback);
    void setOnStatusUpdateCallback(std::function<void(String, bool)> callback);
    
    bool getIsEntrySide() { return isEntrySide; }
    void setSide(bool isEntry);
};

#endif