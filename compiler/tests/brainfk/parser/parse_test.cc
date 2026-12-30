/// @file
/// @author Joe Sweeney
/// @date 12/21/26
#include "brainfk/parser/parse.h"

#include "brainfk/result_matchers.h"
#include "gtest/gtest.h"

struct FooParser {
  using ValueType = bfk::Token;
};

bfk::Result<bfk::Token, bfk::ParseError> Parse(FooParser& parser,
                                               bfk::TokenStream& token_stream) {
  if (token_stream.Empty()) {
    return bfk::ParseError{bfk::ParseErrorKind::kNoMatch, 0, {}};
  }

  return token_stream.Dequeue();
}

TEST(ParseAllTest, SingleTokenParser) {
  using bfk::ParseAll;

  FooParser parser{};
  bfk::TokenStream token_stream{};
  const std::vector tokens{
      bfk::Token{bfk::TokenKind::kPlus, bfk::ByteSpan{0, 1}},
      bfk::Token{bfk::TokenKind::kMinus, bfk::ByteSpan{1, 2}},
      bfk::Token{bfk::TokenKind::kLAngleBracket, bfk::ByteSpan{2, 3}}};

  token_stream.Enqueue(tokens);

  std::vector<bfk::Token> got{};
  auto token_dest =
      std::ranges::subrange(std::back_inserter(got), std::unreachable_sentinel);
  const auto result = ParseAll(parser, token_stream, token_dest);

  BFK_ASSERT_OK(result);
  EXPECT_EQ(result.value(), tokens.size());
  EXPECT_EQ(got, tokens);
}

struct InstructionParserTestParam {
  std::string name;
  std::vector<bfk::Token> tokens;
  bfk::Result<std::vector<bfk::InstructionParser::ValueType>, bfk::ParseError>
      expected;

  static InstructionParserTestParam OneToOne(
      std::string&& name, bfk::TokenKind token_kind,
      bfk::InstructionParser::ValueType expected_value) {
    return {
        .name = std::move(name),
        .tokens = std::vector{bfk::Token{
            token_kind, bfk::ByteSpan{0, static_cast<bfk::ByteSpan::ValueType>(
                                             format_as(token_kind).size())}}},
        .expected = std::vector{expected_value}};
  }
};

class InstructionParserTest
    : public ::testing::TestWithParam<InstructionParserTestParam> {
 public:
  bfk::InstructionParser instruction_parser{};
  bfk::TokenStream token_stream{};
};

TEST_P(InstructionParserTest, ParseReturnsExpected) {
  const InstructionParserTestParam& param = GetParam();
  if (param.expected.value().size() > 1) {
    const std::vector<bfk::Token>& tokens = param.tokens;
    token_stream.Enqueue(tokens);

    std::vector<bfk::AnyInstruction> got{};
    auto instruction_dest = std::ranges::subrange(std::back_inserter(got),
                                                  std::unreachable_sentinel);
    const auto result =
        ParseAll(instruction_parser, token_stream, instruction_dest);

    BFK_ASSERT_OK(result);
    EXPECT_EQ(result.value(), tokens.size());
    EXPECT_EQ(got, param.expected.value());
  } else {
    token_stream.Enqueue(param.tokens[0]);

    const auto result = Parse(instruction_parser, token_stream);

    BFK_ASSERT_OK(result);
    EXPECT_EQ(result.value(), param.expected.value()[0]);
  }
}

INSTANTIATE_TEST_SUITE_P(
    , InstructionParserTest,
    testing::Values(
        InstructionParserTestParam::OneToOne(
            "AddInstruction", bfk::TokenKind::kPlus,
            bfk::AnyInstruction{bfk::AddInstruction{1}}),
        InstructionParserTestParam::OneToOne(
            "SubInstruction", bfk::TokenKind::kMinus,
            bfk::AnyInstruction{bfk::SubInstruction{1}}),
        InstructionParserTestParam::OneToOne(
            "MoveLeftInstruction", bfk::TokenKind::kLAngleBracket,
            bfk::AnyInstruction{bfk::MoveLeftInstruction{1}}),
        InstructionParserTestParam::OneToOne(
            "MoveRightInstruction", bfk::TokenKind::kRAngleBracket,
            bfk::AnyInstruction{bfk::MoveRightInstruction{1}}),
        InstructionParserTestParam::OneToOne(
            "InputInstruction", bfk::TokenKind::kComma,
            bfk::AnyInstruction{bfk::InputInstruction{}}),
        InstructionParserTestParam::OneToOne(
            "OutputInstruction", bfk::TokenKind::kPeriod,
            bfk::AnyInstruction{bfk::OutputInstruction{}}),
        InstructionParserTestParam{
            .name = "ManyInstructions",
            .tokens =
                std::vector{
                    bfk::Token{bfk::TokenKind::kPlus, bfk::ByteSpan{0, 1}},
                    bfk::Token{bfk::TokenKind::kMinus, bfk::ByteSpan{1, 2}},
                },
            .expected = std::vector<bfk::AnyInstruction>{bfk::AddInstruction{1},
                                                         bfk::SubInstruction{
                                                             1}}}),
    [](const testing::TestParamInfo<InstructionParserTest::ParamType>& info) {
      return info.param.name;
    });
