#ifndef TIMERS_H
#define TIMERS_H

#include <cstdint>
#include <mutex>

class Timers {
  uint8_t delay;
  uint8_t sound;

  std::mutex m;

 public:
  Timers& operator--();

  uint8_t getDelay();

  void setDelay(uint8_t new_delay);

  void setSound(uint8_t new_sound);
};

#endif // TIMERS_H