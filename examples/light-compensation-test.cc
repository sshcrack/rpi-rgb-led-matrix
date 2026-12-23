#include "../lib/light-compensation.h"

#include <math.h>
#include <stdio.h>

#include <initializer_list>

using rgb_matrix::internal::LightCompensation;

static int failures = 0;
#define CHECK(c) do { if (!(c)) { fprintf(stderr, "line %d: %s\n", __LINE__, #c); ++failures; } } while (0)

static double Light(int level) {
  return double(LightCompensation::kMinSteps + level) / LightCompensation::kSteps;
}

int main() {
  const uint32_t period = 11300;
  LightCompensation c;
  CHECK(!c.enabled());
  CHECK(c.Next(0, 5) == LightCompensation::kNormalLevel);
  c.SetPeriod(period);

  // On time: always the normal lit time, across the 32 bit counter wrap.
  uint32_t now = 0xffffffffu - 5 * period;
  for (int i = 0; i < 20; ++i, now += period)
    CHECK(c.Next(3, now) == LightCompensation::kNormalLevel);

  // Average brightness holds for a constant delay, also between steps.
  for (const double stretch : {0.9, 1.01, 1.07, 1.2, 1.4}) {
    double light = 0, time = 0;
    for (int i = 0; i < 400; ++i) {
      const uint32_t d = uint32_t(period * stretch);
      now += d;
      light += Light(c.Next(3, now));
      time += double(d) / period;
    }
    CHECK(fabs(light / time - 1) < 0.005);
  }

  // One late flash is lit longer itself; the rest follows, then all is normal.
  c.SetPeriod(0); c.SetPeriod(period);
  c.Next(7, now);
  now += 2 * period - 2000;
  double light = Light(c.Next(7, now));
  CHECK(light == 1.75);
  for (int i = 0; i < 3; ++i) { now += period; light += Light(c.Next(7, now)); }
  CHECK(fabs(light - (5 - 2000.0 / period)) < 0.03);
  now += period;
  CHECK(c.Next(7, now) == LightCompensation::kNormalLevel);

  // A long stall stays within the limits and is soon over.
  now += 1000000;
  CHECK(c.Next(7, now) == LightCompensation::kLevels - 1);
  int bright = 0;
  for (int i = 0; i < 10; ++i) { now += period; bright += c.Next(7, now) != LightCompensation::kNormalLevel; }
  CHECK(bright <= 2);

  CHECK(c.Next(-1, now) == LightCompensation::kNormalLevel);
  CHECK(c.Next(LightCompensation::kMaxRows, now) == LightCompensation::kNormalLevel);
  return failures ? 1 : 0;
}
