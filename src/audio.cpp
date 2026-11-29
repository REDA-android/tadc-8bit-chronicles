#include "audio.hpp"
#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <cstring>

namespace {
constexpr double kSampleRate = 44100.0;

constexpr float kOverworldLead[] = {
    523.25f, 659.25f, 783.99f, 659.25f, 587.33f, 698.46f, 880.00f, 698.46f,
    523.25f, 659.25f, 783.99f, 987.77f, 1046.5f, 783.99f, 659.25f, 0.0f};
constexpr float kOverworldBass[] = {
    130.81f, 196.00f, 130.81f, 196.00f, 146.83f, 220.00f, 146.83f, 220.00f,
    130.81f, 196.00f, 196.00f, 246.94f, 130.81f, 196.00f, 130.81f, 196.00f};

constexpr float kHallwayLead[] = {
    329.63f, 0.0f, 392.00f, 369.99f, 329.63f, 0.0f, 293.66f, 0.0f,
    311.13f, 0.0f, 369.99f, 329.63f, 246.94f, 0.0f, 293.66f, 0.0f};
constexpr float kHallwayBass[] = {
    110.00f, 110.00f, 123.47f, 110.00f, 98.00f, 98.00f, 110.00f, 98.00f,
    103.83f, 103.83f, 110.00f, 103.83f, 82.41f, 82.41f, 98.00f, 82.41f};

constexpr float kBossLead[] = {
    440.00f, 523.25f, 659.25f, 587.33f, 523.25f, 659.25f, 880.00f, 783.99f,
    698.46f, 659.25f, 587.33f, 523.25f, 493.88f, 587.33f, 659.25f, 783.99f};
constexpr float kBossBass[] = {
    110.00f, 110.00f, 164.81f, 110.00f, 130.81f, 130.81f, 196.00f, 130.81f,
    146.83f, 146.83f, 220.00f, 146.83f, 123.47f, 123.47f, 164.81f, 196.00f};

constexpr float kKaufmoLead[] = {
    466.16f, 622.25f, 554.37f, 466.16f, 698.46f, 659.25f, 554.37f, 466.16f,
    739.99f, 698.46f, 622.25f, 554.37f, 830.61f, 739.99f, 622.25f, 466.16f};
constexpr float kKaufmoBass[] = {
    116.54f, 116.54f, 174.61f, 110.00f, 116.54f, 116.54f, 185.00f, 116.54f,
    138.59f, 138.59f, 207.65f, 138.59f, 110.00f, 123.47f, 138.59f, 155.56f};

float sampleWave(float phase, int type) {
  if (type == 0) return (phase < 0.5f) ? 1.0f : -1.0f;
  if (type == 1) return 4.0f * std::fabs(phase - 0.5f) - 1.0f;
  return (static_cast<float>(std::rand()) / RAND_MAX) * 2.0f - 1.0f;
}
}  // namespace

ChiptuneAudio::~ChiptuneAudio() { shutdown(); }

bool ChiptuneAudio::init() {
  if (Mix_OpenAudio(static_cast<int>(kSampleRate), MIX_DEFAULT_FORMAT, 2, 2048) == 0) {
    mixerReady_ = true;
    auto load = [&](MusicTrack tr, const char* path) {
      Mix_Music* m = Mix_LoadMUS(path);
      if (m) musicTracks_[static_cast<int>(tr)] = m;
    };
    load(MusicTrack::Title, "assets/music/overworld_tent.wav");
    load(MusicTrack::Overworld, "assets/music/overworld_tent.wav");
    load(MusicTrack::Hallway, "assets/music/hallway_mystery.wav");
    load(MusicTrack::Boss, "assets/music/boss_caine.wav");
    load(MusicTrack::KaufmoBoss, "assets/music/boss_kaufmo.wav");
    load(MusicTrack::CandyBoss, "assets/music/candy_western.wav");
    load(MusicTrack::ManorBoss, "assets/music/manor_gothic.wav");
    load(MusicTrack::SpudsysBoss, "assets/music/spudsys_rush.wav");
    Mix_VolumeMusic(72);
  }

  SDL_AudioSpec want{}, have{};
  want.freq = static_cast<int>(kSampleRate);
  want.format = AUDIO_F32SYS;
  want.channels = 1;
  want.samples = 1024;
  want.callback = &ChiptuneAudio::audioCallback;
  want.userdata = this;

  dev_ = SDL_OpenAudioDevice(nullptr, 0, &want, &have, 0);
  if (dev_ != 0) SDL_PauseAudioDevice(dev_, 0);
  return mixerReady_ || dev_ != 0;
}

void ChiptuneAudio::shutdown() {
  if (mixerReady_) {
    Mix_HaltMusic();
    for (auto& [_, m] : musicTracks_) {
      if (m) Mix_FreeMusic(m);
    }
    musicTracks_.clear();
    Mix_CloseAudio();
    mixerReady_ = false;
  }
  if (dev_ != 0) {
    SDL_CloseAudioDevice(dev_);
    dev_ = 0;
  }
}

void ChiptuneAudio::setTrack(MusicTrack track) {
  track_.store(static_cast<int>(track));
  if (mixerReady_ && !muted_.load()) {
    auto it = musicTracks_.find(static_cast<int>(track));
    if (it != musicTracks_.end() && it->second) {
      Mix_PlayMusic(it->second, -1);
    }
  }
}

void ChiptuneAudio::toggleMute() {
  bool m = !muted_.load();
  muted_.store(m);
  if (mixerReady_) {
    Mix_VolumeMusic(m ? 0 : 72);
  }
}

void ChiptuneAudio::pushSfx(float freq, float endFreq, float duration,
                            float gain, int waveType) {
  if (dev_ == 0 || muted_.load()) return;
  std::lock_guard<std::mutex> lock(sfxMutex_);
  voices_.push_back({freq, endFreq, duration, duration, 0.0f, gain, waveType});
}

void ChiptuneAudio::playBlip(float pitch) { pushSfx(pitch, pitch * 1.04f, 0.035f, 0.07f, 0); }
void ChiptuneAudio::playMove() { pushSfx(540.0f, 600.0f, 0.04f, 0.06f, 0); }
void ChiptuneAudio::playConfirm() { pushSfx(660.0f, 880.0f, 0.09f, 0.08f, 0); }
void ChiptuneAudio::playSlash() { pushSfx(320.0f, 90.0f, 0.14f, 0.10f, 2); }
void ChiptuneAudio::playCrit() {
  pushSfx(880.0f, 1320.0f, 0.18f, 0.11f, 0);
  pushSfx(440.0f, 120.0f, 0.16f, 0.09f, 2);
}
void ChiptuneAudio::playGraze() { pushSfx(1240.0f, 1560.0f, 0.05f, 0.05f, 1); }
void ChiptuneAudio::playHit() { pushSfx(180.0f, 65.0f, 0.20f, 0.14f, 2); }
void ChiptuneAudio::playHeal() { pushSfx(523.25f, 1046.5f, 0.22f, 0.08f, 1); }
void ChiptuneAudio::playSave() { pushSfx(659.25f, 1318.5f, 0.26f, 0.09f, 0); }
void ChiptuneAudio::playVictory() { pushSfx(523.25f, 1046.5f, 0.35f, 0.10f, 0); }

void ChiptuneAudio::audioCallback(void* userdata, Uint8* stream, int len) {
  auto* self = static_cast<ChiptuneAudio*>(userdata);
  int frames = len / static_cast<int>(sizeof(float));
  self->mix(reinterpret_cast<float*>(stream), frames);
}

void ChiptuneAudio::mix(float* out, int frames) {
  std::memset(out, 0, static_cast<size_t>(frames) * sizeof(float));
  if (muted_.load()) return;

  MusicTrack tr = static_cast<MusicTrack>(track_.load());
  std::lock_guard<std::mutex> lock(sfxMutex_);

  for (int i = 0; i < frames; ++i) {
    float sample = 0.0f;
    const float* leadArr = nullptr;
    const float* bassArr = nullptr;
    double stepDur = 0.2;

    if (tr == MusicTrack::Overworld || tr == MusicTrack::Title) {
      leadArr = kOverworldLead;
      bassArr = kOverworldBass;
      stepDur = (tr == MusicTrack::Title) ? 0.24 : 0.19;
    } else if (tr == MusicTrack::Hallway) {
      leadArr = kHallwayLead;
      bassArr = kHallwayBass;
      stepDur = 0.26;
    } else if (tr == MusicTrack::Boss) {
      leadArr = kBossLead;
      bassArr = kBossBass;
      stepDur = 0.125;
    } else if (tr == MusicTrack::KaufmoBoss) {
      leadArr = kKaufmoLead;
      bassArr = kKaufmoBass;
      stepDur = 0.105;
    } else if (tr == MusicTrack::CandyBoss) {
      static constexpr float kCandyLead[16] = {
          587.33f, 739.99f, 880.00f, 739.99f, 659.25f, 783.99f, 987.77f, 783.99f,
          587.33f, 880.00f, 987.77f, 1174.66f, 987.77f, 880.00f, 739.99f, 659.25f};
      static constexpr float kCandyBass[16] = {
          146.83f, 220.00f, 146.83f, 220.00f, 164.81f, 246.94f, 164.81f, 246.94f,
          146.83f, 220.00f, 196.00f, 293.66f, 146.83f, 220.00f, 146.83f, 196.00f};
      leadArr = kCandyLead;
      bassArr = kCandyBass;
      stepDur = 0.135;
    } else if (tr == MusicTrack::ManorBoss) {
      static constexpr float kManorLead[16] = {
          392.00f, 466.16f, 587.33f, 554.37f, 466.16f, 587.33f, 698.46f, 622.25f,
          587.33f, 554.37f, 466.16f, 392.00f, 369.99f, 466.16f, 587.33f, 392.00f};
      static constexpr float kManorBass[16] = {
          98.00f, 146.83f, 98.00f, 146.83f, 116.54f, 174.61f, 116.54f, 174.61f,
          130.81f, 196.00f, 116.54f, 174.61f, 92.50f, 138.59f, 98.00f, 146.83f};
      leadArr = kManorLead;
      bassArr = kManorBass;
      stepDur = 0.13;
    }

    if (leadArr && bassArr && !(mixerReady_ && !musicTracks_.empty())) {
      int step = static_cast<int>(musicTime_ / stepDur) % 16;
      if (leadArr[step] > 1.0f) {
        leadPhase_ = std::fmod(leadPhase_ + leadArr[step] / kSampleRate, 1.0);
        sample += sampleWave(static_cast<float>(leadPhase_), 0) * 0.036f;
      }
      bassPhase_ = std::fmod(bassPhase_ + bassArr[step] / kSampleRate, 1.0);
      sample += sampleWave(static_cast<float>(bassPhase_), 1) * 0.048f;
    }

    musicTime_ += 1.0 / kSampleRate;

    for (auto& v : voices_) {
      float t = 1.0f - (v.timeLeft / v.duration);
      float freq = v.freq + (v.endFreq - v.freq) * t;
      v.phase = std::fmod(v.phase + freq / static_cast<float>(kSampleRate), 1.0f);
      float env = v.timeLeft / v.duration;
      sample += sampleWave(v.phase, v.waveType) * v.gain * env;
      v.timeLeft -= 1.0f / static_cast<float>(kSampleRate);
    }

    out[i] = std::clamp(sample, -0.8f, 0.8f);
  }

  voices_.erase(
      std::remove_if(voices_.begin(), voices_.end(),
                     [](const SfxVoice& v) { return v.timeLeft <= 0.0f; }),
      voices_.end());
}
