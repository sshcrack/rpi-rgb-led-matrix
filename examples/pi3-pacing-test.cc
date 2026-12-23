#include "../lib/pi3-pacing.h"

#include <stdio.h>

int main() {
  using rgb_matrix::internal::Pi3PacingSelected;
  const char *model = "Raspberry Pi 3 Model B Rev 1.2";
  struct TestCase {
    int slowdown;
    const char *request;
    const char *board;
    const char *max_khz;
    bool expected;
  };
  const TestCase cases[] = {
    {3, "1", model, "1200000\n", true},
    {3, "1", model, "1200000", true},
    {3, NULL, model, "1200000", false},
    {3, "0", model, "1200000", false},
    {3, "10", model, "1200000", false},
    {-1, "1", model, "1200000", false},
    {2, "1", model, "1200000", false},
    {4, "1", model, "1200000", false},
    {3, "1", model, "1400000", false},
    {3, "1", "Raspberry Pi 3 Model B Plus Rev 1.3", "1200000", false},
    {3, "1", "", "1200000", false},
    {3, "1", model, "", false},
  };
  for (const TestCase &test : cases) {
    if (Pi3PacingSelected(test.slowdown, test.request, test.board,
                          test.max_khz) != test.expected) {
      fprintf(stderr, "Unexpected pacing selection for case %td\n",
              &test - cases);
      return 1;
    }
  }
  return 0;
}
