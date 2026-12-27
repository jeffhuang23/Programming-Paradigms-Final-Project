#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")/.."
git submodule update --init --recursive
./third_party/vcpkg/bootstrap-vcpkg.sh
python3 scripts/download-deps-py3.py
git -C third_party/cocos2d-x apply ../../patches/cocos2d-x/apple-toolchain-compat.patch
git -C third_party/cocos2d-x apply ../../patches/cocos2d-x/ios-sdk-compat.patch
echo "Dependencies prepared successfully!"
