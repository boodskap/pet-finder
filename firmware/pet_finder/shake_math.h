// Turns accelerometer samples into one number, without any Arduino code, so that it can be tested
// on a computer.
#pragma once
#include <math.h>
#include <stdint.h>

// How far the samples spread around their own average, over all three directions together.
// Gravity is the same in every sample, so it drops out.
class ShakeMeter {
 public:
  void add(int16_t x, int16_t y, int16_t z) {
    const int32_t v[3] = {x, y, z};
    for (int i = 0; i < 3; i++) {
      sum_[i] += v[i];
      squares_[i] += static_cast<int64_t>(v[i]) * v[i];
    }
    count_++;
  }
  int count() const { return count_; }
  float steps() const {
    if (count_ == 0) return 0;
    int64_t spread = 0;  // count² times the variance, so that nothing is rounded
    for (int i = 0; i < 3; i++) spread += squares_[i] * count_ - sum_[i] * sum_[i];
    return sqrtf(static_cast<float>(spread)) / count_;
  }

 private:
  int64_t sum_[3] = {}, squares_[3] = {};
  int count_ = 0;
};
