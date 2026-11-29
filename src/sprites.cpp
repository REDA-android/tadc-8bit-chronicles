#include "sprites.hpp"
#include <SDL2/SDL_image.h>
#include <cmath>
#include <cstdlib>
#include <vector>

namespace {

struct SpriteDef {
  SpriteId id;
  std::unordered_map<char, SDL_Color> palette;
  std::vector<std::string> rows;
};

SDL_Texture* bakeSprite(SDL_Renderer* r, const SpriteDef& def, int& outW,
                        int& outH) {
  outH = static_cast<int>(def.rows.size());
  outW = outH > 0 ? static_cast<int>(def.rows[0].size()) : 0;
  SDL_Surface* surf = SDL_CreateRGBSurfaceWithFormat(
      0, outW, outH, 32, SDL_PIXELFORMAT_RGBA32);
  if (!surf) return nullptr;

  SDL_LockSurface(surf);
  auto* pixels = static_cast<Uint32*>(surf->pixels);
  for (int y = 0; y < outH; ++y) {
    for (int x = 0; x < outW; ++x) {
      char ch = def.rows[y][x];
      auto it = def.palette.find(ch);
      if (it == def.palette.end() || it->second.a == 0) {
        pixels[y * outW + x] = SDL_MapRGBA(surf->format, 0, 0, 0, 0);
      } else {
        SDL_Color c = it->second;
        pixels[y * outW + x] = SDL_MapRGBA(surf->format, c.r, c.g, c.b, c.a);
      }
    }
  }
  SDL_UnlockSurface(surf);

  SDL_SetHint(SDL_HINT_RENDER_SCALE_QUALITY, "0");
  SDL_Texture* tex = SDL_CreateTextureFromSurface(r, surf);
  SDL_FreeSurface(surf);
  if (tex) SDL_SetTextureBlendMode(tex, SDL_BLENDMODE_BLEND);
  return tex;
}

}  // namespace

SpriteBank::~SpriteBank() { shutdown(); }

void SpriteBank::init(SDL_Renderer* renderer) {
  const SDL_Color K = {18, 12, 28, 255};
  const SDL_Color W = {255, 248, 240, 255};
  const SDL_Color Y = {255, 209, 102, 255};

  std::vector<SpriteDef> defs = {
      {SpriteId::Pomni,
       {{'k', K},
        {'r', {230, 57, 70, 255}},
        {'b', {42, 111, 219, 255}},
        {'y', Y},
        {'w', W},
        {'h', {74, 44, 42, 255}},
        {'c', {255, 143, 163, 255}}},
       {"..yy........yy..",
        ".krrk..kk..kbbk.",
        ".krrkkrbbkkbbk..",
        "..kkrbbbbbbkk...",
        "...khhwwwwhhk...",
        "..khhwkwwkwhhk..",
        "..khwcrwwrcwhk..",
        "...kwwkwwkwwk...",
        "....krrrrbbk....",
        "...krrryybbbk...",
        "..kwwkrbbkwwk...",
        "..kwwkrrrrwwk...",
        "....kbbkkrrk....",
        "....kbbkkrrk....",
        "...krrk..kbbk...",
        "...kkkk..kkkk..."}},
      {SpriteId::Jax,
       {{'k', K},
        {'p', {157, 107, 206, 255}},
        {'l', {197, 163, 235, 255}},
        {'o', {232, 93, 117, 255}},
        {'y', Y},
        {'w', W}},
       {"...kk......kk...",
        "..kpk......kpk..",
        "..kplk....klpk..",
        "..kplk....klpk..",
        "...kppkkkkppk...",
        "...kppppppppk...",
        "..kppyyppyyppk..",
        "..kppkyppykppk..",
        "...kpyyyyyypk...",
        "....kkppppkk....",
        "...kooykkyook...",
        "..kppkoooookppk.",
        "..kwwkoooookwwk.",
        "....kppkkppk....",
        "....kppkkppk....",
        "...kkkk..kkkk..."}},
      {SpriteId::Ragatha,
       {{'k', K},
        {'r', {214, 69, 65, 255}},
        {'s', {242, 211, 177, 255}},
        {'d', {91, 155, 213, 255}},
        {'b', {43, 84, 126, 255}},
        {'w', W},
        {'p', {244, 162, 97, 255}}},
       {"....kkkkkkkk....",
        "..kkrrrrrrrrkk..",
        ".krrrrrbbbrrrrk.",
        ".krrksssssskrrk.",
        ".krrkswssksrrrk.",
        ".krrkssssssrrrk.",
        "..krrkskkskrrk..",
        "...kksssssskk...",
        "....kddddddk....",
        "...kddpdddddk...",
        "..ksskddddkssk..",
        "..kssddddddssk..",
        "...kddddddddk...",
        "...kbbbbbbbbk...",
        "....kssk.kssk...",
        "....kkkk.kkkk..."}},
      {SpriteId::Kinger,
       {{'k', K},
        {'i', {244, 235, 208, 255}},
        {'s', {213, 199, 163, 255}},
        {'w', W},
        {'p', {106, 62, 143, 255}},
        {'f', {233, 216, 166, 255}}},
       {"......kkkk......",
        "......kiik......",
        "....kkiiiiik....",
        "......kiik......",
        ".....kiiiik.....",
        "....kiwwwwik....",
        "....kiwkwkik....",
        "....kiiiiisk....",
        ".....kiissk.....",
        "...kkffffffkk...",
        "..kppppppppppk..",
        "..kppppppppppk..",
        "..kppppppppppk..",
        "..kppppppppppk..",
        "..kppppppppppk..",
        "..kkkkkkkkkkkk.."}},
      {SpriteId::Gangle,
       {{'k', K},
        {'w', W},
        {'r', {230, 57, 70, 255}},
        {'b', {100, 181, 246, 255}}},
       {".....kkkkkk.....",
        "....kwwwwwwk....",
        "...kwwkwwkwwk...",
        "...kwwbwwbwwk...",
        "...kwwwkkwwwk...",
        "....kwwwwwwk....",
        ".....krrrrk.....",
        "....krk..krk....",
        "...krk.kk.krk...",
        "....kkrkkrkk....",
        ".....krrrrk.....",
        "....krk..krk....",
        "...krk....krk...",
        "....kk....kk....",
        "................",
        "................"}},
      {SpriteId::Zooble,
       {{'k', K},
        {'p', {240, 128, 170, 255}},
        {'t', {46, 196, 182, 255}},
        {'y', Y},
        {'o', {255, 159, 28, 255}},
        {'w', W}},
       {"...kk......kk...",
        "..kttk....kppk..",
        "...kppkkkkppk...",
        "..kppwkpkwkppk..",
        "..kppppppppppk..",
        "...kkppppppkk...",
        ".....kyyyyk.....",
        "...kkyyttyykk...",
        "..kookyttykook..",
        "...kk.kttk.kk...",
        ".....kppook.....",
        "....kpp..ook....",
        "....ktt..yyk....",
        "....kkk..kkk....",
        "................",
        "................"}},
      {SpriteId::Bubble,
       {{'k', K},
        {'c', {180, 238, 255, 255}},
        {'w', W},
        {'b', {110, 195, 235, 255}}},
       {".....kkkkkk.....",
        "...kkccwwcckk...",
        "..kccwwccccbck..",
        ".kccwcccccccbck.",
        ".kcckcccccckcck.",
        ".kcckcccccckcck.",
        ".kcccccccccbcck.",
        ".kcckwwwwwkcbck.",
        "..kcckwwwkcbck..",
        "...kkbbbbbbkk...",
        ".....kkkkkk.....",
        "................",
        "................",
        "................",
        "................",
        "................"}},
      {SpriteId::Caine,
       {{'k', K},
        {'h', {30, 27, 46, 255}},
        {'r', {217, 4, 41, 255}},
        {'w', W},
        {'g', {255, 93, 143, 255}},
        {'b', {58, 134, 255, 255}},
        {'e', {46, 196, 182, 255}},
        {'y', Y}},
       {"....kkkkkkkk....",
        "....khhhhhhk....",
        "....krrrrrrk....",
        "..kkkkkkkkkkkk..",
        "...kggggggggk...",
        "..kggwkwkwkggk..",
        "..kgwwbwwweggk..",
        "..kgwwwwwwwwgk..",
        "...kggggggggk...",
        "....kwwkkwwk....",
        "...krrryyrrrk...",
        "..krrkrrrrkrrk..",
        "..kwwkrrrrkwwk..",
        "....khhkkhhk....",
        "....khhkkhhk....",
        "...kkkk..kkkk..."}},
      {SpriteId::GloinkQueen,
       {{'k', K},
        {'g', {198, 92, 165, 255}},
        {'l', {242, 148, 206, 255}},
        {'d', {132, 48, 114, 255}},
        {'y', Y},
        {'w', W},
        {'c', {58, 134, 255, 255}}},
       {"....ky.ky.yk....",
        "....kyyyyyyk....",
        "...kkggggggkk...",
        "..kggllllllggk..",
        ".kggllwwwwllggk.",
        ".kgglwkwwkwlggk.",
        ".kggllwwwwllggk.",
        ".kggglkwwklgggk.",
        "kggggggggggggggk",
        "kggddggggggddggk",
        "kggdgggccgggdggk",
        "kggggggggggggggk",
        ".kddggggggggddk.",
        "..kddddddddddk..",
        "...kkkkkkkkkk...",
        "................"}},
      {SpriteId::KaufmoAbstract,
       {{'k', {8, 4, 14, 255}},
        {'v', {44, 14, 68, 255}},
        {'c', {0, 245, 212, 255}},
        {'m', {255, 42, 133, 255}},
        {'y', {255, 234, 0, 255}},
        {'w', W}},
       {"..kk...kk...kk..",
        ".kvk..kvvk..kvk.",
        "..kvwkkvvkkwvk..",
        ".kvkkckvvkmkkvk.",
        "kvvvkkvvvvkkvvvk",
        "kvkykvvvvvkykvvk",
        "kvvvvkcmcvkvvvvk",
        ".kvvvvkkkkvvvvk.",
        "kvkckvvvvvvkckvk",
        "kvvvvkmvvymvvvvk",
        "kvvkykvvvvkvkvvk",
        ".kvvvvkvvvkvvvk.",
        "..kvvkkvvkkvvk..",
        ".kvk..kvvk..kvk.",
        ".kk...kvvk...kk.",
        "......kkkk......"}},
      {SpriteId::Gummigoo,
       {{'k', K},
        {'h', {156, 98, 52, 255}},
        {'b', {92, 54, 28, 255}},
        {'g', {72, 202, 114, 255}},
        {'y', {255, 224, 92, 255}},
        {'r', {230, 57, 70, 255}},
        {'w', W}},
       {"....kkkkkkkk....",
        "...khhhhhhhhk...",
        "..kbbbbbbbbbbk..",
        ".kkkkkkkkkkkkkk.",
        "...kggggggggk...",
        "..kggwkwkggggk..",
        "..kggggggggggk..",
        "...kgyyyyyygk...",
        "....krrrrrrk....",
        "...kggryyrggk...",
        "..kggkgyygkggk..",
        "..kggkgyygkggk..",
        "....kggkkggk....",
        "....kyykkggk....",
        "...kggk..kggk...",
        "...kkkk..kkkk..."}},
      {SpriteId::Loolilalu,
       {{'k', K},
        {'y', Y},
        {'p', {255, 148, 194, 255}},
        {'c', {255, 232, 214, 255}},
        {'m', {142, 236, 245, 255}},
        {'w', W}},
       {".....kykkyk.....",
        "....kyyyyyyk....",
        "...kkppppppkk...",
        "..kppccccccppk..",
        "..kpcwckcwcppk..",
        "..kppccccccppk..",
        "...kppckkcppk...",
        "....kkcccckk....",
        "...kppmmmmppk...",
        "..kccppppppcck..",
        "..kccpmmmmpcck..",
        "..kppppppppppk..",
        ".kppmmmmmmmmppk.",
        ".kppppppppppppk.",
        "..kkkkkkkkkkkk..",
        "................"}},
      {SpriteId::GhostBaron,
       {{'k', K},
        {'c', {120, 238, 255, 255}},
        {'b', {64, 152, 214, 255}},
        {'d', {32, 76, 132, 255}},
        {'y', Y},
        {'w', W}},
       {"....kkkkkkkk....",
        "...kddddddddk...",
        "..kddbbbbbbddk..",
        "..kdbccccccbdk..",
        ".kdbccwccwccbdk.",
        ".kdbcckcckccbdk.",
        ".kdbcccyycccbdk.",
        "..kdbccccccbdk..",
        "...kdckkkckdk...",
        "..kddbbbbbbddk..",
        ".kdbbccyyccbdk..",
        ".kdbbbbbbbbbdk..",
        "..kddddddddddk..",
        "..kddkdddkdddk..",
        "...kk..kk..kk...",
        "................"}},
      {SpriteId::SaveStar,
       {{'k', K}, {'y', {255, 232, 76, 255}}, {'w', W}},
       {".....k.....",
        "....kyk....",
        "....kyk....",
        "..kkwywkk..",
        ".kyywwwyyk.",
        "..kkwywkk..",
        "....kyk....",
        "....kyk....",
        ".....k....."}},
      {SpriteId::Heart,
       {{'r', {255, 36, 78, 255}}, {'h', {255, 160, 180, 255}}},
       {".rr...rr.",
        "rhrr.rrrr",
        "rhhrrrrrr",
        "rrrrrrrrr",
        ".rrrrrrr.",
        "..rrrrr..",
        "...rrr...",
        "....r....",
        "........."}},
  };

  for (const auto& def : defs) {
    Entry e;
    e.tex = bakeSprite(renderer, def, e.w, e.h);
    textures_[static_cast<int>(def.id)] = e;
  }

  IMG_Init(IMG_INIT_PNG);

  // Load ALL 20 unified Deltarune/Gatekid3 pixel-art PNG sprites (100% consistent pixel density!)
  auto loadPixelSprite = [&](SpriteId id, const char* path) {
    SDL_SetHint(SDL_HINT_RENDER_SCALE_QUALITY, "0");
    SDL_Texture* t = IMG_LoadTexture(renderer, path);
    if (!t) return;
    SDL_SetTextureBlendMode(t, SDL_BLENDMODE_BLEND);
    int tw = 0, th = 0;
    SDL_QueryTexture(t, nullptr, nullptr, &tw, &th);
    auto it = textures_.find(static_cast<int>(id));
    if (it != textures_.end() && it->second.tex) {
      SDL_DestroyTexture(it->second.tex);
    }
    textures_[static_cast<int>(id)] = {t, tw, th, true};
  };

  loadPixelSprite(SpriteId::Pomni, "assets/sprites/pomni.png");
  loadPixelSprite(SpriteId::Jax, "assets/sprites/jax.png");
  loadPixelSprite(SpriteId::Ragatha, "assets/sprites/ragatha.png");
  loadPixelSprite(SpriteId::Kinger, "assets/sprites/kinger.png");
  loadPixelSprite(SpriteId::KingerLucid, "assets/sprites/kinger_lucid.png");
  loadPixelSprite(SpriteId::Gangle, "assets/sprites/gangle.png");
  loadPixelSprite(SpriteId::ManagerGangle, "assets/sprites/manager_gangle.png");
  loadPixelSprite(SpriteId::Zooble, "assets/sprites/zooble.png");
  loadPixelSprite(SpriteId::Caine, "assets/sprites/caine.png");
  loadPixelSprite(SpriteId::Bubble, "assets/sprites/bubble.png");
  loadPixelSprite(SpriteId::GloinkQueen, "assets/sprites/gloink_queen.png");
  loadPixelSprite(SpriteId::GloinkEnemy, "assets/sprites/gloink_enemy.png");
  loadPixelSprite(SpriteId::KaufmoAbstract, "assets/sprites/kaufmo_abstract.png");
  loadPixelSprite(SpriteId::Gummigoo, "assets/sprites/gummigoo.png");
  loadPixelSprite(SpriteId::Loolilalu, "assets/sprites/loolilalu.png");
  loadPixelSprite(SpriteId::GhostBaron, "assets/sprites/ghost_baron.png");
  loadPixelSprite(SpriteId::DisappearingGuy, "assets/sprites/disappearing_guy.png");
  loadPixelSprite(SpriteId::ChestClosed, "assets/sprites/chest_closed.png");
  loadPixelSprite(SpriteId::ChestOpen, "assets/sprites/chest_open.png");
  loadPixelSprite(SpriteId::SaveStar, "assets/sprites/save_star.png");

  // Load unified 32x32 pixel-art tileset
  SDL_SetHint(SDL_HINT_RENDER_SCALE_QUALITY, "0");
  tileset_ = IMG_LoadTexture(renderer, "assets/tiles/tileset.png");
  if (tileset_) SDL_SetTextureBlendMode(tileset_, SDL_BLENDMODE_BLEND);

  auto loadBg = [&](BackdropId id, const char* path) {
    SDL_SetHint(SDL_HINT_RENDER_SCALE_QUALITY, "1");
    SDL_Texture* t = IMG_LoadTexture(renderer, path);
    if (t) {
      SDL_SetTextureBlendMode(t, SDL_BLENDMODE_BLEND);
      backdrops_[static_cast<int>(id)] = t;
    }
    SDL_SetHint(SDL_HINT_RENDER_SCALE_QUALITY, "0");
  };
  loadBg(BackdropId::TitleCircus, "assets/art/title_circus.png");
  loadBg(BackdropId::CircusTent, "assets/art/circus_tent.png");
  loadBg(BackdropId::HallwayMap, "assets/art/hallway_map.png");
  loadBg(BackdropId::GloinkLair, "assets/art/gloink_lair.png");
  loadBg(BackdropId::CandyCanyon, "assets/art/candy_canyon.png");
  loadBg(BackdropId::MildenhallManor, "assets/art/mildenhall_manor.png");
  loadBg(BackdropId::AbstractRift, "assets/art/abstract_rift.png");
  loadBg(BackdropId::SpudsysFastFood, "assets/art/spudsys_diner.png");
}

void SpriteBank::shutdown() {
  for (auto& [_, e] : textures_) {
    if (e.tex) SDL_DestroyTexture(e.tex);
  }
  textures_.clear();
  for (auto& [_, tex] : backdrops_) {
    if (tex) SDL_DestroyTexture(tex);
  }
  backdrops_.clear();
  if (tileset_) {
    SDL_DestroyTexture(tileset_);
    tileset_ = nullptr;
  }
}

void SpriteBank::drawTile(SDL_Renderer* r, int tileId, int x, int y) const {
  if (!tileset_ || tileId < 0) return;
  SDL_Rect src{(tileId % 16) * 32, (tileId / 16) * 32, 32, 32};
  SDL_Rect dst{x, y, 32, 32};
  SDL_RenderCopy(r, tileset_, &src, &dst);
}

void SpriteBank::drawBackdrop(SDL_Renderer* r, BackdropId id, int viewW,
                              int viewH, Uint8 alpha) const {
  drawBackdropRect(r, id, SDL_Rect{0, 0, viewW, viewH}, alpha);
}

void SpriteBank::drawBackdropRect(SDL_Renderer* r, BackdropId id, SDL_Rect dst,
                                  Uint8 alpha) const {
  auto it = backdrops_.find(static_cast<int>(id));
  if (it == backdrops_.end() || !it->second) return;
  SDL_SetTextureAlphaMod(it->second, alpha);
  SDL_RenderCopy(r, it->second, nullptr, &dst);
}

void SpriteBank::draw(SDL_Renderer* r, SpriteId id, int x, int y, int scale,
                      bool flipX, bool shadow, float bobOffset) const {
  auto it = textures_.find(static_cast<int>(id));
  if (it == textures_.end() || !it->second.tex) return;
  const Entry& e = it->second;

  int w, h, drawX, drawY;
  if (e.isUnifiedPng) {
    // scale==2 -> exact 1:1 native pixel density matching the 32x32 tileset!
    float mult = scale * 0.5f;
    w = std::max(8, static_cast<int>(e.w * mult));
    h = std::max(8, static_cast<int>(e.h * mult));
    int cell = 16 * scale;
    drawX = x + (cell - w) / 2;
    drawY = y + cell - h;
  } else {
    w = e.w * scale;
    h = e.h * scale;
    drawX = x;
    drawY = y;
  }

  if (shadow) {
    SDL_SetRenderDrawBlendMode(r, SDL_BLENDMODE_BLEND);
    SDL_SetRenderDrawColor(r, 10, 6, 20, 130);
    int shW = std::max(10, static_cast<int>(w * 0.72f));
    int shH = std::max(4, scale * 3);
    SDL_Rect sh{drawX + (w - shW) / 2, drawY + h - shH / 2, shW, shH};
    SDL_RenderFillRect(r, &sh);
  }

  SDL_Rect dst{drawX, static_cast<int>(drawY + bobOffset), w, h};
  SDL_RenderCopyEx(r, e.tex, nullptr, &dst, 0.0, nullptr,
                   flipX ? SDL_FLIP_HORIZONTAL : SDL_FLIP_NONE);
}

void SpriteBank::drawGlitched(SDL_Renderer* r, SpriteId id, int x, int y,
                              int scale, float time, float intensity) const {
  auto it = textures_.find(static_cast<int>(id));
  if (it == textures_.end() || !it->second.tex) return;
  const Entry& e = it->second;

  int w, h, drawX, drawY;
  if (e.isUnifiedPng) {
    float mult = scale * 0.5f;
    w = std::max(8, static_cast<int>(e.w * mult));
    h = std::max(8, static_cast<int>(e.h * mult));
    int cell = 16 * scale;
    drawX = x + (cell - w) / 2;
    drawY = y + cell - h;
  } else {
    w = e.w * scale;
    h = e.h * scale;
    drawX = x;
    drawY = y;
  }

  int jitter = static_cast<int>(std::sin(time * 27.0f) * 3.0f * intensity);
  SDL_SetTextureColorMod(e.tex, 0, 245, 212);
  SDL_SetTextureAlphaMod(e.tex, 150);
  SDL_Rect leftDst{drawX - 3 - jitter, drawY, w, h};
  SDL_RenderCopy(r, e.tex, nullptr, &leftDst);

  SDL_SetTextureColorMod(e.tex, 255, 42, 133);
  SDL_Rect rightDst{drawX + 3 + jitter, drawY, w, h};
  SDL_RenderCopy(r, e.tex, nullptr, &rightDst);

  SDL_SetTextureColorMod(e.tex, 255, 255, 255);
  SDL_SetTextureAlphaMod(e.tex, 255);
  SDL_Rect mainDst{drawX, drawY, w, h};
  SDL_RenderCopy(r, e.tex, nullptr, &mainDst);
}
