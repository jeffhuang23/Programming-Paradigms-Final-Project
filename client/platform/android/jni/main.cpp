#include <memory>
#include <jni.h>

#include "gui/AppDelegate.h"

namespace {
    std::unique_ptr<game::client::AppDelegate> appDelegate;
}

void cocos_android_app_init(JNIEnv* env) {
    if (!appDelegate) {
        appDelegate =
            std::make_unique<game::client::AppDelegate>();
    }
}