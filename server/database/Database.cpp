// Database.cpp

#include "database/Database.h"

#include <SQLiteCpp/Database.h>

#include <string>

namespace game::server {
Database::Database(const std::string& path)
    : db(path, SQLite::OPEN_READWRITE | SQLite::OPEN_CREATE) {
}

SQLite::Database& Database::getConnection(){
    return db;
}

} // namespace game::server