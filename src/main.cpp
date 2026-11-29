#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <cmath>
#include <cstdlib>
#include <ctime>
#include <iostream>
#include <string>
#include "audio.hpp"
#include "battle.hpp"
#include "font.hpp"
#include "particles.hpp"
#include "party.hpp"
#include "sprites.hpp"
#include "world.hpp"

namespace {
constexpr int kLogicalW = 640;
constexpr int kLogicalH = 360;
constexpr int kWindowW = 1280;
constexpr int kWindowH = 720;
const char* kSavePath = "savegame.json";

enum class ScreenMode { Title, IntroCutscene, Overworld, Battle, EndingCutscene };

void saveScreenshot(SDL_Renderer* renderer, const std::string& path) {
  SDL_Surface* surf = SDL_CreateRGBSurfaceWithFormat(
      0, kLogicalW, kLogicalH, 32, SDL_PIXELFORMAT_ARGB8888);
  if (!surf) return;
  if (SDL_RenderReadPixels(renderer, nullptr, SDL_PIXELFORMAT_ARGB8888,
                           surf->pixels, surf->pitch) == 0) {
    SDL_SaveBMP(surf, path.c_str());
  }
  SDL_FreeSurface(surf);
}

void renderTitleScreen(SDL_Renderer* r, const SpriteBank& sprites, float t) {
  SDL_SetRenderDrawColor(r, 12, 7, 24, 255);
  SDL_RenderClear(r);

  // HD pixel-art Circus Tent backdrop loaded via SDL2_image
  sprites.drawBackdrop(r, BackdropId::TitleCircus, kLogicalW, kLogicalH, 215);
  SDL_SetRenderDrawBlendMode(r, SDL_BLENDMODE_BLEND);
  SDL_SetRenderDrawColor(r, 10, 5, 20, 110);
  SDL_Rect shade{0, 0, kLogicalW, kLogicalH};
  SDL_RenderFillRect(r, &shade);

  Font::drawTextCentered(r, "THE AMAZING DIGITAL CIRCUS", kLogicalW / 2, 28, 3,
                         {255, 209, 102, 255});
  Font::drawTextCentered(r, "8-BIT CHRONICLES : CHAPITRES 1-4 (HD)", kLogicalW / 2,
                         62, 2, {255, 93, 143, 255});

  const SpriteId cast[] = {SpriteId::Pomni,  SpriteId::Jax,    SpriteId::Ragatha,
                           SpriteId::Kinger, SpriteId::Zooble, SpriteId::Gummigoo,
                           SpriteId::Bubble, SpriteId::Caine};
  for (int i = 0; i < 8; ++i) {
    float bob = std::sin(t * 4.5f + i * 0.75f) * 6.0f;
    sprites.draw(r, cast[i], 48 + i * 72, 162, 3, false, true, bob);
  }

  if (static_cast<int>(t * 2.5f) % 2 == 0) {
    Font::drawTextCentered(r, "APPUIE SUR [ENTREE] OU [ESPACE] POUR COMMENCER",
                           kLogicalW / 2, 256, 2, {255, 255, 255, 255});
  }
  Font::drawTextCentered(
      r, "WASD/FLECHES: DEPLACER | Z: AGIR | T: EQUIPE | TAB: QUETES | M: SON",
      kLogicalW / 2, 316, 1, {210, 215, 240, 255});
}

void renderCutscene(SDL_Renderer* r, const SpriteBank& sprites, bool ending,
                    float t) {
  SDL_SetRenderDrawColor(r, 8, 5, 16, 255);
  SDL_RenderClear(r);
  if (!ending) {
    Font::drawTextCentered(r, "PROLOGUE — LA FAILLE DU CHAPITEAU", kLogicalW / 2,
                           48, 2, {255, 209, 102, 255});
    sprites.drawGlitched(r, SpriteId::KaufmoAbstract, 280, 96, 5, t, 1.3f);
    Font::drawWrappedText(
        r,
        "CE MATIN, KAUFMO N'EST PAS SORTI DE SA CHAMBRE. DES GLITCHS SE REPANDENT "
        "DANS LE CHAPITEAU. FORME TON TRIO AVEC POMNI, TRAVERSE LE COULOIR ET "
        "L'ANTRE DES GLOINKS, ET AFFRONTE LA FAILLE ABSTRAITE !",
        76, 204, kLogicalW - 152, 1, 16, {255, 255, 255, 255});
  } else {
    Font::drawTextCentered(r, "FIN DU CHAPITRE 1 — MERCI D'AVOIR JOUE !",
                           kLogicalW / 2, 48, 2, {255, 209, 102, 255});
    sprites.draw(r, SpriteId::Pomni, 210, 110, 4, false, true, std::sin(t * 4.0f) * 4.0f);
    sprites.draw(r, SpriteId::Jax, 290, 110, 4, false, true, std::sin(t * 4.0f + 1.0f) * 4.0f);
    sprites.draw(r, SpriteId::Ragatha, 370, 110, 4, false, true, std::sin(t * 4.0f + 2.0f) * 4.0f);
    Font::drawWrappedText(
        r,
        "LA FAILLE DE KAUFMO EST STABILISEE ! LE CHAPITEAU RETROUVE SES COULEURS "
        "8-BIT. TU PEUX RETOURNER AU CHAPITEAU POUR DEFIER CAINE EN BOSS SECRET !",
        76, 214, kLogicalW - 152, 1, 16, {255, 255, 255, 255});
  }
  Font::drawTextCentered(r, "[ENTREE / Z POUR CONTINUER]", kLogicalW / 2, 310, 1,
                         {255, 209, 102, 255});
}

int runSelfTest() {
  PartyState p;
  if (p.active(0).name != "POMNI" || p.active(1).name != "JAX" ||
      p.active(2).name != "RAGATHA") {
    std::cerr << "FAIL: default trio mismatch\n";
    return 1;
  }
  p.cycleAlly(1);
  if (p.active(1).id == HeroId::Jax || p.active(1).id == p.active(2).id) {
    std::cerr << "FAIL: ally cycling collision\n";
    return 1;
  }
  p.flags.hallwayPuzzleSolved = true;
  p.flags.gloinkDefeated = true;
  p.flags.currentZone = 2;
  const std::string tmpSave = "tadc_selftest_save.json";
  if (!p.saveJson(tmpSave)) {
    std::cerr << "FAIL: saveJson failed\n";
    return 1;
  }
  PartyState p2;
  if (!p2.loadJson(tmpSave)) {
    std::cerr << "FAIL: loadJson failed\n";
    return 1;
  }
  std::remove(tmpSave.c_str());
  if (!p2.flags.hallwayPuzzleSolved || !p2.flags.gloinkDefeated ||
      p2.flags.currentZone != 2 || p2.active(1).id != p.active(1).id) {
    std::cerr << "FAIL: JSON roundtrip mismatch\n";
    return 1;
  }
  std::cout << "SELFTEST OK: PartyState Trio, Ally Cycling, JSON Save/Load passed!\n";
  return 0;
}
}  // namespace

int main(int argc, char* argv[]) {
  std::srand(static_cast<unsigned>(std::time(nullptr)));

  std::string captureDir;
  for (int i = 1; i < argc; ++i) {
    std::string arg = argv[i];
    if (arg == "--selftest") return runSelfTest();
    if (arg == "--selftest-sdl") {
      if (SDL_Init(SDL_INIT_VIDEO) != 0) {
        std::cerr << "FAIL SDL_Init: " << SDL_GetError() << "\n";
        return 1;
      }
      if ((IMG_Init(IMG_INIT_PNG) & IMG_INIT_PNG) == 0) {
        std::cerr << "FAIL IMG_Init: " << IMG_GetError() << "\n";
        SDL_Quit();
        return 1;
      }
      IMG_Quit();
      SDL_Quit();
      return runSelfTest();
    }
    if (arg == "--capture" && i + 1 < argc) captureDir = argv[++i];
  }

  Uint32 initFlags = SDL_INIT_VIDEO | (captureDir.empty() ? SDL_INIT_AUDIO : 0);
  if (SDL_Init(initFlags) != 0) {
    std::cerr << "SDL_Init failed: " << SDL_GetError() << "\n";
    return 1;
  }

  SDL_Window* window = SDL_CreateWindow(
      "THE AMAZING DIGITAL CIRCUS — CHAPITRE 1 (C++20 / SDL2)",
      SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
      captureDir.empty() ? kWindowW : kLogicalW,
      captureDir.empty() ? kWindowH : kLogicalH,
      SDL_WINDOW_SHOWN | SDL_WINDOW_RESIZABLE);
  if (!window) {
    SDL_Quit();
    return 1;
  }

  SDL_Renderer* renderer = SDL_CreateRenderer(
      window, -1,
      captureDir.empty() ? (SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC)
                         : SDL_RENDERER_SOFTWARE);
  if (!renderer) renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_SOFTWARE);
  SDL_RenderSetLogicalSize(renderer, kLogicalW, kLogicalH);

  SpriteBank sprites;
  sprites.init(renderer);

  ChiptuneAudio audio;
  if (captureDir.empty()) {
    audio.init();
    audio.setTrack(MusicTrack::Title);
  }

  PartyState party;
  if (captureDir.empty()) party.loadJson(kSavePath);

  ParticleSystem particles;
  World world;
  world.init(party);
  Battle battle;

  // Headless verification screenshot suite (6 real rendered scenes!)
  if (!captureDir.empty()) {
    const Uint8 emptyKeys[SDL_NUM_SCANCODES] = {};

    // 1. Title screen
    renderTitleScreen(renderer, sprites, 1.2f);
    SDL_RenderPresent(renderer);
    saveScreenshot(renderer, captureDir + "/01_title.bmp");

    // 2. Acte I: Circus Tent Unified Pixel-Art Tilemap with Trio followers
    BossId dummyEnc = BossId::None;
    world.loadZone(ZoneId::CircusTent, 464.0f, 384.0f, party, audio);
    for (int i = 0; i < 40; ++i) world.update(0.016f, emptyKeys, party, particles, audio, dummyEnc);
    world.render(renderer, sprites, party, particles, kLogicalW, kLogicalH);
    SDL_RenderPresent(renderer);
    saveScreenshot(renderer, captureDir + "/02_circus_tent.bmp");

    // 3. Acte II: Hallway with bedroom doors, switches & roaming Gloinks
    world.loadZone(ZoneId::Hallway, 464.0f, 320.0f, party, audio);
    for (int i = 0; i < 40; ++i) world.update(0.016f, emptyKeys, party, particles, audio, dummyEnc);
    world.render(renderer, sprites, party, particles, kLogicalW, kLogicalH);
    SDL_RenderPresent(renderer);
    saveScreenshot(renderer, captureDir + "/03_hallway.bmp");

    // 4. Acte III: Gloink Lair with Gloink Queen & patrolling Gloinks
    world.loadZone(ZoneId::GloinkLair, 430.0f, 310.0f, party, audio);
    for (int i = 0; i < 40; ++i) world.update(0.016f, emptyKeys, party, particles, audio, dummyEnc);
    world.render(renderer, sprites, party, particles, kLogicalW, kLogicalH);
    SDL_RenderPresent(renderer);
    saveScreenshot(renderer, captureDir + "/04_gloink_lair.bmp");

    // 5. Acte IV: Deltarune Trio Battle vs Kaufmo Abstract (dodge phase)
    battle.start(BossId::KaufmoAbstract, party, audio);
    battle.forceDodgePreview();
    for (int i = 0; i < 20; ++i) {
      battle.update(0.016f, emptyKeys, party, audio, particles);
      particles.update(0.016f);
    }
    battle.render(renderer, sprites, party, particles, kLogicalW, kLogicalH);
    SDL_RenderPresent(renderer);
    saveScreenshot(renderer, captureDir + "/05_trio_battle_kaufmo.bmp");

    // 6. Boss Secret: Deltarune Trio Battle vs Caine (Hero Action Menu)
    battle.start(BossId::Caine, party, audio);
    battle.render(renderer, sprites, party, particles, kLogicalW, kLogicalH);
    SDL_RenderPresent(renderer);
    saveScreenshot(renderer, captureDir + "/06_trio_battle_caine.bmp");

    // 7. Chapitre 2: Candy Kingdom Canyon with Syrup River & Bridges
    world.loadZone(ZoneId::CandyKingdom, 480.0f, 240.0f, party, audio);
    for (int i = 0; i < 40; ++i) world.update(0.016f, emptyKeys, party, particles, audio, dummyEnc);
    world.render(renderer, sprites, party, particles, kLogicalW, kLogicalH);
    SDL_RenderPresent(renderer);
    saveScreenshot(renderer, captureDir + "/07_candy_kingdom.bmp");

    // 8. Chapitre 2: Deltarune Trio Battle vs Gummigoo
    battle.start(BossId::Gummigoo, party, audio);
    battle.forceDodgePreview();
    for (int i = 0; i < 18; ++i) {
      battle.update(0.016f, emptyKeys, party, audio, particles);
      particles.update(0.016f);
    }
    battle.render(renderer, sprites, party, particles, kLogicalW, kLogicalH);
    SDL_RenderPresent(renderer);
    saveScreenshot(renderer, captureDir + "/08_trio_battle_gummigoo.bmp");

    // 9. Chapitre 3: Mildenhall Manor with Lucid Kinger & Ghost Baron
    world.loadZone(ZoneId::MildenhallManor, 464.0f, 340.0f, party, audio);
    for (int i = 0; i < 40; ++i) world.update(0.016f, emptyKeys, party, particles, audio, dummyEnc);
    world.render(renderer, sprites, party, particles, kLogicalW, kLogicalH);
    SDL_RenderPresent(renderer);
    saveScreenshot(renderer, captureDir + "/09_mildenhall_manor.bmp");

    // 10. Chapitre 3: Deltarune Trio Battle vs Baron Mildenhall
    battle.start(BossId::GhostBaron, party, audio);
    battle.forceDodgePreview();
    for (int i = 0; i < 18; ++i) {
      battle.update(0.016f, emptyKeys, party, audio, particles);
      particles.update(0.016f);
    }
    battle.render(renderer, sprites, party, particles, kLogicalW, kLogicalH);
    SDL_RenderPresent(renderer);
    saveScreenshot(renderer, captureDir + "/10_trio_battle_baron.bmp");

    // 11. Chapitre 4: Spudsy's Fast-Food Diner with Solid Counters & Booths
    world.loadZone(ZoneId::SpudsysFastFood, 448.0f, 320.0f, party, audio);
    for (int i = 0; i < 40; ++i) world.update(0.016f, emptyKeys, party, particles, audio, dummyEnc);
    world.render(renderer, sprites, party, particles, kLogicalW, kLogicalH);
    SDL_RenderPresent(renderer);
    saveScreenshot(renderer, captureDir + "/11_spudsys_fastfood.bmp");

    // 12. Chapitre 4: Deltarune Trio Battle vs Manager Gangle
    battle.start(BossId::ManagerGangle, party, audio);
    battle.forceDodgePreview();
    for (int i = 0; i < 18; ++i) {
      battle.update(0.016f, emptyKeys, party, audio, particles);
      particles.update(0.016f);
    }
    battle.render(renderer, sprites, party, particles, kLogicalW, kLogicalH);
    SDL_RenderPresent(renderer);
    saveScreenshot(renderer, captureDir + "/12_trio_battle_manager_gangle.bmp");

    // 13. Pause / Quest Log Modal
    world.loadZone(ZoneId::CircusTent, 464.0f, 384.0f, party, audio);
    for (int i = 0; i < 35; ++i) world.update(0.016f, emptyKeys, party, particles, audio, dummyEnc);
    world.setPauseMenuOpen(true);
    world.render(renderer, sprites, party, particles, kLogicalW, kLogicalH);
    SDL_RenderPresent(renderer);
    saveScreenshot(renderer, captureDir + "/13_pause_quests.bmp");

    sprites.shutdown();
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
  }

  ScreenMode mode = ScreenMode::Title;
  float sceneTime = 0.0f;
  bool running = true;
  Uint64 lastCounter = SDL_GetPerformanceCounter();
  double freq = static_cast<double>(SDL_GetPerformanceFrequency());

  while (running) {
    Uint64 now = SDL_GetPerformanceCounter();
    float dt = static_cast<float>(std::min(0.05, (now - lastCounter) / freq));
    lastCounter = now;
    sceneTime += dt;

    SDL_Event ev;
    while (SDL_PollEvent(&ev)) {
      if (ev.type == SDL_QUIT) {
        running = false;
      } else if (ev.type == SDL_KEYDOWN && !ev.key.repeat) {
        SDL_Scancode sc = ev.key.keysym.scancode;
        if (sc == SDL_SCANCODE_M) {
          audio.toggleMute();
        } else if (mode == ScreenMode::Title) {
          if (sc == SDL_SCANCODE_RETURN || sc == SDL_SCANCODE_SPACE ||
              sc == SDL_SCANCODE_Z) {
            audio.playConfirm();
            mode = party.flags.introSeen ? ScreenMode::Overworld
                                         : ScreenMode::IntroCutscene;
            if (mode == ScreenMode::Overworld) audio.setTrack(MusicTrack::Overworld);
          }
        } else if (mode == ScreenMode::IntroCutscene) {
          if (sc == SDL_SCANCODE_RETURN || sc == SDL_SCANCODE_SPACE ||
              sc == SDL_SCANCODE_Z) {
            party.flags.introSeen = true;
            mode = ScreenMode::Overworld;
            audio.playConfirm();
            audio.setTrack(MusicTrack::Overworld);
          }
        } else if (mode == ScreenMode::EndingCutscene) {
          if (sc == SDL_SCANCODE_RETURN || sc == SDL_SCANCODE_SPACE ||
              sc == SDL_SCANCODE_Z) {
            mode = ScreenMode::Overworld;
            world.loadZone(ZoneId::CircusTent, 464.0f, 384.0f, party, audio);
            audio.playConfirm();
          }
        } else if (mode == ScreenMode::Overworld) {
          BossId startBoss = BossId::None;
          bool saveNow = false;
          world.handleKeyDown(sc, party, audio, startBoss, saveNow);
          if (saveNow) party.saveJson(kSavePath);
          if (startBoss != BossId::None) {
            mode = ScreenMode::Battle;
            battle.start(startBoss, party, audio);
          }
        } else if (mode == ScreenMode::Battle) {
          battle.handleKeyDown(sc, party, audio, particles);
        }
      }
    }

    const Uint8* keys = SDL_GetKeyboardState(nullptr);
    particles.update(dt);

    if (mode == ScreenMode::Title) {
      renderTitleScreen(renderer, sprites, sceneTime);
    } else if (mode == ScreenMode::IntroCutscene) {
      renderCutscene(renderer, sprites, false, sceneTime);
    } else if (mode == ScreenMode::EndingCutscene) {
      renderCutscene(renderer, sprites, true, sceneTime);
    } else if (mode == ScreenMode::Overworld) {
      BossId enc = BossId::None;
      world.update(dt, keys, party, particles, audio, enc);
      if (enc != BossId::None) {
        mode = ScreenMode::Battle;
        battle.start(enc, party, audio);
      } else {
        world.render(renderer, sprites, party, particles, kLogicalW, kLogicalH);
      }
    } else if (mode == ScreenMode::Battle) {
      battle.update(dt, keys, party, audio, particles);
      battle.render(renderer, sprites, party, particles, kLogicalW, kLogicalH);
      if (battle.isFinished()) {
        bool wasMob = (battle.bossId() == BossId::GloinkMob);
        if (battle.wasVictory()) {
          if (battle.bossId() == BossId::GloinkQueen) {
            party.flags.gloinkDefeated = true;
            party.flags.gloinkSpared = battle.wasSpared();
          } else if (battle.bossId() == BossId::KaufmoAbstract) {
            party.flags.kaufmoDefeated = true;
            party.flags.kaufmoSpared = battle.wasSpared();
            party.saveJson(kSavePath);
            mode = ScreenMode::EndingCutscene;
            audio.setTrack(MusicTrack::Title);
            SDL_RenderPresent(renderer);
            continue;
          } else if (battle.bossId() == BossId::Caine) {
            party.flags.caineDefeated = true;
          } else if (battle.bossId() == BossId::Gummigoo) {
            party.flags.candyDefeated = true;
            party.flags.candySpared = battle.wasSpared();
          } else if (battle.bossId() == BossId::GhostBaron) {
            party.flags.manorDefeated = true;
            party.flags.manorSpared = battle.wasSpared();
          } else if (battle.bossId() == BossId::ManagerGangle) {
            party.flags.spudsysDefeated = true;
            party.flags.spudsysSpared = battle.wasSpared();
          }
        }
        party.healAll();
        party.saveJson(kSavePath);
        mode = ScreenMode::Overworld;
        if (wasMob) {
          world.clearActiveEnemyCooldown();
          audio.setTrack(MusicTrack::Overworld);
        } else {
          world.loadZone(world.currentZone(), world.playerX, world.playerY, party,
                         audio);
        }
      }
    }

    SDL_RenderPresent(renderer);
  }

  audio.shutdown();
  sprites.shutdown();
  SDL_DestroyRenderer(renderer);
  SDL_DestroyWindow(window);
  SDL_Quit();
  return 0;
}
