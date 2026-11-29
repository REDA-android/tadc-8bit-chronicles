#pragma once
#include <SDL2/SDL.h>
#include <string>

namespace Font {
void drawText(SDL_Renderer* r, const std::string& text, int x, int y,
              int scale, SDL_Color color, bool shadow = true);
void drawTextCentered(SDL_Renderer* r, const std::string& text, int cx, int y,
                      int scale, SDL_Color color, bool shadow = true);
void drawWrappedText(SDL_Renderer* r, const std::string& text, int x, int y,
                     int maxWidth, int scale, int lineHeight, SDL_Color color);
int measureText(const std::string& text, int scale);
}  // namespace Font
