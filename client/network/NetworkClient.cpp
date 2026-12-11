// NetworkClient.cpp

#include "network/NetworkClient.h"
#include <httplib.h>
#include <memory>
#include <mutex>
#include <nlohmann/json.hpp>
#include <nlohmann/json_fwd.hpp>
#include <optional>
#include <string>
#include <thread>
#include <utility>
namespace game::client {

    NetworkClient::NetworkClient() = default;
    
    NetworkClient::~NetworkClient() {
        disconnect();
    }

void NetworkClient::setConnected(bool value) {
    std::lock_guard<std::mutex> lock(mut);
    connected = value;
}

void NetworkClient::disconnect() {
    setConnected(false);
    if (ws && ws->is_open()) {
        ws->close();
    }
    if (receiveThread.joinable()) {
        receiveThread.join();
    }
    ws.reset();
}

bool NetworkClient::isConnected() {
    std::lock_guard<std::mutex> lock(mut);
    return connected;
}

bool NetworkClient::connect(const std::string& url) {
    disconnect();
    ws = std::make_unique<httplib::ws::WebSocketClient>(url);
    ws->set_connection_timeout(5);
    ws->set_read_timeout(0, 200000);
    ws->set_write_timeout(5);
    if (!ws->connect()) {
        ws.reset();
        return false;
    }
    mut.lock();
    messages.clear();
    connected = true;
    mut.unlock();
    receiveThread = std::thread([this]() {
        receiveLoop();
    });
    return true;
}

void NetworkClient::receiveLoop() {
    std::string message;
    while (isConnected()) {
        auto result = ws->read(message);
        if (result == httplib::ws::Fail) {
            break;
        }
        if (result == httplib::ws::Text) {
            std::lock_guard<std::mutex> lock(mut);
            messages.push_back(std::move(message));
        }
    }
    setConnected(false);
}

bool NetworkClient::send(const std::string& message) {
    if (ws && isConnected()) {
        return ws->send(message);
    }
    return false;
}

std::vector<std::string> NetworkClient::getMessage() {
    std::lock_guard<std::mutex> lock(mut);
    auto result = std::move(messages);
    messages.clear();
    return result;
}

std::optional<nlohmann::json> NetworkClient::post(
    const std::string& url,
    const std::string& path,
    const nlohmann::json& data
) {
    httplib::Client client(url);
    client.set_connection_timeout(5);
    client.set_read_timeout(5);
    client.set_write_timeout(5);
    auto result = client.Post(path, data.dump(), "application/json");
    if (!result) {
        return std::nullopt;
    }
    try {
        return nlohmann::json::parse(result->body);
    }
    catch (const nlohmann::json::exception&) {
        return std::nullopt;
    }
}
} // namespace game::client