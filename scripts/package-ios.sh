#!/bin/bash
set -e

cd "$(dirname "$0")/.."

TEAM_ID="GJKSNSMKHA"
VERSION="0.1.0"
BUILD_NUMBER="$(date +%Y%m%d%H%M)"
cmake --preset ios -DCMAKE_XCODE_GENERATE_SCHEME=ON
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