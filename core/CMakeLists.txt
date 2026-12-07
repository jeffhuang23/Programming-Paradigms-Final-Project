find_package(spdlog CONFIG REQUIRED)

add_library(game_core STATIC)

target_include_directories(game_core PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

target_link_libraries(game_core PUBLIC nlohmann_json::nlohmann_json spdlog::spdlog)

target_sources(game_core PRIVATE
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
    player/Watcher.h
    player/Silent.h
    player/Mage.h
    effect/EffectReg.h
    effect/EffectFunctions.h
    effect/EffectReg.cpp
    effect/CharacterEffects.cpp
    effect/PlayerEffects.cpp
    effect/SilentEffects.cpp
    effect/MageEffects.cpp
    effect/WatcherEffects.cpp
    effect/EventsEffects.cpp
    entity/Character.cpp
    entity/Player.cpp
    player/Mage.cpp
    player/Silent.cpp
    player/Watcher.cpp
    card/Card.h
    data/GameDatabase.h
    data/GameDatabase.cpp
    card/Card.cpp
    effect/Effect.cpp
    relic/Relic.h
    relic/Relic.cpp
    enemy/Enemy.h
    enemy/Enemy.cpp
    battle/Battle.h
    battle/Battle.cpp
    utils/Random.h
    adventure/Encounter.h
    adventure/Encounter.cpp
    adventure/Event.h
    adventure/Event.cpp
    adventure/MapNode.h
    adventure/MapNode.cpp
    adventure/Adventure.h
    adventure/Adventure.cpp
    utils/Logger.h
)
add_library(game::core ALIAS game_core)