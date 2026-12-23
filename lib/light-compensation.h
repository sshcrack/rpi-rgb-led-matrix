// Keeps a row's brightness constant when a refresh takes longer than planned.
#ifndef RGB_MATRIX_LIGHT_COMPENSATION_H
#define RGB_MATRIX_LIGHT_COMPENSATION_H

#include <stdint.h>

namespace rgb_matrix {
namespace internal {

// A row's brightness is its lit time divided by the time between its flashes.
// Memory or bus contention delays a flash, which shows as a flicker. Before
// each flash, Next() compares the time since the row's previous flash with the
// planned refresh period and returns how much longer (or shorter) to light it.
// What the limits or the step size leave over carries to the row's next flash.
//
// Pure and GPIO-free for tests. Used by the refresh thread only.
class LightCompensation {
public:
  // Lit time of level i is (kMinSteps + i) / kSteps of the normal time.
  static constexpr int kSteps = 32;
  static constexpr int kMinSteps = 24;   // 0.75x
  static constexpr int kMaxSteps = 56;   // 1.75x
  static constexpr int kLevels = kMaxSteps - kMinSteps + 1;
  static constexpr int kNormalLevel = kSteps - kMinSteps;
  static constexpr int kMaxRows = 64;

  // Changing the period (0: off) forgets all history.
  void SetPeriod(uint32_t period_us) {
    if (period_us == period_us_) return;
    period_us_ = period_us;
    for (int i = 0; i < kMaxRows; ++i) { seen_[i] = false; owed_[i] = 0; }
  }
  bool enabled() const { return period_us_ != 0; }

  int Next(int row, uint32_t now_us) {
    if (!enabled() || row < 0 || row >= kMaxRows) return kNormalLevel;
    const uint32_t interval = now_us - last_us_[row];
    last_us_[row] = now_us;
    if (!seen_[row]) { seen_[row] = true; return kNormalLevel; }
    // Units of 1/256 step. A stall over 4 periods is a visible gap that extra
    // light cannot hide.
    const uint32_t capped = interval < 4 * period_us_ ? interval : 4 * period_us_;
    int32_t wanted = owed_[row]
      + static_cast<int32_t>(uint64_t(capped) * (kSteps * 256) / period_us_);
    int steps = (wanted + 128) >> 8;
    if (steps < kMinSteps) steps = kMinSteps;
    if (steps > kMaxSteps) steps = kMaxSteps;
    int32_t owed = wanted - steps * 256;
    // Repay soon or not at all: late light would be a flash of its own.
    const int32_t limit = kSteps * 256 / 8;
    if (owed > limit) owed = limit;
    if (owed < -limit) owed = -limit;
    owed_[row] = owed;
    return steps - kMinSteps;
  }

private:
  uint32_t period_us_ = 0;
  uint32_t last_us_[kMaxRows] = {};
  int32_t owed_[kMaxRows] = {};
  bool seen_[kMaxRows] = {};
};
}  // namespace internal
}  // namespace rgb_matrix
#endif
