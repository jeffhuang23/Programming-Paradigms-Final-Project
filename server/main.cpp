// main.cpp

#include <string>

#include <httplib.h>

#include "data/GameDatabase.h"
#include "database/Database.h"
#include "database/UserRepository.h"
#include "http/HttpServer.h"

int main() {
    game::core::GameDatabase database;
    game::server::Database db("test.db");
    game::server::UserRepository userRepository(db);
    game::server::HTTPServer server(userRepository, database);
    server.start("127.0.0.1", 8080);
}
