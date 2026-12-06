
#include "mjt_math/matrix.hpp"
#include "mjt_utils/assert.hpp"

auto main() -> int {

  mjt::mjtassert(all(mjt::Mat4::id().mul(mjt::Mat4::id()) == mjt::Mat4::id()),
                 "Should be equal");

  // TODO
  // Arithmetics test

  return 0;
}