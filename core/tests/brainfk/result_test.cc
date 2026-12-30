/// @file
/// @author Joe Sweeney
/// @date 12/17/26
///
#include "brainfk/result.h"

#include <gtest/gtest.h>

#include <string>
#include <utility>

#include "brainfk/formatting.h"

TEST(ResultTest, SwapValueAndValue) {
  using std::swap;

  const bfk::Result<std::string, int> lhs{std::string{"foo"}};
  const bfk::Result<std::string, int> rhs{std::string{"bar"}};
  bfk::Result lhs_swap{lhs};
  bfk::Result rhs_swap{rhs};

  swap(lhs_swap, rhs_swap);

  EXPECT_EQ(lhs_swap, rhs);
  EXPECT_EQ(rhs_swap, lhs);
}

TEST(ResultTest, SwapValueAndError) {
  using std::swap;

  const bfk::Result<std::string, int> lhs{std::string{"foo"}};
  const bfk::Result<std::string, int> rhs{67};
  bfk::Result lhs_swap{lhs};
  bfk::Result rhs_swap{rhs};

  swap(lhs_swap, rhs_swap);

  EXPECT_EQ(lhs_swap, rhs);
  EXPECT_EQ(rhs_swap, lhs);
}

TEST(ResultTest, SwapErrorAndError) {
  using std::swap;

  const bfk::Result<std::string, int> lhs{67};
  const bfk::Result<std::string, int> rhs{80085};
  bfk::Result lhs_swap{lhs};
  bfk::Result rhs_swap{rhs};

  swap(lhs_swap, rhs_swap);

  EXPECT_EQ(lhs_swap, rhs);
  EXPECT_EQ(rhs_swap, lhs);
}

TEST(ResultTest, CopyConstruct) {
  const bfk::Result<std::string, int> expected{"foo"};
  bfk::Result<std::string, int> got{expected};

  EXPECT_EQ(got, expected);
}

TEST(ResultTest, MoveConstruct) {
  bfk::Result<std::string, int> expected{"foo"};
  bfk::Result<std::string, int> got{std::move(expected)};

  EXPECT_EQ(got, (bfk::Result<std::string, int>{"foo"}));
}

TEST(ResultAndTest, SwapValueAndValue) {
  using std::swap;

  const bfk::ResultAnd<std::string, int> lhs{"foo"};
  const bfk::ResultAnd<std::string, int> rhs{"bar"};
  bfk::ResultAnd lhs_swap{lhs};
  bfk::ResultAnd rhs_swap{rhs};

  swap(lhs_swap, rhs_swap);

  EXPECT_EQ(lhs_swap, rhs);
  EXPECT_EQ(rhs_swap, lhs);
}

TEST(ResultAndTest, SwapErrorAndError) {
  using std::swap;

  const bfk::ResultAnd<std::string, int> lhs{67};
  const bfk::ResultAnd<std::string, int> rhs{80085};
  bfk::ResultAnd lhs_swap{lhs};
  bfk::ResultAnd rhs_swap{rhs};

  swap(lhs_swap, rhs_swap);

  EXPECT_EQ(lhs_swap, rhs);
  EXPECT_EQ(rhs_swap, lhs);
}

TEST(ResultAndTest, SwapValueAndError) {
  using std::swap;

  const bfk::ResultAnd<std::string, int> lhs{"foo"};
  const bfk::ResultAnd<std::string, int> rhs{80085};
  bfk::ResultAnd lhs_swap{lhs};
  bfk::ResultAnd rhs_swap{rhs};

  swap(lhs_swap, rhs_swap);

  EXPECT_EQ(lhs_swap, rhs);
  EXPECT_EQ(rhs_swap, lhs);
}

TEST(ResultAndTest, SwapErrorAndValue) {
  using std::swap;

  const bfk::ResultAnd<std::string, int> lhs{80085};
  const bfk::ResultAnd<std::string, int> rhs{"foo"};
  bfk::ResultAnd lhs_swap{lhs};
  bfk::ResultAnd rhs_swap{rhs};

  swap(lhs_swap, rhs_swap);

  EXPECT_EQ(lhs_swap, rhs);
  EXPECT_EQ(rhs_swap, lhs);
}

TEST(ResultAndTest, ValueEqualsValue) {
  const bfk::ResultAnd<std::string, int> lhs{"foo"};
  const bfk::ResultAnd<std::string, int> rhs{"foo"};
  EXPECT_EQ(lhs, rhs);
}

TEST(ResultAndTest, ErrorEqualsError) {
  const bfk::ResultAnd<std::string, int> lhs{67};
  const bfk::ResultAnd<std::string, int> rhs{67};
  EXPECT_EQ(lhs, rhs);
}

TEST(ResultAndTest, ValueDoesntEqualError) {
  const bfk::ResultAnd<std::string, int> lhs{"foo"};
  const bfk::ResultAnd<std::string, int> rhs{80085};
  EXPECT_NE(lhs, rhs);
}

TEST(ResultAndTest, ErrorDoesntEqualValue) {
  const bfk::ResultAnd<std::string, int> lhs{67};
  const bfk::ResultAnd<std::string, int> rhs{"foo"};
  EXPECT_NE(lhs, rhs);
}