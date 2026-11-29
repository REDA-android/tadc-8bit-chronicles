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
  pauseMenuOpen_ = false;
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
         "SAUVEGARDE",
         SpriteId::SaveStar,
         468.0f,
         318.0f,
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
         340.0f,
         325.0f,
         700.0f,
         {},
         BossId::None,
         false,
         true,
         false},
        {"kinger",
         "KINGER",
         SpriteId::Kinger,
         215.0f,
         465.0f,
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
         720.0f,
         455.0f,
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
         345.0f,
         510.0f,
         340.0f,
         {"* LES GLOINKS ONT ENVAHI LE COULOIR DES CHAMBRES.",
          "* CAINE FAIT SEMBLANT QUE TOUT EST NORMAL, COMME D'HABITUDE."},
         BossId::None,
         false,
         false,
         false},
        {"disappearing_guy",
         "HOMME QUI DISPARAIT",
         SpriteId::DisappearingGuy,
         645.0f,
         325.0f,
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
         468.0f,
         185.0f,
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
        {96.0f, 152.0f, 124.0f, 44.0f, ZoneId::SpudsysFastFood, 125.0f, 350.0f,
         "^ CH.4 SPUDSY'S", false, false},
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
         SpriteId::KingerLucid,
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
         195.0f,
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
  } else if (zone_ == ZoneId::SpudsysFastFood) {
    audio.setTrack(MusicTrack::SpudsysBoss);
    npcs_ = {
        {"gummigoo_customer",
         "GUMMIGOO (CLIENT)",
         SpriteId::Gummigoo,
         320.0f,
         380.0f,
         315.0f,
         {"* SALUT POMNI ! JE SUIS JUSTE PASSE COMMANDER UN MENU BURGER...",
          "* ATTENTION, GANGLE A MIS SON MASQUE DE MANAGER EN PLASTIQUE !"},
         BossId::None,
         false,
         false,
         false},
        {"manager_gangle",
         "MANAGER GANGLE",
         SpriteId::Gangle,
         600.0f,
         290.0f,
         720.0f,
         {"* BIENVENUE CHEZ SPUDSY'S ! TOUT LE MONDE AU TRAVAIL AVEC LE SOURIRE !",
          "* VOUS AVEZ OUBLIE LES FRITES DANS LA COMMANDE #42 ! SERVICE EXPRESS !"},
         BossId::ManagerGangle,
         false,
         false,
         false},
    };
    portals_ = {
        {32.0f, 290.0f, 48.0f, 100.0f, ZoneId::CircusTent, 160.0f, 225.0f,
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

  if (std::rand() % 12 == 0) {
    particles.spawnAmbientMote(80.0f + std::rand() % (kMapW - 160),
                               110.0f + std::rand() % (kMapH - 160));
  }

  if (teamMenuOpen_ || pauseMenuOpen_) return;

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
    float spd = 165.0f;
    playerX = std::clamp(playerX + (dx / len) * spd * dt, 52.0f, kMapW - 84.0f);
    playerY = std::clamp(playerY + (dy / len) * spd * dt, 125.0f, kMapH - 76.0f);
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
    walkAnim += dt * 13.0f;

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

void World::renderZoneDecor(SDL_Renderer* r, const SpriteBank& sprites, int cx,
                            int cy, const PartyState& party) const {
  BackdropId bg = BackdropId::CircusTent;
  if (zone_ == ZoneId::Hallway) bg = BackdropId::HallwayMap;
  else if (zone_ == ZoneId::GloinkLair) bg = BackdropId::GloinkLair;
  else if (zone_ == ZoneId::AbstractRift) bg = BackdropId::AbstractRift;
  else if (zone_ == ZoneId::CandyKingdom) bg = BackdropId::CandyCanyon;
  else if (zone_ == ZoneId::MildenhallManor) bg = BackdropId::MildenhallManor;
  else if (zone_ == ZoneId::SpudsysFastFood) bg = BackdropId::SpudsysFastFood;

  // Full-bleed HD-2D illustrated pixel-art map scrolling with the camera!
  SDL_Rect mapDst{-cx, -cy, kMapW, kMapH};
  sprites.drawBackdropRect(r, bg, mapDst, 255);

  // Subtle dark tint so vibrant Gatekid3 characters pop cleanly
  SDL_SetRenderDrawBlendMode(r, SDL_BLENDMODE_BLEND);
  SDL_SetRenderDrawColor(r, 6, 4, 14, 38);
  SDL_RenderFillRect(r, &mapDst);

  // Zone-specific interactive elements
  if (zone_ == ZoneId::Hallway) {
    const int sx[3] = {260, 470, 680};
    const int sy[3] = {300, 380, 300};
    for (int i = 0; i < 3; ++i) {
      bool on = switches_[i] || party.flags.hallwayPuzzleSolved;
      SDL_SetRenderDrawColor(r, on ? 46 : 255, on ? 220 : 190, on ? 182 : 40, 225);
      SDL_Rect sw{sx[i] - cx, sy[i] - cy, 34, 34};
      SDL_RenderFillRect(r, &sw);
      SDL_SetRenderDrawColor(r, 255, 255, 255, 255);
      SDL_RenderDrawRect(r, &sw);
      Font::drawTextCentered(r, on ? "OK" : std::to_string(i + 1),
                             sx[i] + 17 - cx, sy[i] + 12 - cy, 1,
                             {18, 12, 28, 255});
    }
  } else if (zone_ == ZoneId::AbstractRift) {
    SDL_SetRenderDrawColor(r, 0, 245, 212, 175);
    SDL_RenderDrawLine(r, 120 - cx, 120 - cy, 820 - cx, 500 - cy);
    SDL_SetRenderDrawColor(r, 255, 42, 133, 175);
    SDL_RenderDrawLine(r, 820 - cx, 140 - cy, 120 - cx, 490 - cy);
  }

  // Portals with glowing neon border & clean pill label
  for (const auto& p : portals_) {
    bool locked = (p.requiresPuzzle && !party.flags.hallwayPuzzleSolved) ||
                  (p.requiresGloink && !party.flags.gloinkDefeated);
    float pulse = 0.65f + 0.35f * std::sin(time * 5.0f);
    SDL_SetRenderDrawBlendMode(r, SDL_BLENDMODE_BLEND);
    SDL_SetRenderDrawColor(r, locked ? 190 : 38, locked ? 40 : 215,
                           locked ? 60 : 195, static_cast<Uint8>(135 * pulse));
    SDL_Rect pr{static_cast<int>(p.x) - cx, static_cast<int>(p.y) - cy,
                static_cast<int>(p.w), static_cast<int>(p.h)};
    SDL_RenderFillRect(r, &pr);
    SDL_SetRenderDrawColor(r, 255, 255, 255, 235);
    SDL_RenderDrawRect(r, &pr);

    int lw = Font::measureText(p.label, 1) + 10;
    int lx = static_cast<int>(p.x + p.w * 0.5f) - cx - lw / 2;
    int ly = static_cast<int>(p.y) - 18 - cy;
    SDL_SetRenderDrawColor(r, 10, 6, 20, 215);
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
    SDL_SetRenderDrawColor(r, 255, 210, 110, 24);
    SDL_Rect spot1{416 - cx, 96 - cy, 136, 220};
    SDL_RenderFillRect(r, &spot1);
  } else if (zone_ == ZoneId::AbstractRift) {
    SDL_SetRenderDrawColor(r, 140, 20, 200, 32);
    SDL_Rect aura{470 - cx, 185 - cy, 180, 170};
    SDL_RenderFillRect(r, &aura);
  } else if (zone_ == ZoneId::MildenhallManor) {
    SDL_SetRenderDrawColor(r, 80, 210, 255, 28);
    SDL_Rect ghostGlow{418 - cx, 150 - cy, 130, 115};
    SDL_RenderFillRect(r, &ghostGlow);
    SDL_SetRenderDrawColor(r, 255, 215, 110, 24);
    SDL_Rect kingerLantern{275 - cx, 285 - cy, 120, 115};
    SDL_RenderFillRect(r, &kingerLantern);
  }

  // Subtle cinematic top/bottom vignette
  SDL_SetRenderDrawBlendMode(r, SDL_BLENDMODE_BLEND);
  SDL_SetRenderDrawColor(r, 4, 2, 10, 65);
  SDL_Rect top{0, 0, viewW, 8};
  SDL_Rect bot{0, viewH - 8, viewW, 8};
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

  auto drawFollower = [&](int slot, size_t trailIdx) {
    if (trail_.size() > trailIdx) {
      const auto& pt = trail_[trailIdx];
      float fBob = (walkAnim > 0.0f) ? -std::fabs(std::sin(walkAnim - slot)) * 3.5f : 0.0f;
      items.push_back({pt.y - 0.1f * slot, party.active(slot).sprite,
                       static_cast<int>(pt.x) - cx, static_cast<int>(pt.y) - cy,
                       pt.flip, fBob, "", false});
    }
  };
  drawFollower(1, 14);
  drawFollower(2, 28);

  float pBob = (walkAnim > 0.0f) ? -std::fabs(std::sin(walkAnim)) * 4.2f : 0.0f;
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
      // Draw crisp pill name tag below feet so tall sprites never collide with text or HUD
      int lw = Font::measureText(it.label, 1) + 8;
      int lx = it.x + 16 - lw / 2;
      int ly = it.sy + 36;
      SDL_SetRenderDrawBlendMode(r, SDL_BLENDMODE_BLEND);
      SDL_SetRenderDrawColor(r, 8, 6, 18, 200);
      SDL_Rect pill{lx, ly, lw, 12};
      SDL_RenderFillRect(r, &pill);
      Font::drawTextCentered(r, it.label, it.x + 16, ly + 2, 1,
                             {255, 224, 120, 255});
    }
  }

  particles.render(r, camX, camY);
  renderLightingAndVignette(r, cx, cy, viewW, viewH);

  // Prompt above nearby NPC (properly sized box, never overflows!)
  if (!isDialogueOpen() && !teamMenuOpen_ && !pauseMenuOpen_) {
    const Npc* near = findNearbyNpc();
    if (near) {
      const std::string prompt = "[Z] INTERAGIR";
      int pw = Font::measureText(prompt, 1) + 12;
      int px = std::clamp(static_cast<int>(near->x) - cx + 16 - pw / 2, 10, viewW - pw - 10);
      int py = std::max(36, static_cast<int>(near->y) - cy - 36);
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
                        " + " + party.active(2).name + "  [TAB] QUETES";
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

    // Active Trio status bar inside Pause menu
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
        r, "CONTROLES: FLECHES/WASD | Z: AGIR | T: EQUIPE | M: SON | [TAB/ESC] FERMER",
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
