
#include "mjt_math/vec2.hpp"
#include "mjt_math/vec3.hpp"
#include "mjt_math/vec4.hpp"
#include "mjt_utils/assert.hpp"
#include "mjt_utils/log.hpp"

#include <cstddef>
#include <cstdint>

template <typename Vec, typename T> constexpr auto gen_vec() -> Vec {
  Vec res{};
  for (size_t i = 0; i < Vec::Dim; i++) {
    res[i] = static_cast<T>(((i << 1) ^ 0x8078));
  }
  return res;
}

template <typename Vec, typename T> auto vec_test() -> void {
  mjt::Logger::log_info("Gen {} : {}", typeid(Vec).name(), gen_vec<Vec, T>());

  mjt::mjtassert(gen_vec<Vec, T>() == gen_vec<Vec, T>(), "Should be equal");
}

auto main() -> int {

  vec_test<mjt::Vec2, float>();
  vec_test<mjt::Vec3, float>();
  vec_test<mjt::Vec4, float>();

  vec_test<mjt::DVec2, double>();
  vec_test<mjt::DVec3, double>();
  vec_test<mjt::DVec4, double>();

  vec_test<mjt::U32Vec2, uint32_t>();
  vec_test<mjt::U32Vec3, uint32_t>();
  vec_test<mjt::U32Vec4, uint32_t>();

  // TODO :
  //  for each Dim :
  //  - Arithmetics
  //  - Eucl space
  //  Swizzle

  return 0;
}