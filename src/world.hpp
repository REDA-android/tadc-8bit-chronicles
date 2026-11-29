#pragma once
#include <SDL2/SDL.h>
#include <array>
#include <deque>
#include <string>
#include <vector>
#include "audio.hpp"
#include "particles.hpp"
#include "party.hpp"
#include "sprites.hpp"

enum class ZoneId {
  CircusTent = 0,
  Hallway = 1,
  GloinkLair = 2,
  AbstractRift = 3,
  CandyKingdom = 4,
  MildenhallManor = 5,
  SpudsysFastFood = 6
};
enum class BossId {
  None = 0,
  GloinkQueen = 1,
  KaufmoAbstract = 2,
  Caine = 3,
  Gummigoo = 4,
  GhostBaron = 5,
  ManagerGangle = 6,
  GloinkMob = 7
};

struct Npc {
  std::string id;
  std::string name;
  SpriteId sprite;
  float x, y;
  float voicePitch;
  std::vector<std::string> lines;
  BossId triggersBoss = BossId::None;
  bool isSaveStar = false;
  bool isTeamBoard = false;
  bool glitched = false;
};

struct Chest {
  std::string id;
  float x, y;
  bool opened = false;
  std::string rewardText;
  bool givesPopcorn = true;
};

struct RoamingEnemy {
  float x, y;
  float homeX, homeY;
  float vx = 0.0f, vy = 0.0f;
  SpriteId sprite = SpriteId::GloinkEnemy;
  bool alerted = false;
  bool defeated = false;
  float patrolPhase = 0.0f;
};

struct Portal {
  float x, y, w, h;
  ZoneId targetZone;
  float spawnX, spawnY;
  std::string label;
  bool requiresPuzzle = false;
  bool requiresGloink = false;
};

class World {
 public:
  static constexpr int kTileSize = 32;
  static constexpr int kCols = 30;
  static constexpr int kRows = 20;
  static constexpr int kMapW = kCols * kTileSize;  // 960
  static constexpr int kMapH = kRows * kTileSize;  // 640

  void init(PartyState& party);
  void loadZone(ZoneId zone, float spawnX, float spawnY, PartyState& party,
                ChiptuneAudio& audio);

  void update(float dt, const Uint8* keys, PartyState& party,
              ParticleSystem& particles, ChiptuneAudio& audio,
              BossId& outEncounterBoss);
  void render(SDL_Renderer* r, const SpriteBank& sprites,
              const PartyState& party, const ParticleSystem& particles,
              int viewW, int viewH) const;

  const Npc* findNearbyNpc(float range = 52.0f) const;
  bool isDialogueOpen() const { return !dialogueLines_.empty(); }
  bool isTeamMenuOpen() const { return teamMenuOpen_; }
  bool isPauseMenuOpen() const { return pauseMenuOpen_; }
  void setPauseMenuOpen(bool open) { pauseMenuOpen_ = open; }

  void handleKeyDown(SDL_Scancode key, PartyState& party, ChiptuneAudio& audio,
                     BossId& outStartBoss, bool& outSaveTriggered);

  ZoneId currentZone() const { return zone_; }
  void startCustomDialogue(const std::string& speaker, SpriteId portrait,
                           float pitch, const std::vector<std::string>& lines,
                           BossId bossAfter = BossId::None);
  void clearActiveEnemyCooldown() { encounterCooldown_ = 2.0f; }

  float playerX = 464.0f;
  float playerY = 400.0f;
  bool playerFlipX = false;
  int playerDir = 0;  // 0=down, 1=up, 2=left, 3=right
  float walkAnim = 0.0f;
  bool isDashing = false;
  float camX = 0.0f;
  float camY = 0.0f;
  float time = 0.0f;

 private:
  void buildTilemap(ZoneId zone, const PartyState& party);
  bool isTileSolid(int tx, int ty) const;
  bool canStandAt(float x, float y) const;
  void renderZoneDecor(SDL_Renderer* r, const SpriteBank& sprites, int cx,
                       int cy, const PartyState& party) const;
  void renderLightingAndVignette(SDL_Renderer* r, int cx, int cy, int viewW,
                                 int viewH) const;

  ZoneId zone_ = ZoneId::CircusTent;
  int tileMap_[kRows][kCols]{};
  bool solidMap_[kRows][kCols]{};
  std::vector<Npc> npcs_;
  std::vector<Chest> chests_;
  std::vector<RoamingEnemy> enemies_;
  std::vector<Portal> portals_;
  float encounterCooldown_ = 0.0f;

  // Trail history for Deltarune-style party followers
  struct TrailPoint {
    float x, y;
    bool flip;
  };
  std::deque<TrailPoint> trail_;

  // Hallway 3-switch puzzle
  std::array<bool, 3> switches_{false, false, false};

  // Dialogue state
  std::string speakerName_;
  SpriteId speakerPortrait_ = SpriteId::Pomni;
  float speakerPitch_ = 440.0f;
  std::vector<std::string> dialogueLines_;
  size_t lineIndex_ = 0;
  float charProgress_ = 0.0f;
  int lastBlipChar_ = -1;
  BossId pendingBoss_ = BossId::None;

  // Overlays
  bool teamMenuOpen_ = false;
  bool pauseMenuOpen_ = false;
  int teamCursor_ = 0;  // 0=slot1, 1=slot2
  float fadeAlpha_ = 0.0f;
};
