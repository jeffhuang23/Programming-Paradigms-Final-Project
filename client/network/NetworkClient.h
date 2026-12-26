// NetworkClient.h

#ifndef NETWORK_CLIENT_H
#define NETWORK_CLIENT_H

#include <deque>
#include <memory>
#include <mutex>
#include <optional>
#include <string>
#include <thread>
#include <vector>

#include <nlohmann/json.hpp>

namespace httplib::ws {
class WebSocketClient;
}

namespace game::client {
class NetworkClient {
private:
    std::unique_ptr<httplib::ws::WebSocketClient> ws;
    std::thread receiveThread;
    std::mutex mut;
    bool connected = false;
    std::vector<std::string> messages;
    std::deque<std::string> outgoingMessages;
    void receiveLoop();
    void setConnected(bool value);

public:
    NetworkClient();
    ~NetworkClient();
    std::optional<nlohmann::json> post(const std::string& url, const std::string& path, const nlohmann::json& data);
    bool connect(const std::string& url);
    void disconnect();
    bool isConnected();
    bool send(const std::string& message);
    std::vector<std::string> getMessage();
};
}

#endif // NETWORK_CLIENT_H
