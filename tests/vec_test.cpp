
#include "math/vec3.hpp"
#include "utils/assert.hpp"
#include "utils/log.hpp"

#include <cstddef>

template <typename Vec, typename T> constexpr auto gen_vec() -> Vec {
  Vec res{};
  for (size_t i = 0; i < Vec::Dim; i++) {
    res[i] = static_cast<T>(((i << 1) ^ 0x8078));
  }
  return res;
}

auto main() -> int {

  mjt::Logger::log_info("Gen Vec3 : {}", gen_vec<mjt::Vec3, float>());

  mjt::mjtassert(gen_vec<mjt::Vec3, float>() == gen_vec<mjt::Vec3, float>(),
                 "Should be equal");

  //TODO :
  // for each Dim :
  // - Arithmetics
  // - Eucl space
  // Swizzle

  return 0;
}