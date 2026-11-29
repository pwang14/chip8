#include <curses.h>
#include <fmt/format.h>
#include <gflags/gflags.h>

#include <atomic>
#include <cmath>
#include <iostream>
#include <optional>
#include <stdexcept>
#include <thread>

#include "engine.h"
#include "io.h"
#include "timers.h"

DEFINE_string(prog, "", "path to chip8 program");
DEFINE_string(chip, "chip_48", "behavior for shift");

constexpr int k_instruct_per_sec = 700;
constexpr int k_microsec_per_instruct = static_cast<int>(
    std::ceil(1000000.0f / static_cast<float>(k_instruct_per_sec)));

constexpr float k_microsec_per_timer_step = 1000000.0f / 60.0f;

static std::atomic<bool> s_running = true;

void updateTimers(Timers& timers) {
  auto start = std::chrono::steady_clock::now();
  int num_steps{0};
  while (s_running) {
    auto current_us = std::chrono::duration_cast<std::chrono::microseconds>(
        std::chrono::steady_clock::now() - start);
    while (num_steps < static_cast<int>(std::ceil(current_us.count() /
                                                  k_microsec_per_timer_step))) {
      --timers;
      ++num_steps;
    }
  }
}

int main(int argc, char* argv[]) {
  gflags::ParseCommandLineFlags(&argc, &argv, true);

  State state{};
  try {
    state.read(FLAGS_prog);
    state.setChip(FLAGS_chip);
  } catch (const std::runtime_error& e) {
    std::cerr << fmt::format("error: {}\n", e.what());
    return 1;
  }

  if (state.sdl.initUI() != SDL_APP_CONTINUE) {
    return 1;
  }

  int num_instructs{};
  auto start = std::chrono::steady_clock::now();

  SDL_Event event;

  std::thread t_timers(updateTimers, std::ref(state.timers));

  while (s_running) {
    while (SDL_PollEvent(&event)) {
      switch (event.type) {
        case SDL_EVENT_QUIT:
        case SDL_EVENT_WINDOW_CLOSE_REQUESTED:
          s_running = false;
          break;
        case SDL_EVENT_KEY_DOWN:
          state.sdl.key_press = event.key.key;
          break;
      }
    }

    if (!s_running) {
      break;
    }

    auto current = std::chrono::steady_clock::now() - start;
    while (std::chrono::microseconds(num_instructs * k_microsec_per_instruct) <
           current) {
      state.fetchDecodeExecute();
      ++num_instructs;
    }
  }

  t_timers.join();
  return 0;
}