// SPDX-License-Identifier: Zlib
// Copyright (c) 2023-2025 Julien Bernard
#ifndef GF_DIRECTION_H
#define GF_DIRECTION_H

#include <cstdint>

#include "CoreApi.h"
#include "Vec2.h"

namespace gf {

  enum class Direction : int8_t {
    Center = -1,
    Right = 0,
    Down = 1,
    Left = 2,
    Up = 3,
  };

  GF_CORE_API Vec2F unit(Direction direction);
  GF_CORE_API Vec2I displacement(Direction direction);
  GF_CORE_API float angle(Direction direction);
  GF_CORE_API Direction direction(float angle);
  GF_CORE_API Direction opposite(Direction direction);
  GF_CORE_API Direction next_cw(Direction direction);
  GF_CORE_API Direction next_ccw(Direction direction);

} // namespace gf

#endif // GF_DIRECTION_H
