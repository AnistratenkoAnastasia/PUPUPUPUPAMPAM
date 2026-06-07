#include <Arduino.h>
#include "AccessControlSystem.h"

// Глобальный экземпляр системы
AccessControlSystem accessControlSystem;

void setup() {
    // Инициализация всей системы
    accessControlSystem.begin();
}

void loop() {
    // Основной цикл системы
    accessControlSystem.loop();
    
    // Небольшая задержка для стабильности
    delay(10);
}