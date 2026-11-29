#include "world.hpp"
#include <algorithm>
#include <cmath>
#include <cstdlib>
#include "font.hpp"

void World::init(PartyState& party) {
  time = 0.0f;
  switches_ = {party.flags.hallwayPuzzleSolved, party.flags.hallwayPuzzleSolved,
               party.flags.hallwayPuzzleSolved};
  ZoneId z = static_cast<ZoneId>(std::clamp(party.flags.currentZone, 0, 3));
  ChiptuneAudio dummy;
  loadZone(z, 468.0f, 410.0f, party, dummy);
}

void World::loadZone(ZoneId zone, float spawnX, float spawnY, PartyState& party,
                     ChiptuneAudio& audio) {
  zone_ = zone;
  party.flags.currentZone = static_cast<int>(zone);
  playerX = spawnX;
  playerY = spawnY;
  fadeAlpha_ = 1.0f;
  teamMenuOpen_ = false;
  dialogueLines_.clear();
  pendingBoss_ = BossId::None;

  trail_.clear();
  for (int i = 0; i < 40; ++i) {
    trail_.push_back({playerX - i * 2.8f, playerY + 4.0f, false});
  }

  npcs_.clear();
  portals_.clear();

  if (zone_ == ZoneId::CircusTent) {
    audio.setTrack(MusicTrack::Overworld);
    npcs_ = {
        {"save",
         "ETOILE SAUVEGARDE",
         SpriteId::SaveStar,
         476.0f,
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
         350.0f,
         315.0f,
         700.0f,
         {},
         BossId::None,
         false,
         true,
         false},
        {"kinger",
         "KINGER",
         SpriteId::Kinger,
         200.0f,
         475.0f,
         225.0f,
         {"* AAH !! OH... C'EST TOI, POMNI.",
          "* KAUFMO N'EST PAS SORTI DE SA CHAMBRE CE MATIN...",
          "* VA DANS LE COULOIR A L'EST POUR VERIFIER, MAIS SOIS PRUDENTE !"},
         BossId::None,
         false,
         false,
         false},
        {"gangle",
         "GANGLE",
         SpriteId::Gangle,
         680.0f,
         460.0f,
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
         360.0f,
         515.0f,
         340.0f,
         {"* LES GLOINKS ONT ENVAHI LE COULOIR DES CHAMBRES.",
          "* CAINE FAIT SEMBLANT QUE TOUT EST NORMAL, COMME D'HABITUDE."},
         BossId::None,
         false,
         false,
         false},
        {"caine",
         "CAINE (BOSS)",
         SpriteId::Caine,
         468.0f,
         165.0f,
         540.0f,
         {"* MESDAMES ET MESSIEURS ! LE SPECTACLE DU JOUR EST PRET !",
          "* VOUS VOULEZ DEFIER LE MAITRE DU CIRQUE EN PERSONNE ? EN SCENE !"},
         BossId::Caine,
         false,
         false,
         false},
    };
    portals_ = {
        {860.0f, 270.0f, 52.0f, 100.0f, ZoneId::Hallway, 95.0f, 320.0f,
         "COULOIR ->", false, false},
        {32.0f, 270.0f, 48.0f, 100.0f, ZoneId::CandyKingdom, 810.0f, 320.0f,
         "<- CH.2 BONBONS", false, false},
        {424.0f, 556.0f, 120.0f, 44.0f, ZoneId::MildenhallManor, 468.0f, 480.0f,
         "CH.3 MANOIR v", false, false},
    };
  } else if (zone_ == ZoneId::Hallway) {
    audio.setTrack(MusicTrack::Hallway);
    npcs_ = {
        {"kaufmo_door",
         "PORTE DE KAUFMO",
         SpriteId::KaufmoAbstract,
         468.0f,
         140.0f,
         180.0f,
         {"* LA PORTE DE KAUFMO VIBRE D'UNE ENERGIE ABSTRAITE...",
          "* JAX: 'OULA... JE CROIS QU'IL A PERDU LA TETE. ON DOIT TRAVERSER L'ANTRE DES GLOINKS !'",
          "* ACTIVE LES 3 DALLES LUMINEUSES DU COULOIR POUR OUVRIR LE PORTAIL EST."},
         BossId::None,
         false,
         false,
         true},
        {"ragatha_hint",
         "INDICE",
         SpriteId::SaveStar,
         220.0f,
         430.0f,
         520.0f,
         {"* NOTE DE RAGATHA : MARCHE SUR LES 3 DALLES JAUNES POUR DEVERROUILLER L'ANTRE DES GLOINKS."},
         BossId::None,
         false,
         false,
         false},
    };
    portals_ = {
        {32.0f, 270.0f, 44.0f, 100.0f, ZoneId::CircusTent, 800.0f, 320.0f,
         "<- CHAPITEAU", false, false},
        {868.0f, 270.0f, 48.0f, 100.0f, ZoneId::GloinkLair, 95.0f, 320.0f,
         "ANTRE GLOINKS ->", true, false},
    };
  } else if (zone_ == ZoneId::GloinkLair) {
    audio.setTrack(MusicTrack::Overworld);
    if (!party.flags.gloinkDefeated) {
      npcs_ = {
          {"gloink_queen",
           "REINE GLOINK",
           SpriteId::GloinkQueen,
           520.0f,
           285.0f,
           360.0f,
           {"* TOUT DOIT DEVENIR GLOINK ! MEME VOTRE PETITE EQUIPE 8-BIT !",
            "* JAX: 'SUPER, UN VER GEANT. POMNI, ON LUI MONTRE NOTRE COMBO TRIO ?'"},
           BossId::GloinkQueen,
           false,
           false,
           false},
      };
    }
    portals_ = {
        {32.0f, 270.0f, 44.0f, 100.0f, ZoneId::Hallway, 810.0f, 320.0f,
         "<- COULOIR", false, false},
        {868.0f, 270.0f, 48.0f, 100.0f, ZoneId::AbstractRift, 120.0f, 320.0f,
         "FAILLE ABSTRAITE ->", false, true},
    };
  } else if (zone_ == ZoneId::AbstractRift) {
    audio.setTrack(MusicTrack::Hallway);
    if (!party.flags.kaufmoDefeated) {
      npcs_ = {
          {"kaufmo_boss",
           "KAUFMO ABSTRAIT",
           SpriteId::KaufmoAbstract,
           540.0f,
           265.0f,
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
           500.0f,
           290.0f,
           680.0f,
           {"* LA FAILLE EST STABILISEE ! KAUFMO REPOSE EN PAIX.",
            "* TU PEUX RETOURNER AU CHAPITEAU DEFIER CAINE EN BOSS SECRET !"},
           BossId::None,
           true,
           false,
           false},
      };
    }
    portals_ = {
        {32.0f, 270.0f, 44.0f, 100.0f, ZoneId::GloinkLair, 810.0f, 320.0f,
         "<- ANTRE", false, false},
    };
  } else if (zone_ == ZoneId::CandyKingdom) {
    audio.setTrack(MusicTrack::Overworld);
    npcs_ = {
        {"loolilalu",
         "PR. LOOLILALU",
         SpriteId::Loolilalu,
         640.0f,
         220.0f,
         590.0f,
         {"* BIENVENUE AU ROYAUME DU CANYON DE BONBONS, CHERS HEROS !",
          "* LES BANDITS DU SIROP MENES PAR GUMMIGOO ONT VOLE NOTRE CAMION DE SIROP D'ERABLE !",
          "* VOUS LE TROUVEREZ A L'OUEST DU CANYON... MAIS SOYEZ GENTILS AVEC LUI."},
         BossId::None,
         false,
         false,
         false},
        {"gummigoo",
         "GUMMIGOO",
         SpriteId::Gummigoo,
         310.0f,
         310.0f,
         315.0f,
         {"* OH LA ! PAS UN PAS DE PLUS, LES GENS DU CIRQUE !",
          "* CE SIROP D'ERABLE APPARTIENT A MON VILLAGE !",
          "* POMNI: 'ATTENDS GUMMIGOO... ON PEUT DISCUTER !' — EN GARDE !"},
         BossId::Gummigoo,
         false,
         false,
         false},
    };
    portals_ = {
        {868.0f, 270.0f, 48.0f, 100.0f, ZoneId::CircusTent, 105.0f, 320.0f,
         "CHAPITEAU ->", false, false},
    };
  } else if (zone_ == ZoneId::MildenhallManor) {
    audio.setTrack(MusicTrack::Hallway);
    npcs_ = {
        {"kinger_lucid",
         "KINGER (LUCIDE)",
         SpriteId::Kinger,
         320.0f,
         330.0f,
         225.0f,
         {"* DANS LE NOIR, MES SOUVENIRS REVIENNENT CLAIREMENT, POMNI...",
          "* N'AIE PAS PEUR DE CE MANOIR. MEME DANS L'OBSCURITE, ON N'EST JAMAIS SEUL.",
          "* LE BARON MILDENHALL NOUS ATTEND AU NORD. MON BOUCLIER TE PROTEGERA !"},
         BossId::None,
         false,
         false,
         false},
        {"ghost_baron",
         "BARON MILDENHALL",
         SpriteId::GhostBaron,
         468.0f,
         185.0f,
         195.0f,
         {"* QUI OSE TROUBLER LE REPOS ETERNEL DU MANOIR MILDENHALL ?!",
          "* KINGER: 'ON VEUT JUSTE SORTIR D'ICI, BARON !' — EN GARDE, SPECTRE !"},
         BossId::GhostBaron,
         false,
         false,
         true},
    };
    portals_ = {
        {424.0f, 556.0f, 120.0f, 44.0f, ZoneId::CircusTent, 468.0f, 495.0f,
         "^ CHAPITEAU", false, false},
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
                   ParticleSystem& particles, ChiptuneAudio& audio) {
  time += dt;
  if (fadeAlpha_ > 0.0f) fadeAlpha_ = std::max(0.0f, fadeAlpha_ - dt * 2.6f);

  // Ambient dust / glitch motes
  if (std::rand() % 12 == 0) {
    particles.spawnAmbientMote(80.0f + std::rand() % (kMapW - 160),
                               110.0f + std::rand() % (kMapH - 160));
  }

  if (teamMenuOpen_) return;

  if (isDialogueOpen()) {
    const std::string& line = dialogueLines_[lineIndex_];
    if (static_cast<size_t>(charProgress_) < line.size()) {
      charProgress_ += dt * 44.0f;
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

  if (dx != 0.0f || dy != 0.0f) {
    float len = std::hypot(dx, dy);
    float spd = 160.0f;
    playerX = std::clamp(playerX + (dx / len) * spd * dt, 52.0f, kMapW - 84.0f);
    playerY = std::clamp(playerY + (dy / len) * spd * dt, 125.0f, kMapH - 76.0f);
    if (dx < 0) playerFlipX = true;
    if (dx > 0) playerFlipX = false;
    walkAnim += dt * 12.0f;

    trail_.push_front({playerX, playerY, playerFlipX});
    if (trail_.size() > 45) trail_.pop_back();
  } else {
    walkAnim = 0.0f;
  }

  // Hallway 3-switch puzzle check
  if (zone_ == ZoneId::Hallway && !party.flags.hallwayPuzzleSolved) {
    const float sx[3] = {260.0f, 470.0f, 680.0f};
    const float sy[3] = {300.0f, 380.0f, 300.0f};
    for (int i = 0; i < 3; ++i) {
      if (!switches_[i] && std::hypot(playerX - sx[i], playerY - sy[i]) < 32.0f) {
        switches_[i] = true;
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
    bool inside = (playerX + 16 >= p.x && playerX <= p.x + p.w &&
                   playerY + 16 >= p.y && playerY <= p.y + p.h);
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
  camX += (targetX - camX) * std::min(1.0f, dt * 8.0f);
  camY += (targetY - camY) * std::min(1.0f, dt * 8.0f);
}

void World::renderZoneDecor(SDL_Renderer* r, int cx, int cy,
                            const PartyState& party) const {
  if (zone_ == ZoneId::CircusTent) {
    for (int y = 96; y < kMapH - 32; y += 32) {
      for (int x = 48; x < kMapW - 48; x += 32) {
        bool alt = (((x / 32) + (y / 32)) % 2) == 0;
        SDL_SetRenderDrawColor(r, alt ? 38 : 49, alt ? 26 : 34, alt ? 70 : 88, 255);
        SDL_Rect tile{x - cx, y - cy, 32, 32};
        SDL_RenderFillRect(r, &tile);
      }
    }
    for (int x = 0; x < kMapW; x += 40) {
      bool red = ((x / 40) % 2) == 0;
      SDL_SetRenderDrawColor(r, red ? 205 : 242, red ? 38 : 196, red ? 58 : 78, 255);
      SDL_Rect stripe{x - cx, 0 - cy, 40, 96};
      SDL_RenderFillRect(r, &stripe);
    }
    SDL_SetRenderDrawColor(r, 170, 26, 48, 255);
    SDL_Rect carpet{420 - cx, 190 - cy, 128, 330};
    SDL_RenderFillRect(r, &carpet);
    SDL_SetRenderDrawColor(r, 110, 24, 52, 255);
    SDL_Rect stage{360 - cx, 124 - cy, 248, 86};
    SDL_RenderFillRect(r, &stage);
    SDL_SetRenderDrawColor(r, 255, 209, 102, 255);
    SDL_RenderDrawRect(r, &stage);

    SDL_SetRenderDrawColor(r, 98, 72, 148, 255);
    SDL_Rect fort{135 - cx, 455 - cy, 130, 72};
    SDL_RenderFillRect(r, &fort);
    SDL_SetRenderDrawColor(r, 233, 216, 166, 255);
    SDL_RenderDrawRect(r, &fort);
    Font::drawText(r, "FORT DE KINGER", 146 - cx, 441 - cy, 1, {233, 216, 166, 255});
  } else if (zone_ == ZoneId::Hallway) {
    // Mysterious corridor floor & bedroom doors
    for (int y = 96; y < kMapH - 32; y += 32) {
      for (int x = 48; x < kMapW - 48; x += 32) {
        bool alt = (((x / 32) + (y / 32)) % 2) == 0;
        SDL_SetRenderDrawColor(r, alt ? 26 : 34, alt ? 22 : 28, alt ? 52 : 64, 255);
        SDL_Rect tile{x - cx, y - cy, 32, 32};
        SDL_RenderFillRect(r, &tile);
      }
    }
    SDL_SetRenderDrawColor(r, 48, 28, 74, 255);
    SDL_Rect wall{0 - cx, 0 - cy, kMapW, 96};
    SDL_RenderFillRect(r, &wall);

    // Character doors along the north wall
    const char* doorNames[4] = {"POMNI", "JAX", "RAGATHA", "KINGER"};
    const int doorX[4] = {150, 300, 620, 760};
    for (int i = 0; i < 4; ++i) {
      SDL_SetRenderDrawColor(r, 90, 54, 110, 255);
      SDL_Rect d{doorX[i] - cx, 32 - cy, 44, 64};
      SDL_RenderFillRect(r, &d);
      SDL_SetRenderDrawColor(r, 255, 209, 102, 255);
      SDL_RenderDrawRect(r, &d);
      Font::drawTextCentered(r, doorNames[i], doorX[i] + 22 - cx, 18 - cy, 1,
                             {255, 209, 102, 255});
    }

    // 3 Puzzle Switches
    const int sx[3] = {260, 470, 680};
    const int sy[3] = {300, 380, 300};
    for (int i = 0; i < 3; ++i) {
      bool on = switches_[i] || party.flags.hallwayPuzzleSolved;
      SDL_SetRenderDrawColor(r, on ? 46 : 230, on ? 196 : 160, on ? 182 : 40, 255);
      SDL_Rect sw{sx[i] - cx, sy[i] - cy, 32, 32};
      SDL_RenderFillRect(r, &sw);
      SDL_SetRenderDrawColor(r, 255, 255, 255, 255);
      SDL_RenderDrawRect(r, &sw);
    }
  } else if (zone_ == ZoneId::GloinkLair) {
    for (int y = 96; y < kMapH - 32; y += 32) {
      for (int x = 48; x < kMapW - 48; x += 32) {
        bool alt = (((x / 32) + (y / 32)) % 2) == 0;
        SDL_SetRenderDrawColor(r, alt ? 54 : 68, alt ? 24 : 30, alt ? 68 : 84, 255);
        SDL_Rect tile{x - cx, y - cy, 32, 32};
        SDL_RenderFillRect(r, &tile);
      }
    }
    // Floating colorful geometric Gloink blocks
    const SDL_Color gCols[4] = {{255, 93, 143, 255}, {58, 134, 255, 255},
                                {255, 209, 102, 255}, {46, 196, 182, 255}};
    for (int i = 0; i < 10; ++i) {
      int gx = 140 + i * 74;
      int gy = 140 + ((i % 2) * 320) + static_cast<int>(std::sin(time * 3.0f + i) * 8.0f);
      SDL_SetRenderDrawColor(r, gCols[i % 4].r, gCols[i % 4].g, gCols[i % 4].b, 255);
      SDL_Rect b{gx - cx, gy - cy, 18, 18};
      SDL_RenderFillRect(r, &b);
    }
  } else if (zone_ == ZoneId::AbstractRift) {
    // Fractured glitching void for Kaufmo Abstract
    for (int y = 96; y < kMapH - 32; y += 32) {
      for (int x = 48; x < kMapW - 48; x += 32) {
        bool alt = (((x / 32) + (y / 32)) % 2) == 0;
        int j = ((x + y) % 96 == 0) ? static_cast<int>(std::sin(time * 10.0f) * 2.0f) : 0;
        SDL_SetRenderDrawColor(r, alt ? 18 : 28, alt ? 8 : 12, alt ? 32 : 48, 255);
        SDL_Rect tile{x + j - cx, y - cy, 32, 32};
        SDL_RenderFillRect(r, &tile);
      }
    }
    // Neon abstract rift lines
    SDL_SetRenderDrawColor(r, 0, 245, 212, 160);
    SDL_RenderDrawLine(r, 120 - cx, 120 - cy, 820 - cx, 500 - cy);
    SDL_SetRenderDrawColor(r, 255, 42, 133, 160);
    SDL_RenderDrawLine(r, 820 - cx, 140 - cy, 120 - cx, 490 - cy);
  } else if (zone_ == ZoneId::CandyKingdom) {
    // Pastel caramel canyon checkered ground
    for (int y = 96; y < kMapH - 32; y += 32) {
      for (int x = 48; x < kMapW - 48; x += 32) {
        bool alt = (((x / 32) + (y / 32)) % 2) == 0;
        SDL_SetRenderDrawColor(r, alt ? 228 : 244, alt ? 164 : 186, alt ? 124 : 148, 255);
        SDL_Rect tile{x - cx, y - cy, 32, 32};
        SDL_RenderFillRect(r, &tile);
      }
    }
    // Pink frosting horizon wall
    SDL_SetRenderDrawColor(r, 255, 148, 194, 255);
    SDL_Rect wall{0 - cx, 0 - cy, kMapW, 96};
    SDL_RenderFillRect(r, &wall);
    // Golden maple syrup river strip
    SDL_SetRenderDrawColor(r, 238, 155, 32, 255);
    SDL_Rect river{420 - cx, 96 - cy, 84, kMapH - 128};
    SDL_RenderFillRect(r, &river);
    // Candy-cane pillars
    for (int i = 0; i < 6; ++i) {
      int px = 140 + i * 145;
      SDL_SetRenderDrawColor(r, 255, 250, 245, 255);
      SDL_Rect cane{px - cx, 118 - cy, 14, 52};
      SDL_RenderFillRect(r, &cane);
      SDL_SetRenderDrawColor(r, 230, 57, 70, 255);
      SDL_Rect s1{px - cx, 126 - cy, 14, 8};
      SDL_Rect s2{px - cx, 144 - cy, 14, 8};
      SDL_RenderFillRect(r, &s1);
      SDL_RenderFillRect(r, &s2);
    }
  } else if (zone_ == ZoneId::MildenhallManor) {
    // Dark Victorian floorboards
    for (int y = 96; y < kMapH - 32; y += 32) {
      for (int x = 48; x < kMapW - 48; x += 32) {
        bool alt = (((x / 32) + (y / 32)) % 2) == 0;
        SDL_SetRenderDrawColor(r, alt ? 24 : 32, alt ? 18 : 22, alt ? 30 : 40, 255);
        SDL_Rect tile{x - cx, y - cy, 32, 32};
        SDL_RenderFillRect(r, &tile);
      }
    }
    // Haunted wallpaper & antique portraits
    SDL_SetRenderDrawColor(r, 38, 20, 44, 255);
    SDL_Rect wall{0 - cx, 0 - cy, kMapW, 96};
    SDL_RenderFillRect(r, &wall);
    // Deep crimson Victorian carpet
    SDL_SetRenderDrawColor(r, 108, 18, 34, 255);
    SDL_Rect rug{416 - cx, 130 - cy, 136, 410};
    SDL_RenderFillRect(r, &rug);
    // Flickering golden candelabras
    const int cxPos[4] = {240, 380, 580, 720};
    for (int i = 0; i < 4; ++i) {
      int fx = cxPos[i];
      SDL_SetRenderDrawColor(r, 180, 140, 60, 255);
      SDL_Rect base{fx - cx, 145 - cy, 10, 24};
      SDL_RenderFillRect(r, &base);
      int flick = static_cast<int>(std::sin(time * 14.0f + i * 2.0f) * 2.0f);
      SDL_SetRenderDrawColor(r, 255, 224, 102, 255);
      SDL_Rect flame{fx + 1 - cx, 137 + flick - cy, 8, 8};
      SDL_RenderFillRect(r, &flame);
    }
  }

  // Portals
  for (const auto& p : portals_) {
    bool locked = (p.requiresPuzzle && !party.flags.hallwayPuzzleSolved) ||
                  (p.requiresGloink && !party.flags.gloinkDefeated);
    SDL_SetRenderDrawBlendMode(r, SDL_BLENDMODE_BLEND);
    SDL_SetRenderDrawColor(r, locked ? 180 : 46, locked ? 40 : 210,
                           locked ? 60 : 190, 140);
    SDL_Rect pr{static_cast<int>(p.x) - cx, static_cast<int>(p.y) - cy,
                static_cast<int>(p.w), static_cast<int>(p.h)};
    SDL_RenderFillRect(r, &pr);
    SDL_SetRenderDrawColor(r, 255, 255, 255, 255);
    SDL_RenderDrawRect(r, &pr);
    Font::drawTextCentered(r, p.label, static_cast<int>(p.x + p.w * 0.5f) - cx,
                           static_cast<int>(p.y) - 14 - cy, 1,
                           locked ? SDL_Color{255, 110, 120, 255}
                                  : SDL_Color{255, 232, 110, 255});
  }
}

void World::renderLightingAndVignette(SDL_Renderer* r, int cx, int cy,
                                      int viewW, int viewH) const {
  SDL_SetRenderDrawBlendMode(r, SDL_BLENDMODE_ADD);
  if (zone_ == ZoneId::CircusTent) {
    SDL_SetRenderDrawColor(r, 255, 210, 110, 26);
    SDL_Rect spot1{426 - cx, 96 - cy, 116, 210};
    SDL_RenderFillRect(r, &spot1);
    SDL_SetRenderDrawColor(r, 255, 100, 150, 18);
    SDL_Rect spot2{150 - cx, 420 - cy, 110, 110};
    SDL_RenderFillRect(r, &spot2);
  } else if (zone_ == ZoneId::AbstractRift) {
    SDL_SetRenderDrawColor(r, 120, 20, 180, 28);
    SDL_Rect aura{480 - cx, 190 - cy, 160, 160};
    SDL_RenderFillRect(r, &aura);
  } else if (zone_ == ZoneId::CandyKingdom) {
    SDL_SetRenderDrawColor(r, 255, 200, 120, 24);
    SDL_Rect sun{0, 0, viewW, 90};
    SDL_RenderFillRect(r, &sun);
  } else if (zone_ == ZoneId::MildenhallManor) {
    // Spectral cyan glow around Baron + warm candelabra halos
    SDL_SetRenderDrawColor(r, 80, 210, 255, 28);
    SDL_Rect ghostGlow{418 - cx, 145 - cy, 130, 110};
    SDL_RenderFillRect(r, &ghostGlow);
    SDL_SetRenderDrawColor(r, 255, 200, 90, 22);
    SDL_Rect kingerLantern{280 - cx, 290 - cy, 110, 110};
    SDL_RenderFillRect(r, &kingerLantern);
  }

  // Subtle HD-2D cinematic vignette frame
  SDL_SetRenderDrawBlendMode(r, SDL_BLENDMODE_BLEND);
  SDL_SetRenderDrawColor(r, 4, 2, 10, 70);
  SDL_Rect top{0, 0, viewW, 10};
  SDL_Rect bot{0, viewH - 10, viewW, 10};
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

  renderZoneDecor(r, cx, cy, party);

  // Depth-sorted entities: NPCs + Pomni + 2 Deltarune Followers
  struct DrawItem {
    float y;
    SpriteId sprite;
    int x, sy;
    bool flip;
    float bob;
    std::string label;
    bool glitched;
  };
  std::vector<DrawItem> items;

  for (const auto& n : npcs_) {
    float bob = std::sin(time * 3.5f + n.x * 0.05f) * 2.5f;
    items.push_back({n.y, n.sprite, static_cast<int>(n.x) - cx,
                     static_cast<int>(n.y) - cy, false, bob, n.name, n.glitched});
  }

  // Party followers from trail
  auto drawFollower = [&](int slot, size_t trailIdx) {
    if (trail_.size() > trailIdx) {
      const auto& pt = trail_[trailIdx];
      float fBob = (walkAnim > 0.0f) ? -std::fabs(std::sin(walkAnim - slot)) * 3.5f : 0.0f;
      items.push_back({pt.y - 0.1f * slot, party.active(slot).sprite,
                       static_cast<int>(pt.x) - cx, static_cast<int>(pt.y) - cy,
                       pt.flip, fBob, "", false});
    }
  };
  drawFollower(1, 12);
  drawFollower(2, 24);

  float pBob = (walkAnim > 0.0f) ? -std::fabs(std::sin(walkAnim)) * 4.0f : 0.0f;
  items.push_back({playerY, SpriteId::Pomni, static_cast<int>(playerX) - cx,
                   static_cast<int>(playerY) - cy, playerFlipX, pBob, "", false});

  std::sort(items.begin(), items.end(),
            [](const DrawItem& a, const DrawItem& b) { return a.y < b.y; });

  for (const auto& it : items) {
    if (it.glitched) {
      sprites.drawGlitched(r, it.sprite, it.x, it.sy, 2, time, 1.0f);
    } else {
      sprites.draw(r, it.sprite, it.x, it.sy, 2, it.flip, true, it.bob);
    }
    if (!it.label.empty()) {
      Font::drawTextCentered(r, it.label, it.x + 16, it.sy - 11, 1,
                             {255, 214, 102, 255});
    }
  }

  particles.render(r, camX, camY);
  renderLightingAndVignette(r, cx, cy, viewW, viewH);

  // Prompt above nearby NPC
  if (!isDialogueOpen() && !teamMenuOpen_) {
    const Npc* near = findNearbyNpc();
    if (near) {
      int px = static_cast<int>(near->x) - cx - 22;
      int py = static_cast<int>(near->y) - cy - 28;
      SDL_SetRenderDrawColor(r, 0, 0, 0, 225);
      SDL_Rect box{px, py, 82, 15};
      SDL_RenderFillRect(r, &box);
      SDL_SetRenderDrawColor(r, 255, 255, 255, 255);
      SDL_RenderDrawRect(r, &box);
      Font::drawText(r, "[Z] INTERAGIR", px + 4, py + 4, 1, {255, 255, 255, 255});
    }
  }

  // Top HUD Bar
  const char* zoneNames[6] = {"ACTE I : CHAPITEAU PRINCIPAL",
                              "ACTE II : COULOIR DES CHAMBRES",
                              "ACTE III : ANTRE DES GLOINKS",
                              "ACTE IV : FAILLE DE KAUFMO",
                              "CHAPITRE 2 : ROYAUME DE BONBONS",
                              "CHAPITRE 3 : MANOIR MILDENHALL"};
  SDL_SetRenderDrawBlendMode(r, SDL_BLENDMODE_BLEND);
  SDL_SetRenderDrawColor(r, 8, 6, 18, 220);
  SDL_Rect hud{8, 8, viewW - 16, 22};
  SDL_RenderFillRect(r, &hud);
  SDL_SetRenderDrawColor(r, 255, 209, 102, 255);
  SDL_RenderDrawRect(r, &hud);
  Font::drawText(r, zoneNames[static_cast<int>(zone_)], 16, 15, 1,
                 {255, 209, 102, 255});
  std::string trioStr = party.active(0).name + " + " + party.active(1).name +
                        " + " + party.active(2).name;
  Font::drawText(r, trioStr, viewW - Font::measureText(trioStr, 1) - 16, 15, 1,
                 {255, 255, 255, 255});

  // Team Selector Modal (Circus Tent)
  if (teamMenuOpen_) {
    SDL_Rect modal{120, 74, 400, 196};
    SDL_SetRenderDrawColor(r, 8, 6, 18, 245);
    SDL_RenderFillRect(r, &modal);
    SDL_SetRenderDrawColor(r, 255, 209, 102, 255);
    SDL_RenderDrawRect(r, &modal);
    Font::drawTextCentered(r, "GESTION DU TRIO (FLECHES / Z / X)", 320, 88, 1,
                           {255, 209, 102, 255});

    for (int slot = 0; slot < 3; ++slot) {
      int y = 116 + slot * 42;
      const Hero& h = party.active(slot);
      bool sel = (slot > 0 && teamCursor_ == slot - 1);
      sprites.draw(r, h.sprite, 144, y - 4, 2, false, false, 0.0f);
      std::string row = (slot == 0 ? "CHEF: " : "ALLIE: ") + h.name + " (" +
                        h.skillName + ")";
      Font::drawText(r, row, 188, y + 2, 1,
                     sel ? SDL_Color{255, 232, 90, 255}
                         : SDL_Color{255, 255, 255, 255});
      Font::drawText(r, h.skillDesc, 188, y + 14, 1, {180, 180, 210, 255});
      if (sel) {
        sprites.draw(r, SpriteId::Heart, 126, y + 4, 2, false, false, 0.0f);
      }
    }
    Font::drawTextCentered(r, "[Z / GAUCHE / DROITE] CHANGER   [X] FERMER",
                           320, 250, 1, {200, 200, 230, 255});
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

    sprites.draw(r, speakerPortrait_, dlg.x + 14, dlg.y + 16, 3, false, false, 0.0f);
    Font::drawText(r, speakerName_, dlg.x + 76, dlg.y + 12, 2, {255, 209, 102, 255});
    const std::string& full = dialogueLines_[lineIndex_];
    std::string shown = full.substr(0, std::min(full.size(), static_cast<size_t>(charProgress_)));
    Font::drawWrappedText(r, shown, dlg.x + 76, dlg.y + 34, dlg.w - 92, 1, 13,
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
