// SceneAudio.h

#ifndef SCENE_AUDIO_H
#define SCENE_AUDIO_H

#include <audio/include/AudioEngine.h>
#include <cocos2d.h>

namespace game::client::audio {

#if COCOS2D_VERSION >= 0x00040000
using Engine = cocos2d::AudioEngine;
#else
using Engine = cocos2d::experimental::AudioEngine;
#endif

inline constexpr const char* BATTLE =
    "assets/music/BGM/battle/A Legend Will Rise.mp3";
inline constexpr const char* BOSS =
    "assets/music/BGM/boss/Ancient_Power_Of_Serpents.ogg";
inline constexpr const char* VICTORY =
    "assets/music/BGM/victory/fanfare1.ogg";
inline constexpr const char* DEFEAT =
    "assets/music/BGM/fail/sadending2.ogg";
inline constexpr const char* SELECT_CARD =
    "assets/music/sound_effect/click/click_1.ogg";
inline constexpr const char* PLAY_CARD =
    "assets/music/sound_effect/card_move/swish-whoosh-large.ogg";

inline constexpr float MUSIC_VOLUME = 0.45f;
inline constexpr float EFFECT_VOLUME = 0.8f;

inline void stopMusic(int& musicId) {
    if (musicId != Engine::INVALID_AUDIO_ID) {
        Engine::stop(musicId);
        musicId = Engine::INVALID_AUDIO_ID;
    }
}

inline void playMusic(int& musicId, const char* path, bool loop) {
    stopMusic(musicId);
    musicId = Engine::play2d(path, loop, MUSIC_VOLUME);
}

inline void playEffect(const char* path) {
    Engine::play2d(path, false, EFFECT_VOLUME);
}

inline void preloadCardEffects() {
    Engine::preload(SELECT_CARD);
    Engine::preload(PLAY_CARD);
}

} // namespace game::client::audio

#endif // SCENE_AUDIO_H
