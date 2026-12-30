/// @file
/// @author Joe Sweeney
/// @date 12/19/26
#include "brainfk/parser/tokenize.h"

#include <fmt/format.h>
#include <fmt/ranges.h>
#include <gtest/gtest.h>

#include "brainfk/formatting.h"  // IWYU pragma: keep
#include "brainfk/lang/instruction.h"
#include "brainfk/result_matchers.h"

class TokenizerTest : public ::testing::Test {
 public:
  TokenizerTest() : input_buf(), input(&input_buf), tokenizer(&input) {}

  std::basic_stringbuf<char> input_buf;
  std::basic_iostream<char> input;
  bfk::Tokenizer tokenizer;

 protected:
  void TearDown() override { input.clear(); }
};

TEST_F(TokenizerTest, PeekPlusSymbolReturnsPlusToken) {
  input << '+';

  const auto token_result = tokenizer.Peek();
  BFK_ASSERT_OK(token_result);
  EXPECT_EQ(token_result.value(),
            (bfk::Token{bfk::TokenKind::kPlus, bfk::ByteSpan{0, 1}}));
}

TEST_F(TokenizerTest, PeekMinusSymbolReturnsMinusToken) {
  input << '-';
  const auto token_result = tokenizer.Peek();

  BFK_ASSERT_OK(token_result);
  EXPECT_EQ(token_result.value(),
            (bfk::Token{bfk::TokenKind::kMinus, bfk::ByteSpan{0, 1}}));
}

TEST_F(TokenizerTest, ReadCharAdvancesPosition) {
  input << '+';
  auto read_result = tokenizer.Read();

  BFK_ASSERT_OK(read_result);
  EXPECT_EQ(tokenizer.byte_position(), 1);
}

TEST_F(TokenizerTest, ReadMultiCharAdvancesPosition) {
  input << "+-+-";
  std::vector<bfk::Token> got{};
  auto read_dest =
      std::ranges::subrange(std::back_inserter(got), std::unreachable_sentinel);
  const auto read_result = tokenizer.Read(read_dest);

  BFK_ASSERT_OK(read_result);
  EXPECT_EQ(tokenizer.byte_position(), 4);
}

struct TokenizerIteratorTestParam {
  std::string name;
  std::string source;
  bfk::Result<std::vector<bfk::Token>, bfk::TokenizeError> expected;
};

class TokenizerIteratorTest
    : public TokenizerTest,
      public testing::WithParamInterface<TokenizerIteratorTestParam> {
 public:
  bfk::Tokenizer::Iterator tokenizer_begin{};
  bfk::Tokenizer::Iterator tokenizer_end{};

  void Update() {
    tokenizer_begin = tokenizer.begin();
    tokenizer_end = tokenizer.end();
  }

 protected:
  void SetUp() override {
    TokenizerTest::SetUp();
    Update();
  }
};

TEST_F(TokenizerIteratorTest, IterateValidSourceReturnsExpected) {
  input << "+-";
  Update();

  std::vector<bfk::Token> got{};
  while (tokenizer_begin != tokenizer_end) {
    bfk::Result<bfk::Token, bfk::TokenizeError> token_result = *tokenizer_begin;
    BFK_ASSERT_OK(token_result);
    got.push_back(token_result.value());
    ++tokenizer_begin;
  }

  ASSERT_EQ(got, (std::vector{
                     bfk::Token{bfk::TokenKind::kPlus, bfk::ByteSpan{0, 1}},
                     bfk::Token{bfk::TokenKind::kMinus, bfk::ByteSpan{1, 2}}}));
}

TEST_F(TokenizerIteratorTest, EmptyTokenizerIteratorEqualsNullIterator) {
  EXPECT_EQ(tokenizer_begin, tokenizer_end);
  EXPECT_EQ(tokenizer_begin.next, std::nullopt);
}

TEST_F(TokenizerIteratorTest,
       NotEmptyTokenizerIteratorDoesntEqualNullIterator) {
  input << "+++";
  Update();

  EXPECT_NE(tokenizer_begin, tokenizer_end);
}