#pragma once
#include <SDL2/SDL.h>
#include <array>
#include <string>
#include <vector>
#include "sprites.hpp"

enum class HeroId { Pomni = 0, Jax, Ragatha, Kinger, Gangle, Zooble, Gummigoo, Count };

struct Hero {
  HeroId id;
  std::string name;
  std::string role;
  std::string skillName;
  std::string skillDesc;
  int skillTpCost;
  SpriteId sprite;
  SDL_Color accentColor;
  int hp;
  int maxHp;
  int atk;
  int def;
  bool defending = false;
};

struct StoryFlags {
  bool introSeen = false;
  bool hallwayPuzzleSolved = false;
  bool gloinkDefeated = false;
  bool gloinkSpared = false;
  bool kaufmoDefeated = false;
  bool kaufmoSpared = false;
  bool caineDefeated = false;
  bool candyDefeated = false;
  bool candySpared = false;
  bool manorDefeated = false;
  bool manorSpared = false;
  bool spudsysDefeated = false;
  bool spudsysSpared = false;
  int currentZone = 0;  // 0=CircusTent..6=SpudsysFastFood
  int popcornCount = 3;
  int pieCount = 2;
};

class PartyState {
 public:
  PartyState();

  void reset();
  Hero& hero(HeroId id) { return roster_[static_cast<int>(id)]; }
  const Hero& hero(HeroId id) const { return roster_[static_cast<int>(id)]; }

  Hero& active(int slot) { return hero(activeSlots_[slot]); }
  const Hero& active(int slot) const { return hero(activeSlots_[slot]); }
  HeroId activeId(int slot) const { return activeSlots_[slot]; }

  // Cycle ally in slot 1 or 2 (slot 0 is always Pomni)
  void cycleAlly(int slot);
  void healAll();
  bool allDown() const;

  bool saveJson(const std::string& path) const;
  bool loadJson(const std::string& path);

  StoryFlags flags;

 private:
  std::array<Hero, static_cast<int>(HeroId::Count)> roster_;
  std::array<HeroId, 3> activeSlots_{HeroId::Pomni, HeroId::Jax, HeroId::Ragatha};
};
