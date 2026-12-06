#pragma once

#include "./concepts.hpp"
#include "./vec2.hpp"
#include "./vec3.hpp"
#include "./vec4.hpp"
namespace mjt {

//=== Swizlle2 ===//

#define MAKE_SWIZZLE_2(VecType, name, v1, v2)                                  \
  template <typename T, OptionalNTTP<T> AddNeutral = {},                       \
            OptionalNTTP<T> MultNeutral = {}>                                  \
  static inline auto name(VecType<T, AddNeutral, MultNeutral>& v) {            \
    return VectorMath2<T, AddNeutral, MultNeutral>(v.v1, v.v2);                \
  }

MAKE_SWIZZLE_2(VectorMath4, xx, x, x)
MAKE_SWIZZLE_2(VectorMath3, xx, x, x)
MAKE_SWIZZLE_2(VectorMath2, xx, x, x)

MAKE_SWIZZLE_2(VectorMath4, xy, x, y)
MAKE_SWIZZLE_2(VectorMath3, xy, x, y)
MAKE_SWIZZLE_2(VectorMath2, xy, x, y)

MAKE_SWIZZLE_2(VectorMath4, xz, x, z)
MAKE_SWIZZLE_2(VectorMath3, xz, x, z)

MAKE_SWIZZLE_2(VectorMath4, xw, x, w)

MAKE_SWIZZLE_2(VectorMath4, yx, y, x)
MAKE_SWIZZLE_2(VectorMath3, yx, y, x)
MAKE_SWIZZLE_2(VectorMath2, yx, y, x)

MAKE_SWIZZLE_2(VectorMath4, yy, y, y)
MAKE_SWIZZLE_2(VectorMath3, yy, y, y)
MAKE_SWIZZLE_2(VectorMath2, yy, y, y)

MAKE_SWIZZLE_2(VectorMath4, yz, y, z)
MAKE_SWIZZLE_2(VectorMath3, yz, y, z)

MAKE_SWIZZLE_2(VectorMath4, yw, y, w)

MAKE_SWIZZLE_2(VectorMath4, zx, z, x)
MAKE_SWIZZLE_2(VectorMath3, zx, z, x)

MAKE_SWIZZLE_2(VectorMath4, zy, z, y)
MAKE_SWIZZLE_2(VectorMath3, zy, z, y)

MAKE_SWIZZLE_2(VectorMath4, zz, z, z)
MAKE_SWIZZLE_2(VectorMath3, zz, z, z)

MAKE_SWIZZLE_2(VectorMath4, zw, z, w)

MAKE_SWIZZLE_2(VectorMath4, wx, w, x)
MAKE_SWIZZLE_2(VectorMath4, wy, w, y)
MAKE_SWIZZLE_2(VectorMath4, wz, w, z)
MAKE_SWIZZLE_2(VectorMath4, ww, w, w)

#undef MAKE_SWIZZLE_2

//=== Swizlle3 ===//

//..

} // namespace mjt