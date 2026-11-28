#ifndef ENGINE_H
#define ENGINE_H

#include "io.h"
#include "timers.h"

#include <cstdint>
#include <array>
#include <random>
#include <vector>

enum class Chip : uint8_t {
  UNKNOWN,
  COSMAC_VIP,
  CHIP_48,
  SUPER_CHIP,
};


struct State {
  uint16_t pc;
  uint16_t i;

  std::vector<uint16_t> stack;
  std::array<uint8_t, 16> registers;
  std::array<uint8_t, 4096> mem;

  std::array<uint32_t, k_d_width * k_d_scale * k_d_height * k_d_scale> display;
  SDLState sdl;

  Timers timers;

  State() : chip{Chip::UNKNOWN}, rand_eng{rand_dev()} {}

  void read(const std::string& prog_path);

  void setChip(const std::string& chip_arg);

  Chip getChip() const;

  void fetchDecodeExecute();

  ~State() = default;

 private:
  uint16_t fetch();

  uint16_t getRand();

  inline int translateCoords(int x, int y) {
    return y * k_d_width * k_d_scale * k_d_scale + x * k_d_scale;
  }

  void setDisplay(int x, int y, uint32_t value);

  uint32_t getDisplay(int x, int y);

  Chip chip;

  std::random_device rand_dev;
  std::default_random_engine rand_eng;
  std::uniform_int_distribution<uint16_t> uniform_dist{0x0, 0xFFFF};
};

struct Inst {
  uint8_t first;
  uint8_t second;

  operator uint16_t() const {
    return (static_cast<uint16_t>(first) << 8) + static_cast<uint16_t>(second);
  }
};

#endif // ENGINE_H