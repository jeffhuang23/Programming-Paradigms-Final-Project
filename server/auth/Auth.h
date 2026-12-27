// Auth.h

#ifndef AUTH_H
#define AUTH_H

#include <string>

namespace game::server::auth {
std::string hashPassword(const std::string& password);
bool verifyPassword(const std::string& passwordHash, const std::string& password);
std::string generateToken();
}

#endif // AUTH_H
