// UserRepository.h

#ifndef USER_REPOSITORY_H
#define USER_REPOSITORY_H

#include <mutex>
#include <optional>
#include <string>

#include <SQLiteCpp/SQLiteCpp.h>

#include "database/Database.h"
#include "database/User.h"

namespace game::server {
class UserRepository {
private:
    Database& db;
    std::mutex mut;

public:
    UserRepository(Database& db);
    bool addUser(const std::string& username, const std::string& passwordHash, const std::string& token);
    std::optional<User> findByUserName(const std::string& username);
    std::optional<User> findByID(int id);
    std::optional<User> findByToken(const std::string& token);
    bool updateToken(int id, const std::string& token);
    bool clearToken(const std::string& token);
    bool updatePassword(int id, const std::string& passwordHash);
    bool deleteUser(int id);
};
} // namespace game::server

#endif // USER_REPOSITORY_H
