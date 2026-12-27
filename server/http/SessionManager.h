// SessionManager.h

#ifndef SESSION_MANAGER_H
#define SESSION_MANAGER_H

#include <mutex>
#include <string>
#include <unordered_map>

#include <httplib.h>

namespace game::server {
class SessionManager {
private:
    std::unordered_map<int, httplib::ws::WebSocket*> clients;
    std::mutex mut;

public:
    bool addClient(int id, httplib::ws::WebSocket* ws);
    void removeClient(int id);
    void sendMessage(int id, const std::string& message);
};
}

#endif // SESSION_MANAGER_H
