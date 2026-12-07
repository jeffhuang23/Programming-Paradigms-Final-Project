// Database.h

#ifndef DATABASE_H
#define DATABASE_H

#include <SQLiteCpp/Database.h>
#include <string>

namespace game::server {
class Database {
private:
    SQLite::Database db;

public:
    Database(const std::string& path);
    SQLite::Database& getConnection();
};
} // namespace game::server

#endif