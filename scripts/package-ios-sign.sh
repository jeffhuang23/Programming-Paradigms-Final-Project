#!/bin/bash
set -e

cd "$(dirname "$0")/.."

TEAM_ID="GJKSNSMKHA"
VERSION="0.1.0"
BUILD_NUMBER="$(date +%Y%m%d%H%M)"
BUNDLE_ID="com.chenxuanhuang.slaythesummit"

cmake --preset ios -DCMAKE_XCODE_GENERATE_SCHEME=ON

if [[ "${1:-}" == "--archive" ]]; then
    mkdir -p dist/ios

    xcodebuild \
        -project build/ios/GameProject.xcodeproj \
        -scheme game_client \
        -configuration Release \
        -destination "generic/platform=iOS" \
        -archivePath "$PWD/dist/ios/SlayTheSummit.xcarchive" \
        DEVELOPMENT_TEAM="$TEAM_ID" \
        MARKETING_VERSION="$VERSION" \
        CURRENT_PROJECT_VERSION="$BUILD_NUMBER" \
        CODE_SIGN_STYLE=Automatic \
        -allowProvisioningUpdates \
        archive

    open dist/ios/SlayTheSummit.xcarchive
else
    DEVICE_ID="${1:?请传入设备 Identifier}"

    xcodebuild \
        -project build/ios/GameProject.xcodeproj \
        -scheme game_client \
        -configuration Debug \
        -destination "generic/platform=iOS" \
        DEVELOPMENT_TEAM="$TEAM_ID" \
        CODE_SIGN_STYLE=Automatic \
        -allowProvisioningUpdates \
        -allowProvisioningDeviceRegistration \
        build

    APP="build/ios/client/Debug-iphoneos/Slay the Summit.app"

    xcrun devicectl device install app \
        --device "$DEVICE_ID" "$APP"

    xcrun devicectl device process launch \
        --device "$DEVICE_ID" --console "$BUNDLE_ID"
fi