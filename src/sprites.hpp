#pragma once
#include <SDL2/SDL.h>
#include <string>
#include <unordered_map>

enum class SpriteId {
  Pomni,
  Jax,
  Ragatha,
  Kinger,
  KingerLucid,
  Gangle,
  ManagerGangle,
  Zooble,
  Bubble,
  Caine,
  GloinkQueen,
  GloinkEnemy,
  KaufmoAbstract,
  Gummigoo,
  Loolilalu,
  GhostBaron,
  DisappearingGuy,
  ChestClosed,
  ChestOpen,
  SaveStar,
  Heart
};

enum class BackdropId {
  TitleCircus,
  CircusTent,
  HallwayMap,
  GloinkLair,
  CandyCanyon,
  MildenhallManor,
  AbstractRift,
  SpudsysFastFood
};

class SpriteBank {
 public:
  SpriteBank() = default;
  ~SpriteBank();

  void init(SDL_Renderer* renderer);
  void shutdown();

  void draw(SDL_Renderer* r, SpriteId id, int x, int y, int scale,
            bool flipX = false, bool shadow = true, float bobOffset = 0.0f) const;

  void drawGlitched(SDL_Renderer* r, SpriteId id, int x, int y, int scale,
                    float time, float intensity = 1.0f) const;

  // Render crisp 32x32 tile from unified pixel-art tileset
  void drawTile(SDL_Renderer* r, int tileId, int x, int y) const;

  // Render high-res PNG backdrop loaded via SDL2_image (Title / Battle accents)
  void drawBackdrop(SDL_Renderer* r, BackdropId id, int viewW, int viewH,
                    Uint8 alpha = 255) const;
  void drawBackdropRect(SDL_Renderer* r, BackdropId id, SDL_Rect dst,
                        Uint8 alpha = 255) const;

 private:
  struct Entry {
    SDL_Texture* tex = nullptr;
    int w = 0;
    int h = 0;
    bool isUnifiedPng = false;
  };
  std::unordered_map<int, Entry> textures_;
  std::unordered_map<int, SDL_Texture*> backdrops_;
  SDL_Texture* tileset_ = nullptr;
};
