// UserRepository.cpp

#include <mutex>
#include <optional>
#include <string>

#include <SQLiteCpp/Database.h>
#include <SQLiteCpp/SQLiteCpp.h>
#include <SQLiteCpp/Statement.h>

#include "database/User.h"
#include "database/UserRepository.h"

namespace game::server {
UserRepository::UserRepository(Database& db) : db(db) {
    db.getConnection().exec(R"(
            CREATE TABLE IF NOT EXISTS users(
            id INTEGER PRIMARY KEY,
            username TEXT NOT NULL UNIQUE,
            password_hash TEXT NOT NULL,
            token TEXT UNIQUE
        ))");
}

bool UserRepository::addUser(const std::string& username, const std::string& passwordHash, const std::string& token) {
    std::lock_guard<std::mutex> lock(mut);
    SQLite::Statement query(db.getConnection(), R"(
        INSERT INTO users (username, password_hash, token)
        VALUES (?, ?, ?)
        ON CONFLICT(username) DO NOTHING
    )");
    query.bind(1, username);
    query.bind(2, passwordHash);
    query.bind(3, token);
    return query.exec() == 1;
}

std::optional<User> UserRepository::findByUserName(const std::string& username) {
    std::lock_guard<std::mutex> lock(mut);
    SQLite::Statement query(db.getConnection(), "SELECT id, username, password_hash, token FROM users WHERE username = ?");
    query.bind(1, username);
    while (query.executeStep()) {
        User user;
        user.id = query.getColumn(0).getInt();
        user.username = query.getColumn(1).getString();
        user.passwordHash = query.getColumn(2).getString();
        user.token = query.getColumn(3).getString();
        return user;
    }
    return std::nullopt;
}

std::optional<User> UserRepository::findByID(int id) {
    std::lock_guard<std::mutex> lock(mut);
    SQLite::Statement query(db.getConnection(), "SELECT id, username, password_hash, token FROM users WHERE id = ?");
    query.bind(1, id);
    while (query.executeStep()) {
        User user;
        user.id = query.getColumn(0).getInt();
        user.username = query.getColumn(1).getString();
        user.passwordHash = query.getColumn(2).getString();
        user.token = query.getColumn(3).getString();
        return user;
    }
    return std::nullopt;
}

std::optional<User> UserRepository::findByToken(const std::string& token) {
    std::lock_guard<std::mutex> lock(mut);
    SQLite::Statement query(db.getConnection(), "SELECT id, username, password_hash, token FROM users WHERE token = ?");
    query.bind(1, token);
    while (query.executeStep()) {
        User user;
        user.id = query.getColumn(0).getInt();
        user.username = query.getColumn(1).getString();
        user.passwordHash = query.getColumn(2).getString();
        user.token = query.getColumn(3).getString();
        return user;
    }
    return std::nullopt;
}

bool UserRepository::updateToken(int id, const std::string& token) {
    std::lock_guard<std::mutex> lock(mut);
    SQLite::Statement query(db.getConnection(), "UPDATE users SET token = ? WHERE id = ?");
    query.bind(1, token);
    query.bind(2, id);
    return query.exec() == 1;
}

bool UserRepository::clearToken(const std::string& token) {
    std::lock_guard<std::mutex> lock(mut);
    SQLite::Statement query(db.getConnection(), "UPDATE users SET token = NULL WHERE token = ?");
    query.bind(1, token);
    return query.exec() == 1;
}

bool UserRepository::updatePassword(int id, const std::string& passwordHash) {
    std::lock_guard<std::mutex> lock(mut);
    SQLite::Statement query(db.getConnection(), "UPDATE users SET password_hash = ? WHERE id = ?");
    query.bind(1, passwordHash);
    query.bind(2, id);
    return query.exec() == 1;
}

bool UserRepository::deleteUser(int id) {
    std::lock_guard<std::mutex> lock(mut);
    SQLite::Statement query(db.getConnection(), "DELETE FROM users WHERE id = ?");
    query.bind(1, id);
    return query.exec() == 1;
}
} // namespace game::server
