#import "AppController.h"
#import "cocos2d.h"
#import "gui/AppDelegate.h"

#include <filesystem>

@implementation AppController

- (BOOL)application:(UIApplication *)application
    didFinishLaunchingWithOptions:(NSDictionary *)launchOptions {

    std::filesystem::current_path(
        [[NSBundle mainBundle] resourcePath]
            .fileSystemRepresentation
    );

    static game::client::AppDelegate s_sharedApplication;

    auto* app = cocos2d::Application::getInstance();

    app->initGLContextAttrs();
    cocos2d::GLViewImpl::convertAttrs();

    return YES;
}

@end