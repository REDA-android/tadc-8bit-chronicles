#include "battle.hpp"
#include <algorithm>
#include <cmath>
#include <cstdlib>
#include "font.hpp"

namespace {
constexpr int kBoxX = 210;
constexpr int kBoxY = 128;
constexpr int kBoxW = 220;
constexpr int kBoxH = 112;

const char* kCmdLabels[5] = {"COMBAT", "SPECIAL", "OBJET", "DEFENSE", "EPARGNER"};
}  // namespace

void Battle::start(BossId boss, PartyState& party, ChiptuneAudio& audio) {
  boss_ = boss;
  bossGlitched_ = (boss == BossId::KaufmoAbstract);

  if (boss == BossId::GloinkQueen) {
    bossName_ = "REINE GLOINK (MINI-BOSS)";
    bossSprite_ = SpriteId::GloinkQueen;
    enemyMaxHp_ = 170;
    message_ = "* LA REINE GLOINK VEUT TRANSFORMER TON TRIO EN GLOINKS !";
    audio.setTrack(MusicTrack::Boss);
  } else if (boss == BossId::KaufmoAbstract) {
    bossName_ = "KAUFMO ABSTRAIT (BOSS FINAL)";
    bossSprite_ = SpriteId::KaufmoAbstract;
    enemyMaxHp_ = 260;
    message_ = "* LA REALITE SE FRACTURE ! KAUFMO ABSTRAIT SURGIT DU NEANT !";
    audio.setTrack(MusicTrack::KaufmoBoss);
  } else if (boss == BossId::Gummigoo) {
    bossName_ = "GUMMIGOO (CH.2 BANDIT DU SIROP)";
    bossSprite_ = SpriteId::Gummigoo;
    enemyMaxHp_ = 210;
    message_ = "* GUMMIGOO AJUSTE SON CHAPEAU DE COWBOY ! LE DUEL DU CANYON COMMENCE !";
    audio.setTrack(MusicTrack::CandyBoss);
  } else if (boss == BossId::GhostBaron) {
    bossName_ = "BARON MILDENHALL (CH.3 SPECTRE)";
    bossSprite_ = SpriteId::GhostBaron;
    enemyMaxHp_ = 240;
    message_ = "* UN FRISSON GLACIAL TRAVERSE LE MANOIR ! LE BARON MILDENHALL APPARAIT !";
    audio.setTrack(MusicTrack::ManorBoss);
  } else if (boss == BossId::ManagerGangle) {
    bossName_ = "MANAGER GANGLE (CH.4 SPUDSY'S)";
    bossSprite_ = SpriteId::ManagerGangle;
    enemyMaxHp_ = 230;
    message_ = "* MANAGER GANGLE AJUSTE SON MASQUE DE PLASTIQUE ! SERVICE EXPRESS !";
    audio.setTrack(MusicTrack::SpudsysBoss);
  } else if (boss == BossId::GloinkMob) {
    bossName_ = "GLOINK SAUVAGE (ENNEMI)";
    bossSprite_ = SpriteId::GloinkEnemy;
    enemyMaxHp_ = 95;
    message_ = "* UN GLOINK SAUVAGE TE BARRE LA ROUTE ! ELIMINE-LE OU EPARGNE-LE !";
    audio.setTrack(MusicTrack::Boss);
  } else {
    bossName_ = "CAINE (BOSS SECRET)";
    bossSprite_ = SpriteId::Caine;
    enemyMaxHp_ = 220;
    message_ = "* CAINE FAIT TOURNER SA CANNE ! LE GRAND SPECTACLE COMMENCE !";
    audio.setTrack(MusicTrack::Boss);
  }

  enemyHp_ = enemyMaxHp_;
  mercy_ = 0;
  tp_ = 30;
  turn_ = 0;
  activeHeroIdx_ = 0;
  menuIndex_ = 0;
  itemIndex_ = 0;
  queued_ = {HeroAction::None, HeroAction::None, HeroAction::None};
  teamShield_ = false;
  slowBullets_ = false;
  phase_ = BattlePhase::HeroSelect;
  time_ = 0.0f;
  shakeTimer_ = 0.0f;
  enemyFlash_ = 0.0f;
  finished_ = false;
  victory_ = false;
  spared_ = false;
  bullets_.clear();

  for (int i = 0; i < 3; ++i) {
    party.active(i).defending = false;
    if (party.active(i).hp <= 0) party.active(i).hp = party.active(i).maxHp / 2;
  }
}

void Battle::forceDodgePreview() { startDodgeWave(); }

void Battle::advanceHeroSelection(PartyState& party, ChiptuneAudio& audio,
                                  ParticleSystem& particles) {
  activeHeroIdx_++;
  while (activeHeroIdx_ < 3 && party.active(activeHeroIdx_).hp <= 0) {
    queued_[activeHeroIdx_] = HeroAction::None;
    activeHeroIdx_++;
  }
  menuIndex_ = 0;

  if (activeHeroIdx_ >= 3) {
    bool anyFight = false;
    for (auto a : queued_) {
      if (a == HeroAction::Fight) anyFight = true;
    }
    if (anyFight) {
      phase_ = BattlePhase::AttackBar;
      attackCursor_ = 0.0f;
      attackDir_ = 1.0f;
    } else {
      resolveQueuedActions(party, audio, particles, 0.0f);
    }
  } else {
    phase_ = BattlePhase::HeroSelect;
  }
}

void Battle::resolveQueuedActions(PartyState& party, ChiptuneAudio& audio,
                                  ParticleSystem& particles,
                                  float timingAccuracy) {
  teamShield_ = false;
  slowBullets_ = false;
  int totalDmg = 0;
  int mercyGain = 0;
  bool triedSpare = false;

  for (int i = 0; i < 3; ++i) {
    Hero& h = party.active(i);
    h.defending = false;
    HeroAction act = queued_[i];
    if (h.hp <= 0) continue;

    if (act == HeroAction::Fight) {
      bool crit = timingAccuracy > 0.88f;
      int dmg = static_cast<int>((h.atk * 1.4f) * (0.55f + timingAccuracy * 0.75f));
      if (crit) dmg = static_cast<int>(dmg * 1.35f);
      totalDmg += dmg;
      tp_ = std::min(100, tp_ + (crit ? 10 : 6));
    } else if (act == HeroAction::Special) {
      if (tp_ >= h.skillTpCost) {
        tp_ -= h.skillTpCost;
        if (h.id == HeroId::Pomni) {
          mercyGain += 35;
        } else if (h.id == HeroId::Jax) {
          totalDmg += 44;
        } else if (h.id == HeroId::Ragatha) {
          for (int k = 0; k < 3; ++k) {
            Hero& ally = party.active(k);
            if (ally.hp > 0) ally.hp = std::min(ally.maxHp, ally.hp + 28);
          }
          mercyGain += 12;
          audio.playHeal();
          particles.spawnBurst(320, 260, 24, {46, 196, 182, 255}, 90.0f);
        } else if (h.id == HeroId::Kinger) {
          teamShield_ = true;
          mercyGain += 10;
        } else if (h.id == HeroId::Gangle) {
          mercyGain += 38;
        } else if (h.id == HeroId::Zooble) {
          totalDmg += 22;
          slowBullets_ = true;
        } else if (h.id == HeroId::Gummigoo) {
          totalDmg += 24;
          mercyGain += 22;
        }
      }
    } else if (act == HeroAction::ItemPopcorn && party.flags.popcornCount > 0) {
      party.flags.popcornCount--;
      h.hp = std::min(h.maxHp, h.hp + 30);
      audio.playHeal();
    } else if (act == HeroAction::ItemPie && party.flags.pieCount > 0) {
      party.flags.pieCount--;
      for (int k = 0; k < 3; ++k) {
        Hero& ally = party.active(k);
        if (ally.hp > 0) ally.hp = std::min(ally.maxHp, ally.hp + 26);
      }
      audio.playHeal();
    } else if (act == HeroAction::Defend) {
      h.defending = true;
      tp_ = std::min(100, tp_ + 16);
    } else if (act == HeroAction::Spare) {
      triedSpare = true;
    }
  }

  if (totalDmg > 0) {
    enemyHp_ = std::max(0, enemyHp_ - totalDmg);
    enemyFlash_ = 0.4f;
    shakeTimer_ = (timingAccuracy > 0.88f) ? 0.32f : 0.16f;
    if (timingAccuracy > 0.88f) {
      audio.playCrit();
      particles.spawnBurst(320, 68, 36, {255, 209, 102, 255}, 150.0f, true, 4.0f);
      particles.spawnText(286, 48, "CRITIQUE -" + std::to_string(totalDmg),
                          {255, 209, 102, 255});
    } else {
      audio.playSlash();
      particles.spawnBurst(320, 68, 20, {255, 93, 143, 255}, 110.0f, false, 3.0f);
      particles.spawnText(304, 52, "-" + std::to_string(totalDmg),
                          {255, 255, 255, 255});
    }
  }

  if (mercyGain > 0) {
    mercy_ = std::min(100, mercy_ + mercyGain);
    particles.spawnText(450, 74, "+" + std::to_string(mercyGain) + "% PAIX",
                        {255, 232, 90, 255});
  }

  if (triedSpare && mercy_ >= 100) {
    phase_ = BattlePhase::Victory;
    victory_ = true;
    spared_ = true;
    audio.playVictory();
    particles.spawnBurst(320, 72, 48, {255, 232, 90, 255}, 150.0f, true, 4.0f);
    message_ = "* VICTOIRE PACIFISTE ! TON TRIO A APAISE " + bossName_ + " !";
    return;
  }

  if (enemyHp_ == 0) {
    phase_ = BattlePhase::Victory;
    victory_ = true;
    spared_ = false;
    audio.playVictory();
    particles.spawnBurst(320, 72, 48, {255, 93, 143, 255}, 150.0f, true, 4.0f);
    message_ = "* VICTOIRE ! TON TRIO A VAINCU " + bossName_ + " !";
    return;
  }

  phase_ = BattlePhase::Message;
  if (totalDmg > 0 && mercyGain > 0) {
    message_ = "* COMBO TRIO ! -" + std::to_string(totalDmg) + " PV ET +" +
               std::to_string(mercyGain) + "% PAIX ! PREPAREZ L'ESQUIVE !";
  } else if (totalDmg > 0) {
    message_ = "* LE TRIO FRAPPE POUR " + std::to_string(totalDmg) +
               " DEGATS ! ATTENTION A LA RIPOSTE !";
  } else if (mercyGain > 0) {
    message_ = (mercy_ >= 100)
                   ? "* LA PAIX EST A 100% ! TU PEUX MAINTENANT UTILISER EPARGNER !"
                   : "* TON TRIO APAISE LE BOSS (+" + std::to_string(mercyGain) + "% PAIX) !";
  } else if (triedSpare) {
    message_ = "* LE BOSS N'EST PAS ENCORE PRET ! MONTE LA PAIX A 100% AVEC SPECIAL.";
  } else {
    message_ = "* LE TRIO SE PREPARE ET CHARGE LA JAUGE TP !";
  }
}

void Battle::startDodgeWave() {
  bullets_.clear();
  soulX_ = kBoxX + kBoxW * 0.5f - 8.0f;
  soulY_ = kBoxY + kBoxH * 0.5f - 8.0f;
  dodgeTimer_ = 4.8f;
  invulnTimer_ = 0.0f;
  phase_ = BattlePhase::Dodge;

  float spdMult = slowBullets_ ? 0.68f : 1.0f;
  int pattern = turn_ % 4;
  turn_++;

  if (boss_ == BossId::KaufmoAbstract) {
    // Kaufmo Abstract: intense neon glitch eyes & fractured crossfire
    int count = (pattern % 2 == 0) ? 16 : 14;
    for (int i = 0; i < count; ++i) {
      Bullet b;
      float ang = (i / static_cast<float>(count)) * 6.283185f + pattern * 0.4f;
      if (pattern % 2 == 0) {
        b.x = kBoxX + kBoxW * 0.5f + std::cos(ang) * 98.0f;
        b.y = kBoxY + kBoxH * 0.5f + std::sin(ang) * 52.0f;
        b.vx = -std::cos(ang) * 62.0f * spdMult;
        b.vy = -std::sin(ang) * 62.0f * spdMult;
      } else {
        bool left = (i % 2 == 0);
        b.x = left ? (kBoxX + 4.0f) : (kBoxX + kBoxW - 10.0f);
        b.y = kBoxY + 10.0f + static_cast<float>((i * 17) % (kBoxH - 20));
        b.vx = (left ? 95.0f : -95.0f) * spdMult;
        b.vy = std::sin(i * 1.3f) * 38.0f * spdMult;
      }
      b.size = 7.0f;
      const SDL_Color kCols[3] = {{0, 245, 212, 255}, {255, 42, 133, 255}, {255, 234, 0, 255}};
      b.color = kCols[i % 3];
      b.bounces = true;
      bullets_.push_back(b);
    }
  } else if (boss_ == BossId::Gummigoo) {
    // Gummigoo: gummy candy drops & western lasso crossfire
    const SDL_Color cCols[3] = {{72, 202, 114, 255}, {255, 224, 92, 255}, {255, 148, 194, 255}};
    for (int i = 0; i < 14; ++i) {
      bool left = (i % 2 == 0);
      Bullet b;
      b.x = left ? (kBoxX + 6.0f) : (kBoxX + kBoxW - 12.0f);
      b.y = kBoxY + 10.0f + static_cast<float>((i * 17) % (kBoxH - 20));
      b.vx = (left ? 80.0f : -80.0f) * spdMult;
      b.vy = ((i % 3) - 1) * 30.0f * spdMult;
      b.size = 8.0f;
      b.color = cCols[i % 3];
      b.bounces = true;
      bullets_.push_back(b);
    }
  } else if (boss_ == BossId::GhostBaron) {
    // Baron Mildenhall: spectral cyan & violet ghost wisps spiraling inward
    const SDL_Color gCols[2] = {{120, 238, 255, 255}, {170, 110, 255, 255}};
    for (int i = 0; i < 14; ++i) {
      float ang = (i / 14.0f) * 6.283185f + pattern * 0.5f;
      Bullet b;
      b.x = kBoxX + kBoxW * 0.5f + std::cos(ang) * 96.0f;
      b.y = kBoxY + kBoxH * 0.5f + std::sin(ang) * 50.0f;
      b.vx = (-std::cos(ang) * 56.0f - std::sin(ang) * 18.0f) * spdMult;
      b.vy = (-std::sin(ang) * 56.0f + std::cos(ang) * 18.0f) * spdMult;
      b.size = 8.0f;
      b.color = gCols[i % 2];
      b.bounces = true;
      bullets_.push_back(b);
    }
  } else if (boss_ == BossId::ManagerGangle) {
    // Manager Gangle: flying burgers (amber), golden fries (yellow), order tickets (white)
    const SDL_Color fCols[3] = {{230, 126, 34, 255}, {255, 214, 70, 255}, {245, 245, 255, 255}};
    for (int i = 0; i < 15; ++i) {
      Bullet b;
      bool fromTop = (i % 3 != 0);
      if (fromTop) {
        b.x = kBoxX + 12.0f + static_cast<float>((i * 29) % (kBoxW - 24));
        b.y = kBoxY + 6.0f;
        b.vx = std::sin(i * 1.4f + pattern) * 48.0f * spdMult;
        b.vy = (64.0f + (i % 3) * 18.0f) * spdMult;
      } else {
        bool left = (i % 2 == 0);
        b.x = left ? (kBoxX + 6.0f) : (kBoxX + kBoxW - 14.0f);
        b.y = kBoxY + 14.0f + static_cast<float>((i * 19) % (kBoxH - 28));
        b.vx = (left ? 86.0f : -86.0f) * spdMult;
        b.vy = ((i % 2 == 0) ? 18.0f : -18.0f) * spdMult;
      }
      b.size = (i % 3 == 0) ? 9.0f : 7.0f;
      b.color = fCols[i % 3];
      b.bounces = true;
      bullets_.push_back(b);
    }
  } else if (boss_ == BossId::GloinkQueen) {
    // Gloink Queen: bouncy colorful geometric Gloinks
    for (int i = 0; i < 12; ++i) {
      Bullet b;
      b.x = kBoxX + 14.0f + static_cast<float>((i * 31) % (kBoxW - 28));
      b.y = kBoxY + 6.0f;
      b.vx = ((i % 2 == 0) ? 55.0f : -55.0f) * spdMult;
      b.vy = (65.0f + (i % 3) * 18.0f) * spdMult;
      b.size = 8.0f;
      b.color = (i % 2 == 0) ? SDL_Color{242, 148, 206, 255}
                             : SDL_Color{58, 134, 255, 255};
      b.bounces = true;
      bullets_.push_back(b);
    }
  } else {
    // Caine: circus stars & sparkling hats
    for (int i = 0; i < 14; ++i) {
      Bullet b;
      b.x = kBoxX + 12.0f + static_cast<float>((i * 37) % (kBoxW - 24));
      b.y = kBoxY - 8.0f - i * 12.0f;
      b.vx = std::sin(i * 1.1f) * 34.0f * spdMult;
      b.vy = (68.0f + (i % 3) * 18.0f) * spdMult;
      b.size = 7.0f;
      b.color = (i % 2 == 0) ? SDL_Color{255, 209, 102, 255}
                             : SDL_Color{255, 93, 143, 255};
      b.bounces = true;
      bullets_.push_back(b);
    }
  }
}

void Battle::handleKeyDown(SDL_Scancode key, PartyState& party,
                           ChiptuneAudio& audio, ParticleSystem& particles) {
  bool confirm = (key == SDL_SCANCODE_Z || key == SDL_SCANCODE_RETURN ||
                  key == SDL_SCANCODE_SPACE);
  bool cancel = (key == SDL_SCANCODE_X || key == SDL_SCANCODE_ESCAPE);

  if (phase_ == BattlePhase::HeroSelect) {
    if (key == SDL_SCANCODE_LEFT || key == SDL_SCANCODE_A) {
      menuIndex_ = (menuIndex_ + 4) % 5;
      audio.playMove();
    } else if (key == SDL_SCANCODE_RIGHT || key == SDL_SCANCODE_D) {
      menuIndex_ = (menuIndex_ + 1) % 5;
      audio.playMove();
    } else if (cancel && activeHeroIdx_ > 0) {
      activeHeroIdx_--;
      audio.playMove();
    } else if (confirm) {
      audio.playConfirm();
      if (menuIndex_ == 0) {
        queued_[activeHeroIdx_] = HeroAction::Fight;
        advanceHeroSelection(party, audio, particles);
      } else if (menuIndex_ == 1) {
        if (tp_ >= party.active(activeHeroIdx_).skillTpCost) {
          queued_[activeHeroIdx_] = HeroAction::Special;
          advanceHeroSelection(party, audio, particles);
        } else {
          message_ = "* PAS ASSEZ DE TP (" +
                     std::to_string(party.active(activeHeroIdx_).skillTpCost) +
                     "% REQUIS) ! UTILISE DEFENSE OU FROLE LES TIRS.";
          audio.playHit();
        }
      } else if (menuIndex_ == 2) {
        phase_ = BattlePhase::ItemMenu;
        itemIndex_ = 0;
      } else if (menuIndex_ == 3) {
        queued_[activeHeroIdx_] = HeroAction::Defend;
        advanceHeroSelection(party, audio, particles);
      } else if (menuIndex_ == 4) {
        queued_[activeHeroIdx_] = HeroAction::Spare;
        advanceHeroSelection(party, audio, particles);
      }
    }
    return;
  }

  if (phase_ == BattlePhase::ItemMenu) {
    if (cancel) {
      phase_ = BattlePhase::HeroSelect;
      audio.playMove();
    } else if (key == SDL_SCANCODE_UP || key == SDL_SCANCODE_W ||
               key == SDL_SCANCODE_DOWN || key == SDL_SCANCODE_S) {
      itemIndex_ = 1 - itemIndex_;
      audio.playMove();
    } else if (confirm) {
      audio.playConfirm();
      queued_[activeHeroIdx_] =
          (itemIndex_ == 0) ? HeroAction::ItemPopcorn : HeroAction::ItemPie;
      advanceHeroSelection(party, audio, particles);
    }
    return;
  }

  if (phase_ == BattlePhase::AttackBar && confirm) {
    float dist = std::fabs(attackCursor_ - 0.5f);
    float acc = std::max(0.0f, 1.0f - dist * 2.0f);
    resolveQueuedActions(party, audio, particles, acc);
    return;
  }

  if (phase_ == BattlePhase::Message && confirm) {
    startDodgeWave();
    return;
  }

  if ((phase_ == BattlePhase::Victory || phase_ == BattlePhase::Defeat) && confirm) {
    finished_ = true;
    audio.playConfirm();
  }
}

void Battle::update(float dt, const Uint8* keys, PartyState& party,
                    ChiptuneAudio& audio, ParticleSystem& particles) {
  time_ += dt;
  if (shakeTimer_ > 0.0f) shakeTimer_ = std::max(0.0f, shakeTimer_ - dt);
  if (enemyFlash_ > 0.0f) enemyFlash_ = std::max(0.0f, enemyFlash_ - dt);
  if (grazeFlash_ > 0.0f) grazeFlash_ = std::max(0.0f, grazeFlash_ - dt);

  if (phase_ == BattlePhase::AttackBar) {
    attackCursor_ += attackDir_ * dt * 1.55f;
    if (attackCursor_ >= 1.0f) {
      attackCursor_ = 1.0f;
      attackDir_ = -1.0f;
    } else if (attackCursor_ <= 0.0f) {
      attackCursor_ = 0.0f;
      attackDir_ = 1.0f;
    }
    return;
  }

  if (phase_ == BattlePhase::Dodge) {
    float spd = 148.0f;
    if (keys[SDL_SCANCODE_LEFT] || keys[SDL_SCANCODE_A]) soulX_ -= spd * dt;
    if (keys[SDL_SCANCODE_RIGHT] || keys[SDL_SCANCODE_D]) soulX_ += spd * dt;
    if (keys[SDL_SCANCODE_UP] || keys[SDL_SCANCODE_W]) soulY_ -= spd * dt;
    if (keys[SDL_SCANCODE_DOWN] || keys[SDL_SCANCODE_S]) soulY_ += spd * dt;

    soulX_ = std::clamp(soulX_, static_cast<float>(kBoxX + 4),
                        static_cast<float>(kBoxX + kBoxW - 20));
    soulY_ = std::clamp(soulY_, static_cast<float>(kBoxY + 4),
                        static_cast<float>(kBoxY + kBoxH - 20));

    if (invulnTimer_ > 0.0f) invulnTimer_ = std::max(0.0f, invulnTimer_ - dt);

    float scx = soulX_ + 8.0f;
    float scy = soulY_ + 8.0f;

    for (auto& b : bullets_) {
      b.x += b.vx * dt;
      b.y += b.vy * dt;
      if (b.bounces) {
        if (b.x < kBoxX + 4 || b.x > kBoxX + kBoxW - b.size - 4) b.vx *= -1.0f;
        if (b.y > kBoxY + kBoxH - b.size - 4) b.vy *= -1.0f;
        if (b.y < kBoxY + 4 && b.vy < 0.0f) b.vy *= -1.0f;
      }

      float dist = std::hypot((b.x + b.size * 0.5f) - scx,
                              (b.y + b.size * 0.5f) - scy);
      if (dist < 10.0f && invulnTimer_ <= 0.0f) {
        // Damage a living party member
        for (int tries = 0; tries < 3; ++tries) {
          int target = (turn_ + tries) % 3;
          Hero& h = party.active(target);
          if (h.hp > 0) {
            int raw = (boss_ == BossId::KaufmoAbstract) ? 16 : 12;
            if (h.defending || teamShield_) raw /= 2;
            h.hp = std::max(0, h.hp - raw);
            break;
          }
        }
        invulnTimer_ = 0.7f;
        shakeTimer_ = 0.25f;
        audio.playHit();
        particles.spawnBurst(scx, scy, 16, {255, 36, 78, 255}, 105.0f);
        if (party.allDown()) {
          phase_ = BattlePhase::Defeat;
          victory_ = false;
          message_ = "* TON TRIO EST A TERRE... MAIS LA DETERMINATION PERSISTE !";
          return;
        }
      } else if (dist < 26.0f && !b.grazed) {
        b.grazed = true;
        tp_ = std::min(100, tp_ + 6);
        grazeFlash_ = 0.16f;
        audio.playGraze();
      }
    }

    dodgeTimer_ -= dt;
    if (dodgeTimer_ <= 0.0f) {
      bullets_.clear();
      activeHeroIdx_ = 0;
      while (activeHeroIdx_ < 3 && party.active(activeHeroIdx_).hp <= 0) {
        activeHeroIdx_++;
      }
      menuIndex_ = 0;
      queued_ = {HeroAction::None, HeroAction::None, HeroAction::None};
      phase_ = BattlePhase::HeroSelect;
      message_ = "* NOUVEAU TOUR ! CHOISIS LES ACTIONS DE TON TRIO.";
    }
  }
}

void Battle::render(SDL_Renderer* r, const SpriteBank& sprites,
                    const PartyState& party, const ParticleSystem& particles,
                    int viewW, int viewH) const {
  int shakeX = (shakeTimer_ > 0.0f) ? ((std::rand() % 9) - 4) : 0;
  int shakeY = (shakeTimer_ > 0.0f) ? ((std::rand() % 9) - 4) : 0;

  // Pure Deltarune-style animated neon pixel-art battle backdrop (100% cohesive with pixel sprites!)
  SDL_Color bgCol = {10, 6, 22, 255};
  SDL_Color gridCol = {62, 28, 98, 130};
  if (boss_ == BossId::KaufmoAbstract) {
    bgCol = {14, 4, 24, 255};
    gridCol = {140, 20, 120, 140};
  } else if (boss_ == BossId::Gummigoo) {
    bgCol = {36, 18, 28, 255};
    gridCol = {210, 110, 145, 110};
  } else if (boss_ == BossId::GhostBaron) {
    bgCol = {8, 12, 26, 255};
    gridCol = {48, 135, 195, 125};
  } else if (boss_ == BossId::ManagerGangle) {
    bgCol = {28, 10, 20, 255};
    gridCol = {225, 155, 55, 120};
  }
  SDL_SetRenderDrawColor(r, bgCol.r, bgCol.g, bgCol.b, 255);
  SDL_RenderClear(r);
  SDL_SetRenderDrawBlendMode(r, SDL_BLENDMODE_BLEND);
  SDL_SetRenderDrawColor(r, gridCol.r, gridCol.g, gridCol.b, gridCol.a);
  int offset = static_cast<int>(time_ * (bossGlitched_ ? 36.0f : 22.0f)) % 32;
  for (int x = -32; x < viewW + 32; x += 32) {
    SDL_RenderDrawLine(r, x + offset, 0, x + offset, viewH);
  }
  for (int y = -32; y < viewH + 32; y += 32) {
    SDL_RenderDrawLine(r, 0, y + offset, viewW, y + offset);
  }

  // Left vertical Deltarune TP Gauge
  SDL_Rect tpOuter{18, 86, 22, 134};
  SDL_SetRenderDrawColor(r, 15, 10, 28, 255);
  SDL_RenderFillRect(r, &tpOuter);
  int tpFillH = static_cast<int>((tp_ / 100.0f) * 130.0f);
  SDL_SetRenderDrawColor(r, 255, 160, 28, 255);
  SDL_Rect tpInner{20, 88 + (130 - tpFillH), 18, tpFillH};
  SDL_RenderFillRect(r, &tpInner);
  SDL_SetRenderDrawColor(r, 255, 255, 255, 255);
  SDL_RenderDrawRect(r, &tpOuter);
  Font::drawTextCentered(r, "TP", 29, 68, 2, {255, 209, 102, 255});
  Font::drawTextCentered(r, std::to_string(tp_) + "%", 29, 226, 1, {255, 255, 255, 255});

  // Boss Sprite (glitched for Kaufmo Abstract!)
  float bossBob = std::sin(time_ * 4.0f) * 4.0f;
  int bossScale = (boss_ == BossId::KaufmoAbstract) ? 3 : 4;
  int bossY = (boss_ == BossId::KaufmoAbstract) ? 62 : 44;
  if (enemyFlash_ <= 0.0f || static_cast<int>(time_ * 30.0f) % 2 == 0) {
    if (bossGlitched_) {
      sprites.drawGlitched(r, bossSprite_, 288 + shakeX,
                           static_cast<int>(bossY + bossBob) + shakeY, bossScale, time_, 1.4f);
    } else {
      sprites.draw(r, bossSprite_, 288 + shakeX, bossY + shakeY, bossScale, false, false, bossBob);
    }
  }

  // Boss HP & Mercy Bars
  Font::drawText(r, bossName_, 400, 14, 1, {255, 209, 102, 255});
  SDL_Rect hpBg{400, 28, 214, 10};
  SDL_SetRenderDrawColor(r, 50, 20, 30, 255);
  SDL_RenderFillRect(r, &hpBg);
  SDL_SetRenderDrawColor(r, bossGlitched_ ? 0 : 46, bossGlitched_ ? 245 : 196,
                         bossGlitched_ ? 212 : 182, 255);
  SDL_Rect hpFg{400, 28,
                static_cast<int>((enemyHp_ / static_cast<float>(enemyMaxHp_)) * 214),
                10};
  SDL_RenderFillRect(r, &hpFg);
  SDL_SetRenderDrawColor(r, 255, 255, 255, 255);
  SDL_RenderDrawRect(r, &hpBg);
  Font::drawText(r, "PAIX: " + std::to_string(mercy_) + "%", 400, 44, 1,
                 mercy_ >= 100 ? SDL_Color{255, 240, 80, 255}
                               : SDL_Color{255, 255, 255, 255});

  // Arena / Action Box
  SDL_Rect box = (phase_ == BattlePhase::Dodge)
                     ? SDL_Rect{kBoxX + shakeX, kBoxY + shakeY, kBoxW, kBoxH}
                     : SDL_Rect{56 + shakeX, 128 + shakeY, viewW - 112, 112};
  SDL_SetRenderDrawColor(r, 6, 4, 14, 245);
  SDL_RenderFillRect(r, &box);
  SDL_SetRenderDrawColor(r, bossGlitched_ ? 0 : 255, bossGlitched_ ? 245 : 255,
                         bossGlitched_ ? 212 : 255, 255);
  SDL_RenderDrawRect(r, &box);

  if (phase_ == BattlePhase::Dodge) {
    // Visible Deltarune Graze Ring around Soul!
    SDL_SetRenderDrawBlendMode(r, SDL_BLENDMODE_BLEND);
    SDL_SetRenderDrawColor(r, 255, 255, 255, grazeFlash_ > 0.0f ? 220 : 55);
    SDL_Rect grazeRect{static_cast<int>(soulX_) - 5 + shakeX,
                       static_cast<int>(soulY_) - 5 + shakeY, 26, 26};
    SDL_RenderDrawRect(r, &grazeRect);

    if (invulnTimer_ <= 0.0f || static_cast<int>(time_ * 20.0f) % 2 == 0) {
      sprites.draw(r, SpriteId::Heart, static_cast<int>(soulX_) + shakeX,
                   static_cast<int>(soulY_) + shakeY, 2, false, false, 0.0f);
    }
    for (const auto& b : bullets_) {
      SDL_SetRenderDrawColor(r, b.color.r, b.color.g, b.color.b, b.color.a);
      SDL_Rect br{static_cast<int>(b.x) + shakeX, static_cast<int>(b.y) + shakeY,
                  static_cast<int>(b.size), static_cast<int>(b.size)};
      SDL_RenderFillRect(r, &br);
    }
  } else if (phase_ == BattlePhase::AttackBar) {
    Font::drawTextCentered(r, "TIMING TRIO ! APPUIE SUR [Z] OU [ESPACE] AU CENTRE !",
                           viewW / 2, 142, 1, {255, 209, 102, 255});
    int barX = 104, barY = 170, barW = viewW - 208, barH = 38;
    SDL_SetRenderDrawColor(r, 32, 22, 54, 255);
    SDL_Rect bg{barX, barY, barW, barH};
    SDL_RenderFillRect(r, &bg);
    SDL_SetRenderDrawColor(r, 255, 209, 102, 255);
    SDL_Rect crit{barX + barW / 2 - 22, barY + 2, 44, barH - 4};
    SDL_RenderFillRect(r, &crit);
    SDL_SetRenderDrawColor(r, 255, 255, 255, 255);
    SDL_RenderDrawRect(r, &bg);
    int curX = barX + static_cast<int>(attackCursor_ * (barW - 8));
    SDL_Rect cursor{curX, barY - 4, 8, barH + 8};
    SDL_RenderFillRect(r, &cursor);
  } else if (phase_ == BattlePhase::ItemMenu) {
    std::string items[2] = {
        "POP-CORN NUMERIQUE (+30 PV) x" + std::to_string(party.flags.popcornCount),
        "TARTE AUX PIXELS (+26 PV A TOUS) x" + std::to_string(party.flags.pieCount)};
    for (int i = 0; i < 2; ++i) {
      bool sel = (i == itemIndex_);
      int y = 154 + i * 28;
      if (sel) sprites.draw(r, SpriteId::Heart, 74, y - 2, 2, false, false, 0.0f);
      Font::drawText(r, items[i], 98, y, 1,
                     sel ? SDL_Color{255, 209, 102, 255}
                         : SDL_Color{255, 255, 255, 255});
    }
  } else if (phase_ == BattlePhase::HeroSelect) {
    const Hero& cur = party.active(activeHeroIdx_);
    Font::drawWrappedText(r, message_, 72, 140, viewW - 144, 1, 13,
                          {255, 255, 255, 255});
    std::string hint = "SPECIAL DE " + cur.name + " : " + cur.skillName +
                       " (" + std::to_string(cur.skillTpCost) + "% TP) - " +
                       cur.skillDesc;
    Font::drawText(r, hint, 72, 178, 1, {255, 209, 102, 255});

    // 5 Action Buttons inside lower battle box
    for (int i = 0; i < 5; ++i) {
      int bx = 66 + i * 102;
      int by = 202;
      bool active = (i == menuIndex_);
      SDL_Color col = active ? SDL_Color{255, 232, 90, 255}
                             : SDL_Color{255, 136, 36, 255};
      SDL_SetRenderDrawColor(r, 14, 10, 26, 255);
      SDL_Rect btn{bx, by, 96, 26};
      SDL_RenderFillRect(r, &btn);
      SDL_SetRenderDrawColor(r, col.r, col.g, col.b, 255);
      SDL_RenderDrawRect(r, &btn);
      if (active) sprites.draw(r, SpriteId::Heart, bx + 4, by + 5, 2, false, false, 0.0f);
      Font::drawText(r, kCmdLabels[i], bx + 24, by + 10, 1, col);
    }
  } else {
    Font::drawWrappedText(r, message_, 74, 152, viewW - 148, 2, 22,
                          {255, 255, 255, 255});
    Font::drawText(r, "[Z / ENTREE POUR CONTINUER]", 74, 218, 1,
                   {255, 209, 102, 255});
  }

  // Particles & floating combat text
  particles.render(r, 0, 0);
  for (const auto& ft : particles.texts) {
    Font::drawText(r, ft.text, static_cast<int>(ft.x), static_cast<int>(ft.y), 2,
                   ft.color);
  }

  // 3 Deltarune Party Cards along the bottom!
  for (int i = 0; i < 3; ++i) {
    const Hero& h = party.active(i);
    int cx = 24 + i * 202;
    int cy = 252;
    bool isTurn = (phase_ == BattlePhase::HeroSelect && i == activeHeroIdx_);

    SDL_Rect card{cx, cy - (isTurn ? 8 : 0), 190, 96};
    SDL_SetRenderDrawColor(r, 10, 7, 22, 245);
    SDL_RenderFillRect(r, &card);
    SDL_Color border = isTurn ? h.accentColor : SDL_Color{90, 80, 120, 255};
    SDL_SetRenderDrawColor(r, border.r, border.g, border.b, 255);
    SDL_RenderDrawRect(r, &card);
    if (isTurn) {
      SDL_Rect inner{card.x + 2, card.y + 2, card.w - 4, card.h - 4};
      SDL_RenderDrawRect(r, &inner);
    }

    sprites.draw(r, h.sprite, card.x + 10, card.y + 12, 2, false, false, 0.0f);
    Font::drawText(r, h.name, card.x + 50, card.y + 12, 2, h.accentColor);
    Font::drawText(r, h.role, card.x + 50, card.y + 30, 1, {190, 190, 220, 255});

    // HP Bar
    SDL_Rect pBg{card.x + 12, card.y + 52, 166, 10};
    SDL_SetRenderDrawColor(r, 120, 24, 38, 255);
    SDL_RenderFillRect(r, &pBg);
    SDL_SetRenderDrawColor(r, h.accentColor.r, h.accentColor.g, h.accentColor.b, 255);
    SDL_Rect pFg{card.x + 12, card.y + 52,
                 static_cast<int>((h.hp / static_cast<float>(h.maxHp)) * 166), 10};
    SDL_RenderFillRect(r, &pFg);
    Font::drawText(r, "PV " + std::to_string(h.hp) + "/" + std::to_string(h.maxHp),
                   card.x + 12, card.y + 68, 1, {255, 255, 255, 255});
    if (h.defending) {
      Font::drawText(r, "[DEF]", card.x + 132, card.y + 68, 1, {46, 196, 182, 255});
    }
  }
}
