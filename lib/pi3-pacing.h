// CPU-paced pixel clock for the stock 1.2 GHz BCM2837 on the Pi 3 Model B.
#ifndef RGB_MATRIX_PI3_PACING_H
#define RGB_MATRIX_PI3_PACING_H

#include <cstring>

namespace rgb_matrix {
namespace internal {
inline bool Pi3PacingSelected(int slowdown, const char *request,
                              const char *model, const char *max_khz) {
  constexpr char prefix[] = "Raspberry Pi 3 Model B Rev ";
  return slowdown == 3 && request && std::strcmp(request, "1") == 0 &&
         std::strncmp(model, prefix, sizeof(prefix) - 1) == 0 &&
         (std::strcmp(max_khz, "1200000\n") == 0 ||
          std::strcmp(max_khz, "1200000") == 0);
}
}  // namespace internal
}  // namespace rgb_matrix
#endif
