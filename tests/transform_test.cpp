
#include "mjt_math/transform.hpp"
#include "mjt_utils/assert.hpp"

auto main() -> int {

  mjt::mjtassert(all(mjt::Transform{}.to_matrix() == mjt::Mat4::id()),
                 "Default transform should lead to the identity");

  return 0;
}