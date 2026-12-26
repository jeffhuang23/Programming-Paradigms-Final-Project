// NetworkClient.cpp

// connect()、send()、receiveLoop()、disconnect() 及构造函数中的 SIGPIPE 忽略由 Antigravity (Gemini) 辅助修复：更正了 connect() 前设置 200ms 读超时导致 TLS/WS 握手失败的问题，以及多线程并发操作 OpenSSL SSL* 引发断网恢复瞬间段错误的问题，经人工审核与实测更正后使用（详见 docs/ai-records/009-dev-chat-transcript.md）

#include "network/NetworkClient.h"
#include "platform/CCFileUtils.h"
#if defined(_MSC_VER) && defined(__SSIZE_T) && !defined(_SSIZE_T_DEFINED)
#define _SSIZE_T_DEFINED
#endif
#include <deque>
#include <memory>
#include <mutex>
#include <optional>
#include <string>
#include <thread>
#include <utility>

#include <httplib.h>
#include <nlohmann/json.hpp>
#include <nlohmann/json_fwd.hpp>
#include <platform/CCFileUtils.h>

#include "network/NetworkClient.h"

#ifndef _WIN32
#include <csignal>
#endif
namespace game::client {

NetworkClient::NetworkClient() {
#ifndef _WIN32
    std::signal(SIGPIPE, SIG_IGN);
#endif
}

NetworkClient::~NetworkClient() {
    disconnect();
}

void NetworkClient::setConnected(bool value) {
    std::lock_guard<std::mutex> lock(mut);
    connected = value;
}

void NetworkClient::disconnect() {
    setConnected(false);
    if (receiveThread.joinable()) {
        receiveThread.join();
    }
    if (ws && ws->is_open()) {
        ws->close();
    }
    {
        std::lock_guard<std::mutex> lock(mut);
        outgoingMessages.clear();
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
    auto caPath = cocos2d::FileUtils::getInstance()->fullPathForFilename("assets/certs/cacert.pem");
    ws->set_ca_cert_path(caPath);
    ws->set_connection_timeout(5);
    ws->set_write_timeout(5);
    if (!ws->connect()) {
        ws.reset();
        return false;
    }
    ws->set_read_timeout(0, 50000);
    {
        std::lock_guard<std::mutex> lock(mut);
        messages.clear();
        outgoingMessages.clear();
        connected = true;
    }
    receiveThread = std::thread([this]() {
        receiveLoop();
    });
    return true;
}

void NetworkClient::receiveLoop() {
    std::string message;
    while (isConnected()) {
        std::deque<std::string> pending;
        {
            std::lock_guard<std::mutex> lock(mut);
            pending.swap(outgoingMessages);
        }
        bool sendFailed = false;
        for (const auto& out : pending) {
            if (!ws->send(out)) {
                sendFailed = true;
                break;
            }
        }
        if (sendFailed) {
            break;
        }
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
    std::lock_guard<std::mutex> lock(mut);
    if (!connected || !ws) {
        return false;
    }
    outgoingMessages.push_back(message);
    return true;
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
    auto caPath = cocos2d::FileUtils::getInstance()->fullPathForFilename("assets/certs/cacert.pem");
    client.set_ca_cert_path(caPath);
    client.set_connection_timeout(5);
    client.set_read_timeout(5);
    client.set_write_timeout(5);
    auto result = client.Post(path, data.dump(), "application/json");
    if (!result) {
        std::cerr << "[HTTP] Request failed: "
                  << httplib::to_string(result.error())
                  << std::endl;
        return std::nullopt;
    }
    try {
        return nlohmann::json::parse(result->body);
    }
    catch (const nlohmann::json::exception& e) {
        std::cerr << "[HTTP] JSON parse failed: "
                  << e.what() << std::endl;
        return std::nullopt;
    }
}
} // namespace game::client
