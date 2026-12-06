#pragma once

#include "./linalg.hpp"
#include "./math.hpp"
#include "./matrix.hpp"
#include "./quaternion.hpp"
#include "./vec3.hpp"

namespace mjt {

struct Rotation {
  UnitF<Quat> quat;

  //== Constructor ==//
  constexpr Rotation()
      : quat(UnitF<Quat>::assume_unit(Quat{1.f, 0.f, 0.f, 0.f})) {}
  explicit constexpr Rotation(Quat q)
      : quat(UnitF<Quat>::normalize(std::forward<Quat>(q))) {}
  explicit constexpr Rotation(UnitF<Quat> q)
      : quat(std::forward<UnitF<Quat>>(q)) {}
  //== Methods ==//
  [[nodiscard]] constexpr auto rotate(const Vec3& v) const -> Vec3 {
    return (quat.get() * Quat(0.f, Vec3(v)) * quat.get().inverse()).im();
  }

  [[nodiscard]] constexpr auto to_matrix() const -> Mat4 {
    const auto& [r, i, j, k] = quat.get();
    const auto& q0 = r;
    const auto& q1 = i.val;
    const auto& q2 = j.val;
    const auto& q3 = k.val;

    auto result = Mat4::id();

    result[0][0] = 2.f * (sq(q0) + sq(q1)) - 1.f;
    result[0][1] = 2.f * (q1 * q2 - q0 * q3);
    result[0][2] = 2.f * (q1 * q3 + q0 * q2);

    result[1][0] = 2.f * (q1 * q2 + q0 * q3);
    result[1][1] = 2.f * (sq(q0) + sq(q2)) - 1.f;
    result[1][2] = 2.f * (q2 * q3 - q0 * q1);

    result[2][0] = 2.f * (q1 * q3 - q0 * q2);
    result[2][1] = 2.f * (q2 * q3 + q0 * q1);
    result[2][2] = 2.f * (sq(q0) + sq(q3)) - 1.f;

    return result;
  }
};

struct Transform {
  Vec3 translation{0};
  float scale = 1.f;
  Rotation rotation;

  [[nodiscard]] constexpr auto to_matrix() const -> Mat4 {
    Mat4 m = rotation.to_matrix();
    for (size_t r = 0; r < 3; r++)
      for (size_t c = 0; c < 3; c++) m[r][c] *= scale;
    m[0][3] = translation.x;
    m[1][3] = translation.y;
    m[2][3] = translation.z;
    return m;
  }
};

static_assert(all(Transform{}.to_matrix() == Mat4::id()));

[[nodiscard]] inline auto perspective(float fov_y_rad, float aspect,
                                      float near_z, float far_z) -> Mat4 {
  const float f = 1.f / std::tan(fov_y_rad * 0.5f);
  Mat4 m{};
  m[0][0] = f / aspect;
  m[1][1] = -f;
  m[2][2] = far_z / (near_z - far_z);
  m[2][3] = (near_z * far_z) / (near_z - far_z);
  m[3][2] = -1.f;
  return m;
}

[[nodiscard]] inline auto look_at(const Vec3& eye, const Vec3& target,
                                  const Vec3& up) -> Mat4 {
  const Vec3 f = normalize<Vec3, float>(target - eye);
  const Vec3 s = normalize<Vec3, float>(f.cross(up));
  const Vec3 u = s.cross(f);

  Mat4 m = Mat4::id();
  m[0][0] = s.x;
  m[0][1] = s.y;
  m[0][2] = s.z;
  m[0][3] = -s.dot(eye);
  m[1][0] = u.x;
  m[1][1] = u.y;
  m[1][2] = u.z;
  m[1][3] = -u.dot(eye);
  m[2][0] = -f.x;
  m[2][1] = -f.y;
  m[2][2] = -f.z;
  m[2][3] = f.dot(eye);
  return m;
}

} // namespace mjt