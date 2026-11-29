#pragma once
#include <SDL2/SDL.h>
#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <string>
#include <vector>

struct Particle {
  float x, y;
  float vx, vy;
  float life, maxLife;
  float size;
  SDL_Color color;
  bool gravity = false;
};

struct FloatingText {
  float x, y;
  float vy;
  float life, maxLife;
  std::string text;
  SDL_Color color;
};

class ParticleSystem {
 public:
  std::vector<Particle> particles;
  std::vector<FloatingText> texts;

  void spawnBurst(float x, float y, int count, SDL_Color color, float speed = 90.0f,
                  bool gravity = false, float size = 3.0f) {
    for (int i = 0; i < count; ++i) {
      float angle = (static_cast<float>(std::rand()) / RAND_MAX) * 6.283185f;
      float spd = (0.3f + 0.7f * (static_cast<float>(std::rand()) / RAND_MAX)) * speed;
      Particle p;
      p.x = x;
      p.y = y;
      p.vx = std::cos(angle) * spd;
      p.vy = std::sin(angle) * spd - (gravity ? 40.0f : 0.0f);
      p.maxLife = 0.35f + 0.45f * (static_cast<float>(std::rand()) / RAND_MAX);
      p.life = p.maxLife;
      p.size = size;
      p.color = color;
      p.gravity = gravity;
      particles.push_back(p);
    }
  }

  void spawnAmbientMote(float x, float y) {
    Particle p;
    p.x = x;
    p.y = y;
    p.vx = -6.0f + 12.0f * (static_cast<float>(std::rand()) / RAND_MAX);
    p.vy = -12.0f - 10.0f * (static_cast<float>(std::rand()) / RAND_MAX);
    p.maxLife = 2.0f + 1.5f * (static_cast<float>(std::rand()) / RAND_MAX);
    p.life = p.maxLife;
    p.size = 2.0f;
    p.color = {255, 224, 130, 180};
    p.gravity = false;
    particles.push_back(p);
  }

  void spawnText(float x, float y, const std::string& text, SDL_Color color) {
    texts.push_back({x, y, -32.0f, 1.1f, 1.1f, text, color});
  }

  void update(float dt) {
    for (auto& p : particles) {
      p.x += p.vx * dt;
      p.y += p.vy * dt;
      if (p.gravity) p.vy += 180.0f * dt;
      p.life -= dt;
    }
    particles.erase(
        std::remove_if(particles.begin(), particles.end(),
                       [](const Particle& p) { return p.life <= 0.0f; }),
        particles.end());

    for (auto& t : texts) {
      t.y += t.vy * dt;
      t.vy *= 0.96f;
      t.life -= dt;
    }
    texts.erase(
        std::remove_if(texts.begin(), texts.end(),
                       [](const FloatingText& t) { return t.life <= 0.0f; }),
        texts.end());
  }

  void render(SDL_Renderer* r, float camX, float camY) const {
    SDL_SetRenderDrawBlendMode(r, SDL_BLENDMODE_BLEND);
    for (const auto& p : particles) {
      float alpha = std::max(0.0f, p.life / p.maxLife);
      SDL_SetRenderDrawColor(r, p.color.r, p.color.g, p.color.b,
                             static_cast<Uint8>(p.color.a * alpha));
      SDL_Rect rect{static_cast<int>(p.x - camX - p.size * 0.5f),
                    static_cast<int>(p.y - camY - p.size * 0.5f),
                    static_cast<int>(p.size), static_cast<int>(p.size)};
      SDL_RenderFillRect(r, &rect);
    }
  }
};
