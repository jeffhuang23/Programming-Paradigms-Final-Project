// User.h

#ifndef USER_H
#define USER_H

#include <string>

namespace game::server {
struct User {
    int id;
    std::string username;
    std::string passwordHash;
    std::string token;
};
}

#endif // USER_H
