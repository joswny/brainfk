/// @file
/// @author Joe Sweeney
/// @date 12/15/26
#include "brainfk/lang/value.h"

#include <fmt/format.h>
#include <gtest/gtest.h>

TEST(BfkValueTest, StrictEqualsSameValueAndTypeReturnsTrue) {
  const std::vector tests{std::make_tuple(bfk::BfkValue{bfk::BfkByte{1}},
                                          bfk::BfkValue{bfk::BfkByte{1}}),
                          std::make_tuple(bfk::BfkValue{bfk::BfkInt{1}},
                                          bfk::BfkValue{bfk::BfkInt{1}}),
                          std::make_tuple(bfk::BfkValue{bfk::BfkLong{1}},
                                          bfk::BfkValue{bfk::BfkLong{1}})};
  for (const auto& [lhs, rhs] : tests) {
    EXPECT_TRUE(lhs.StrictEquals(rhs))
        << fmt::format("Failed; lhs={}, rhs={}", lhs, rhs);
  }
}

TEST(BfkValueTest, TryCastSameTypeReturnsOk) {
  const std::vector tests{
      bfk::BfkValue{bfk::BfkByte{1}}, bfk::BfkValue{bfk::BfkInt{1}},
      bfk::BfkValue{bfk::BfkLong{1}}, bfk::BfkValue{bfk::BfkULong{1}}};
  for (const auto& value : tests) {
    const bfk::Result<bfk::BfkValue, bfk::BfkCastError> expected{value};
    EXPECT_EQ(value.TryCast(value.type()), expected);
  }
}