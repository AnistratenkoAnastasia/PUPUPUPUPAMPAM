#include "Database.h"

Database::Database() {
}

Database::~Database() {
}

void Database::begin() {
    Serial.println("[DATABASE] Initialized");
}

bool Database::addUser(String cardId, String password, String name) {
    // Проверка на дубликат
    for (auto& user : users) {
        if (user.cardId == cardId) {
            Serial.println("[DATABASE] User already exists");
            return false;
        }
    }
    
    User newUser(cardId, password, name);
    users.push_back(newUser);
    Serial.print("[DATABASE] Added user: ");
    Serial.println(name);
    return true;
}

bool Database::removeUser(String cardId) {
    for (auto it = users.begin(); it != users.end(); ++it) {
        if (it->cardId == cardId) {
            users.erase(it);
            return true;
        }
    }
    return false;
}

bool Database::blockUser(String cardId) {
    User* user = getUserByCardId(cardId);
    if (user) {
        user->isBlocked = true;
        return true;
    }
    return false;
}

bool Database::unblockUser(String cardId) {
    User* user = getUserByCardId(cardId);
    if (user) {
        user->isBlocked = false;
        return true;
    }
    return false;
}

User* Database::getUserByCardId(String cardId) {
    for (auto& user : users) {
        if (user.cardId == cardId) {
            return &user;
        }
    }
    return nullptr;
}

User* Database::getUserByPassword(String password) {
    for (auto& user : users) {
        if (user.password == password) {
            return &user;
        }
    }
    return nullptr;
}

bool Database::isUserInside(String cardId) {
    User* user = getUserByCardId(cardId);
    return user != nullptr && user->isInside;
}

bool Database::isUserInsideByPassword(String password) {
    User* user = getUserByPassword(password);
    return user != nullptr && user->isInside;
}

bool Database::setUserInside(String cardId, bool isInside) {
    User* user = getUserByCardId(cardId);
    if (user) {
        user->isInside = isInside;
        return true;
    }
    return false;
}

bool Database::setUserInsideByPassword(String password, bool isInside) {
    User* user = getUserByPassword(password);
    if (user) {
        user->isInside = isInside;
        return true;
    }
    return false;
}

size_t Database::getUserCount() {
    return users.size();
}

void Database::printDebug() {
    Serial.println("[DATABASE] Debug Info:");
    Serial.print("Total users: ");
    Serial.println(users.size());
    
    for (const auto& user : users) {
        Serial.print("- ");
        Serial.print(user.name);
        Serial.print(" (");
        Serial.print(user.cardId);
        Serial.print("): ");
        Serial.println(user.isInside ? "INSIDE" : "OUTSIDE");
    }
}