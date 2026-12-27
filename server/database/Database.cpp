// Database.cpp

#include <string>

#include <SQLiteCpp/Database.h>

#include "database/Database.h"

namespace game::server {
Database::Database(const std::string& path)
    : db(path, SQLite::OPEN_READWRITE | SQLite::OPEN_CREATE) {
}

SQLite::Database& Database::getConnection() {
    return db;
}

} // namespace game::server
