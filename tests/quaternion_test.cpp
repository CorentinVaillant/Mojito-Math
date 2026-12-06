
#include "mjt_math/linalg.hpp"
#include "mjt_math/quaternion.hpp"
#include "mjt_utils/assert.hpp"

auto main() -> int {

  using mjt::Quat;

  mjt::mjtassert(Quat{1.f, 0.f, 0.f, 0.f}.r == 1.f, "Should be true");
  mjt::mjtassert(Quat{1.f, 0.f, 0.f, 0.f} == Quat{1.f, 0.f, 0.f, 0.f},
                 "Should be true");
  mjt::mjtassert((Quat{1.f, 0.f, 0.f, 0.f} * 2.f).r == 2.f, "Should be true");
  mjt::mjtassert((Quat{1.f, 0.f, 0.f, 0.f} * Quat::I{1.f}).i.val == 1.f,
                 "Should be true");

  // Test (3i - k) * (2 + j + k) = 1 + 7i - 3j + k
  mjt::mjtassert(Quat{0.f, 3.f, 0.f, -1.f} * Quat{2.f, 0.f, 1.f, 1.f} ==
                     Quat{1.f, 7.f, -3.f, 1.f},
                 "(3i - k) * (2 + j + k) = 1 + 7i - 3j + k");

  mjt::mjtassert(Quat{2.f}.inverse() == Quat{1.f / 2.f}, "Should be true");
  mjt::mjtassert(mjt::normalize<Quat, float>(Quat{2.f}) == Quat{1.f},
                 "Should be true");

  mjt::mjtassert(mjt::ConstexprField<Quat, Quat{0.f}, Quat{1.f}>,
                 "Should be true");
  mjt::mjtassert(mjt::EuclidianSpace<Quat, float>, "Should be true");

  return 0;
}