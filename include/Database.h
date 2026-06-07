#ifndef DATABASE_H
#define DATABASE_H

#include <Arduino.h>
#include <vector>

struct User {
    String cardId;
    String password;
    String name;
    bool isBlocked;
    bool isInside;
    
    User() : isBlocked(false), isInside(false) {}
    
    User(String id, String pwd, String userName) 
        : cardId(id), password(pwd), name(userName), 
          isBlocked(false), isInside(false) {}
};

class Database {
private:
    std::vector<User> users;
    
public:
    Database();
    ~Database();
    
    void begin();
    
    // Управление пользователями
    bool addUser(String cardId, String password, String name);
    bool removeUser(String cardId);
    bool blockUser(String cardId);
    bool unblockUser(String cardId);
    
    // Поиск пользователей
    User* getUserByCardId(String cardId);
    User* getUserByPassword(String password);
    
    // Проверка статуса
    bool isUserInside(String cardId);
    bool isUserInsideByPassword(String password);
    bool setUserInside(String cardId, bool isInside);
    bool setUserInsideByPassword(String password, bool isInside);
    
    // Утилиты
    size_t getUserCount();
    void printDebug();
};

#endif