#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")/.."
cmake --preset macos-x64 -B build/macos-release -DCMAKE_BUILD_TYPE=Release
cmake --build build/macos-release --target copy_game_assets -j16
APP="build/macos-release/client/Slay the Summit.app"
codesign --force \
    --options runtime \
    --timestamp \
    --sign "Developer ID Application: Chenxuan Huang (GJKSNSMKHA)" \
    "$APP"
codesign --verify --deep --strict --verbose=2 "$APP"
codesign -dv --verbose=4 "$APP"
rm -rf dist/macos
mkdir -p dist/macos
ditto "$APP" "dist/macos/Slay the Summit.app"
ln -s /Applications dist/macos/Applications
DMG="dist/Slay-the-Summit-macOS-x64.dmg"
rm -f "$DMG"
diskutil image create from \
    --volumeName "Slay the Summit" \
    --format UDZO \
    dist/macos \
    "$DMG"
codesign --force \
    --timestamp \
    --sign "Developer ID Application: Chenxuan Huang (GJKSNSMKHA)" \
    "$DMG"
codesign --verify --verbose=2 "$DMG"
if [[ "${1:-}" == "--notarize" ]]; then
    xcrun notarytool submit "$DMG" \
        --keychain-profile "SlayNotary" \
        --wait \
        --output-format json | tee dist/notary.json

    if [[ "$(plutil -extract status raw -o - dist/notary.json)" != "Accepted" ]]; then
        echo "Notarization failed!"
        exit 1
    fi

    xcrun stapler staple "$DMG"
    xcrun stapler validate "$DMG"
else
    echo "Skipping Apple notarization."
fi
rm -rf dist/macos
echo "Packaging completed successfully!"
echo "$DMG"