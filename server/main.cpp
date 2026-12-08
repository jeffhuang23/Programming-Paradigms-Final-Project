
#include "database/Database.h"
#include "database/UserRepository.h"
#include "http/HttpServer.h"
using namespace game::server;
using namespace std;

int main(){
    Database db("game.db");
    UserRepository userRepository(db);
    HTTPServer server(userRepository);
    server.start("127.0.0.1", 8080);
    return 0;
}