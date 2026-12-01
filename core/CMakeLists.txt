add_library(game_core STATIC)

target_include_directories(game_core PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(game_core PUBLIC nlohmann_json::nlohmann_json)
target_sources(game_core PRIVATE 
    data/EnemyDefinition.cpp
    data/EnemyDefinition.h
    data/PlayerDefinition.h
    data/CardDefinition.h
    data/RelicDefinition.h
    data/EncounterDefinition.h
    data/EventDefinition.h
    data/MapDefinition.h
    entity/Character.h
    entity/Player.h
    effect/Effect.h
    effect/EffectType.h
    player/Ironclad.h
    player/silent.h
    player/Silent.h
    player/Mage.h
)
add_library(game::core ALIAS game_core)