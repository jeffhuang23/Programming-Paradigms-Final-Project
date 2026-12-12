#!/bin/bash
set -e

cd "$(dirname "$0")/.."

export ANDROID_HOME="$HOME/Library/Android/sdk"
export ANDROID_NDK_HOME="$ANDROID_HOME/ndk/27.0.12077973"
export JAVA_HOME="$(brew --prefix openjdk@17)/libexec/openjdk.jdk/Contents/Home"
export PATH="$JAVA_HOME/bin:$ANDROID_HOME/platform-tools:$PATH"
cmake --preset android
cmake --build build/android --target game_client -j16
mkdir -p client/platform/android/app/src/main/jniLibs/arm64-v8a
cp build/android/client/libgame_client.so \
    client/platform/android/app/src/main/jniLibs/arm64-v8a/

cp "$ANDROID_NDK_HOME"/toolchains/llvm/prebuilt/darwin-x86_64/sysroot/usr/lib/aarch64-linux-android/libc++_shared.so \
    client/platform/android/app/src/main/jniLibs/arm64-v8a/
cd client/platform/android
./gradlew assembleDebug
cd ../../..
mkdir -p dist/android
cp client/platform/android/app/build/outputs/apk/debug/app-debug.apk \
    dist/android/SlayTheSummit.apk