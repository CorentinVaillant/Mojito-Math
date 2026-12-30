#pragma once

#include <climits>
#include <cstdint>
#include <limits>
#include <type_traits>

#include "concepts.hpp"
#include "mjt_math/math.hpp"
#include "mjt_math/vec3.hpp"
namespace mjt {

/// @struct Interval
/// @brief This struct represents an interval between its two members, min and
/// max. It is empty when max < min.
///@tparam T must be an ordered type (see @link Ordered Ordered) <br>
///@tparam INF is the lowest possible value for a T interval <br>
///@tparam SUP is the highest possible value for a T interval
template <Ordered T, T INF, T SUP> struct Interval {
  T min, max;

  ///@brief return the [INF, SUP] interval
  static constexpr auto universe() -> Interval { return Interval{INF, SUP}; }

  ///@brief return the [SUP, INF] interval
  static constexpr auto empty() -> Interval { return Interval{SUP, INF}; }

  ///@brief return true if and only if the interval contains no value
  constexpr auto is_empty() const -> bool { return max < min; }

  ///@brief return the value val clamped in the interval (NaN stays NaN)
  ///@pre the interval is not empty
  constexpr auto clamp(const T& val) const -> T {
    return val < min ? min : (max < val ? max : val);
  }

  ///@brief return true if and only if val belongs to [min, max]
  constexpr auto contains(const T& val) const -> bool {
    return min <= val && val <= max;
  }

  ///@brief return true if and only if val belongs to (min, max)
  constexpr auto surround(const T& val) const -> bool {
    return min < val && val < max;
  }

  ///@brief return true if and only if other is included in [min, max]
  constexpr auto include(const Interval& other) const -> bool {
    return other.is_empty() || (contains(other.min) && contains(other.max));
  }

  ///@brief same as contains, on the interval padded with epsilon
  constexpr auto contains(const T& val, const T& epsilon) const -> bool
    requires AdditiveGroup<T>
  {
    return pad(epsilon).contains(val);
  }

  ///@brief same as surround, on the interval padded with epsilon
  constexpr auto surround(const T& val, const T& epsilon) const -> bool
    requires AdditiveGroup<T>
  {
    return pad(epsilon).surround(val);
  }

  ///@brief same as include, on the interval padded with epsilon
  constexpr auto include(const Interval& other, const T& epsilon) const -> bool
    requires AdditiveGroup<T>
  {
    return pad(epsilon).include(other);
  }

  ///@brief size of the interval, 0 if empty. Saturates at the largest value of
  /// T if the difference does not fit.
  constexpr auto size() const -> T
    requires AdditiveGroup<T>
  {
    if (!(min < max))
      return T{};
    if constexpr (std::is_arithmetic_v<T>) {
      constexpr T top = std::numeric_limits<T>::max();
      if (min < T{} && max > top + min)
        return top;
    }
    return static_cast<T>(max - min);
  }

  ///@brief pad the interval with val (a negative val shrinks it)
  ///@return Interval{min - val, max + val}, saturated to [INF, SUP].
  /// An empty interval is returned unchanged.
  constexpr auto pad(const T& val) const -> Interval
    requires AdditiveGroup<T>
  {
    if (is_empty())
      return *this;
    return Interval{sat_sub(min, val), sat_add(max, val)};
  }

  ///@brief displace the interval with val
  ///@return Interval{min + val, max + val}, saturated to [INF, SUP].
  /// An empty interval is returned unchanged.
  constexpr auto displace(const T& val) const -> Interval
    requires AdditiveGroup<T>
  {
    if (is_empty())
      return *this;
    return Interval{sat_add(min, val), sat_add(max, val)};
  }

  ///@brief inflate the interval with val (a negative val mirrors it)
  ///@return the interval bounded by min * val and max * val, saturated to
  /// [INF, SUP]. An empty interval is returned unchanged.
  ///@tparam T must be part of @link MultiplicativeGroup
  constexpr auto inflate(const T& val) const -> Interval
    requires MultiplicativeGroup<T>
  {
    if (is_empty())
      return *this;
    const T a = sat_mul(min, val);
    const T b = sat_mul(max, val);
    return b < a ? Interval{b, a} : Interval{a, b};
  }

private:
  static constexpr auto bound(const T& v) -> T {
    return v < INF ? INF : (SUP < v ? SUP : v);
  }

  // Overflow is tested before computing: signed overflow is undefined.
  static constexpr auto sat_add(const T& a, const T& b) -> T {
    if constexpr (std::is_arithmetic_v<T>) {
      using L = std::numeric_limits<T>;
      if (b > T{} && a > L::max() - b)
        return SUP;
      if (b < T{} && a < L::lowest() - b)
        return INF;
    }
    return bound(static_cast<T>(a + b));
  }

  static constexpr auto sat_sub(const T& a, const T& b) -> T {
    if constexpr (std::is_arithmetic_v<T>) {
      using L = std::numeric_limits<T>;
      if (b > T{} && a < L::lowest() + b)
        return INF;
      if (b < T{} && a > L::max() + b)
        return SUP;
    }
    return bound(static_cast<T>(a - b));
  }

  static constexpr auto sat_mul(const T& a, const T& b) -> T {
    // avoids 0 * infinity = NaN
    if (a == T{} || b == T{})
      return bound(T{});
    if constexpr (std::is_integral_v<T>) {
      using L = std::numeric_limits<T>;
      if (a > T{}) {
        if (b > T{} && a > L::max() / b)
          return SUP;
        if (b < T{} && b < L::lowest() / a)
          return INF;
      } else {
        if (b > T{} && a < L::lowest() / b)
          return INF;
        if (b < T{} && a < L::max() / b)
          return SUP;
      }
    }
    return bound(static_cast<T>(a * b));
  }
};

///@typedef Int interval
using IInterval = Interval<int, INT_MIN, INT_MAX>;
///@typedef int8_t interval
using I8Interval = Interval<int8_t, INT8_MIN, INT8_MAX>;
///@typedef int16_t interval
using I16Interval = Interval<int16_t, INT16_MIN, INT16_MAX>;
///@typedef int32_t interval
using I32Interval = Interval<int32_t, INT32_MIN, INT32_MAX>;
///@typedef int64_t interval
using I64Interval = Interval<int64_t, INT64_MIN, INT64_MAX>;

///@typedef unsigned int interval
using UInterval = Interval<unsigned int, 0, UINT_MAX>;

///@typedef uint8_t interval
using U8Interval = Interval<uint8_t, 0, UINT8_MAX>;
///@typedef uint16_t interval
using U16Interval = Interval<uint16_t, 0, UINT16_MAX>;
///@typedef uint32_t interval
using U32Interval = Interval<uint32_t, 0, UINT32_MAX>;
///@typedef uint64_t interval
using U64Interval = Interval<uint64_t, 0, UINT64_MAX>;

///@typedef FInterval a float interval
using FInterval = Interval<float, -FINFTY, FINFTY>;
///@typedef double interval
using DInterval = Interval<double, -DINFTY, DINFTY>;


using AABB = Interval<Vec3, Vec3{-FINFTY}, Vec3{FINFTY}>;

} // namespace mjt