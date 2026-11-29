#include "party.hpp"
#include <algorithm>
#include <fstream>
#include <sstream>

PartyState::PartyState() { reset(); }

void PartyState::reset() {
  roster_[static_cast<int>(HeroId::Pomni)] = {
      HeroId::Pomni, "POMNI", "CHEF", "RAPPEL DU CIRQUE",
      "APAISE LE BOSS (+35% PAIX)", 45, SpriteId::Pomni,
      {230, 57, 70, 255}, 90, 90, 11, 8, false};

  roster_[static_cast<int>(HeroId::Jax)] = {
      HeroId::Jax, "JAX", "FARCEUR", "FARCE EXPLOSIVE",
      "GROS DEGATS CRITIQUES", 35, SpriteId::Jax,
      {157, 107, 206, 255}, 110, 110, 16, 6, false};

  roster_[static_cast<int>(HeroId::Ragatha)] = {
      HeroId::Ragatha, "RAGATHA", "SOUTIEN", "RECONFORT",
      "SOIGNE TOUT LE TRIO (+28 PV)", 32, SpriteId::Ragatha,
      {91, 155, 213, 255}, 100, 100, 9, 10, false};

  roster_[static_cast<int>(HeroId::Kinger)] = {
      HeroId::Kinger, "KINGER", "TANK", "FORT D'OREILLERS",
      "BOUCLIER D'EQUIPE (-50% DEG)", 30, SpriteId::Kinger,
      {233, 216, 166, 255}, 130, 130, 10, 14, false};

  roster_[static_cast<int>(HeroId::Gangle)] = {
      HeroId::Gangle, "GANGLE", "PACIFISTE", "MASQUE COMIQUE",
      "+38% PAIX SUR L'ENNEMI", 25, SpriteId::Gangle,
      {255, 143, 163, 255}, 85, 85, 8, 9, false};

  roster_[static_cast<int>(HeroId::Zooble)] = {
      HeroId::Zooble, "ZOOBLE", "POLYVALENT", "LANCER DE PIECE",
      "DEGATS + RALENTIT LES TIRS", 25, SpriteId::Zooble,
      {46, 196, 182, 255}, 105, 105, 13, 11, false};

  roster_[static_cast<int>(HeroId::Gummigoo)] = {
      HeroId::Gummigoo, "GUMMIGOO", "BANDIT", "LASSO SIROP",
      "DEGATS + +22% PAIX", 30, SpriteId::Gummigoo,
      {72, 202, 114, 255}, 115, 115, 14, 10, false};

  activeSlots_ = {HeroId::Pomni, HeroId::Jax, HeroId::Ragatha};
  flags = StoryFlags{};
}

void PartyState::cycleAlly(int slot) {
  if (slot < 1 || slot > 2) return;
  int otherSlot = (slot == 1) ? 2 : 1;
  int cur = static_cast<int>(activeSlots_[slot]);
  for (int tries = 0; tries < static_cast<int>(HeroId::Count); ++tries) {
    cur = 1 + (cur % (static_cast<int>(HeroId::Count) - 1));
    HeroId candidate = static_cast<HeroId>(cur);
    if (candidate != activeSlots_[otherSlot]) {
      activeSlots_[slot] = candidate;
      return;
    }
  }
}

void PartyState::healAll() {
  for (auto& h : roster_) {
    h.hp = h.maxHp;
    h.defending = false;
  }
}

bool PartyState::allDown() const {
  for (int i = 0; i < 3; ++i) {
    if (active(i).hp > 0) return false;
  }
  return true;
}

bool PartyState::saveJson(const std::string& path) const {
  std::ofstream out(path);
  if (!out.is_open()) return false;
  out << "{\n";
  out << "  \"currentZone\": " << flags.currentZone << ",\n";
  out << "  \"introSeen\": " << (flags.introSeen ? 1 : 0) << ",\n";
  out << "  \"hallwayPuzzleSolved\": " << (flags.hallwayPuzzleSolved ? 1 : 0) << ",\n";
  out << "  \"gloinkDefeated\": " << (flags.gloinkDefeated ? 1 : 0) << ",\n";
  out << "  \"gloinkSpared\": " << (flags.gloinkSpared ? 1 : 0) << ",\n";
  out << "  \"kaufmoDefeated\": " << (flags.kaufmoDefeated ? 1 : 0) << ",\n";
  out << "  \"kaufmoSpared\": " << (flags.kaufmoSpared ? 1 : 0) << ",\n";
  out << "  \"caineDefeated\": " << (flags.caineDefeated ? 1 : 0) << ",\n";
  out << "  \"candyDefeated\": " << (flags.candyDefeated ? 1 : 0) << ",\n";
  out << "  \"candySpared\": " << (flags.candySpared ? 1 : 0) << ",\n";
  out << "  \"manorDefeated\": " << (flags.manorDefeated ? 1 : 0) << ",\n";
  out << "  \"manorSpared\": " << (flags.manorSpared ? 1 : 0) << ",\n";
  out << "  \"spudsysDefeated\": " << (flags.spudsysDefeated ? 1 : 0) << ",\n";
  out << "  \"spudsysSpared\": " << (flags.spudsysSpared ? 1 : 0) << ",\n";
  out << "  \"popcornCount\": " << flags.popcornCount << ",\n";
  out << "  \"pieCount\": " << flags.pieCount << ",\n";
  out << "  \"slot1\": " << static_cast<int>(activeSlots_[1]) << ",\n";
  out << "  \"slot2\": " << static_cast<int>(activeSlots_[2]) << "\n";
  out << "}\n";
  return out.good();
}

namespace {
int extractInt(const std::string& src, const std::string& key, int fallback) {
  std::string needle = "\"" + key + "\":";
  auto pos = src.find(needle);
  if (pos == std::string::npos) return fallback;
  pos += needle.size();
  while (pos < src.size() && (src[pos] == ' ' || src[pos] == '\t')) pos++;
  try {
    return std::stoi(src.substr(pos));
  } catch (...) {
    return fallback;
  }
}
}  // namespace

bool PartyState::loadJson(const std::string& path) {
  std::ifstream in(path);
  if (!in.is_open()) return false;
  std::stringstream ss;
  ss << in.rdbuf();
  std::string data = ss.str();

  flags.currentZone = std::clamp(extractInt(data, "currentZone", 0), 0, 6);
  flags.introSeen = extractInt(data, "introSeen", 0) != 0;
  flags.hallwayPuzzleSolved = extractInt(data, "hallwayPuzzleSolved", 0) != 0;
  flags.gloinkDefeated = extractInt(data, "gloinkDefeated", 0) != 0;
  flags.gloinkSpared = extractInt(data, "gloinkSpared", 0) != 0;
  flags.kaufmoDefeated = extractInt(data, "kaufmoDefeated", 0) != 0;
  flags.kaufmoSpared = extractInt(data, "kaufmoSpared", 0) != 0;
  flags.caineDefeated = extractInt(data, "caineDefeated", 0) != 0;
  flags.candyDefeated = extractInt(data, "candyDefeated", 0) != 0;
  flags.candySpared = extractInt(data, "candySpared", 0) != 0;
  flags.manorDefeated = extractInt(data, "manorDefeated", 0) != 0;
  flags.manorSpared = extractInt(data, "manorSpared", 0) != 0;
  flags.spudsysDefeated = extractInt(data, "spudsysDefeated", 0) != 0;
  flags.spudsysSpared = extractInt(data, "spudsysSpared", 0) != 0;
  flags.popcornCount = std::max(0, extractInt(data, "popcornCount", 3));
  flags.pieCount = std::max(0, extractInt(data, "pieCount", 2));

  int s1 = std::clamp(extractInt(data, "slot1", 1), 1, static_cast<int>(HeroId::Count) - 1);
  int s2 = std::clamp(extractInt(data, "slot2", 2), 1, static_cast<int>(HeroId::Count) - 1);
  if (s1 == s2) s2 = (s1 == 2) ? 1 : 2;
  activeSlots_[1] = static_cast<HeroId>(s1);
  activeSlots_[2] = static_cast<HeroId>(s2);
  healAll();
  return true;
}
