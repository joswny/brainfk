/// @file
/// @author Joe Sweeney
/// @date 12/17/26
#include "brainfk/runtime/tape.h"

#include <gtest/gtest.h>

#include "brainfk/formatting.h"

class TapeTest : public ::testing::Test {
 public:
  static constexpr size_t kTapeSize = 256;

  TapeTest() : tape(kTapeSize) {}

  bfk::Tape tape;

 protected:
  void TearDown() override { tape.Clear(); }
};

TEST_F(TapeTest, ReadByteAfterWriteByte) {
  const bfk::BfkByte written_value{67};
  tape.Write(tape.position(), written_value);

  EXPECT_EQ(tape.ReadByte(tape.position()), written_value);
}

TEST_F(TapeTest, ReadIntAfterWriteInt) {
  const bfk::BfkInt written_value{67};
  tape.Write(tape.position(), written_value);

  EXPECT_EQ(tape.ReadInt(tape.position()), written_value);
}

TEST_F(TapeTest, ReadLongAfterWriteLong) {
  const bfk::BfkLong written_value{67};
  tape.Write(tape.position(), written_value);

  EXPECT_EQ(tape.ReadLong(tape.position()), written_value);
}

TEST_F(TapeTest, ReadULongAfterWriteULong) {
  const bfk::BfkULong written_value{67};
  tape.Write(tape.position(), written_value);

  EXPECT_EQ(tape.ReadULong(tape.position()), written_value);
}