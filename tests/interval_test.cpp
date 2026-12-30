#include "mjt_math/interval.hpp"
#include "mjt_math/vec3.hpp"

#include <climits>
#include <cstdint>
#include <iostream>
#include <limits>
#include <type_traits>

int g_failures = 0;

#define CHECK(cond)                                                            \
  do {                                                                         \
    if (!(cond)) {                                                             \
      ++g_failures;                                                            \
      std::cerr << __FILE__ << ':' << __LINE__ << " CHECK failed: " #cond      \
                << '\n';                                                       \
    }                                                                          \
  } while (false)

auto test_clamp() -> void {
  constexpr mjt::IInterval i{-5, 5};
  CHECK(i.clamp(0) == 0);
  CHECK(i.clamp(-5) == -5);
  CHECK(i.clamp(5) == 5);
  CHECK(i.clamp(-6) == -5);
  CHECK(i.clamp(6) == 5);
  CHECK(i.clamp(INT_MIN) == -5);
  CHECK(i.clamp(INT_MAX) == 5);

  constexpr mjt::FInterval f{-1.f, 1.f};
  constexpr float inf = std::numeric_limits<float>::infinity();
  CHECK(f.clamp(inf) == 1.f);
  CHECK(f.clamp(-inf) == -1.f);
  CHECK(f.clamp(0.25f) == 0.25f);
}

auto test_contains_surround() -> void {
  constexpr mjt::IInterval i{0, 10};

  CHECK(i.contains(0));
  CHECK(i.contains(5));
  CHECK(i.contains(10));
  CHECK(!i.contains(-1));
  CHECK(!i.contains(11));

  CHECK(!i.surround(0));
  CHECK(i.surround(1));
  CHECK(i.surround(9));
  CHECK(!i.surround(10));
  CHECK(!i.surround(-1));
  CHECK(!i.surround(11));
}

auto test_include() -> void {
  constexpr mjt::IInterval i{0, 10};
  CHECK(i.include(i));
  CHECK(i.include(mjt::IInterval{2, 3}));
  CHECK(i.include(mjt::IInterval{0, 10}));
  CHECK(!i.include(mjt::IInterval{-1, 5}));
  CHECK(!i.include(mjt::IInterval{5, 11}));
  CHECK(!i.include(mjt::IInterval{-1, 11}));
  CHECK(!i.include(mjt::IInterval{20, 30}));
}

auto test_epsilon() -> void {
  constexpr mjt::IInterval i{0, 10};

  CHECK(i.contains(11, 1));
  CHECK(i.contains(-1, 1));
  CHECK(!i.contains(12, 1));
  CHECK(!i.contains(-2, 1));
  CHECK(i.contains(5, 0));

  CHECK(i.surround(10, 1));
  CHECK(!i.surround(11, 1));
  CHECK(!i.surround(-1, 1));
  CHECK(!i.surround(12, 1));

  CHECK(i.include({-1, 11}, 1));
  CHECK(!i.include({-2, 11}, 1));
  CHECK(!i.include({-1, 12}, 1));

  constexpr mjt::FInterval f{0.f, 1.f};
  CHECK(f.contains(1.05f, 0.1f));
  CHECK(f.contains(-0.05f, 0.1f));
  CHECK(!f.contains(1.2f, 0.1f));
}

auto test_size_pad() -> void {
  constexpr mjt::IInterval i{2, 7};
  CHECK(i.size() == 5);

  auto padded = i.pad(3);
  CHECK(padded.min == -1);
  CHECK(padded.max == 10);

  auto same = i.pad(0);
  CHECK(same.min == i.min && same.max == i.max);

  constexpr mjt::FInterval f{0.5f, 2.f};
  CHECK(f.size() == 1.5f);
}

auto test_constants() -> void {
  CHECK(mjt::IInterval::universe().min == INT_MIN);
  CHECK(mjt::IInterval::universe().max == INT_MAX);
  CHECK(mjt::I8Interval::universe().min == INT8_MIN);
  CHECK(mjt::I8Interval::universe().max == INT8_MAX);
  CHECK(mjt::I16Interval::universe().max == INT16_MAX);
  CHECK(mjt::I32Interval::universe().max == INT32_MAX);
  CHECK(mjt::I64Interval::universe().max == INT64_MAX);
  CHECK(mjt::IInterval::universe().contains(0));
  CHECK(mjt::IInterval::universe().contains(INT_MIN));
  CHECK(mjt::IInterval::universe().contains(INT_MAX));

  CHECK(mjt::U8Interval::universe().min == 0);
  CHECK(mjt::U8Interval::universe().max == UINT8_MAX);
  CHECK(mjt::U16Interval::universe().max == UINT16_MAX);
  CHECK(mjt::U32Interval::universe().max == UINT32_MAX);
  CHECK(mjt::U64Interval::universe().max == UINT64_MAX);

  CHECK(mjt::FInterval::universe().contains(std::numeric_limits<float>::max()));
  CHECK(mjt::FInterval::universe().contains(
      std::numeric_limits<float>::lowest()));
  CHECK(mjt::FInterval::universe().contains(
      std::numeric_limits<float>::infinity()));

  CHECK(!mjt::IInterval::empty().contains(0));
  CHECK(!mjt::IInterval::empty().contains(1));
  CHECK(!mjt::IInterval::empty().contains(-1));
  CHECK(mjt::IInterval::empty().size() == 0);
}

auto test_aabb() -> void {
  auto u = mjt::AABB::universe();
  auto e = mjt::AABB::empty();
  auto bb = mjt::AABB{
      mjt::Vec3{-1.f},
      mjt::Vec3{1.f},
  };

  auto p1 = mjt::Vec3{1.f, 2.f, 3.f};
  auto p2 = mjt::Vec3{1.f, 1.f, 0.f};

  CHECK(u.contains(p1));
  CHECK(!e.contains(p1));
  CHECK(!bb.contains(p1));
  CHECK(!bb.surround(p2));
  CHECK(u.include(e));
  CHECK(u.include(bb));
}

auto test_known_issues() -> void {
  CHECK((std::is_same_v<decltype(mjt::UInterval{}.min), unsigned int>) );
  CHECK(mjt::UInterval::universe().min == 0u);
  CHECK(mjt::UInterval::universe().max == UINT_MAX);

  CHECK((std::is_same_v<decltype(mjt::DInterval{}.min), double>) );
  CHECK(
      mjt::DInterval::universe().contains(std::numeric_limits<double>::max()));

  if constexpr (mjt::AdditiveGroup<std::uint32_t>) {
    constexpr mjt::U32Interval u{0u, 10u};
    CHECK(u.contains(0u, 1u));
    CHECK(u.contains(5u, 1u));
    CHECK(u.contains(11u, 1u));
  }
}

auto main() -> int {
  test_clamp();
  test_contains_surround();
  test_include();
  test_epsilon();
  test_size_pad();
  test_constants();
  test_aabb();
  test_known_issues();

  if (g_failures != 0) {
    std::cerr << g_failures << " check(s) failed\n";
    return 1;
  }
  std::cout << "All interval tests passed\n";
  return 0;
}