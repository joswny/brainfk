/// @file
/// @author Joe Sweeney
/// @date 9/6/26
#include "brainfk/runtime/state.h"

#include <gtest/gtest.h>

#include "brainfk/formatting.h"
#include "brainfk/result_matchers.h"
#include "brainfk/runtime/program.h"

class StateTest : public ::testing::Test {
 public:
  StateTest() : state(bfk::Program{}) {}
  bfk::RuntimeState state;

 protected:
  void TearDown() override {
    state.tape().Clear();
    state.program().Clear();
  }
};

TEST_F(StateTest, AddIncreasesCellValue) {
  state.tape().Write(state.tape().position(), 0);
  state.program().Push(bfk::AddInstruction{1});
  const auto result = state.Step();

  EXPECT_TRUE(bfk_testing::IsOk(result));
  EXPECT_EQ(state.tape().ReadByte(state.tape().position()), 1);
}

TEST_F(StateTest, SubDecreasesCellValue) {
  state.tape().Write(state.tape().position(), 2);
  state.program().Push(bfk::SubInstruction{1});
  const auto result = state.Step();

  EXPECT_TRUE(bfk_testing::IsOk(result));
  EXPECT_EQ(state.tape().ReadByte(state.tape().position()), 1);
}