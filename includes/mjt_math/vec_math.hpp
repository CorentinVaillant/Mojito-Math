#pragma once

#include "./concepts.hpp"
#include "./matrix.hpp"

namespace mjt {

template <typename T, size_t Width, OptionalNTTP<T> AddNeutral = {},
          OptionalNTTP<T> MultNeutral = {}>
using VecMath = Matrix<T, 1, Width, AddNeutral, MultNeutral>;

template <typename T, size_t Height, OptionalNTTP<T> AddNeutral = {},
          OptionalNTTP<T> MultNeutral = {}>
using CollumnVecMath = Matrix<T, Height, 1, AddNeutral, MultNeutral>;



} // namespace mjt