#include "AudioMixer.h"
#include "AssetManager.h"
#include "Config.h"
#include "Logger.h"

#include <algorithm>

using namespace Config;

AudioMixer::AudioMixer()
    : musicVolume(DEFAULT_VOLUME), gMixer(nullptr), gMusic(nullptr),
      gMusicTrack(nullptr), gEffectTrack(nullptr) {
  if (!MIX_Init()) {
    Logger::Error("SDL_mixer could not initialize! Error: ", SDL_GetError());
    return;
  }

  gMixer = MIX_CreateMixerDevice(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, nullptr);
  if (gMixer == nullptr) {
    Logger::Error("Could not create mixer! Error: ", SDL_GetError());
    return;
  }

  gMusic = MIX_LoadAudio(gMixer, "assets/audio/placeholder.mp3", true);
  if (gMusic == nullptr) {
    Logger::Error("Failed to load beat music! SDL_mixer Error: ",
                  SDL_GetError());
  }

  gMusicTrack = MIX_CreateTrack(gMixer);
  gEffectTrack = MIX_CreateTrack(gMixer);

  if (gMusicTrack == nullptr || gEffectTrack == nullptr) {
    Logger::Error("Could not create audio tracks! Error: ", SDL_GetError());
    return;
  }

  if (gMusic != nullptr && !MIX_SetTrackAudio(gMusicTrack, gMusic)) {
    Logger::Error("Could not set music audio! Error: ", SDL_GetError());
  }

  SDL_PropertiesID props = SDL_CreateProperties();
  SDL_SetNumberProperty(props, MIX_PROP_PLAY_LOOPS_NUMBER, -1);
  if (gMusic != nullptr) {
    MIX_PlayTrack(gMusicTrack, props);
  }
  SDL_DestroyProperties(props);

  MIX_Audio *gameOver =
      MIX_LoadAudio(gMixer, "assets/audio/snoring_sfx.mp3", true);
  MIX_Audio *menuSelect =
      MIX_LoadAudio(gMixer, "assets/audio/menu_select.mp3", true);

  soundEffects.emplace(GAME_OVER, AudioAsset(gameOver, MIX_DestroyAudio));
  soundEffects.emplace(MENU_SELECT, AudioAsset(menuSelect, MIX_DestroyAudio));

  if(menuSelect == nullptr || gameOver == nullptr) {
    Logger::Error("One ore more sound effects could not load! Error: ", SDL_GetError());
  }

  setMusicVolume(musicVolume);
}

AudioMixer::~AudioMixer() {
  if (gEffectTrack != nullptr) {
    MIX_DestroyTrack(gEffectTrack);
  }
  if (gMusicTrack != nullptr) {
    MIX_DestroyTrack(gMusicTrack);
  }
  soundEffects.clear();
  if (gMusic != nullptr) {
    MIX_DestroyAudio(gMusic);
  }
  if (gMixer != nullptr) {
    MIX_DestroyMixer(gMixer);
  }
  MIX_Quit();
}

void AudioMixer::playSound(SoundEffect sound) {
  if (gEffectTrack == nullptr) {
    return;
  }

  auto it = soundEffects.find(sound);
  if (it == soundEffects.end()) {
    return;
  }

  if (MIX_SetTrackAudio(gEffectTrack, it->second.get())) {
    MIX_PlayTrack(gEffectTrack, 0);
  }
}

// 
void AudioMixer::setMusicVolume(int val) {
  musicVolume = std::clamp(val, 0, 100);
  if (gMusicTrack != nullptr) {
    MIX_SetTrackGain(gMusicTrack,  static_cast<float>(musicVolume) / 100.0f);
  }
}