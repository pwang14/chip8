#ifndef IO_H
#define IO_H

#include <SDL3/SDL.h>

#include <unordered_map>
#include <optional>

const std::unordered_map<SDL_Keycode, uint8_t> k_key_mapping = {
    {SDLK_1, 0x1}, {SDLK_2, 0x2}, {SDLK_3, 0x3}, {SDLK_4, 0xC},
    {SDLK_Q, 0x4}, {SDLK_W, 0x5}, {SDLK_E, 0x6}, {SDLK_R, 0xD},
    {SDLK_A, 0x7}, {SDLK_S, 0x8}, {SDLK_D, 0x9}, {SDLK_F, 0xE},
    {SDLK_Z, 0xA}, {SDLK_X, 0x0}, {SDLK_C, 0xB}, {SDLK_V, 0xF},
};

constexpr int k_d_width = 64;
constexpr int k_d_height = 32;
constexpr int k_d_scale = 10;

struct SDLState {
  std::optional<SDL_Keycode> key_press;

  SDL_AppResult initUI();

  SDL_AppResult updateDisplay(const void* pixels);

private:
  SDL_Window* window = nullptr;
  SDL_Renderer* renderer = nullptr;
  SDL_Texture* texture = nullptr;

};

#endif // IO_H