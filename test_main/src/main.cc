/// @file
/// @author Joe Sweeney
/// @date 12/29/26

#include <gtest/gtest.h>

#include <memory>

#include "brainfk/logging.h"

int main(int argc, char** argv) {
  auto log_handler = std::make_shared<bfk::OStreamLogHandler>(&std::cout, bfk::LogLevel::kDebug);
  bfk::SetGlobalLogHandler(log_handler);

  testing::InitGoogleTest(&argc, argv);
  return RUN_ALL_TESTS();
}