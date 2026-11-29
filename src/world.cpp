#include "world.hpp"
#include <algorithm>
#include <cmath>
#include <cstdlib>
#include "font.hpp"

void World::init(PartyState& party) {
  time = 0.0f;
  switches_ = {party.flags.hallwayPuzzleSolved, party.flags.hallwayPuzzleSolved,
               party.flags.hallwayPuzzleSolved};
  ZoneId z = static_cast<ZoneId>(std::clamp(party.flags.currentZone, 0, 6));
  ChiptuneAudio dummy;
  loadZone(z, 464.0f, 384.0f, party, dummy);
}

void World::buildTilemap(ZoneId zone, const PartyState& party) {
  auto fillAll = [&](int floorA, int floorB, int wallTile) {
    for (int y = 0; y < kRows; ++y) {
      for (int x = 0; x < kCols; ++x) {
        bool border = (y <= 2 || y == kRows - 1 || x == 0 || x == kCols - 1);
        tileMap_[y][x] = border ? wallTile : (((x + y) % 2 == 0) ? floorA : floorB);
        solidMap_[y][x] = border;
      }
    }
  };
  auto setTile = [&](int x, int y, int tid, bool solid) {
    if (x >= 0 && x < kCols && y >= 0 && y < kRows) {
      tileMap_[y][x] = tid;
      solidMap_[y][x] = solid;
    }
  };
  auto fillRect = [&](int x0, int y0, int w, int h, int tid, bool solid) {
    for (int y = y0; y < y0 + h; ++y)
      for (int x = x0; x < x0 + w; ++x) setTile(x, y, tid, solid);
  };

  if (zone == ZoneId::CircusTent) {
    fillAll(0, 1, 3);
    // Wooden stage at north center
    fillRect(11, 3, 8, 3, 4, false);
    // Royal red carpet down the center
    fillRect(13, 6, 4, 13, 2, false);
    // Toy block obstacles (SOLID!)
    setTile(6, 7, 5, true);
    setTile(7, 7, 6, true);
    setTile(6, 8, 6, true);
    setTile(22, 7, 6, true);
    setTile(23, 7, 5, true);
    setTile(23, 8, 5, true);
    // Kinger's Pillow Fort (SOLID walls with open entrance)
    fillRect(4, 13, 5, 1, 7, true);
    fillRect(4, 14, 1, 3, 7, true);
    fillRect(8, 14, 1, 3, 7, true);
    fillRect(4, 16, 2, 1, 7, true);
    // Open portal doorways through walls
    fillRect(29, 8, 1, 3, 40, false);   // East -> Hallway
    fillRect(0, 8, 1, 3, 40, false);    // West -> Ch.2 Candy
    fillRect(13, 19, 4, 1, 40, false);  // South -> Ch.3 Manor
    fillRect(4, 2, 3, 1, 40, false);    // North-West -> Ch.4 Spudsy's
  } else if (zone == ZoneId::Hallway) {
    fillAll(8, 8, 9);
    // Character bedroom doors along north wall
    const int doors[5] = {5, 10, 15, 20, 25};
    for (int dx : doors) setTile(dx, 2, 10, true);
    // Decorative pillars creating tactical paths around roaming enemies
    setTile(9, 7, 9, true);
    setTile(9, 13, 9, true);
    setTile(20, 7, 9, true);
    setTile(20, 13, 9, true);
    // 3 Puzzle Switches
    const int sx[3] = {8, 15, 22};
    const int sy[3] = {10, 12, 10};
    for (int i = 0; i < 3; ++i) {
      bool on = switches_[i] || party.flags.hallwayPuzzleSolved;
      setTile(sx[i], sy[i], on ? 12 : 11, false);
    }
    fillRect(0, 8, 1, 3, 40, false);   // West -> CircusTent
    fillRect(29, 8, 1, 3, 40, false);  // East -> GloinkLair
  } else if (zone == ZoneId::GloinkLair) {
    fillAll(16, 16, 17);
    // Crystal formations (SOLID)
    fillRect(7, 6, 2, 2, 17, true);
    fillRect(7, 13, 2, 2, 17, true);
    fillRect(20, 6, 2, 2, 17, true);
    fillRect(20, 13, 2, 2, 17, true);
    fillRect(0, 8, 1, 3, 40, false);
    fillRect(29, 8, 1, 3, 40, false);
  } else if (zone == ZoneId::AbstractRift) {
    fillAll(20, 20, 21);
    // Fractured glitch monoliths (SOLID)
    setTile(8, 6, 21, true);
    setTile(21, 6, 21, true);
    setTile(8, 14, 21, true);
    setTile(21, 14, 21, true);
    fillRect(0, 8, 1, 3, 40, false);
  } else if (zone == ZoneId::CandyKingdom) {
    fillAll(24, 24, 25);
    // Maple Syrup River cutting through the canyon (SOLID!)
    fillRect(13, 3, 3, 16, 26, true);
    // 2 Wooden Bridges over the syrup river (WALKABLE!)
    fillRect(13, 7, 3, 2, 27, false);
    fillRect(13, 14, 3, 2, 27, false);
    // Frosting rock outcrops
    setTile(6, 6, 25, true);
    setTile(23, 13, 25, true);
    fillRect(29, 8, 1, 3, 40, false);  // East -> CircusTent
  } else if (zone == ZoneId::MildenhallManor) {
    fillAll(32, 32, 34);
    fillRect(13, 3, 4, 16, 33, false);  // Crimson Victorian runner
    // Haunted pillars (SOLID)
    setTile(7, 6, 34, true);
    setTile(7, 13, 34, true);
    setTile(22, 6, 34, true);
    setTile(22, 13, 34, true);
    fillRect(13, 19, 4, 1, 40, false);  // South -> CircusTent
  } else if (zone == ZoneId::SpudsysFastFood) {
    fillAll(36, 36, 37);
    // Solid Chrome Kitchen Counter along the right side with an open service gap!
    fillRect(17, 4, 1, 5, 38, true);
    fillRect(17, 12, 1, 6, 38, true);
    // Solid Red Diner Booths on the left!
    fillRect(4, 5, 3, 2, 39, true);
    fillRect(4, 10, 3, 2, 39, true);
    fillRect(4, 15, 3, 2, 39, true);
    fillRect(0, 8, 1, 3, 40, false);  // West -> CircusTent
  }
}

bool World::isTileSolid(int tx, int ty) const {
  if (tx < 0 || tx >= kCols || ty < 0 || ty >= kRows) return true;
  return solidMap_[ty][tx];
}

bool World::canStandAt(float x, float y) const {
  // Compact feet hitbox (18x14 centered at feet of 32x32 cell)
  const float left = x + 7.0f;
  const float right = x + 25.0f;
  const float top = y + 16.0f;
  const float bottom = y + 30.0f;
  int tx0 = static_cast<int>(left) / kTileSize;
  int tx1 = static_cast<int>(right) / kTileSize;
  int ty0 = static_cast<int>(top) / kTileSize;
  int ty1 = static_cast<int>(bottom) / kTileSize;
  for (int ty = ty0; ty <= ty1; ++ty) {
    for (int tx = tx0; tx <= tx1; ++tx) {
      if (isTileSolid(tx, ty)) return false;
    }
  }
  return true;
}

void World::loadZone(ZoneId zone, float spawnX, float spawnY, PartyState& party,
                     ChiptuneAudio& audio) {
  zone_ = zone;
  party.flags.currentZone = static_cast<int>(zone);
  playerX = spawnX;
  playerY = spawnY;
  fadeAlpha_ = 1.0f;
  teamMenuOpen_ = false;
  pauseMenuOpen_ = false;
  dialogueLines_.clear();
  pendingBoss_ = BossId::None;
  encounterCooldown_ = 1.0f;

  buildTilemap(zone_, party);

  trail_.clear();
  for (int i = 0; i < 45; ++i) {
    trail_.push_back({playerX - i * 2.4f, playerY, false});
  }

  npcs_.clear();
  chests_.clear();
  enemies_.clear();
  portals_.clear();

  if (zone_ == ZoneId::CircusTent) {
    audio.setTrack(MusicTrack::Overworld);
    npcs_ = {
        {"save",
         "SAUVEGARDE",
         SpriteId::SaveStar,
         464.0f,
         310.0f,
         640.0f,
         {"* LA LUMIERE DU CHAPITEAU REMPLIT TON TRIO DE DETERMINATION.",
          "* PARTIE SAUVEGARDEE DANS SAVEGAME.JSON ! TOUS LES PV RESTAURES."},
         BossId::None,
         true,
         false,
         false},
        {"teamboard",
         "EQUIPE [T]",
         SpriteId::Bubble,
         352.0f,
         320.0f,
         700.0f,
         {},
         BossId::None,
         false,
         true,
         false},
        {"kinger",
         "KINGER",
         SpriteId::Kinger,
         192.0f,
         468.0f,
         225.0f,
         {"* AAH !! OH... C'EST TOI, POMNI.",
          "* KAUFMO N'EST PAS SORTI DE SA CHAMBRE CE MATIN...",
          "* VA DANS LE COULOIR A L'EST POUR VERIFIER, ET UTILISE [SHIFT] POUR COURIR !"},
         BossId::None,
         false,
         false,
         false},
        {"gangle",
         "GANGLE",
         SpriteId::Gangle,
         736.0f,
         448.0f,
         580.0f,
         {"* SI TU AS BESOIN DE MOI DANS TON TRIO, PARLE A BUBBLE AU CENTRE !",
          "* MON MASQUE COMIQUE PEUT APAISER LES BOSS EN UN CLIN D'OEIL."},
         BossId::None,
         false,
         false,
         false},
        {"zooble",
         "ZOOBLE",
         SpriteId::Zooble,
         352.0f,
         496.0f,
         340.0f,
         {"* LES GLOINKS PATROUILLENT DANS LE COULOIR DES CHAMBRES.",
          "* ESQUIVE-LES AVEC [SHIFT] OU AFFRONTE-LES EN COMBAT TRIO !"},
         BossId::None,
         false,
         false,
         false},
        {"disappearing_guy",
         "HOMME QUI DISPARAIT",
         SpriteId::DisappearingGuy,
         608.0f,
         320.0f,
         390.0f,
         {"* OH SALU--",
          "* (IL A ENCORE DISPARU AVANT DE FINIR SA PHRASE...)"},
         BossId::None,
         false,
         false,
         false},
        {"caine",
         "CAINE (BOSS)",
         SpriteId::Caine,
         464.0f,
         140.0f,
         540.0f,
         {"* MESDAMES ET MESSIEURS ! LE SPECTACLE DU JOUR EST PRET !",
          "* VOUS VOULEZ DEFIER LE MAITRE DU CIRQUE EN PERSONNE ? EN SCENE !"},
         BossId::Caine,
         false,
         false,
         false},
    };
    chests_ = {
        {"tent_chest", 768.0f, 160.0f, false, "+1 POPCORN DU CIRQUE (+45 PV) !", true},
    };
    portals_ = {
        {920.0f, 256.0f, 40.0f, 96.0f, ZoneId::Hallway, 64.0f, 288.0f,
         "COULOIR ->", false, false},
        {0.0f, 256.0f, 40.0f, 96.0f, ZoneId::CandyKingdom, 860.0f, 288.0f,
         "<- CH.2 BONBONS", false, false},
        {416.0f, 600.0f, 128.0f, 40.0f, ZoneId::MildenhallManor, 464.0f, 520.0f,
         "CH.3 MANOIR v", false, false},
        {128.0f, 64.0f, 96.0f, 38.0f, ZoneId::SpudsysFastFood, 72.0f, 288.0f,
         "^ CH.4 SPUDSY'S", false, false},
    };
  } else if (zone_ == ZoneId::Hallway) {
    audio.setTrack(MusicTrack::Hallway);
    npcs_ = {
        {"kaufmo_door",
         "PORTE DE KAUFMO",
         SpriteId::KaufmoAbstract,
         480.0f,
         120.0f,
         180.0f,
         {"* LA PORTE DE KAUFMO VIBRE D'UNE ENERGIE ABSTRAITE...",
          "* ACTIVE LES 3 DALLES JAUNES DU COULOIR POUR OUVRIR L'ANTRE DES GLOINKS !"},
         BossId::None,
         false,
         false,
         true},
    };
    chests_ = {
        {"hall_chest", 160.0f, 480.0f, false, "+1 TARTE DE RAGATHA (+35 PV TRIO) !", false},
    };
    enemies_ = {
        {384.0f, 256.0f, 384.0f, 256.0f, 0.0f, 0.0f, SpriteId::GloinkEnemy, false, false, 0.0f},
        {640.0f, 416.0f, 640.0f, 416.0f, 0.0f, 0.0f, SpriteId::GloinkEnemy, false, false, 2.2f},
    };
    portals_ = {
        {0.0f, 256.0f, 40.0f, 96.0f, ZoneId::CircusTent, 856.0f, 288.0f,
         "<- CHAPITEAU", false, false},
        {920.0f, 256.0f, 40.0f, 96.0f, ZoneId::GloinkLair, 64.0f, 288.0f,
         "ANTRE GLOINKS ->", true, false},
    };
  } else if (zone_ == ZoneId::GloinkLair) {
    audio.setTrack(MusicTrack::Overworld);
    if (!party.flags.gloinkDefeated) {
      npcs_ = {
          {"gloink_queen",
           "REINE GLOINK",
           SpriteId::GloinkQueen,
           512.0f,
           288.0f,
           360.0f,
           {"* TOUT DOIT DEVENIR GLOINK ! MEME VOTRE PETITE EQUIPE 8-BIT !",
            "* JAX: 'SUPER, UN VER GEANT. POMNI, ON LUI MONTRE NOTRE COMBO TRIO ?'"},
           BossId::GloinkQueen,
           false,
           false,
           false},
      };
    }
    enemies_ = {
        {320.0f, 224.0f, 320.0f, 224.0f, 0.0f, 0.0f, SpriteId::GloinkEnemy, false, false, 0.5f},
        {352.0f, 448.0f, 352.0f, 448.0f, 0.0f, 0.0f, SpriteId::GloinkEnemy, false, false, 1.8f},
        {736.0f, 320.0f, 736.0f, 320.0f, 0.0f, 0.0f, SpriteId::GloinkEnemy, false, false, 3.1f},
    };
    chests_ = {
        {"gloink_chest", 464.0f, 512.0f, false, "+1 POPCORN DU CIRQUE (+45 PV) !", true},
    };
    portals_ = {
        {0.0f, 256.0f, 40.0f, 96.0f, ZoneId::Hallway, 856.0f, 288.0f,
         "<- COULOIR", false, false},
        {920.0f, 256.0f, 40.0f, 96.0f, ZoneId::AbstractRift, 72.0f, 288.0f,
         "FAILLE ABSTRAITE ->", false, true},
    };
  } else if (zone_ == ZoneId::AbstractRift) {
    audio.setTrack(MusicTrack::Hallway);
    if (!party.flags.kaufmoDefeated) {
      npcs_ = {
          {"kaufmo_boss",
           "KAUFMO ABSTRAIT",
           SpriteId::KaufmoAbstract,
           544.0f,
           288.0f,
           140.0f,
           {"* ... K-KAUFMO... NE VOIT PLUS QUE DES PIXELS BRISES...",
            "* RAGATHA: 'POMNI ! ON PEUT L'APAISER AVEC RAPPEL DU CIRQUE OU L'AFFRONTER !'",
            "* LA FAILLE SE REFERME ! PREPAREZ-VOUS POUR LE BOSS FINAL !"},
           BossId::KaufmoAbstract,
           false,
           false,
           true},
      };
    } else {
      npcs_ = {
          {"victory_star",
           "CHAPITRE 1 TERMINE",
           SpriteId::SaveStar,
           512.0f,
           288.0f,
           680.0f,
           {"* LA FAILLE EST STABILISEE ! KAUFMO REPOSE EN PAIX.",
            "* RETOURNE AU CHAPITEAU EXPLORER LES CHAPITRES 2, 3 ET 4 !"},
           BossId::None,
           true,
           false,
           false},
      };
    }
    portals_ = {
        {0.0f, 256.0f, 40.0f, 96.0f, ZoneId::GloinkLair, 856.0f, 288.0f,
         "<- ANTRE", false, false},
    };
  } else if (zone_ == ZoneId::CandyKingdom) {
    audio.setTrack(MusicTrack::Overworld);
    npcs_ = {
        {"loolilalu",
         "PR. LOOLILALU",
         SpriteId::Loolilalu,
         672.0f,
         224.0f,
         590.0f,
         {"* BIENVENUE AU ROYAUME DU CANYON DE BONBONS !",
          "* TRAVERSE LES PONTS SUR LA RIVIERE DE SIROP D'ERABLE POUR TROUVER GUMMIGOO !"},
         BossId::None,
         false,
         false,
         false},
        {"gummigoo",
         "GUMMIGOO",
         SpriteId::Gummigoo,
         224.0f,
         320.0f,
         315.0f,
         {"* OH LA ! PAS UN PAS DE PLUS, LES GENS DU CIRQUE !",
          "* CE SIROP D'ERABLE APPARTIENT A MON VILLAGE ! EN GARDE !"},
         BossId::Gummigoo,
         false,
         false,
         false},
    };
    enemies_ = {
        {608.0f, 448.0f, 608.0f, 448.0f, 0.0f, 0.0f, SpriteId::GloinkEnemy, false, false, 1.0f},
        {288.0f, 192.0f, 288.0f, 192.0f, 0.0f, 0.0f, SpriteId::GloinkEnemy, false, false, 2.5f},
    };
    chests_ = {
        {"candy_chest", 128.0f, 512.0f, false, "+1 TARTE DE RAGATHA (+35 PV TRIO) !", false},
    };
    portals_ = {
        {920.0f, 256.0f, 40.0f, 96.0f, ZoneId::CircusTent, 64.0f, 288.0f,
         "CHAPITEAU ->", false, false},
    };
  } else if (zone_ == ZoneId::MildenhallManor) {
    audio.setTrack(MusicTrack::Hallway);
    npcs_ = {
        {"kinger_lucid",
         "KINGER (LUCIDE)",
         SpriteId::KingerLucid,
         320.0f,
         352.0f,
         225.0f,
         {"* DANS LE NOIR, MES SOUVENIRS REVIENNENT CLAIREMENT, POMNI...",
          "* LE BARON MILDENHALL NOUS ATTEND AU NORD. MON BOUCLIER TE PROTEGERA !"},
         BossId::None,
         false,
         false,
         false},
        {"ghost_baron",
         "BARON MILDENHALL",
         SpriteId::GhostBaron,
         464.0f,
         160.0f,
         195.0f,
         {"* QUI OSE TROUBLER LE REPOS ETERNEL DU MANOIR MILDENHALL ?!",
          "* KINGER: 'ON VEUT JUSTE SORTIR D'ICI, BARON !' — EN GARDE !"},
         BossId::GhostBaron,
         false,
         false,
         true},
    };
    enemies_ = {
        {640.0f, 320.0f, 640.0f, 320.0f, 0.0f, 0.0f, SpriteId::GloinkEnemy, false, false, 0.7f},
    };
    chests_ = {
        {"manor_chest", 160.0f, 160.0f, false, "+1 POPCORN DU CIRQUE (+45 PV) !", true},
    };
    portals_ = {
        {416.0f, 600.0f, 128.0f, 40.0f, ZoneId::CircusTent, 464.0f, 528.0f,
         "^ CHAPITEAU", false, false},
    };
  } else if (zone_ == ZoneId::SpudsysFastFood) {
    audio.setTrack(MusicTrack::SpudsysBoss);
    npcs_ = {
        {"gummigoo_customer",
         "GUMMIGOO (CLIENT)",
         SpriteId::Gummigoo,
         320.0f,
         352.0f,
         315.0f,
         {"* SALUT POMNI ! JE SUIS JUSTE PASSE COMMANDER UN MENU BURGER...",
          "* FAIS LE TOUR DU COMPTOIR POUR PARLER A MANAGER GANGLE !"},
         BossId::None,
         false,
         false,
         false},
        {"manager_gangle",
         "MANAGER GANGLE",
         SpriteId::ManagerGangle,
         672.0f,
         288.0f,
         720.0f,
         {"* BIENVENUE CHEZ SPUDSY'S ! TOUT LE MONDE AU TRAVAIL AVEC LE SOURIRE !",
          "* VOUS AVEZ OUBLIE LES FRITES DANS LA COMMANDE #42 ! SERVICE EXPRESS !"},
         BossId::ManagerGangle,
         false,
         false,
         false},
    };
    chests_ = {
        {"spudsys_chest", 768.0f, 480.0f, false, "+1 TARTE DE RAGATHA (+35 PV TRIO) !", false},
    };
    portals_ = {
        {0.0f, 256.0f, 40.0f, 96.0f, ZoneId::CircusTent, 160.0f, 128.0f,
         "<- CHAPITEAU", false, false},
    };
  }

  camX = std::clamp(playerX - 300.0f, 0.0f, static_cast<float>(kMapW - 640));
  camY = std::clamp(playerY - 170.0f, 0.0f, static_cast<float>(kMapH - 360));
}

void World::startCustomDialogue(const std::string& speaker, SpriteId portrait,
                                float pitch,
                                const std::vector<std::string>& lines,
                                BossId bossAfter) {
  speakerName_ = speaker;
  speakerPortrait_ = portrait;
  speakerPitch_ = pitch;
  dialogueLines_ = lines;
  lineIndex_ = 0;
  charProgress_ = 0.0f;
  lastBlipChar_ = -1;
  pendingBoss_ = bossAfter;
}

const Npc* World::findNearbyNpc(float range) const {
  const Npc* best = nullptr;
  float bestD = range;
  for (const auto& n : npcs_) {
    float d = std::hypot(n.x - playerX, n.y - playerY);
    if (d < bestD) {
      bestD = d;
      best = &n;
    }
  }
  return best;
}

void World::handleKeyDown(SDL_Scancode key, PartyState& party,
                          ChiptuneAudio& audio, BossId& outStartBoss,
                          bool& outSaveTriggered) {
  outStartBoss = BossId::None;
  outSaveTriggered = false;

  bool confirm = (key == SDL_SCANCODE_Z || key == SDL_SCANCODE_RETURN ||
                  key == SDL_SCANCODE_SPACE);
  bool cancel = (key == SDL_SCANCODE_X || key == SDL_SCANCODE_ESCAPE);

  if (pauseMenuOpen_) {
    if (cancel || key == SDL_SCANCODE_TAB) {
      pauseMenuOpen_ = false;
      audio.playMove();
    }
    return;
  }

  if (teamMenuOpen_) {
    if (cancel || key == SDL_SCANCODE_T) {
      teamMenuOpen_ = false;
      audio.playMove();
    } else if (key == SDL_SCANCODE_UP || key == SDL_SCANCODE_W ||
               key == SDL_SCANCODE_DOWN || key == SDL_SCANCODE_S) {
      teamCursor_ = 1 - teamCursor_;
      audio.playMove();
    } else if (key == SDL_SCANCODE_LEFT || key == SDL_SCANCODE_RIGHT ||
               key == SDL_SCANCODE_A || key == SDL_SCANCODE_D || confirm) {
      party.cycleAlly(teamCursor_ + 1);
      audio.playConfirm();
    }
    return;
  }

  if ((key == SDL_SCANCODE_TAB || key == SDL_SCANCODE_ESCAPE) && !isDialogueOpen()) {
    pauseMenuOpen_ = true;
    audio.playConfirm();
    return;
  }

  if (key == SDL_SCANCODE_T && zone_ == ZoneId::CircusTent && !isDialogueOpen()) {
    teamMenuOpen_ = true;
    teamCursor_ = 0;
    audio.playConfirm();
    return;
  }

  if (isDialogueOpen()) {
    const std::string& line = dialogueLines_[lineIndex_];
    if (cancel) {
      charProgress_ = static_cast<float>(line.size());
      return;
    }
    if (!confirm) return;
    if (static_cast<size_t>(charProgress_) < line.size()) {
      charProgress_ = static_cast<float>(line.size());
      return;
    }
    if (lineIndex_ + 1 < dialogueLines_.size()) {
      lineIndex_++;
      charProgress_ = 0.0f;
      lastBlipChar_ = -1;
      audio.playConfirm();
    } else {
      BossId trigger = pendingBoss_;
      dialogueLines_.clear();
      pendingBoss_ = BossId::None;
      audio.playConfirm();
      if (trigger != BossId::None) {
        outStartBoss = trigger;
      }
    }
    return;
  }

  if (confirm) {
    // Check nearby unopened treasure chests first!
    for (auto& c : chests_) {
      if (!c.opened && std::hypot(c.x - playerX, c.y - playerY) < 46.0f) {
        c.opened = true;
        if (c.givesPopcorn) party.flags.popcornCount++;
        else party.flags.pieCount++;
        audio.playVictory();
        startCustomDialogue("COFFRE AU TRESOR", SpriteId::ChestOpen, 660.0f,
                            {"* TU OUVRES LE COFFRE ! " + c.rewardText});
        return;
      }
    }

    const Npc* near = findNearbyNpc();
    if (!near) return;
    if (near->isTeamBoard) {
      teamMenuOpen_ = true;
      teamCursor_ = 0;
      audio.playConfirm();
      return;
    }
    if (near->isSaveStar) {
      party.healAll();
      outSaveTriggered = true;
      audio.playSave();
    } else {
      audio.playConfirm();
    }
    startCustomDialogue(near->name, near->sprite, near->voicePitch, near->lines,
                        near->triggersBoss);
  }
}

void World::update(float dt, const Uint8* keys, PartyState& party,
                   ParticleSystem& particles, ChiptuneAudio& audio,
                   BossId& outEncounterBoss) {
  outEncounterBoss = BossId::None;
  time += dt;
  if (fadeAlpha_ > 0.0f) fadeAlpha_ = std::max(0.0f, fadeAlpha_ - dt * 2.6f);
  if (encounterCooldown_ > 0.0f) encounterCooldown_ = std::max(0.0f, encounterCooldown_ - dt);

  if (std::rand() % 14 == 0) {
    particles.spawnAmbientMote(64.0f + std::rand() % (kMapW - 128),
                               96.0f + std::rand() % (kMapH - 128));
  }

  if (teamMenuOpen_ || pauseMenuOpen_) return;

  if (isDialogueOpen()) {
    const std::string& line = dialogueLines_[lineIndex_];
    if (static_cast<size_t>(charProgress_) < line.size()) {
      charProgress_ += dt * 48.0f;
      int idx = static_cast<int>(charProgress_);
      if (idx / 2 != lastBlipChar_ / 2 && idx < static_cast<int>(line.size())) {
        if (line[idx] != ' ') audio.playBlip(speakerPitch_);
        lastBlipChar_ = idx;
      }
    }
    return;
  }

  float dx = 0.0f, dy = 0.0f;
  if (keys[SDL_SCANCODE_LEFT] || keys[SDL_SCANCODE_A]) dx -= 1.0f;
  if (keys[SDL_SCANCODE_RIGHT] || keys[SDL_SCANCODE_D]) dx += 1.0f;
  if (keys[SDL_SCANCODE_UP] || keys[SDL_SCANCODE_W]) dy -= 1.0f;
  if (keys[SDL_SCANCODE_DOWN] || keys[SDL_SCANCODE_S]) dy += 1.0f;

  isDashing = (keys[SDL_SCANCODE_LSHIFT] || keys[SDL_SCANCODE_RSHIFT] || keys[SDL_SCANCODE_X]);

  if (dx != 0.0f || dy != 0.0f) {
    float len = std::hypot(dx, dy);
    float spd = isDashing ? 250.0f : 155.0f;
    float nx = playerX + (dx / len) * spd * dt;
    float ny = playerY + (dy / len) * spd * dt;

    // REAL AABB sliding collision against tilemap walls, counters, rivers & blocks!
    if (canStandAt(nx, playerY)) playerX = nx;
    if (canStandAt(playerX, ny)) playerY = ny;

    if (dx < 0) {
      playerFlipX = true;
      playerDir = 2;
    } else if (dx > 0) {
      playerFlipX = false;
      playerDir = 3;
    } else if (dy < 0) {
      playerDir = 1;
    } else {
      playerDir = 0;
    }
    walkAnim += dt * (isDashing ? 19.0f : 13.0f);

    if (isDashing && std::rand() % 4 == 0) {
      particles.spawnBurst(playerX + 16, playerY + 30, 2, {255, 232, 160, 200}, 35.0f);
    }

    trail_.push_front({playerX, playerY, playerFlipX});
    if (trail_.size() > 45) trail_.pop_back();
  } else {
    walkAnim = 0.0f;
  }

  // Update Roaming Overworld Enemies (Patrol -> Alert -> Chase -> Encounter!)
  for (auto& e : enemies_) {
    if (e.defeated) continue;
    float dist = std::hypot(playerX - e.x, playerY - e.y);
    e.alerted = (dist < 135.0f && encounterCooldown_ <= 0.0f);
    float ex = e.x, ey = e.y;
    if (e.alerted) {
      float chaseSpd = 98.0f;
      ex += ((playerX - e.x) / std::max(1.0f, dist)) * chaseSpd * dt;
      ey += ((playerY - e.y) / std::max(1.0f, dist)) * chaseSpd * dt;
    } else {
      e.patrolPhase += dt * 1.8f;
      ex = e.homeX + std::sin(e.patrolPhase) * 44.0f;
      ey = e.homeY + std::cos(e.patrolPhase * 0.7f) * 26.0f;
    }
    if (canStandAt(ex, e.y)) e.x = ex;
    if (canStandAt(e.x, ey)) e.y = ey;

    if (dist < 26.0f && encounterCooldown_ <= 0.0f) {
      e.defeated = true;
      encounterCooldown_ = 2.0f;
      outEncounterBoss = BossId::GloinkMob;
      return;
    }
  }

  // Hallway 3-switch puzzle check
  if (zone_ == ZoneId::Hallway && !party.flags.hallwayPuzzleSolved) {
    const float sx[3] = {8 * 32.0f, 15 * 32.0f, 22 * 32.0f};
    const float sy[3] = {10 * 32.0f, 12 * 32.0f, 10 * 32.0f};
    for (int i = 0; i < 3; ++i) {
      if (!switches_[i] && std::hypot(playerX - sx[i], playerY - sy[i]) < 28.0f) {
        switches_[i] = true;
        tileMap_[static_cast<int>(sy[i]) / 32][static_cast<int>(sx[i]) / 32] = 12;
        audio.playConfirm();
        particles.spawnBurst(sx[i] + 16, sy[i] + 16, 18, {255, 209, 102, 255}, 90.0f);
      }
    }
    if (switches_[0] && switches_[1] && switches_[2]) {
      party.flags.hallwayPuzzleSolved = true;
      audio.playVictory();
      startCustomDialogue(
          "SYSTEME DU CIRQUE", SpriteId::SaveStar, 620.0f,
          {"* LES 3 DALLES SONT ACTIVEES ! LE PORTAIL VERS L'ANTRE DES GLOINKS EST OUVERT !"});
    }
  }

  // Check zone portals
  for (const auto& p : portals_) {
    bool inside = (playerX + 20 >= p.x && playerX + 8 <= p.x + p.w &&
                   playerY + 26 >= p.y && playerY + 12 <= p.y + p.h);
    if (inside) {
      if (p.requiresPuzzle && !party.flags.hallwayPuzzleSolved) {
        playerX -= 28.0f;
        startCustomDialogue(
            "PORTAIL VERROUILLE", SpriteId::SaveStar, 300.0f,
            {"* CE PORTAIL EST SCELLE ! ACTIVE LES 3 DALLES JAUNES DU COULOIR D'ABORD."});
        return;
      }
      if (p.requiresGloink && !party.flags.gloinkDefeated) {
        playerX -= 28.0f;
        startCustomDialogue(
            "REINE GLOINK", SpriteId::GloinkQueen, 360.0f,
            {"* PAS SI VITE ! PERSONNE NE PASSE SANS AFFRONTER LA REINE GLOINK !"});
        return;
      }
      loadZone(p.targetZone, p.spawnX, p.spawnY, party, audio);
      return;
    }
  }

  float targetX = std::clamp(playerX - 300.0f, 0.0f, static_cast<float>(kMapW - 640));
  float targetY = std::clamp(playerY - 170.0f, 0.0f, static_cast<float>(kMapH - 360));
  camX += (targetX - camX) * std::min(1.0f, dt * 9.0f);
  camY += (targetY - camY) * std::min(1.0f, dt * 9.0f);
}

void World::renderZoneDecor(SDL_Renderer* r, const SpriteBank& sprites, int cx,
                            int cy, const PartyState& party) const {
  // 100% Unified Pixel-Art 32x32 Tilemap (Deltarune / Undertale cohesion!)
  for (int y = 0; y < kRows; ++y) {
    int sy = y * kTileSize - cy;
    if (sy + kTileSize < 0 || sy > 360) continue;
    for (int x = 0; x < kCols; ++x) {
      int sx = x * kTileSize - cx;
      if (sx + kTileSize < 0 || sx > 640) continue;
      sprites.drawTile(r, tileMap_[y][x], sx, sy);
    }
  }

  // Animated neon rift cracks in Abstract Rift
  if (zone_ == ZoneId::AbstractRift) {
    SDL_SetRenderDrawBlendMode(r, SDL_BLENDMODE_BLEND);
    SDL_SetRenderDrawColor(r, 0, 245, 212, 165);
    SDL_RenderDrawLine(r, 96 - cx, 128 - cy, 864 - cx, 512 - cy);
    SDL_SetRenderDrawColor(r, 255, 42, 133, 165);
    SDL_RenderDrawLine(r, 864 - cx, 128 - cy, 96 - cx, 512 - cy);
  }

  // Clean portal labels above glowing doorways
  for (const auto& p : portals_) {
    bool locked = (p.requiresPuzzle && !party.flags.hallwayPuzzleSolved) ||
                  (p.requiresGloink && !party.flags.gloinkDefeated);
    int lw = Font::measureText(p.label, 1) + 10;
    int lx = std::clamp(static_cast<int>(p.x + p.w * 0.5f) - cx - lw / 2, 6, 634 - lw);
    int ly = std::clamp(static_cast<int>(p.y) - 16 - cy, 34, 340);
    SDL_SetRenderDrawBlendMode(r, SDL_BLENDMODE_BLEND);
    SDL_SetRenderDrawColor(r, 12, 8, 24, 220);
    SDL_Rect lbg{lx, ly, lw, 14};
    SDL_RenderFillRect(r, &lbg);
    SDL_SetRenderDrawColor(r, locked ? 255 : 255, locked ? 100 : 215,
                           locked ? 110 : 102, 255);
    SDL_RenderDrawRect(r, &lbg);
    Font::drawTextCentered(r, p.label, lx + lw / 2, ly + 3, 1,
                           locked ? SDL_Color{255, 110, 120, 255}
                                  : SDL_Color{255, 232, 110, 255});
  }
}

void World::renderLightingAndVignette(SDL_Renderer* r, int cx, int cy,
                                      int viewW, int viewH) const {
  SDL_SetRenderDrawBlendMode(r, SDL_BLENDMODE_ADD);
  if (zone_ == ZoneId::CircusTent) {
    SDL_SetRenderDrawColor(r, 255, 210, 110, 22);
    SDL_Rect spot1{416 - cx, 96 - cy, 128, 192};
    SDL_RenderFillRect(r, &spot1);
  } else if (zone_ == ZoneId::AbstractRift) {
    SDL_SetRenderDrawColor(r, 140, 20, 200, 30);
    SDL_Rect aura{470 - cx, 210 - cy, 180, 160};
    SDL_RenderFillRect(r, &aura);
  } else if (zone_ == ZoneId::MildenhallManor) {
    SDL_SetRenderDrawColor(r, 80, 210, 255, 26);
    SDL_Rect ghostGlow{418 - cx, 120 - cy, 130, 115};
    SDL_RenderFillRect(r, &ghostGlow);
    SDL_SetRenderDrawColor(r, 255, 215, 110, 24);
    SDL_Rect kingerLantern{275 - cx, 305 - cy, 120, 115};
    SDL_RenderFillRect(r, &kingerLantern);
  }

  SDL_SetRenderDrawBlendMode(r, SDL_BLENDMODE_BLEND);
  SDL_SetRenderDrawColor(r, 4, 2, 10, 55);
  SDL_Rect top{0, 0, viewW, 6};
  SDL_Rect bot{0, viewH - 6, viewW, 6};
  SDL_RenderFillRect(r, &top);
  SDL_RenderFillRect(r, &bot);
}

void World::render(SDL_Renderer* r, const SpriteBank& sprites,
                   const PartyState& party, const ParticleSystem& particles,
                   int viewW, int viewH) const {
  int cx = static_cast<int>(camX);
  int cy = static_cast<int>(camY);

  SDL_SetRenderDrawColor(r, 10, 6, 20, 255);
  SDL_RenderClear(r);

  renderZoneDecor(r, sprites, cx, cy, party);

  struct DrawItem {
    float y;
    SpriteId sprite;
    int x, sy;
    bool flip;
    float bob;
    std::string label;
    bool glitched;
    bool alerted;
  };
  std::vector<DrawItem> items;

  for (const auto& c : chests_) {
    items.push_back({c.y, c.opened ? SpriteId::ChestOpen : SpriteId::ChestClosed,
                     static_cast<int>(c.x) - cx, static_cast<int>(c.y) - cy,
                     false, 0.0f, c.opened ? "" : "COFFRE", false, false});
  }

  for (const auto& e : enemies_) {
    if (e.defeated) continue;
    float ebob = -std::fabs(std::sin(time * 8.0f + e.patrolPhase)) * 5.0f;
    items.push_back({e.y, e.sprite, static_cast<int>(e.x) - cx,
                     static_cast<int>(e.y) - cy, e.x > playerX, ebob, "", false,
                     e.alerted});
  }

  for (const auto& n : npcs_) {
    float bob = std::sin(time * 3.5f + n.x * 0.05f) * 2.0f;
    items.push_back({n.y, n.sprite, static_cast<int>(n.x) - cx,
                     static_cast<int>(n.y) - cy, false, bob, n.name, n.glitched,
                     false});
  }

  auto drawFollower = [&](int slot, size_t trailIdx) {
    if (trail_.size() > trailIdx) {
      const auto& pt = trail_[trailIdx];
      float fBob = (walkAnim > 0.0f) ? -std::fabs(std::sin(walkAnim - slot)) * 3.5f : 0.0f;
      items.push_back({pt.y - 0.1f * slot, party.active(slot).sprite,
                       static_cast<int>(pt.x) - cx, static_cast<int>(pt.y) - cy,
                       pt.flip, fBob, "", false, false});
    }
  };
  drawFollower(1, 14);
  drawFollower(2, 28);

  float pBob = (walkAnim > 0.0f) ? -std::fabs(std::sin(walkAnim)) * 4.5f : 0.0f;
  items.push_back({playerY, SpriteId::Pomni, static_cast<int>(playerX) - cx,
                   static_cast<int>(playerY) - cy, playerFlipX, pBob, "", false,
                   false});

  std::sort(items.begin(), items.end(),
            [](const DrawItem& a, const DrawItem& b) { return a.y < b.y; });

  for (const auto& it : items) {
    if (it.glitched) {
      sprites.drawGlitched(r, it.sprite, it.x, it.sy, 2, time, 1.0f);
    } else {
      sprites.draw(r, it.sprite, it.x, it.sy, 2, it.flip, true, it.bob);
    }
    if (it.alerted) {
      SDL_SetRenderDrawBlendMode(r, SDL_BLENDMODE_BLEND);
      SDL_SetRenderDrawColor(r, 230, 36, 62, 240);
      SDL_Rect ab{it.x + 10, it.sy - 14, 12, 14};
      SDL_RenderFillRect(r, &ab);
      Font::drawTextCentered(r, "!", it.x + 16, it.sy - 11, 1, {255, 255, 255, 255});
    }
    if (!it.label.empty()) {
      int lw = Font::measureText(it.label, 1) + 8;
      int lx = it.x + 16 - lw / 2;
      int ly = it.sy + 35;
      SDL_SetRenderDrawBlendMode(r, SDL_BLENDMODE_BLEND);
      SDL_SetRenderDrawColor(r, 8, 6, 18, 205);
      SDL_Rect pill{lx, ly, lw, 12};
      SDL_RenderFillRect(r, &pill);
      Font::drawTextCentered(r, it.label, it.x + 16, ly + 2, 1,
                             {255, 224, 120, 255});
    }
  }

  particles.render(r, camX, camY);
  renderLightingAndVignette(r, cx, cy, viewW, viewH);

  // Prompt above nearby NPC or unopened Chest
  if (!isDialogueOpen() && !teamMenuOpen_ && !pauseMenuOpen_) {
    float promptX = -1.0f, promptY = -1.0f;
    std::string prompt;
    for (const auto& c : chests_) {
      if (!c.opened && std::hypot(c.x - playerX, c.y - playerY) < 46.0f) {
        promptX = c.x;
        promptY = c.y;
        prompt = "[Z] OUVRIR";
        break;
      }
    }
    if (prompt.empty()) {
      const Npc* near = findNearbyNpc();
      if (near) {
        promptX = near->x;
        promptY = near->y;
        prompt = "[Z] INTERAGIR";
      }
    }
    if (!prompt.empty()) {
      int pw = Font::measureText(prompt, 1) + 12;
      int px = std::clamp(static_cast<int>(promptX) - cx + 16 - pw / 2, 10, viewW - pw - 10);
      int py = std::max(36, static_cast<int>(promptY) - cy - 30);
      SDL_SetRenderDrawBlendMode(r, SDL_BLENDMODE_BLEND);
      SDL_SetRenderDrawColor(r, 8, 6, 20, 235);
      SDL_Rect box{px, py, pw, 16};
      SDL_RenderFillRect(r, &box);
      SDL_SetRenderDrawColor(r, 255, 232, 102, 255);
      SDL_RenderDrawRect(r, &box);
      Font::drawTextCentered(r, prompt, px + pw / 2, py + 4, 1, {255, 255, 255, 255});
    }
  }

  // Top HUD Bar
  const char* zoneNames[7] = {"ACTE I : CHAPITEAU PRINCIPAL",
                              "ACTE II : COULOIR DES CHAMBRES",
                              "ACTE III : ANTRE DES GLOINKS",
                              "ACTE IV : FAILLE DE KAUFMO",
                              "CHAPITRE 2 : ROYAUME DE BONBONS",
                              "CHAPITRE 3 : MANOIR MILDENHALL",
                              "CHAPITRE 4 : SPUDSY'S FAST-FOOD"};
  int zIdx = std::clamp(static_cast<int>(zone_), 0, 6);
  SDL_SetRenderDrawBlendMode(r, SDL_BLENDMODE_BLEND);
  SDL_SetRenderDrawColor(r, 8, 6, 18, 225);
  SDL_Rect hud{8, 6, viewW - 16, 22};
  SDL_RenderFillRect(r, &hud);
  SDL_SetRenderDrawColor(r, 255, 209, 102, 255);
  SDL_RenderDrawRect(r, &hud);
  Font::drawText(r, zoneNames[zIdx], 16, 13, 1, {255, 209, 102, 255});
  std::string trioStr = party.active(0).name + " + " + party.active(1).name +
                        " + " + party.active(2).name + "  [SHIFT: COURIR]";
  Font::drawText(r, trioStr, viewW - Font::measureText(trioStr, 1) - 16, 13, 1,
                 {255, 255, 255, 255});

  // Pause / Quest Log Modal ([TAB] or [ESC])
  if (pauseMenuOpen_) {
    SDL_Rect modal{80, 46, 480, 266};
    SDL_SetRenderDrawColor(r, 8, 6, 20, 245);
    SDL_RenderFillRect(r, &modal);
    SDL_SetRenderDrawColor(r, 255, 209, 102, 255);
    SDL_RenderDrawRect(r, &modal);
    Font::drawTextCentered(r, "JOURNAL DES QUETES — CHAPITRES 1 A 4", 320, 58, 1,
                           {255, 209, 102, 255});

    auto drawQuest = [&](int y, const std::string& label, bool done) {
      std::string row = std::string(done ? "[OK] " : "[  ] ") + label;
      Font::drawText(r, row, 104, y, 1,
                     done ? SDL_Color{72, 232, 160, 255}
                          : SDL_Color{225, 225, 240, 255});
    };
    drawQuest(82, "CH.1 — REINE GLOINK (ANTRE DES GLOINKS)", party.flags.gloinkDefeated);
    drawQuest(98, "CH.1 — KAUFMO ABSTRAIT (FAILLE ABSTRAITE)", party.flags.kaufmoDefeated);
    drawQuest(114, "CH.1 — CAINE (BOSS SECRET DU CHAPITEAU)", party.flags.caineDefeated);
    drawQuest(130, "CH.2 — GUMMIGOO (ROYAUME DE BONBONS)", party.flags.candyDefeated);
    drawQuest(146, "CH.3 — BARON MILDENHALL (MANOIR HANTE)", party.flags.manorDefeated);
    drawQuest(162, "CH.4 — MANAGER GANGLE (SPUDSY'S FAST-FOOD)", party.flags.spudsysDefeated);

    Font::drawText(r, "TRIO ACTIF :", 104, 188, 1, {255, 209, 102, 255});
    for (int i = 0; i < 3; ++i) {
      const Hero& h = party.active(i);
      int hx = 108 + i * 148;
      sprites.draw(r, h.sprite, hx, 210, 2, false, false, 0.0f);
      Font::drawText(r, h.name, hx + 40, 212, 1, h.accentColor);
      Font::drawText(r, "PV " + std::to_string(h.hp) + "/" + std::to_string(h.maxHp),
                     hx + 40, 226, 1, {255, 255, 255, 255});
    }

    Font::drawTextCentered(
        r, "FLECHES/WASD | SHIFT: COURIR | Z: AGIR | T: EQUIPE | [TAB/ESC] FERMER",
        320, 294, 1, {190, 195, 225, 255});
  }

  // Team Selector Modal (Circus Tent)
  if (teamMenuOpen_) {
    SDL_Rect modal{110, 68, 420, 206};
    SDL_SetRenderDrawColor(r, 8, 6, 18, 245);
    SDL_RenderFillRect(r, &modal);
    SDL_SetRenderDrawColor(r, 255, 209, 102, 255);
    SDL_RenderDrawRect(r, &modal);
    Font::drawTextCentered(r, "GESTION DU TRIO (FLECHES / Z / X)", 320, 82, 1,
                           {255, 209, 102, 255});

    for (int slot = 0; slot < 3; ++slot) {
      int y = 112 + slot * 44;
      const Hero& h = party.active(slot);
      bool sel = (slot > 0 && teamCursor_ == slot - 1);
      sprites.draw(r, h.sprite, 138, y - 4, 2, false, false, 0.0f);
      std::string row = (slot == 0 ? "CHEF: " : "ALLIE: ") + h.name + " (" +
                        h.skillName + ")";
      Font::drawText(r, row, 186, y + 2, 1,
                     sel ? SDL_Color{255, 232, 90, 255}
                         : SDL_Color{255, 255, 255, 255});
      Font::drawText(r, h.skillDesc, 186, y + 14, 1, {180, 180, 210, 255});
      if (sel) {
        sprites.draw(r, SpriteId::Heart, 118, y + 4, 2, false, false, 0.0f);
      }
    }
    Font::drawTextCentered(r, "[Z / GAUCHE / DROITE] CHANGER   [X] FERMER",
                           320, 254, 1, {200, 200, 230, 255});
  }

  // Deltarune Dialogue Box
  if (isDialogueOpen()) {
    SDL_Rect dlg{24, viewH - 96, viewW - 48, 82};
    SDL_SetRenderDrawColor(r, 6, 4, 14, 245);
    SDL_RenderFillRect(r, &dlg);
    SDL_SetRenderDrawColor(r, 255, 255, 255, 255);
    SDL_RenderDrawRect(r, &dlg);
    SDL_Rect inner{dlg.x + 3, dlg.y + 3, dlg.w - 6, dlg.h - 6};
    SDL_RenderDrawRect(r, &inner);

    sprites.draw(r, speakerPortrait_, dlg.x + 16, dlg.y + 18, 3, false, false, 0.0f);
    Font::drawText(r, speakerName_, dlg.x + 82, dlg.y + 12, 2, {255, 209, 102, 255});
    const std::string& full = dialogueLines_[lineIndex_];
    std::string shown = full.substr(0, std::min(full.size(), static_cast<size_t>(charProgress_)));
    Font::drawWrappedText(r, shown, dlg.x + 82, dlg.y + 34, dlg.w - 98, 1, 13,
                          {255, 255, 255, 255});
  }

  // Smooth fade-in overlay on zone transitions
  if (fadeAlpha_ > 0.01f) {
    SDL_SetRenderDrawBlendMode(r, SDL_BLENDMODE_BLEND);
    SDL_SetRenderDrawColor(r, 0, 0, 0, static_cast<Uint8>(fadeAlpha_ * 255));
    SDL_Rect full{0, 0, viewW, viewH};
    SDL_RenderFillRect(r, &full);
  }
}
