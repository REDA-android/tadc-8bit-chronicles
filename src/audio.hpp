#pragma once
#include <SDL2/SDL.h>
#include <SDL2/SDL_mixer.h>
#include <atomic>
#include <mutex>
#include <unordered_map>
#include <vector>

enum class MusicTrack { None, Title, Overworld, Hallway, Boss, KaufmoBoss, CandyBoss, ManorBoss, SpudsysBoss };

struct SfxVoice {
  float freq;
  float endFreq;
  float timeLeft;
  float duration;
  float phase;
  float gain;
  int waveType;  // 0=square, 1=triangle, 2=noise
};

class ChiptuneAudio {
 public:
  ChiptuneAudio() = default;
  ~ChiptuneAudio();

  bool init();
  void shutdown();
  void setTrack(MusicTrack track);
  void toggleMute();
  bool isMuted() const { return muted_.load(); }

  void playBlip(float pitch);
  void playMove();
  void playConfirm();
  void playSlash();
  void playCrit();
  void playGraze();
  void playHit();
  void playHeal();
  void playSave();
  void playVictory();

 private:
  static void audioCallback(void* userdata, Uint8* stream, int len);
  void mix(float* out, int frames);
  void pushSfx(float freq, float endFreq, float duration, float gain,
               int waveType);

  bool mixerReady_ = false;
  std::unordered_map<int, Mix_Music*> musicTracks_;
  SDL_AudioDeviceID dev_ = 0;
  std::atomic<bool> muted_{false};
  std::atomic<int> track_{static_cast<int>(MusicTrack::Title)};
  double musicTime_ = 0.0;
  double leadPhase_ = 0.0;
  double bassPhase_ = 0.0;
  std::mutex sfxMutex_;
  std::vector<SfxVoice> voices_;
};
