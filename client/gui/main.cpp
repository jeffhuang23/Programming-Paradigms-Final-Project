// main.cpp

#include <iostream>

#ifdef __APPLE__
#include <filesystem>
#endif

#include <cocos2d.h>

#include "gui/AppDelegate.h"

int main(int argc, char* argv[]) {
#ifdef __APPLE__
    auto resources = std::filesystem::canonical(argv[0]).parent_path().parent_path() / "Resources";
    if (std::filesystem::is_directory(resources / "assets")) {
        std::filesystem::current_path(resources);
        std::cout << "change to resources" << std::endl;
    }
#endif
    game::client::AppDelegate app;
    return app.run();
}
