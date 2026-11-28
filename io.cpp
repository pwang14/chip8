#include "io.h"

SDL_AppResult SDLState::initUI() {
  if (!SDL_Init(SDL_INIT_VIDEO)) {
    SDL_Log("SDL_Init failed: %s", SDL_GetError());
    return SDL_APP_FAILURE;
  }

  if (!SDL_CreateWindowAndRenderer("chip8", k_d_width * k_d_scale,
                                   k_d_height * k_d_scale, 0, &window,
                                   &renderer)) {
    SDL_Log("SDL_CreateWindowAndRenderer failed: %s", SDL_GetError());
    return SDL_APP_FAILURE;
  }

  SDL_Log("renderer: %s", SDL_GetRendererName(renderer));
  SDL_Log("video driver: %s", SDL_GetCurrentVideoDriver());

  texture = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_RGBA8888,
                              SDL_TEXTUREACCESS_STREAMING,
                              k_d_width * k_d_scale, k_d_height * k_d_scale);

  return SDL_APP_CONTINUE;
}

SDL_AppResult SDLState::updateDisplay(const void* pixels) {
  if (!SDL_UpdateTexture(texture, nullptr, pixels,
                         k_d_width * k_d_scale * sizeof(uint32_t))) {
    SDL_Log("SDL_UpdateTexture failed: %s", SDL_GetError());
    return SDL_APP_FAILURE;
  }

  SDL_RenderClear(renderer);
  SDL_RenderTexture(renderer, texture, nullptr, nullptr);
  SDL_RenderPresent(renderer);

  return SDL_APP_CONTINUE;
}