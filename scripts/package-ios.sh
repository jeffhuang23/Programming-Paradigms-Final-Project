#!/bin/bash
set -e
cd "$(dirname "$0")/.."
cmake --preset ios -DCMAKE_XCODE_GENERATE_SCHEME=ON
open build/ios/GameProject.xcodeproj