Set-Location "$PSScriptRoot\.."
cmake --preset windows
cmake --build build/windows --target game_client
build\windows\client\game_client.exe