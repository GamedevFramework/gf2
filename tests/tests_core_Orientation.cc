#include <gf2/core/Orientation.h>

#include <gtest/gtest.h>

TEST(OrientationTest, Displacement) {
  EXPECT_EQ(gf::displacement(gf::Orientation::Center), gf::vec(0, 0));
  EXPECT_EQ(gf::displacement(gf::Orientation::East), gf::vec(+1, 0));
  EXPECT_EQ(gf::displacement(gf::Orientation::SouthEast), gf::vec(+1, +1));
  EXPECT_EQ(gf::displacement(gf::Orientation::South), gf::vec(0, +1));
  EXPECT_EQ(gf::displacement(gf::Orientation::SouthWest), gf::vec(-1, +1));
  EXPECT_EQ(gf::displacement(gf::Orientation::West), gf::vec(-1, 0));
  EXPECT_EQ(gf::displacement(gf::Orientation::NorthWest), gf::vec(-1, -1));
  EXPECT_EQ(gf::displacement(gf::Orientation::North), gf::vec(0, -1));
  EXPECT_EQ(gf::displacement(gf::Orientation::NorthEast), gf::vec(+1, -1));
}

TEST(OrientationTest, Angle) {
  EXPECT_FLOAT_EQ(gf::angle(gf::Orientation::East),       0.0f * gf::Pi4);
  EXPECT_FLOAT_EQ(gf::angle(gf::Orientation::SouthEast),  1.0f * gf::Pi4);
  EXPECT_FLOAT_EQ(gf::angle(gf::Orientation::South),      2.0f * gf::Pi4);
  EXPECT_FLOAT_EQ(gf::angle(gf::Orientation::SouthWest),  3.0f * gf::Pi4);
  EXPECT_FLOAT_EQ(gf::angle(gf::Orientation::West),       4.0f * gf::Pi4);
  EXPECT_FLOAT_EQ(gf::angle(gf::Orientation::NorthWest),  5.0f * gf::Pi4);
  EXPECT_FLOAT_EQ(gf::angle(gf::Orientation::North),      6.0f * gf::Pi4);
  EXPECT_FLOAT_EQ(gf::angle(gf::Orientation::NorthEast),  7.0f * gf::Pi4);
}

TEST(OrientationTest, Orientation) {
  EXPECT_EQ(gf::orientation(gf::angle(gf::Orientation::East)), gf::Orientation::East);
  EXPECT_EQ(gf::orientation(gf::angle(gf::Orientation::South)), gf::Orientation::South);
  EXPECT_EQ(gf::orientation(gf::angle(gf::Orientation::West)), gf::Orientation::West);
  EXPECT_EQ(gf::orientation(gf::angle(gf::Orientation::North)), gf::Orientation::North);
}

TEST(OrientationTest, Opposite) {
  EXPECT_EQ(gf::opposite(gf::Orientation::Center), gf::Orientation::Center);
  EXPECT_EQ(gf::opposite(gf::Orientation::East), gf::Orientation::West);
  EXPECT_EQ(gf::opposite(gf::Orientation::SouthEast), gf::Orientation::NorthWest);
  EXPECT_EQ(gf::opposite(gf::Orientation::South), gf::Orientation::North);
  EXPECT_EQ(gf::opposite(gf::Orientation::SouthWest), gf::Orientation::NorthEast);
  EXPECT_EQ(gf::opposite(gf::Orientation::West), gf::Orientation::East);
  EXPECT_EQ(gf::opposite(gf::Orientation::NorthWest), gf::Orientation::SouthEast);
  EXPECT_EQ(gf::opposite(gf::Orientation::North), gf::Orientation::South);
  EXPECT_EQ(gf::opposite(gf::Orientation::NorthEast), gf::Orientation::SouthWest);
}

TEST(OrientationTest, NextCw) {
  EXPECT_EQ(gf::next_cw(gf::Orientation::Center), gf::Orientation::Center);
  EXPECT_EQ(gf::next_cw(gf::Orientation::East), gf::Orientation::SouthEast);
  EXPECT_EQ(gf::next_cw(gf::Orientation::SouthEast), gf::Orientation::South);
  EXPECT_EQ(gf::next_cw(gf::Orientation::South), gf::Orientation::SouthWest);
  EXPECT_EQ(gf::next_cw(gf::Orientation::SouthWest), gf::Orientation::West);
  EXPECT_EQ(gf::next_cw(gf::Orientation::West), gf::Orientation::NorthWest);
  EXPECT_EQ(gf::next_cw(gf::Orientation::NorthWest), gf::Orientation::North);
  EXPECT_EQ(gf::next_cw(gf::Orientation::North), gf::Orientation::NorthEast);
  EXPECT_EQ(gf::next_cw(gf::Orientation::NorthEast), gf::Orientation::East);
}

TEST(OrientationTest, NextCcw) {
  EXPECT_EQ(gf::next_ccw(gf::Orientation::Center), gf::Orientation::Center);
  EXPECT_EQ(gf::next_ccw(gf::Orientation::East), gf::Orientation::NorthEast);
  EXPECT_EQ(gf::next_ccw(gf::Orientation::SouthEast), gf::Orientation::East);
  EXPECT_EQ(gf::next_ccw(gf::Orientation::South), gf::Orientation::SouthEast);
  EXPECT_EQ(gf::next_ccw(gf::Orientation::SouthWest), gf::Orientation::South);
  EXPECT_EQ(gf::next_ccw(gf::Orientation::West), gf::Orientation::SouthWest);
  EXPECT_EQ(gf::next_ccw(gf::Orientation::NorthWest), gf::Orientation::West);
  EXPECT_EQ(gf::next_ccw(gf::Orientation::North), gf::Orientation::NorthWest);
  EXPECT_EQ(gf::next_ccw(gf::Orientation::NorthEast), gf::Orientation::North);
}
