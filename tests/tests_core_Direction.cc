#include <gf2/core/Direction.h>

#include <gtest/gtest.h>

TEST(DirectionTest, Displacement) {
  EXPECT_EQ(gf::displacement(gf::Direction::Center), gf::vec(0, 0));
  EXPECT_EQ(gf::displacement(gf::Direction::Right), gf::vec(+1, 0));
  EXPECT_EQ(gf::displacement(gf::Direction::Down), gf::vec(0, +1));
  EXPECT_EQ(gf::displacement(gf::Direction::Left), gf::vec(-1, 0));
  EXPECT_EQ(gf::displacement(gf::Direction::Up), gf::vec(0, -1));
}

TEST(DirectionTest, Angle) {
  EXPECT_FLOAT_EQ(gf::angle(gf::Direction::Right),  0.0f * gf::Pi2);
  EXPECT_FLOAT_EQ(gf::angle(gf::Direction::Down),   1.0f * gf::Pi2);
  EXPECT_FLOAT_EQ(gf::angle(gf::Direction::Left),   2.0f * gf::Pi2);
  EXPECT_FLOAT_EQ(gf::angle(gf::Direction::Up),     3.0f * gf::Pi2);
}

TEST(DirectionTest, Direction) {
  EXPECT_EQ(gf::direction(gf::angle(gf::Direction::Right)), gf::Direction::Right);
  EXPECT_EQ(gf::direction(gf::angle(gf::Direction::Down)), gf::Direction::Down);
  EXPECT_EQ(gf::direction(gf::angle(gf::Direction::Left)), gf::Direction::Left);
  EXPECT_EQ(gf::direction(gf::angle(gf::Direction::Up)), gf::Direction::Up);
}

TEST(DirectionTest, Opposite) {
  EXPECT_EQ(gf::opposite(gf::Direction::Center), gf::Direction::Center);
  EXPECT_EQ(gf::opposite(gf::Direction::Right), gf::Direction::Left);
  EXPECT_EQ(gf::opposite(gf::Direction::Down), gf::Direction::Up);
  EXPECT_EQ(gf::opposite(gf::Direction::Left), gf::Direction::Right);
  EXPECT_EQ(gf::opposite(gf::Direction::Up), gf::Direction::Down);
}

TEST(DirectionTest, NextCw) {
  EXPECT_EQ(gf::next_cw(gf::Direction::Center), gf::Direction::Center);
  EXPECT_EQ(gf::next_cw(gf::Direction::Right), gf::Direction::Down);
  EXPECT_EQ(gf::next_cw(gf::Direction::Down), gf::Direction::Left);
  EXPECT_EQ(gf::next_cw(gf::Direction::Left), gf::Direction::Up);
  EXPECT_EQ(gf::next_cw(gf::Direction::Up), gf::Direction::Right);
}

TEST(DirectionTest, NextCcw) {
  EXPECT_EQ(gf::next_ccw(gf::Direction::Center), gf::Direction::Center);
  EXPECT_EQ(gf::next_ccw(gf::Direction::Right), gf::Direction::Up);
  EXPECT_EQ(gf::next_ccw(gf::Direction::Down), gf::Direction::Right);
  EXPECT_EQ(gf::next_ccw(gf::Direction::Left), gf::Direction::Down);
  EXPECT_EQ(gf::next_ccw(gf::Direction::Up), gf::Direction::Left);
}
