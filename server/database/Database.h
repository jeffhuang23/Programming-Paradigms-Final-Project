// Database.h

#ifndef DATABASE_H
#define DATABASE_H

#include <string>

#include <SQLiteCpp/Database.h>

namespace game::server {
class Database {
private:
    SQLite::Database db;

public:
    Database(const std::string& path);
    SQLite::Database& getConnection();
};
} // namespace game::server

#endif // DATABASE_H
