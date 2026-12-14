// SPDX-License-Identifier: Zlib
// Copyright (c) 2023-2025 Julien Bernard
#ifndef GF_GEOMETRY_H
#define GF_GEOMETRY_H

#include <optional>
#include <span>
#include <vector>

#include "Circ.h"
#include "CoreApi.h"
#include "Polyline.h"
#include "Vec2.h"

namespace gf {

  template<typename T>
  struct GF_CORE_API Segment {
    T p0;
    T p1;

    constexpr auto operator<=>(const Segment&) const = default;
  };

  using SegmentI = Segment<Vec2<int32_t>>;
  using SegmentF = Segment<Vec2<float>>;
  using SegmentZ = Segment<std::size_t>;

  template<typename T>
  struct GF_CORE_API Capsule {
    Vec2<T> center0;
    Vec2<T> center1;
    T radius;

    constexpr auto operator<=>(const Capsule&) const = default;
  };

  using CapsuleI = Capsule<int32_t>;
  using CapsuleF = Capsule<float>;

  template<typename T>
  struct GF_CORE_API Triangle {
    T p0;
    T p1;
    T p2;

    constexpr auto operator<=>(const Triangle&) const = default;
  };

  using TriangleI = Triangle<Vec2<int32_t>>;
  using TriangleF = Triangle<Vec2<float>>;
  using TriangleZ = Triangle<std::size_t>;

  GF_CORE_API std::vector<Polyline> compute_lines(std::span<const SegmentI> segments);

  class GF_CORE_API BresenhamAlgorithm {
  public:
    BresenhamAlgorithm(Vec2I p0, Vec2I p1);

    std::optional<Vec2I> step();

  private:
    Vec2I m_p0 = { 0, 0 };
    Vec2I m_p1 = { 0, 0 };
    Vec2I m_delta = { 0, 0 };
    Vec2I m_step = { 0, 0 };
    int32_t m_error = 0;
  };

  GF_CORE_API std::vector<Vec2I> generate_line(Vec2I p0, Vec2I p1);

  class GF_CORE_API AndresAlgorithm {
  public:
    AndresAlgorithm(int32_t radius);

    std::optional<Vec2I> step();

  private:
    int32_t m_radius = 0;
    int32_t m_d = 0;
    int32_t m_x = 0;
    int32_t m_y = 0;
  };

  GF_CORE_API std::vector<Vec2I> generate_circle(Vec2I center, int32_t radius);

  GF_CORE_API CircF circumcircle(Vec2F p0, Vec2F p1, Vec2F p2);

  GF_CORE_API std::vector<TriangleZ> triangulate(std::span<const Vec2F> points);

}

#endif // GF_GEOMETRY_H
