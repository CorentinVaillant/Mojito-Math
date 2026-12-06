#pragma once

#include <cmath>
#include <concepts>
#include <optional>
#include <utility>

#include "./concepts.hpp"
namespace mjt {

// length
template <typename T, typename S>
  requires EuclidianSpace<T, S> && requires(const S& scalar) {
    { std::sqrt(scalar) } -> std::convertible_to<S>;
  }
constexpr static inline auto length(const T& v) -> S {
  return std::sqrt(v.dot(v));
}

template <typename T, typename S>
  requires EuclidianSpace<T, S>
constexpr static inline auto sq_length(const T& v) -> S {
  return v.dot(v);
}

template <typename T, typename S>
  requires EuclidianSpace<T, S> && requires(const S& scalar) {
    { std::sqrt(scalar) } -> std::convertible_to<S>;
  }
constexpr static inline auto normalize(const T& v_ref) -> T {

  return v_ref / length<T, S>(v_ref);
}

template <typename T, typename S, S AddNeutral, S MultNeutral, S Epsilon>
  requires EuclidianSpace<T, S> && ConstexprField<S, AddNeutral, MultNeutral>
class Unit {

  T inner;

  //== Constructor ==//
private:
  constexpr explicit Unit(T val) : inner(std::move(val)) {}

public:
  static constexpr auto assume_unit(T val) -> Unit {

    return Unit(std::move(val));
  }

  static constexpr auto try_from(T val) -> std::optional<Unit> {
    if (!check_val(val))
      return std::nullopt;
    return Unit(std::move(val));
  }

  static constexpr auto normalize(T val) -> Unit
    requires std::floating_point<S>
  {
    return Unit(mjt::normalize<T, S>(val));
  }

  //== Methods ==//
public:
  [[nodiscard]] constexpr auto get() const -> const T& { return inner; }

private:
  [[nodiscard]] constexpr auto check() const -> bool {
    return check_val(inner);
  }
  [[nodiscard]] static constexpr auto check_val(const T& val) -> bool {
    const S n = sq_length<T, S>(val);
    return MultNeutral - Epsilon <= n && n <= MultNeutral + Epsilon;
  }
};

static_assert(ConstexprField<float, 0.f, 1.f>);
static_assert(ConstexprField<double, 0., 1.>);
static_assert(ConstexprField<int, 0, 1>);
static_assert(ConstexprField<int8_t, 0, 1>);
static_assert(ConstexprField<int16_t, 0, 1>);
static_assert(ConstexprField<int32_t, 0, 1>);
static_assert(ConstexprField<int64_t, 0, 1>);

template <typename T> using UnitF = Unit<T, float, 0.f, 1.f, 1e-6f>;
template <typename T> using UnitD = Unit<T, double, 0., 1., 1e-10>;

template <typename T> using UnitI = Unit<T, int, 0, 1, 0>;
template <typename T> using UnitI8 = Unit<T, int8_t, 0, 1, 0>;
template <typename T> using UnitI16 = Unit<T, int16_t, 0, 1, 0>;
template <typename T> using UnitI32 = Unit<T, int32_t, 0, 1, 0>;
template <typename T> using UnitI64 = Unit<T, int64_t, 0, 1, 0>;
} // namespace mjt