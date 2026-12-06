#pragma once

#include <numbers>
namespace mjt {

static constexpr float PI = std::numbers::pi_v<float>;
static constexpr float RAD_TO_DEG_FACTOR = 180.f / PI;
static constexpr float DEG_TO_RAD_FACTOR = PI / 180.f;

template <typename T>
  requires requires(T a) {
    { a * a };
  }
[[nodiscard]]
static inline constexpr auto sq(const T& val) -> auto {
  return val * val;
}

} // namespace mjt