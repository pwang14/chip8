#include "timers.h"

Timers& Timers::operator--() {
  std::lock_guard<std::mutex> guard{m};
  if (delay > 0) {
    --delay;
  }
  if (sound > 0) {
    --sound;
  }
  return *this;
}

uint8_t Timers::getDelay() {
  std::lock_guard<std::mutex> guard(m);
  return delay;
}

void Timers::setDelay(uint8_t new_delay) {
  std::lock_guard<std::mutex> guard(m);
  delay = new_delay;
}

void Timers::setSound(uint8_t new_sound) {
  std::lock_guard<std::mutex> guard(m);
  sound = new_sound;
}
