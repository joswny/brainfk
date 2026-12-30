/// @file
/// @author Joe Sweeney
/// @date 12/17/26
#ifndef BRAINFK_RESULT_MATCHERS_H
#define BRAINFK_RESULT_MATCHERS_H

#include <gtest/gtest-assertion-result.h>
#include <gtest/gtest.h>

#include "brainfk/result.h"

namespace bfk_testing {

template <class ResultType>
  requires bfk::ResultType<ResultType>
testing::AssertionResult IsOk(const ResultType& value) {
  if (value.IsOk()) {
    std::string message;
    if constexpr (fmt::formattable<ResultType>) {
      message = fmt::format("{} is ok", value);
    } else {
      message = "Result is ok";
    }
    return testing::AssertionSuccess() << message;
  }

  std::string message;
  if constexpr (fmt::formattable<ResultType>) {
    message = fmt::format("{} is not ok", value);
  } else {
    message = "Result is not ok";
  }
  return testing::AssertionFailure() << message;
}

#define BFK_EXPECT_OK(value) EXPECT_TRUE(::bfk_testing::IsOk(value))
#define BFK_ASSERT_OK(value) ASSERT_TRUE(::bfk_testing::IsOk(value))

}  // namespace bfk_testing

#endif  // BRAINFK_RESULT_MATCHERS_H
