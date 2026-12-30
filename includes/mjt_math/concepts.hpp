#pragma once

#include <concepts>
#include <cstddef>
#include <cstdint>

namespace mjt {

template <typename T> struct OptionalNTTP {
  bool has_value = false;
  T value = T{};

  constexpr OptionalNTTP() = default;
  constexpr OptionalNTTP(T v) : has_value(true), value(v) {}
};

///@concept AdditiveGroup
///@todo
template <typename T>
concept AdditiveGroup = requires(T a, T b) {
  { a + b } -> std::convertible_to<T>;
  { a - b } -> std::convertible_to<T>;
  { -a } -> std::convertible_to<T>;
};

///@concept MultiplicativeGroup
///@todo
template <typename T>
concept MultiplicativeGroup = requires(T a, T b) {
  { a * b } -> std::convertible_to<T>;
  { a / b } -> std::convertible_to<T>;
};

///@concept Field
///@todo
template <typename T>
concept Field = AdditiveGroup<T> && MultiplicativeGroup<T>;


///@concept Comparable
///@todo
template <typename T>
concept Comparable = requires(T a, T b) {
  { a == b } -> std::convertible_to<bool>;
  { a != b } -> std::convertible_to<bool>;
};

///@concept Ordered
///@todo
template <typename T>
concept Ordered = Comparable<T> && requires(T a, T b) {
  { a > b } -> std::convertible_to<bool>;
  { a >= b } -> std::convertible_to<bool>;
  { a < b } -> std::convertible_to<bool>;
  { a <= b } -> std::convertible_to<bool>;
};

#define CONSTEXPR_REQUIRES(...) requires(__VA_ARGS__, true)

template <typename T, T Neutral>
concept ConstexprAdditiveGroup = AdditiveGroup<T> && requires {
  CONSTEXPR_REQUIRES(Neutral + Neutral == Neutral);
  CONSTEXPR_REQUIRES(Neutral - Neutral == Neutral);
  CONSTEXPR_REQUIRES(-Neutral == Neutral);
};

template <typename T, T Neutral>
concept ConstexprMultiplicativeGroup = MultiplicativeGroup<T> && requires {
  CONSTEXPR_REQUIRES(Neutral * Neutral == Neutral);
  CONSTEXPR_REQUIRES(Neutral / Neutral == Neutral);
};

template <typename T, T AddNeutral, T MultNeutral>
concept ConstexprField = ConstexprAdditiveGroup<T, AddNeutral> &&
                         ConstexprMultiplicativeGroup<T, MultNeutral>;

template <typename T, T Elem1, T Elem2>
concept ConstexprComparable = Comparable<T> && requires {
  CONSTEXPR_REQUIRES(Elem1 == Elem1);
  CONSTEXPR_REQUIRES(Elem2 == Elem2);
  CONSTEXPR_REQUIRES(Elem1 != Elem2);
  CONSTEXPR_REQUIRES(Elem2 != Elem1);
};

template <typename T, T Lower, T Greater>
concept ConstexprOrdered = Ordered<T> && requires {
  CONSTEXPR_REQUIRES(Lower < Greater);
  CONSTEXPR_REQUIRES(Lower <= Greater);
  CONSTEXPR_REQUIRES(Lower > Greater == false);
  CONSTEXPR_REQUIRES(Lower >= Greater == false);
  CONSTEXPR_REQUIRES(Greater > Lower);
  CONSTEXPR_REQUIRES(Greater >= Lower);
  CONSTEXPR_REQUIRES(Greater < Lower == false);
  CONSTEXPR_REQUIRES(Greater <= Lower == false);
};

#undef CONSTEXPR_REQUIRES

// Test static assertions
#define ConstFieldTest(Type, AddNeut, MultNeut)                                \
  static_assert(ConstexprField<Type, AddNeut, MultNeut>)

ConstFieldTest(int, 0, 1);
ConstFieldTest(int8_t, 0, 1);
ConstFieldTest(int16_t, 0, 1);
ConstFieldTest(int32_t, 0, 1);
ConstFieldTest(int64_t, 0, 1);
ConstFieldTest(unsigned int, 0, 1);
ConstFieldTest(uint8_t, 0, 1);
ConstFieldTest(uint16_t, 0, 1);
ConstFieldTest(uint32_t, 0, 1);
ConstFieldTest(uint64_t, 0, 1);
ConstFieldTest(size_t, 0, 1);

ConstFieldTest(float, 0.f, 1.f);
ConstFieldTest(double, 0., 1.);

#undef ConstFieldTest

#define ConstOrderedTest(Type, Lower, Greater)                                 \
  static_assert(ConstexprOrdered<Type, Lower, Greater>,                        \
                "Type should be const comparable")

ConstOrderedTest(int, 0, 1);
ConstOrderedTest(int8_t, 0, 1);
ConstOrderedTest(int16_t, 0, 1);
ConstOrderedTest(int32_t, 0, 1);
ConstOrderedTest(int64_t, 0, 1);
ConstOrderedTest(unsigned int, 0, 1);
ConstOrderedTest(uint8_t, 0, 1);
ConstOrderedTest(uint16_t, 0, 1);
ConstOrderedTest(uint32_t, 0, 1);
ConstOrderedTest(uint64_t, 0, 1);
ConstOrderedTest(size_t, 0, 1);

ConstOrderedTest(float, 0.f, 1.f);
ConstOrderedTest(double, 0., 1.);

#undef ConstOrderedTest

template <typename V, typename S>
concept VectorialSpace =
    AdditiveGroup<V> && Field<S> && requires(V vec, S scalar) {
      { vec * scalar } -> std::convertible_to<V>;
    };

template <typename V, typename S>
concept EuclidianSpace =
    VectorialSpace<V, S> && requires(V vec1, V vec2, S scalar) {
      { vec1.dot(vec2) } -> std::convertible_to<S>;
    };

} // namespace mjt