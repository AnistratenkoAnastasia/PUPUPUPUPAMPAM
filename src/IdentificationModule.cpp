#include "IdentificationModule.h"

IdentificationModule::IdentificationModule(uint8_t ssPin, uint8_t rstPin,
                                           uint8_t sdaPin, uint8_t sclPin,
                                           bool isEntrySide)
    : ssPin(ssPin), rstPin(rstPin), isEntrySide(isEntrySide) {
    
    // Инициализация пинов клавиатуры
    if (isEntrySide) {
        byte entryRows[NUM_ROWS] = {33, 32, 35, 34};
        byte entryCols[NUM_COLS] = {14, 27, 26, 25};
        for (int i = 0; i < NUM_ROWS; i++) rowPins[i] = entryRows[i];
        for (int i = 0; i < NUM_COLS; i++) colPins[i] = entryCols[i];
    } else {
        byte exitRows[NUM_ROWS] = {21, 22, 23, 24};
        byte exitCols[NUM_COLS] = {12, 13, 17, 16};
        for (int i = 0; i < NUM_ROWS; i++) rowPins[i] = exitRows[i];
        for (int i = 0; i < NUM_COLS; i++) colPins[i] = exitCols[i];
    }
    
    // Матрица клавиш
    char defaultKeys[NUM_ROWS][NUM_COLS] = {
        {'1','2','3','A'},
        {'4','5','6','B'},
        {'7','8','9','C'},
        {'*','0','#','D'}
    };
    for (int i = 0; i < NUM_ROWS; i++) {
        for (int j = 0; j < NUM_COLS; j++) {
            keys[i][j] = defaultKeys[i][j];
        }
    }
    
    rfid = new MFRC522(ssPin, rstPin);
    keypad = new Keypad(makeKeymap(keys), rowPins, colPins, NUM_ROWS, NUM_COLS);
    display = new Adafruit_SSD1306(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);
}

IdentificationModule::~IdentificationModule() {
    delete rfid;
    delete keypad;
    delete display;
}

void IdentificationModule::begin() {
    SPI.begin();
    rfid->PCD_Init();
    
    Serial.print("[MODULE] RFID Reader ");
    Serial.println(isEntrySide ? "Entry" : "Exit");
    
    if (!display->begin(SSD1306_SWITCHCAPVCC, SCREEN_ADDRESS)) {
        Serial.println("[MODULE] SSD1306 failed");
        return;
    }
    
    display->clearDisplay();
    display->setTextColor(SSD1306_WHITE);
    display->setTextSize(1);
    displayWelcome();
    
    Serial.print("[MODULE] ");
    Serial.println(isEntrySide ? "Entry" : "Exit");
    Serial.println(" initialized");
}

void IdentificationModule::loop() {
    if (isCardPresent()) {
        String cardId = getCardUID();
        if (cardId.length() > 0 && onCardRead) {
            onCardRead(cardId, isEntrySide);
        }
        delay(500);
    }
    
    char key = keypad->getKey();
    if (key != NO_KEY && onPasswordEntered) {
        String password = readPassword(4);
        if (password.length() > 0) {
            onPasswordEntered(password, isEntrySide);
        }
    }
}

String IdentificationModule::readCard() {
    if (!rfid->PICC_IsNewCardPresent() || !rfid->PICC_ReadCardSerial()) {
        return "";
    }
    
    String uid = "";
    for (byte i = 0; i < rfid->uid.size; i++) {
        if (rfid->uid.uidByte[i] < 0x10) uid += "0";
        uid += String(rfid->uid.uidByte[i], HEX);
    }
    uid.toUpperCase();
    
    rfid->PICC_HaltA();
    rfid->PCD_StopCrypto1();
    
    return uid;
}

bool IdentificationModule::isCardPresent() {
    return rfid->PICC_IsNewCardPresent();
}

String IdentificationModule::getCardUID() {
    return readCard();
}

char IdentificationModule::getKey() {
    return keypad->getKey();
}

String IdentificationModule::readPassword(int length) {
    String password = "";
    unsigned long startTime = millis();
    const unsigned long timeout = 10000;
    
    displayPromptPassword();
    
    while (password.length() < (size_t)length && (millis() - startTime) < timeout) {
        char key = keypad->getKey();
        
        if (key != NO_KEY) {
            if (key >= '0' && key <= '9') {
                password += key;
                display->clearDisplay();
                display->setCursor(0, 0);
                display->print("Password: ");
                
                for (size_t i = 0; i < password.length(); i++) {
                    display->print("*");
                }
                display->display();
            }
        }
        delay(50);
    }
    
    return password;
}

void IdentificationModule::displayStatus(String message) {
    display->clearDisplay();
    display->setCursor(0, 0);
    display->println(isEntrySide ? "ENTRY" : "EXIT");
    display->setCursor(0, 10);
    display->println(message);
    display->display();
}

void IdentificationModule::displayWelcome() {
    display->clearDisplay();
    display->setCursor(0, 0);
    display->println("ACCESS CONTROL");
    display->setCursor(0, 10);
    display->println("Scan card");
    display->display();
}

void IdentificationModule::displayPromptPassword() {
    display->clearDisplay();
    display->setCursor(0, 0);
    display->println("Enter PIN:");
    display->display();
}

void IdentificationModule::displayAccessGranted() {
    display->clearDisplay();
    display->setCursor(0, 0);
    display->println("ACCESS");
    display->setCursor(0, 10);
    display->println("GRANTED");
    display->display();
    delay(2000);
    displayWelcome();
}

void IdentificationModule::displayAccessDenied() {
    display->clearDisplay();
    display->setCursor(0, 0);
    display->println("ACCESS");
    display->setCursor(0, 10);
    display->println("DENIED");
    display->display();
    delay(2000);
    displayWelcome();
}

void IdentificationModule::displayInsideStatus(bool isInside) {
    display->clearDisplay();
    display->setCursor(0, 0);
    display->println("Status:");
    display->setCursor(0, 10);
    display->print(isInside ? "INSIDE" : "OUTSIDE");
    display->display();
}

void IdentificationModule::setOnCardReadCallback(std::function<void(String, bool)> callback) {
    onCardRead = callback;
}

void IdentificationModule::setOnPasswordEnteredCallback(std::function<void(String, bool)> callback) {
    onPasswordEntered = callback;
}

void IdentificationModule::setOnStatusUpdateCallback(std::function<void(String, bool)> callback) {
    onStatusUpdate = callback;
}

void IdentificationModule::setSide(bool isEntry) {
    isEntrySide = isEntry;
}