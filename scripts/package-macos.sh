#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")/.."
cmake --preset macos-x64 -B build/macos-release -DCMAKE_BUILD_TYPE=Release
cmake --build build/macos-release --target copy_game_assets -j16
APP="build/macos-release/client/Slay the Summit.app"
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
echo "Packaging completed successfully!"
echo "$DMG"
rm -rf dist/macos
open "$DMG"