#pragma once

#include <format>
#include <type_traits>

#include "./concepts.hpp"
#include "mjt_utils/assert.hpp"

namespace mjt {

#define VEC VectorMath3
#define COMMA ,
#define BLANK
#define UNARY_OP(op, separator, ptr_name)                                      \
  op(ptr_name->x) separator op(ptr_name->y) separator op(ptr_name -> z)

#define BIN_OP(op, separator, lhs_ptr_name, rhs_name)                          \
  (lhs_ptr_name->x op rhs_name.x) separator(lhs_ptr_name->y op rhs_name.y)     \
      separator(lhs_ptr_name->z op rhs_name.z)

#define BIN_OP_SCALAR(op, separator, lhs_ptr_name, rhs_name)                   \
  (lhs_ptr_name->x op rhs_name) separator(lhs_ptr_name->y op rhs_name)         \
      separator(lhs_ptr_name->z op rhs_name)

template <typename T, OptionalNTTP<T> AddNeutral = {},
          OptionalNTTP<T> MultNeutral = {}>
struct VEC {
  static constexpr size_t Dim = 3;
  using This = VEC<T, AddNeutral, MultNeutral>;

  T x, y, z;

  //== Constructors ==//

  ///@brief Default constructor
  ///@note Will put the Add neutral value specified in the template
  constexpr VEC()
    requires std::is_default_constructible_v<T>
      : x{}, y{}, z{} {
    if constexpr (AddNeutral.has_value) {
      x = y = z = AddNeutral.value;
    }
  }

  constexpr VEC(VEC&&) = default;
  constexpr VEC(const VEC& b) = default;

  ///@brief Scalar constructor
  constexpr explicit VEC(const T& s)
    requires std::is_copy_constructible_v<T>
      : x(s), y(s), z(s) {}

  ///@brief By elements constructor
  template <typename X, typename Y, typename Z>
    requires(std::is_constructible_v<T, X &&> &&
             std::is_constructible_v<T, Y &&> &&
             std::is_constructible_v<T, Z &&>)
  constexpr VEC(X&& x_, Y&& y_, Z&& z_)
      : x(std::forward<X>(x_)), y(std::forward<Y>(y_)), z(std::forward<Z>(z_)) {
  }

  //-- Assignment operators

  ///@brief Copy assignment (généré par défaut si tu ne l'écris pas)
  constexpr auto operator=(const VEC&) -> VEC& = default;

  ///@brief Scalar assignmentd
  constexpr auto operator=(const T& val) -> VEC&
    requires std::is_copy_assignable_v<T>
  {
    x = y = z = val;
    return *this;
  }

  //-- Conversion operator
  template <typename U, OptionalNTTP<U> U_AddNeutral = {},
            OptionalNTTP<U> U_MultNeutral = {}>
  constexpr operator VEC<U, U_AddNeutral, U_MultNeutral>() const
    requires std::is_convertible_v<T, bool>
  {
    return {UNARY_OP(static_cast<U>, COMMA, this)};
  }

  template <typename F>
  constexpr explicit VEC(F functor)
    requires std::is_invocable_r_v<T, F&, size_t>
      : x{functor(0)}, y{functor(1)}, z{functor(2)} {}

  //== Utils operators ==//
  constexpr auto operator[](size_t i) -> T& {
    mjtassert(i < Dim,
              "the index should be less than the dimension, got index : {}, "
              "with dim :",
              i, Dim);
    switch (i) {
    case 0:
      return x;
    case 1:
      return y;
    case 2:
      return z;
    default:
      mjtassert(false, "Unreachable code, for {}.", typeid(This).name());
      return x; // UNREACHABLE
    }
  }

  constexpr auto operator[](size_t i) const -> const T& {
    mjtassert(i < Dim,
              "the index should be less than the dimension, got index : {}, "
              "with dim :",
              i, Dim);
    switch (i) {
    case 0:
      return x;
    case 1:
      return y;
    case 2:
      return z;
    default:
      mjtassert(false, "Unreachable code, for {}.", typeid(This).name());
      return x; // UNREACHABLE
    }
  }

  //== Boolean operators ==//

  constexpr auto operator==(const This& rhs) const -> VEC<bool>
    requires Comparable<T>
  {
    return {BIN_OP(==, COMMA, this, rhs)};
  }

  constexpr auto operator!=(const This& rhs) const -> VEC<bool>
    requires Comparable<T>
  {
    return {BIN_OP(!=, COMMA, this, rhs)};
  }

  constexpr auto operator<(const This& rhs) const -> VEC<bool> {
    return {BIN_OP(<, COMMA, this, rhs)};
  }

  constexpr auto operator<=(const This& rhs) const -> VEC<bool> {
    return {BIN_OP(<=, COMMA, this, rhs)};
  }

  constexpr auto operator>(const This& rhs) const -> VEC<bool> {
    return {BIN_OP(>, COMMA, this, rhs)};
  }

  constexpr auto operator>=(const This& rhs) const -> VEC<bool> {
    return {BIN_OP(>=, COMMA, this, rhs)};
  }

  template <typename U = bool, OptionalNTTP<U> U_AddNeutral = {},
            OptionalNTTP<U> U_MultNeutral = {}>
  constexpr auto operator!() const -> VEC<U, U_AddNeutral, U_MultNeutral>
    requires requires(const T& a) {
      { !a } -> std::convertible_to<U>;
    }
  {
    return {UNARY_OP(!, COMMA, this)};
  }

  constexpr operator bool() const
    requires std::is_convertible_v<T, bool>
  {
    return UNARY_OP(static_cast<bool>, &&, this);
  }

  [[nodiscard]] constexpr auto all() const -> bool
    requires std::is_convertible_v<T, bool>

  {
    return static_cast<bool>(*this);
  }

  [[nodiscard]] constexpr auto any() const -> bool
    requires std::is_convertible_v<T, bool>
  {
    return UNARY_OP(static_cast<bool>, ||, this);
  }

  //== Arithmetics ==//

  ///@brief Addition operator
  constexpr auto operator+(This other) const -> This
    requires AdditiveGroup<T>
  {
    return {BIN_OP(+, COMMA, this, other)};
  }

  ///@brief Substraction operator
  constexpr auto operator-(This other) const -> This
    requires AdditiveGroup<T>
  {
    return {BIN_OP(-, COMMA, this, other)};
  }

  ///@brief Sign operator
  constexpr auto operator-() const -> This
    requires AdditiveGroup<T>
  {
    return {UNARY_OP(-, COMMA, this)};
  }

  ///@brief Element wise multiplication operator
  constexpr auto operator*(This other) const -> This
    requires MultiplicativeGroup<T>
  {
    return {BIN_OP(*, COMMA, this, other)};
  }

  ///@brief Element wise division operator
  constexpr auto operator/(This other) const -> This
    requires MultiplicativeGroup<T>
  {
    return {BIN_OP(/, COMMA, this, other)};
  }

  //== Vector space arithmetics ==//

  ///@brief Scalar multiplication operation
  [[nodiscard]] constexpr auto scale(const T& s) const -> This
    requires Field<T>
  {
    return {BIN_OP_SCALAR(*, COMMA, this, s)};
  }

  ///@brief Scalar multiplication operator
  [[nodiscard]] constexpr auto operator*(const T& s) const -> This
    requires Field<T>
  {
    return this->scale(s);
  }

  ///@brief Scalar multiplication operator
  [[nodiscard]] constexpr auto operator/(const T& s) const -> This
    requires Field<T>
  {
    return this->scale(1 / s);
  }

  //== Euclidian space arithmetics ==//

  ///@brief Canonical dot product
  [[nodiscard]] constexpr auto dot(const This& other) const -> T
    requires AdditiveGroup<T> && MultiplicativeGroup<T>
  {
    return BIN_OP(*, +, this, other);
  }

  //== Misc math ==//

  ///@brief The cross product for the 3rnd dimension.
  [[nodiscard]] constexpr auto cross(const This& other) const -> This {
    return This{y * other.z - z * other.y, z * other.x - x * other.z,
                x * other.y - y * other.x};
  }

  //== Utils ==//

  template <typename F, typename U = std::invoke_result_t<F&, const T&>,
            OptionalNTTP<U> U_AddNeutral = {},
            OptionalNTTP<U> U_MultNeutral = {}>
  [[nodiscard]] constexpr auto
  map(F functor) & -> VEC<U, U_AddNeutral, U_MultNeutral>
    requires std::invocable<F, T&> && requires(T& v) {
      { functor(v) } -> std::same_as<U>;
    }
  {
    return {UNARY_OP(functor, COMMA, this)};
  }

  template <typename F, typename U = std::invoke_result_t<F&, const T&>,
            OptionalNTTP<U> U_AddNeutral = {},
            OptionalNTTP<U> U_MultNeutral = {}>
  [[nodiscard]] constexpr auto map(F&& functor) const
      -> VEC<U, U_AddNeutral, U_MultNeutral>
    requires std::invocable<F, const T&> && requires(const T& v) {
      { functor(v) } -> std::same_as<U>;
    }
  {
    return {UNARY_OP(functor, COMMA, this)};
  }

  template <typename F, typename U = std::invoke_result_t<F&, const T&>,
            OptionalNTTP<U> U_AddNeutral = {},
            OptionalNTTP<U> U_MultNeutral = {}>
  [[nodiscard]] constexpr auto
  map(F functor) && -> VEC<U, U_AddNeutral, U_MultNeutral>
    requires std::invocable<F, T&&> && requires(T&& v) {
      { functor(std::forward<T>(v)) } -> std::same_as<U>;
    }
  {
    auto move_functor = [&functor](T& v) -> auto {
      return functor(std::forward<T>(v));
    };
    return {UNARY_OP(move_functor, COMMA, this)};
  }

#undef COMMA
#undef BLANK
#undef UNARY_OP
#undef BIN_OP
#undef BIN_OP_SCALAR
};
#undef VEC

using Vec3 = VectorMath3<float, 0, 1>;
using DVec3 = VectorMath3<double, 0, 1>;

using IVec3 = VectorMath3<int, 0, 1>;
using I8Vec3 = VectorMath3<int8_t, 0, 1>;
using I16Vec3 = VectorMath3<int16_t, 0, 1>;
using I32Vec3 = VectorMath3<int32_t, 0, 1>;
using I64Vec3 = VectorMath3<int64_t, 0, 1>;

using UVec3 = VectorMath3<unsigned int, 0, 1>;
using U8Vec3 = VectorMath3<uint8_t, 0, 1>;
using U16Vec3 = VectorMath3<uint16_t, 0, 1>;
using U32Vec3 = VectorMath3<uint32_t, 0, 1>;
using U64Vec3 = VectorMath3<uint64_t, 0, 1>;
using SVec3 = VectorMath3<size_t, 0, 1>;

using BVec3 = VectorMath3<bool>;

static inline auto all(BVec3 v) -> bool { return (v.x && v.y && v.z); }
static inline auto any(BVec3 v) -> bool { return (v.x || v.y || v.z); }

static_assert(Vec3(0.f, 0.f, 0.f) * 5.f == Vec3(0.f), "Should be true ! ");
static_assert(5 * Vec3(0.f, 0.f, 0.f) == Vec3(0.f), "Should be true ! ");
static_assert(VectorialSpace<Vec3, float>,
              "Vec3 with float should be an Vector space");
static_assert(EuclidianSpace<Vec3, float>,
              "Vec3 with float should be an Euclidian space");

} // namespace mjt

// -- Formating --
template <typename T, mjt::OptionalNTTP<T> AddNeutral,
          mjt::OptionalNTTP<T> MultNeutral>
  requires requires(T t, std::format_context& ctx) {
    std::formatter<T>{}.format(t, ctx);
  }
struct std::formatter<mjt::VectorMath3<T, AddNeutral, MultNeutral>>
    : std::formatter<std::string> {
  auto format(const mjt::VectorMath3<T, AddNeutral, MultNeutral>& vec,
              std::format_context& ctx) const {
    return std::format_to(ctx.out(), "[{}, {}, {}]", vec.x, vec.y, vec.z);
  }
};