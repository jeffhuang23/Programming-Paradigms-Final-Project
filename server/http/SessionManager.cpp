// SessionManager.cpp

#include <mutex>
#include <string>

#include <httplib.h>

#include "http/SessionManager.h"

namespace game::server {
bool SessionManager::addClient(int id, httplib::ws::WebSocket* ws) {
    std::lock_guard<std::mutex> lock(mut); // 线程锁，避免多线程同时修改
    return clients.emplace(id, ws).second;
}

void SessionManager::removeClient(int id) {
    std::lock_guard<std::mutex> lock(mut);
    clients.erase(id);
}

void SessionManager::sendMessage(int id, const std::string& message) {
    std::lock_guard<std::mutex> lock(mut);
    if (auto it = clients.find(id); it != clients.end()) {
        auto ws = it->second;
        ws->send(message);
    }
}
}
