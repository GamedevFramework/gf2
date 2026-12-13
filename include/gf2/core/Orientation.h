// SPDX-License-Identifier: Zlib
// Copyright (c) 2023-2025 Julien Bernard
#ifndef GF_ORIENTATION_H
#define GF_ORIENTATION_H

#include <cstdint>

#include "CoreApi.h"
#include "Vec2.h"

namespace gf {

  enum class Orientation : int8_t {
    Center = -1,
    East = 0,
    SouthEast = 1,
    South = 2,
    SouthWest = 3,
    West = 4,
    NorthWest = 5,
    North = 6,
    NorthEast = 7,
  };

  GF_CORE_API Vec2F unit(Orientation orientation);
  GF_CORE_API Vec2I displacement(Orientation orientation);
  GF_CORE_API float angle(Orientation orientation);
  GF_CORE_API Orientation orientation(float angle);
  GF_CORE_API Orientation opposite(Orientation orientation);
  GF_CORE_API Orientation next_cw(Orientation orientation);
  GF_CORE_API Orientation next_ccw(Orientation orientation);


} // namespace gf

#endif // GF_ORIENTATION_H
