cd "$PSScriptRoot\.."
cmake --preset windows -DCMAKE_BUILD_TYPE=Release
cmake --build build/windows --target game_client
.\build\windows\client\game_client.exe