#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <type_traits>
#include <utility>

#include "./concepts.hpp"

namespace mjt {

template <typename T, size_t Height, size_t Width,
          OptionalNTTP<T> AddNeutral = {}, OptionalNTTP<T> MultNeutral = {}>
struct Matrix {
  using Row = std::array<T, Width>;
  using MatrixArray = std::array<Row, Height>;

  template <size_t P>
  using RightMulMat = Matrix<T, Width, P, AddNeutral, MultNeutral>;
  template <size_t P>
  using MultRes = Matrix<T, Height, P, AddNeutral, MultNeutral>;

  MatrixArray array;

  constexpr Matrix()
    requires std::is_default_constructible_v<T>
      : array{} {
    if constexpr (AddNeutral.has_value) {
      for (size_t i = 0; i < Height; i++)
        for (size_t j = 0; j < Width; j++) array[i][j] = AddNeutral.value;
    }
  }

  constexpr Matrix(const MatrixArray& array)
    requires std::is_copy_constructible_v<T>
      : array(array) {}

  constexpr Matrix(MatrixArray&& array)
      : array(std::forward<MatrixArray>(array)) {}

  constexpr Matrix(const T& value)
    requires(AddNeutral.has_value && std::is_copy_assignable_v<T>)
  {
    for (size_t i = 0; i < Height; i++)
      for (size_t j = 0; j < Width; j++)
        (*this)[i][j] = i == j ? value : AddNeutral.value;
  }

  constexpr auto operator[](size_t i) & -> Row& { return array[i]; }
  constexpr auto operator[](size_t i) const& -> const Row& { return array[i]; }

  //== Math ==//

#define CompOperators(op, req, constexpr_req)                                  \
  auto operator op(const Matrix& rhs)                                          \
      const&->Matrix<bool, Height, Width, false, true>                         \
    requires(req)                                                              \
  {                                                                            \
    using ResultArray = Matrix<bool, Height, Width, false, true>::MatrixArray; \
    ResultArray result;                                                        \
                                                                               \
    for (size_t i = 0; i < Height; i++)                                        \
      for (size_t j = 0; j < Width; j++)                                       \
        result[i][j] = (*this)[i][j] op rhs[i][j];                             \
                                                                               \
    return result;                                                             \
  }                                                                            \
                                                                               \
  constexpr auto operator op(const Matrix& rhs)                                \
      const&->Matrix<bool, Height, Width, false, true>                         \
    requires(constexpr_req)                                                    \
  {                                                                            \
    using ResultArray = Matrix<bool, Height, Width, false, true>::MatrixArray; \
    ResultArray result;                                                        \
                                                                               \
    for (size_t i = 0; i < Height; i++)                                        \
      for (size_t j = 0; j < Width; j++)                                       \
        result[i][j] = (*this)[i][j] op rhs[i][j];                             \
                                                                               \
    return result;                                                             \
  }

  CompOperators(==, Comparable<T>,
                (AddNeutral.has_value && MultNeutral.has_value &&
                 ConstexprComparable<T, AddNeutral.value, MultNeutral.value>) );
  CompOperators(!=, Comparable<T>,
                (AddNeutral.has_value && MultNeutral.has_value &&
                 ConstexprComparable<T, AddNeutral.value, MultNeutral.value>) );
  CompOperators(>=, Ordered<T>,
                (AddNeutral.has_value && MultNeutral.has_value &&
                 ConstexprOrdered<T, AddNeutral.value, MultNeutral.value>) );
  CompOperators(<=, Ordered<T>,
                (AddNeutral.has_value && MultNeutral.has_value &&
                 ConstexprOrdered<T, AddNeutral.value, MultNeutral.value>) );
  CompOperators(<, Ordered<T>,
                (AddNeutral.has_value && MultNeutral.has_value &&
                 ConstexprOrdered<T, AddNeutral.value, MultNeutral.value>) );
  CompOperators(>, Ordered<T>,
                (AddNeutral.has_value && MultNeutral.has_value &&
                 ConstexprOrdered<T, AddNeutral.value, MultNeutral.value>) );

#undef CompOperators

  constexpr static auto id() -> Matrix
    requires(AddNeutral.has_value && MultNeutral.has_value &&
             ConstexprField<T, AddNeutral.value, MultNeutral.value>)
  {
    MatrixArray result;
    for (size_t i = 0; i < Height; i++)
      for (size_t j = 0; j < Width; j++)
        result[i][j] = i == j ? MultNeutral.value : AddNeutral.value;

    return {std::forward<decltype(result)>(result)};
  }

  constexpr static auto zero() -> Matrix
    requires(AddNeutral.has_value &&
             ConstexprAdditiveGroup<T, AddNeutral.value>)
  {
    MatrixArray result;
    for (size_t i = 0; i < Height; i++)
      for (size_t j = 0; j < Width; j++) result[i][j] = AddNeutral.value;

    return {std::forward<decltype(result)>(result)};
  }

  auto operator+(const Matrix& rhs) const& -> Matrix
    requires AdditiveGroup<T>
  {
    MatrixArray result;
    for (size_t i = 0; i < Height; i++)
      for (size_t j = 0; j < Width; j++)
        result[i][j] = (*this)[i][j] + rhs[i][j];
    return {std::forward<decltype(result)>(result)};
  }

  constexpr auto operator+(const Matrix& rhs) const& -> Matrix
    requires(AddNeutral.has_value &&
             ConstexprAdditiveGroup<T, AddNeutral.value>)
  {
    MatrixArray result;
    for (size_t i = 0; i < Height; i++)
      for (size_t j = 0; j < Width; j++)
        result[i][j] = (*this)[i][j] + rhs[i][j];
    return {std::forward<decltype(result)>(result)};
  }

  template <size_t P>
  [[nodiscard]] auto mul(const RightMulMat<P>& rhs) const& -> MultRes<P>
    requires Field<T>
  {
    using ResultArray = MultRes<P>::MatrixArray;
    ResultArray result;
    for (size_t i = 0; i < Height; i++)
      for (size_t j = 0; j < P; j++) {
        T acc{AddNeutral.value};
        for (size_t k = 0; k < Width; k++)
          acc = acc + (*this)[i][k] * rhs[k][j];
        result[i][j] = acc;
      }

    return {std::forward<decltype(result)>(result)};
  }

  template <size_t P>
  [[nodiscard]] constexpr auto
  mul(const RightMulMat<P>& rhs) const& -> MultRes<P>
    requires(AddNeutral.has_value && MultNeutral.has_value &&
             ConstexprField<T, AddNeutral.value, MultNeutral.value>)
  {
    using ResultArray = MultRes<P>::MatrixArray;
    ResultArray result;
    for (size_t i = 0; i < Height; i++)
      for (size_t j = 0; j < Width; j++) {
        T acc{AddNeutral.value};
        for (size_t k = 0; k < P; k++) acc = acc + (*this)[i][k] * rhs[k][j];
        result[i][j] = acc;
      }

    return {std::forward<decltype(result)>(result)};
  }
};

template <size_t Height, size_t Width, OptionalNTTP<bool> AddNeutral = {},
          OptionalNTTP<bool> MultNeutral = {}>
static inline constexpr auto
all(const Matrix<bool, Height, Width, AddNeutral, MultNeutral>& mat) -> bool {
  for (size_t i = 0; i < Height; i++)
    for (size_t j = 0; j < Width; j++)
      if (!mat[i][j])
        return false;
  return true;
}

template <size_t Height, size_t Width, OptionalNTTP<bool> AddNeutral = {},
          OptionalNTTP<bool> MultNeutral = {}>
static inline constexpr auto
any(const Matrix<bool, Height, Width, AddNeutral, MultNeutral>& mat) -> bool {
  for (size_t i = 0; i < Height; i++)
    for (size_t j = 0; j < Width; j++)
      if (mat[i][j])
        return true;
  return false;
}

template <typename T, size_t Size, OptionalNTTP<T> AddNeutral = {},
          OptionalNTTP<T> MultNeutral = {}>
using SquareMatrix = Matrix<T, Size, Size, AddNeutral, MultNeutral>;

#define SqMatrixUsings(dim)                                                    \
  using Mat##dim = SquareMatrix<float, dim, 0.f, 1.f>;                         \
  using DMat##dim = SquareMatrix<double, dim, 0., 1.>;                         \
                                                                               \
  using IMat##dim = SquareMatrix<int, dim, 0, 1>;                              \
  using I8Mat##dim = SquareMatrix<int8_t, dim, 0, 1>;                          \
  using I16Mat##dim = SquareMatrix<int16_t, dim, 0, 1>;                        \
  using I32Mat##dim = SquareMatrix<int32_t, dim, 0, 1>;                        \
  using I64Mat##dim = SquareMatrix<int64_t, dim, 0, 1>;                        \
                                                                               \
  using UMat##dim = SquareMatrix<unsigned int, dim, 0u, 1u>;                   \
  using U8Mat##dim = SquareMatrix<uint8_t, dim, 0u, 1u>;                       \
  using U16Mat##dim = SquareMatrix<uint16_t, dim, 0u, 1u>;                     \
  using U32Mat##dim = SquareMatrix<uint32_t, dim, 0u, 1u>;                     \
  using U64Mat##dim = SquareMatrix<uint64_t, dim, 0u, 1u>;                     \
  using SMat##dim = SquareMatrix<size_t, dim, 0u, 1u>;                         \
                                                                               \
  using BMat##dim = SquareMatrix<bool, dim, false, true>;

SqMatrixUsings(4);
SqMatrixUsings(3);
SqMatrixUsings(2);
SqMatrixUsings(1);

#undef SqMatrixUsings

#define MatrixUsings(Height, Width)                                            \
  using Mat##Height##x##Width = Matrix<float, Height, Width, 0.f, 1.f>;        \
  using DMat##Height##x##Width = Matrix<double, Height, Width, 0.0, 1.0>;      \
                                                                               \
  using IMat##Height##x##Width = Matrix<int, Height, Width, 0, 1>;             \
  using I8Mat##Height##x##Width = Matrix<int8_t, Height, Width, 0, 1>;         \
  using I16Mat##Height##x##Width = Matrix<int16_t, Height, Width, 0, 1>;       \
  using I32Mat##Height##x##Width = Matrix<int32_t, Height, Width, 0, 1>;       \
  using I64dimMat##Height##x##Width = Matrix<int64_t, Height, Width, 0, 1>;    \
                                                                               \
  using UMat##Height##x##Width = Matrix<unsigned int, Height, Width, 0u, 1u>;  \
  using U8Mat##Height##x##Width = Matrix<uint8_t, Height, Width, 0u, 1u>;      \
  using U16Mat##Height##x##Width = Matrix<uint16_t, Height, Width, 0u, 1u>;    \
  using U32Mat##Height##x##Width = Matrix<uint32_t, Height, Width, 0u, 1u>;    \
  using U64dimMat##Height##x##Width = Matrix<uint64_t, Height, Width, 0u, 1u>; \
  using SMat##Height##x##Width = Matrix<size_t, Height, Width, 0u, 1u>;        \
                                                                               \
  using BMat##Height##x##Width = Matrix<bool, Height, Width, false, true>;

#define MatrixUsingsBatch(Height)                                              \
  MatrixUsings(Height, 1) MatrixUsings(Height, 2) MatrixUsings(Height, 3)      \
      MatrixUsings(Height, 4)

MatrixUsingsBatch(1);
MatrixUsingsBatch(2);
MatrixUsingsBatch(3);
MatrixUsingsBatch(4);

#undef MatrixUsingsBatch
#undef MatrixUsings

} // namespace mjt