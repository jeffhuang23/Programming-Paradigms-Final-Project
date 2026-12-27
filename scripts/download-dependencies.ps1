$ErrorActionPreference = "Stop"
$PSNativeCommandUseErrorActionPreference = $true
cd "$PSScriptRoot\.."
git submodule update --init --recursive
./third_party/vcpkg/bootstrap-vcpkg.bat
python scripts/download-deps-py3.py
git -C third_party/cocos2d-x apply ../../patches/cocos2d-x/windows-msvc-compat.patch
echo "Dependencies prepared successfully!"