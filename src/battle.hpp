#pragma once
#include <SDL2/SDL.h>
#include <array>
#include <string>
#include <vector>
#include "audio.hpp"
#include "particles.hpp"
#include "party.hpp"
#include "sprites.hpp"
#include "world.hpp"

enum class BattlePhase {
  HeroSelect,
  ItemMenu,
  AttackBar,
  Message,
  Dodge,
  Victory,
  Defeat
};

enum class HeroAction { None, Fight, Special, ItemPopcorn, ItemPie, Defend, Spare };

struct Bullet {
  float x, y;
  float vx, vy;
  float size;
  SDL_Color color;
  bool grazed = false;
  bool bounces = false;
};

class Battle {
 public:
  void start(BossId boss, PartyState& party, ChiptuneAudio& audio);
  void handleKeyDown(SDL_Scancode key, PartyState& party, ChiptuneAudio& audio,
                     ParticleSystem& particles);
  void update(float dt, const Uint8* keys, PartyState& party,
              ChiptuneAudio& audio, ParticleSystem& particles);
  void render(SDL_Renderer* r, const SpriteBank& sprites,
              const PartyState& party, const ParticleSystem& particles,
              int viewW, int viewH) const;

  bool isFinished() const { return finished_; }
  bool wasVictory() const { return victory_; }
  bool wasSpared() const { return spared_; }
  BossId bossId() const { return boss_; }

  void forceDodgePreview();

 private:
  void advanceHeroSelection(PartyState& party, ChiptuneAudio& audio,
                            ParticleSystem& particles);
  void resolveQueuedActions(PartyState& party, ChiptuneAudio& audio,
                            ParticleSystem& particles, float timingAccuracy);
  void startDodgeWave();

  BossId boss_ = BossId::Caine;
  std::string bossName_ = "CAINE";
  SpriteId bossSprite_ = SpriteId::Caine;
  bool bossGlitched_ = false;

  BattlePhase phase_ = BattlePhase::HeroSelect;
  int activeHeroIdx_ = 0;  // 0..2
  int menuIndex_ = 0;      // 0=COMBAT, 1=SPECIAL, 2=OBJET, 3=DEFENSE, 4=EPARGNER
  int itemIndex_ = 0;
  std::array<HeroAction, 3> queued_{HeroAction::None, HeroAction::None, HeroAction::None};

  int enemyHp_ = 160;
  int enemyMaxHp_ = 160;
  int mercy_ = 0;
  int tp_ = 30;
  int turn_ = 0;
  bool teamShield_ = false;
  bool slowBullets_ = false;

  float time_ = 0.0f;
  float shakeTimer_ = 0.0f;
  float enemyFlash_ = 0.0f;
  float attackCursor_ = 0.0f;
  float attackDir_ = 1.0f;
  float dodgeTimer_ = 0.0f;
  float invulnTimer_ = 0.0f;
  float grazeFlash_ = 0.0f;

  float soulX_ = 312.0f;
  float soulY_ = 192.0f;

  std::string message_;
  std::vector<Bullet> bullets_;
  bool finished_ = false;
  bool victory_ = false;
  bool spared_ = false;
};
