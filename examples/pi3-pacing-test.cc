#include "../lib/pi3-pacing.h"

int main() {
  using rgb_matrix::internal::Pi3PacingSelected;
  const char *model = "Raspberry Pi 3 Model B Rev 1.2";
  if (!Pi3PacingSelected(3, "1", model, "1200000\n")) return 1;
  if (!Pi3PacingSelected(3, "1", model, "1200000")) return 2;
  if (Pi3PacingSelected(3, nullptr, model, "1200000")) return 3;
  if (Pi3PacingSelected(3, "0", model, "1200000")) return 4;
  if (Pi3PacingSelected(2, "1", model, "1200000")) return 5;
  if (Pi3PacingSelected(3, "1", model, "1400000")) return 6;
  if (Pi3PacingSelected(3, "1", "Raspberry Pi 3 Model B Plus Rev 1.3",
                        "1200000")) return 7;
  if (Pi3PacingSelected(3, "1", "", "")) return 8;
  return 0;
}
