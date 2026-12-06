#pragma once

#include <format>

#include "./concepts.hpp"
#include "./vec3.hpp"

namespace mjt {

// Forward declaration

template <typename T, T AddNeutral, T MultNeutral>
  requires ConstexprField<T, AddNeutral, MultNeutral>
struct ImI;

template <typename T, T AddNeutral, T MultNeutral>
  requires ConstexprField<T, AddNeutral, MultNeutral>
struct ImJ;

template <typename T, T AddNeutral, T MultNeutral>
  requires ConstexprField<T, AddNeutral, MultNeutral>
struct ImK;

template <typename T, T AddNeutral, T MultNeutral>
  requires ConstexprField<T, AddNeutral, MultNeutral>
struct Quaternion;

// Declarations

#define COMMON_USING                                                           \
  using Real = T;                                                              \
  using I = ImI<T, AddNeutral, MultNeutral>;                                   \
  using J = ImJ<T, AddNeutral, MultNeutral>;                                   \
  using K = ImK<T, AddNeutral, MultNeutral>;                                   \
  using Q = Quaternion<T, AddNeutral, MultNeutral>

#define COMMON_METHODS(ty)                                                     \
                                                                               \
  constexpr ty() = default;                                                    \
  constexpr ty(const ty&) = default;                                           \
  constexpr auto operator=(const ty&)->ty& = default;                          \
  constexpr ty(ty&&) = default;                                                \
  constexpr auto operator=(ty&&)->ty& = default;                         \
                                                                               \
  constexpr ty(const T& v) : val(v) {}                                         \
  constexpr ty(T&& val_) : val(std::forward<T>(val_)) {}                       \
  constexpr auto operator=(const T& v)->ty& {                                  \
    val = v;                                                                   \
    return *this;                                                              \
  }                                                                            \
  constexpr auto operator=(T&& val_)->auto& {                                  \
    this->val(std::forward<T>(val_));                                          \
    return *this;                                                              \
  }                                                                            \
                                                                               \
  constexpr auto operator*(const ty& v) const->Real { return -val * v.val; }   \
  constexpr auto operator*(const Real& r) const->ty { return ty{val * r}; }    \
  friend constexpr auto operator*(const T& r, const ty& v)->ty {               \
    return ty{static_cast<T>(r * v.val)};                                      \
  }                                                                            \
  constexpr auto operator*=(const Real& r)->ty& {                              \
    val *= r;                                                                  \
    return *this;                                                              \
  }                                                                            \
  constexpr auto operator/(const Real& r) const->ty { return ty{val / r}; }    \
  constexpr auto operator/=(const Real& r)->ty& {                              \
    val /= r;                                                                  \
    return *this;                                                              \
  }                                                                            \
  constexpr auto operator+(const ty& v) const->ty { return ty{val + v.val}; }  \
  constexpr auto operator+=(const ty& v)->ty& {                                \
    val += v.val;                                                              \
    return *this;                                                              \
  }                                                                            \
  constexpr auto operator-() const->ty { return ty{-val}; }                    \
  constexpr auto operator-(const ty& v) const->ty { return ty{val - v.val}; }  \
  constexpr auto operator-=(const ty& v)->ty& {                                \
    val -= v.val;                                                              \
    return *this;                                                              \
  }                                                                            \
  [[nodiscard]] constexpr auto operator==(const ty& rhs) const->bool {         \
    return val == rhs.val;                                                     \
  }                                                                            \
  [[nodiscard]] constexpr auto operator!=(const ty& rhs) const->bool {         \
    return val != rhs.val;                                                     \
  }                                                                            \
  [[nodiscard]] constexpr explicit operator bool() const noexcept {            \
    return static_cast<bool>(val);                                             \
  }                                                                            \
  [[nodiscard]] constexpr auto abs() const -> T                                \
    requires requires(T a) {                                                   \
      { std::abs(a) } -> std::convertible_to<T>;                               \
    }                                                                          \
  {                                                                            \
    return std::abs(val);                                                      \
  }                                                                            \
  [[nodiscard]] constexpr auto conjugate() const -> ty { return -(*this); }

template <typename T, T AddNeutral, T MultNeutral>
  requires ConstexprField<T, AddNeutral, MultNeutral>
struct ImI {
  T val = 0.f;

  COMMON_USING;
  COMMON_METHODS(ImI);

  constexpr auto operator*(const J&) const -> K;
  constexpr auto operator*(const K&) const -> J;

  constexpr operator Q() const;
  constexpr auto operator+(const Q&) const -> Q;
  constexpr auto operator+(const J&) const -> Q;
  constexpr auto operator+(const K&) const -> Q;
};

template <typename T, T AddNeutral, T MultNeutral>
  requires ConstexprField<T, AddNeutral, MultNeutral>
struct ImJ {
  T val = 0.f;

  COMMON_USING;
  COMMON_METHODS(ImJ);

  constexpr auto operator*(const I&) const -> K;
  constexpr auto operator*(const K&) const -> I;

  constexpr operator Q() const;
  constexpr auto operator+(const Q&) const -> Q;
  constexpr auto operator+(const I&) const -> Q;
  constexpr auto operator+(const K&) const -> Q;
};

template <typename T, T AddNeutral, T MultNeutral>
  requires ConstexprField<T, AddNeutral, MultNeutral>
struct ImK {
  T val = 0.f;

  COMMON_USING;
  COMMON_METHODS(ImK);

  constexpr auto operator*(const I&) const -> J;
  constexpr auto operator*(const J&) const -> I;

  constexpr operator Q() const;
  constexpr auto operator+(const Q&) const -> Q;
  constexpr auto operator+(const I&) const -> Q;
  constexpr auto operator+(const J&) const -> Q;
};
#define COMMA ,
#define BLANK
#define UNARY_OP(op, separator, ptr_name)                                      \
  op(ptr_name->r) separator op(ptr_name->i) separator op(ptr_name -> j)        \
      separator op(ptr_name->k)
#define BIN_OP(op, separator, lhs_ptr_name, rhs_name)                          \
  (lhs_ptr_name->r op rhs_name.r) separator(lhs_ptr_name->i op rhs_name.i)     \
      separator(lhs_ptr_name->j op rhs_name.j)                                 \
          separator(lhs_ptr_name->k op rhs_name.k)
#define BIN_OP_SCALAR(op, separator, lhs_ptr_name, rhs_name)                   \
  (lhs_ptr_name->r op rhs_name) separator(lhs_ptr_name->i op rhs_name)         \
      separator(lhs_ptr_name->j op rhs_name)                                   \
          separator(lhs_ptr_name->k op rhs_name)

//== Quaternion definition ==//
template <typename T, T AddNeutral, T MultNeutral>
  requires ConstexprField<T, AddNeutral, MultNeutral>
struct Quaternion {
  COMMON_USING;
  using ImVec = VectorMath3<T, AddNeutral, MultNeutral>;

  Real r{AddNeutral};

  I i{AddNeutral};
  J j{AddNeutral};
  K k{AddNeutral};

  static_assert(sizeof(ImVec) == sizeof(I) + sizeof(J) + sizeof(k));

  constexpr Quaternion(Real&& r, I&& i, J&& j, K&& k)
      : r{std::forward<T>(r)}, i{std::forward<I>(i)}, j{std::forward<J>(j)},
        k{std::forward<K>(k)} {}
  constexpr Quaternion(Real&& r, ImVec&& im)
      : r{std::forward<T>(r)}, i{std::forward<T>(im.x)},
        j{std::forward<T>(im.y)}, k{std::forward<T>(im.z)} {}
  constexpr Quaternion(T&& val)
      : r{std::forward<T>(val)}, i{AddNeutral}, j{AddNeutral}, k{AddNeutral} {}
  constexpr Quaternion(I&& val)
      : r{AddNeutral}, i{std::forward<I>(val)}, j{AddNeutral}, k{AddNeutral} {}
  constexpr Quaternion(J&& val)
      : r{AddNeutral}, i{AddNeutral}, j{std::forward<J>(val)}, k{AddNeutral} {}
  constexpr Quaternion(K&& val)
      : r{AddNeutral}, i{AddNeutral}, j{AddNeutral}, k{std::forward<K>(val)} {}

  [[nodiscard]] constexpr auto im() const -> ImVec {
    return ImVec(i.val, j.val, k.val);
  }

  [[nodiscard]] constexpr auto operator==(const Q& rhs) const -> bool {
    return BIN_OP(==, &&, this, rhs);
  }
  [[nodiscard]] constexpr auto operator!=(const Q& rhs) const -> bool {
    return BIN_OP(!=, ||, this, rhs);
  }
  [[nodiscard]] constexpr explicit operator bool() const {
    return static_cast<bool>(r) || static_cast<bool>(i) ||
           static_cast<bool>(j) || static_cast<bool>(k);
  }

  [[nodiscard]] constexpr auto operator+(const Q& rhs) const -> Q {
    return Q{BIN_OP(+, COMMA, this, rhs)};
  }
  [[nodiscard]] constexpr auto operator-(const Q& rhs) const -> Q {
    return Q{BIN_OP(-, COMMA, this, rhs)};
  }
  [[nodiscard]] constexpr auto operator-() const -> Q {
    return Q{UNARY_OP(-, COMMA, this)};
  }
  [[nodiscard]] constexpr auto operator*(const Real& s) const -> Q {
    return Q{
        {r * s},
        {i * s},
        {j * s},
        {k * s},
    };
  }
  friend constexpr auto operator*(const T& r, const Q& v) -> Q {
    return Q{UNARY_OP(r*, COMMA, (&v))};
  }
  [[nodiscard]] constexpr auto operator*(const I& i_val) const -> Q {
    return Q{
        {i * i_val},
        {r * i_val},
        {k * i_val},
        {j * i_val},
    };
  }
  [[nodiscard]] constexpr auto operator*(const J& j_val) const -> Q {
    return Q{
        {j * j_val},
        {k * j_val},
        {r * j_val},
        {i * j_val},
    };
  }
  [[nodiscard]] constexpr auto operator*(const K& k_val) const -> Q {
    return Q{
        {k * k_val},
        {j * k_val},
        {i * k_val},
        {r * k_val},
    };
  }

  [[nodiscard]] constexpr auto operator*(const Q& rhs) const -> Q {
    return (*this) * rhs.r + //
           (*this) * rhs.i + //
           (*this) * rhs.j + //
           (*this) * rhs.k;
  }
  [[nodiscard]] constexpr auto operator/(const Q& rhs) const -> Q {
    return *this * rhs.inverse();
  }

  [[nodiscard]] constexpr auto conjugate() const -> Q {
    return Q{
        T(r),
        i.conjugate(),
        j.conjugate(),
        k.conjugate(),
    };
  }

  [[nodiscard]] constexpr auto dot(const Q& rhs) const -> T {
    return (this->r * rhs.r) + (this->i.val * rhs.i.val) +
           (this->j.val * rhs.j.val) + (this->k.val * rhs.k.val);
  }

  [[nodiscard]] constexpr auto inverse() const -> Q {
    return conjugate() * (MultNeutral / this->dot(*this));
  }
};

// Implementations

#define MULT_OP_IMPL(sign, LHS, RHS, RET)                                      \
  template <typename T, T AddNeutral, T MultNeutral>                           \
    requires ConstexprField<T, AddNeutral, MultNeutral>                        \
  constexpr auto LHS<T, AddNeutral, MultNeutral>::operator*(                   \
      const RHS<T, AddNeutral, MultNeutral>& rhs) const                        \
      -> RET<T, AddNeutral, MultNeutral> {                                     \
    return RET<T, AddNeutral, MultNeutral>{sign val * rhs.val};                \
  }

#define ADD_OP_IMPL(LHS, RHS)                                                  \
  template <typename T, T AddNeutral, T MultNeutral>                           \
    requires ConstexprField<T, AddNeutral, MultNeutral>                        \
  constexpr auto LHS<T, AddNeutral, MultNeutral>::operator+(                   \
      const RHS<T, AddNeutral, MultNeutral>& rhs) const                        \
      -> Quaternion<T, AddNeutral, MultNeutral> {                              \
    return Quaternion<T, AddNeutral, MultNeutral>{*this} +                     \
           Quaternion<T, AddNeutral, MultNeutral>{rhs};                        \
  }

#define OP_Q(ty, r, i, j, k)                                                   \
  template <typename T, T AddNeutral, T MultNeutral>                           \
    requires ConstexprField<T, AddNeutral, MultNeutral>                        \
  constexpr ty<T, AddNeutral, MultNeutral>::operator Quaternion<T, AddNeutral, \
                                                                MultNeutral>() \
      const {                                                                  \
    return Quaternion<T, AddNeutral, MultNeutral>{r, i, j, k};                 \
  }
//-- ImI
OP_Q(ImI, AddNeutral, val, AddNeutral, AddNeutral);
MULT_OP_IMPL(+, ImI, ImJ, ImK);
MULT_OP_IMPL(-, ImI, ImK, ImJ);
ADD_OP_IMPL(ImI, ImJ);
ADD_OP_IMPL(ImI, ImK);
ADD_OP_IMPL(ImI, Quaternion);

//-- ImJ
OP_Q(ImJ, AddNeutral, AddNeutral, val, AddNeutral);
MULT_OP_IMPL(-, ImJ, ImI, ImK);
MULT_OP_IMPL(+, ImJ, ImK, ImI);
ADD_OP_IMPL(ImJ, ImI);
ADD_OP_IMPL(ImJ, ImK);
ADD_OP_IMPL(ImJ, Quaternion);
//-- ImK
OP_Q(ImK, AddNeutral, AddNeutral, AddNeutral, val);
MULT_OP_IMPL(+, ImK, ImI, ImJ);
MULT_OP_IMPL(-, ImK, ImJ, ImI);
ADD_OP_IMPL(ImK, ImI);
ADD_OP_IMPL(ImK, ImJ);
ADD_OP_IMPL(ImK, Quaternion);

#undef OP_Q
#undef ADD_OP_IMPL
#undef MULT_OP_IMPL

#undef BIN_OP_SCALAR
#undef BIN_OP
#undef UNARY_OP
#undef BLANK
#undef COMMA

#undef COMMON_USING
#undef COMMON_METHODS

using Quat = Quaternion<float, 0.f, 1.f>;
using DQuat = Quaternion<double, 0., 1.>;

using IQuat = Quaternion<int, 0, 1>;
using I8Quat = Quaternion<int8_t, 0, 1>;
using I16Quat = Quaternion<int16_t, 0, 1>;
using I32Quat = Quaternion<int32_t, 0, 1>;
using I64Quat = Quaternion<int64_t, 0, 1>;

static_assert(Quat{1.f, 0.f, 0.f, 0.f}.r == 1.f);
static_assert(Quat{1.f, 0.f, 0.f, 0.f} == Quat{1.f, 0.f, 0.f, 0.f});
static_assert((Quat{1.f, 0.f, 0.f, 0.f} * 2.f).r == 2.f);
static_assert((Quat{1.f, 0.f, 0.f, 0.f} * Quat::I{1.f}).i.val == 1.f);

// Test (3i - k) * (2 + j + k) = 1 + 7i - 3j + k
static_assert(Quat{0.f, 3.f, 0.f, -1.f} * Quat{2.f, 0.f, 1.f, 1.f} ==
                  Quat{1.f, 7.f, -3.f, 1.f},
              "(3i - k) * (2 + j + k) = 1 + 7i - 3j + k");

static_assert(Quat{2.f}.inverse() == Quat{1.f / 2.f});
// static_assert(normalize<Quat,float>(Quat{2.f}) == Quat{1.f});

static_assert(ConstexprField<Quat, Quat{0.f}, Quat{1.f}>);
static_assert(EuclidianSpace<Quat, float>);

} // namespace mjt

// -- Formating --
template <typename T, T AddNeutral, T MultNeutral>
  requires requires(T t, std::format_context& ctx) {
    std::formatter<T>{}.format(t, ctx);
  }
struct std::formatter<mjt::Quaternion<T, AddNeutral, MultNeutral>>
    : std::formatter<std::string> {
  auto format(const mjt::Quaternion<T, AddNeutral, MultNeutral>& q,
              std::format_context& ctx) const {
    return std::format_to(ctx.out(), "{}+ {}i+ {}j+ {}k", q.r, q.x, q.y, q.z);
  }
};