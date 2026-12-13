// SPDX-License-Identifier: Zlib
// Copyright (c) 2023-2025 Julien Bernard

#include <gf2/core/Geometry.h>

#include <algorithm>
#include <ranges>
#include <set>
#include <tuple>

namespace gf {

  namespace {

    template<typename Iterator>
    std::tuple<Iterator, bool> find_next_segment(Iterator begin, Iterator end, Vec2I end_point)
    {
      for (auto iterator = begin; iterator != end; ++iterator) {
        if (iterator->p0 == end_point) {
          return std::make_tuple(iterator, false);
        }

        if (iterator->p1 == end_point) {
          return std::make_tuple(iterator, true);
        }
      }

      return std::make_tuple(end, false);
    }

  }

  std::vector<Polyline> compute_lines(std::span<const SegmentI> segments)
  {
    std::vector<Polyline> lines;

    auto segment_comparator = [](const SegmentI& lhs, const SegmentI& rhs) {
      return std::tie(lhs.p0.x, lhs.p0.y, lhs.p1.x, lhs.p1.y) < std::tie(rhs.p0.x, rhs.p0.y, rhs.p1.x, rhs.p1.y);
    };

    std::multiset<SegmentI, decltype(segment_comparator)> remaining(segments.begin(), segments.end(), segment_comparator);

    for (auto iterator = remaining.begin(); iterator != remaining.end(); /*  not done here */) {
      // start a new polyline
      Polyline polyline;

      const Vec2I first_point = iterator->p0;
      polyline.points.emplace_back(first_point);

      Vec2I current_point = iterator->p1;

      for (;;) {
        polyline.points.emplace_back(current_point);

        auto [next_iterator, reverse] = find_next_segment(std::next(iterator), remaining.end(), current_point);

        if (next_iterator == remaining.end()) {
          polyline.type = PolylineType::Chain;
          break;
        }

        SegmentI next_segment = *next_iterator;
        remaining.erase(next_iterator);

        if (reverse) {
          std::swap(next_segment.p0, next_segment.p1);
        }

        assert(next_segment.p0 == current_point);
        current_point = next_segment.p1;

        if (current_point == first_point) {
          polyline.type = PolylineType::Loop;
          break;
        }
      }

      iterator = remaining.erase(iterator);
      lines.emplace_back(std::move(polyline));
    }

    return lines;
  }

  BresenhamAlgorithm::BresenhamAlgorithm(Vec2I p0, Vec2I p1)
  : m_p0(p0)
  , m_p1(p1)
  , m_delta(p1 - p0)
  {
    m_step.x = gf::sign(m_delta.x);
    m_step.y = gf::sign(m_delta.y);
    m_error = std::max(m_step.x * m_delta.x, m_step.y * m_delta.y);
    m_delta *= 2;
  }

  std::optional<Vec2I> BresenhamAlgorithm::step()
  {
    if (m_step.x * m_delta.x > m_step.y * m_delta.y) {
      if (m_p0.x == m_p1.x) {
        return std::nullopt;
      }

      m_p0.x += m_step.x;
      m_error -= m_step.y * m_delta.y;

      if (m_error < 0) {
        m_p0.y += m_step.y;
        m_error += m_step.x * m_delta.x;
      }
    } else {
      if (m_p0.y == m_p1.y) {
        return std::nullopt;
      }

      m_p0.y += m_step.y;
      m_error -= m_step.x * m_delta.x;

      if (m_error < 0) {
        m_p0.x += m_step.x;
        m_error += m_step.y * m_delta.y;
      }
    }

    return m_p0;
  }

  std::vector<Vec2I> generate_line(Vec2I p0, Vec2I p1)
  {
    BresenhamAlgorithm bresenham(p0, p1);

    std::vector<Vec2I> line;
    line.push_back(p0);

    for (;;) {
      if (std::optional<Vec2I> maybe_next = bresenham.step(); maybe_next) {
        line.push_back(*maybe_next);
      } else {
        break;
      }
    }

    assert(line.back() == p1);
    line.pop_back(); // to remove p1

    return line;
  }

  AndresAlgorithm::AndresAlgorithm(int32_t radius)
  : m_radius(radius)
  , m_d(radius - 1)
  , m_y(radius)
  {
  }

  std::optional<Vec2I> AndresAlgorithm::step()
  {
    if (m_y < m_x) {
      return std::nullopt;
    }

    const gf::Vec2I point = { m_x, m_y };

    if (m_d >= 2 * m_x) {
      m_d = m_d - (2 * m_x) - 1;
      ++m_x;
    } else if (m_d < 2 * (m_radius - m_y)) {
      m_d = m_d + (2 * m_y) - 1;
      --m_y;
    } else {
      m_d = m_d + (2 * (m_y - m_x + 1));
      ++m_x;
      --m_y;
    }

    return point;
  }

  std::vector<Vec2I> generate_circle(Vec2I center, int32_t radius)
  {
    AndresAlgorithm andres(radius);

    std::vector<Vec2I> circle;

    auto plot_8_pixels = [&](Vec2I point) {
      circle.emplace_back(center.x + point.x, center.y + point.y);
      circle.emplace_back(center.x + point.y, center.y + point.x);
      circle.emplace_back(center.x - point.x, center.y + point.y);
      circle.emplace_back(center.x - point.y, center.y + point.x);
      circle.emplace_back(center.x + point.x, center.y - point.y);
      circle.emplace_back(center.x + point.y, center.y - point.x);
      circle.emplace_back(center.x - point.x, center.y - point.y);
      circle.emplace_back(center.x - point.y, center.y - point.x);
    };

    for (;;) {
      if (std::optional<Vec2I> maybe_next = andres.step(); maybe_next) {
        plot_8_pixels(*maybe_next);
      } else {
        break;
      }
    }

    return circle;
  }


  // https://en.wikipedia.org/wiki/Circumcircle
  CircF circumcircle(Vec2F p0, Vec2F p1, Vec2F p2)
  {
    const Vec2F d01 = p0 - p1;
    const Vec2F d12 = p1 - p2;
    const Vec2F d20 = p2 - p0;

    const float d = 2.0f * ((p0.x * d12.y) + (p1.x * d20.y) + (p2.x * d01.y));

    const float l0 = gf::square_length(p0);
    const float l1 = gf::square_length(p1);
    const float l2 = gf::square_length(p2);

    CircF circ;
    circ.center = { ((l0 * d12.y) + (l1 * d20.y) + (l2 * d01.y)) / d, -((l0 * d12.x) + (l1 * d20.x) + (l2 * d01.x)) / d };
    circ.radius = gf::euclidean_distance(circ.center, p0);
    return circ;
  }

  namespace {
    struct ExtendedTriangle : TriangleZ {
      bool marked;
      CircF circumcircle;
    };

    struct Edge {
      std::size_t p0;
      std::size_t p1;

      auto operator<=>(const Edge&) const = default;
    };

  }

  // https://en.wikipedia.org/wiki/Bowyer%E2%80%93Watson_algorithm
  std::vector<TriangleZ> triangulate(std::span<const Vec2F> points)
  {
    const std::size_t count = points.size();

    if (count < 3) {
      return {};
    }


    Vec2F min = points.front();
    Vec2F max = points.front();

    for (const Vec2F point : points) {
      min = gf::min(min, point);
      max = gf::max(max, point);
    }

    constexpr float Padding = 10.0f;

    std::array<Vec2F, 3> super_triangle = {};
    super_triangle[0] = min - Padding;
    super_triangle[1] = { min.x + (2.0f * (max.x - min.x)) + (3.0f * Padding), min.y - Padding };
    super_triangle[2] = { min.x - Padding, min.y + (2.0f * (max.y - min.y)) + (3.0f * Padding) };

    auto nth_point = [&](std::size_t index)
    {
      if (index < count) {
        return points[index];
      }

      index -= count;
      assert(index < 3);
      return super_triangle[index];
    };

    ExtendedTriangle super_extended_triangle = {};
    super_extended_triangle.p0 = count + 0;
    super_extended_triangle.p1 = count + 1;
    super_extended_triangle.p2 = count + 2;
    super_extended_triangle.marked = false;
    super_extended_triangle.circumcircle = circumcircle(super_triangle[0], super_triangle[1], super_triangle[2]);

    std::vector<ExtendedTriangle> triangles;
    triangles.emplace_back(super_extended_triangle);

    for (auto [ index, point ] : std::views::enumerate(points)) {
      std::vector<Edge> polygon;

      auto add_to_polygon = [&polygon](std::size_t p0, std::size_t p1)
      {
        auto [ min, max ] = std::minmax(p0, p1);
        polygon.emplace_back(min, max);
      };

      for (ExtendedTriangle& triangle : triangles) {
        if (gf::square_distance(point, triangle.circumcircle.center) <= gf::square(triangle.circumcircle.radius)) {
          triangle.marked = true;
          add_to_polygon(triangle.p0, triangle.p1);
          add_to_polygon(triangle.p1, triangle.p2);
          add_to_polygon(triangle.p2, triangle.p0);
        }
      }

      std::erase_if(triangles, [](const ExtendedTriangle& triangle) { return triangle.marked; });

      std::ranges::sort(polygon);
      auto erased = std::ranges::unique(polygon);
      polygon.erase(erased.begin(), erased.end());

      for (const Edge& edge : polygon) {
        ExtendedTriangle triangle = {};
        triangle.p0 = edge.p0;
        triangle.p1 = edge.p1;
        triangle.p2 = index;
        triangle.marked = false;
        triangle.circumcircle = circumcircle(nth_point(triangle.p0), nth_point(triangle.p1), nth_point(triangle.p2));
        triangles.emplace_back(triangle);
      }
    }

    std::vector<TriangleZ> result;

    for (const ExtendedTriangle& triangle : triangles) {
      if (triangle.p0 >= count || triangle.p1 >= count || triangle.p2 >= count) {
        continue;
      }

      result.emplace_back(triangle);
    }

    return result;
  }

}
