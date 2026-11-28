#include "engine.h"
#include "fonts.h"

#include <fmt/format.h>

#include <algorithm>
#include <iostream>
#include <filesystem>
#include <stdexcept>
#include <fstream>

void State::read(const std::string& prog_path) {
  std::cout << fmt::format("opening program: {}\n", prog_path);
  std::ifstream prog{prog_path, std::ios::binary};
  if (!prog) {
    throw std::runtime_error(fmt::format("cannot open file: {}", prog_path));
  }
  prog.read(reinterpret_cast<char*>(mem.data() + 0x200), 4096 - 0x200);

  std::copy(std::begin(k_fonts), std::end(k_fonts), std::begin(mem));

  pc = 0x200;
}

void State::setChip(const std::string& chip_arg) {
  if (chip_arg == "cosmac_vip") {
    chip = Chip::COSMAC_VIP;
  } else if (chip_arg == "chip_48") {
    chip = Chip::CHIP_48;
  } else if (chip_arg == "super_chip") {
    chip = Chip::SUPER_CHIP;
  } else {
    throw std::runtime_error(fmt::format("invalid chip_arg: {}", chip_arg));
  }
}

Chip State::getChip() const { return chip; }

uint16_t State::getRand() { return uniform_dist(rand_eng); }

void State::setDisplay(int x, int y, uint32_t value) {
  auto it = std::begin(display) + translateCoords(x, y);
  for (int dy = 0; dy < k_d_scale; ++dy) {
    std::fill_n(it, k_d_scale, value);
    it += k_d_width * k_d_scale;
  }
}

uint32_t State::getDisplay(int x, int y) { return display[translateCoords(x, y)]; }

uint16_t State::fetch() {
  Inst inst{mem[pc], mem[pc + 1]};
  pc += 2;
  return static_cast<uint16_t>(inst);
}

void State::fetchDecodeExecute() {
  auto inst = fetch();

  switch (inst >> 12) {
    case 0x0: {
      switch (inst & 0xFFF) {
        case 0xE0:
          display.fill(0);
          break;
        case 0xEE:
          pc = stack.back();
          stack.pop_back();
          break;
      }
      break;
    }
    case 0x1: {
      pc = inst & 0xFFF;
      break;
    }
    case 0x2: {
      stack.push_back(pc);
      pc = inst & 0xFFF;
      break;
    }
    case 0x3: {
      uint8_t vx = registers.at((inst & 0xF00) >> 8);
      uint8_t nn = inst & 0xFF;
      if (vx == nn) {
        pc += 2;
      }
      break;
    }
    case 0x4: {
      uint8_t vx = registers.at((inst & 0xF00) >> 8);
      uint8_t nn = inst & 0xFF;
      if (vx != nn) {
        pc += 2;
      }
      break;
    }
    case 0x5: {
      uint8_t vx = registers.at((inst & 0xF00) >> 8);
      uint8_t vy = registers.at((inst & 0xF0) >> 4);
      if (vx == vy) {
        pc += 2;
      }
      break;
    }
    case 0x6: {
      uint8_t& vx = registers.at((inst & 0xF00) >> 8);
      uint8_t nn = inst & 0xFF;
      vx = nn;
      break;
    }
    case 0x7: {
      uint8_t& vx = registers.at((inst & 0xF00) >> 8);
      uint8_t nn = inst & 0xFF;
      vx += nn;
      break;
    }
    case 0x8: {
      uint8_t& vx = registers.at((inst & 0xF00) >> 8);
      uint8_t vy = registers.at((inst & 0xF0) >> 4);
      switch (inst & 0xF) {
        case 0x0:
          vx = vy;
          break;
        case 0x1:
          vx |= vy;
          break;
        case 0x2:
          vx &= vy;
          break;
        case 0x3:
          vx ^= vy;
          break;
        case 0x4:
          vx += vy;
          break;
        case 0x5:
          registers.back() = vx >= vy ? 0x1 : 0x0;
          vx = vx - vy;
          break;
        case 0x6:
          vx = getChip() == Chip::COSMAC_VIP ? vy : vx;
          registers.back() = vx & 0x1;
          vx >>= 1;
          break;
        case 0x7:
          registers.back() = vy >= vx ? 0x1 : 0x0;
          vx = vy - vx;
          break;
        case 0xE:
          vx = getChip() == Chip::COSMAC_VIP ? vy : vx;
          registers.back() = vx & 0xA0;
          vx <<= 1;
          break;
      }
      break;
    }
    case 0x9: {
      uint8_t vx = registers.at((inst & 0xF00) >> 8);
      uint8_t vy = registers.at((inst & 0xF0) >> 4);
      if (vx != vy) {
        pc += 2;
      }
      break;
    }
    case 0xA: {
      i = inst & 0xFFF;
      break;
    }
    case 0xB: {
      auto addr = inst & 0xFFF;
      if (getChip() == Chip::COSMAC_VIP) {
        pc = addr + registers.front();
      } else {
        pc = addr + registers.at((inst & 0xF00) >> 8);
      }
      break;
    }
    case 0xC: {
      auto& vx = registers.at((inst & 0xF00) >> 8);
      vx = getRand() & (inst & 0xFF);
      break;
    }
    case 0xD: {
      uint8_t vx = registers.at((inst & 0xF00) >> 8) % (k_d_width);
      uint8_t vy = registers.at((inst & 0xF0) >> 4) % (k_d_height);

      uint8_t N = inst & 0xF;

      registers.back() = 0x0;

      auto y = vy;
      for (int di = 0; di < N; ++di) {
        if (y >= k_d_height) {
          break;
        }

        uint8_t data = mem[i + di];

        auto x = vx;
        for (int b = 0; b < 8; ++b) {
          if (x >= k_d_width) {
            break;
          }
          uint8_t sp = data & (1 << (7 - b));
          uint32_t p = getDisplay(x, y);

          if (sp && p) {
            setDisplay(x, y, 0);
            registers.back() = 0x1;
          } else if (sp && !p) {
            setDisplay(x, y, 0xFFFFFFFF);
          }
          ++x;
        }
        ++y;
      }
      break;
    }
    case 0xE: {
      if (sdl.key_press) {
        auto vx = registers.at((inst & 0xF00) >> 8);
        auto key = k_key_mapping.at(*sdl.key_press);
        switch (inst & 0xFF) {
          case 0x9E:
            pc += key == vx ? 2 : 0;
            break;
          case 0xA1:
            pc += key != vx ? 2 : 0;
            break;
        }
      }
    }
    case 0xF: {
      auto x = (inst & 0xF00) >> 8;
      auto& vx = registers.at(x);
      switch (inst & 0xFF) {
        case 0x07:
          vx = timers.getDelay();
        case 0x0A:
          if (!sdl.key_press) {
            pc -= 2;
          } else {
            vx = static_cast<uint8_t>(k_key_mapping.at(*sdl.key_press));
          }
        case 0x15:
          timers.setDelay(vx);
        case 0x18:
          timers.setSound(vx);
        case 0x1E:
          i += vx;
          if (i > 0x1000) {
            registers.back() = 0x1;
          }
        case 0x29:
          i = k_font_width * (vx & 0xF);
          break;
        case 0x33:
          mem.at(i) = vx / 100;
          mem.at(i + 1) = (vx % 100) / 10;
          mem.at(i + 2) = vx % 10;
          break;
        case 0x55:
          std::copy_n(registers.begin(), x, mem.begin() + i);
          if (getChip() == Chip::COSMAC_VIP) {
            i += x + 1;
          }
          break;
        case 0x65:
          std::copy_n(mem.begin() + i, x, registers.begin());
          if (getChip() == Chip::COSMAC_VIP) {
            i += x + 1;
          }
          break;
      }
      break;
    }
  }

  sdl.updateDisplay(display.data());
  sdl.key_press = std::nullopt;
}