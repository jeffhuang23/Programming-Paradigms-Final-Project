// Auth.cpp

#include <stdexcept>
#include <string>

#include <openssl/crypto.h>
#include <openssl/evp.h>
#include <openssl/rand.h>

#include "auth/Auth.h"
#include "utils/Logger.h"

namespace game::server::auth {
std::string hashPassword(const std::string& password) {
    std::string salt = generateToken().substr(0, 32); // 取 token 的前 32 位作为盐
    unsigned char hash[32];
    if (PKCS5_PBKDF2_HMAC(
            password.c_str(),
            static_cast<int>(password.size()),
            reinterpret_cast<const unsigned char*>(salt.data()),
            static_cast<int>(salt.size()),
            600000,
            EVP_sha256(),
            sizeof(hash),
            hash
        ) != 1) {
        core::logger::log->error("Failed to hash password");
        throw std::runtime_error("");
    }
    const char* hex = "0123456789abcdef";
    std::string passwordHash = salt; // 前 32 位为salt
    for (auto byte : hash) {         // 后 64 位为密码哈希值
        passwordHash += hex[byte >> 4];
        passwordHash += hex[byte & 0x0F];
    }
    return passwordHash;
}

bool verifyPassword(const std::string& passwordHash, const std::string& password) {
    if (passwordHash.size() != 96) {
        return false;
    }
    std::string salt = passwordHash.substr(0, 32);
    unsigned char hash[32];
    if (PKCS5_PBKDF2_HMAC(
            password.c_str(),
            static_cast<int>(password.size()),
            reinterpret_cast<const unsigned char*>(salt.data()),
            static_cast<int>(salt.size()),
            600000,
            EVP_sha256(),
            sizeof(hash),
            hash
        ) != 1) {
        core::logger::log->error("Failed to hash password");
        throw std::runtime_error("");
    }
    const char* hex = "0123456789abcdef";
    std::string hashed;
    for (auto byte : hash) { // 后 64 位为密码哈希值
        hashed += hex[byte >> 4];
        hashed += hex[byte & 0x0F];
    }
    return CRYPTO_memcmp(hashed.data(), passwordHash.data() + 32, 64) == 0; // 使用密码学安全的等时比较
}

std::string generateToken() {
    unsigned char buff[32];
    if (RAND_bytes(buff, 32) != 1) {
        core::logger::log->error("Failed to generate token");
        throw std::runtime_error("");
    }
    const char* hex = "0123456789abcdef";
    std::string token;
    for (auto byte : buff) {
        token += hex[byte >> 4];
        token += hex[byte & 0x0F];
    }
    return token;
}
} // namespace game::server::auth
