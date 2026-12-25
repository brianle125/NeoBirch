#pragma once
#include <SDL3_mixer/SDL_mixer.h>
#include <map>
#include <memory>

typedef enum { GAME_WON, GAME_OVER, MENU_SELECT } SoundEffect;
static constexpr int DEFAULT_VOLUME = 20;

using AudioAsset = std::unique_ptr<MIX_Audio, decltype(&MIX_DestroyAudio)>;

class AudioMixer {
public:
  AudioMixer();
  ~AudioMixer();
  void playSound(SoundEffect sound);
  void setMusicVolume(int val);

private:
  int musicVolume;
  MIX_Mixer* gMixer;
  MIX_Audio *gMusic;
  MIX_Track *gMusicTrack;
  MIX_Track *gEffectTrack;
  std::map<SoundEffect, AudioAsset> soundEffects;
};