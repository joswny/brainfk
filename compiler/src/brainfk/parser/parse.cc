/// @file
/// @author Joe Sweeney
/// @date 12/14/26

#include "brainfk/parser/parse.h"

#include <fmt/format.h>
#include <fmt/ranges.h>

#include <stack>

namespace bfk {

auto format_as(ParseErrorKind kind) -> std::string_view {
  switch (kind) {
    case ParseErrorKind::kNoMatch:
      return "no match";
    case ParseErrorKind::kUnclosedBranch:
      return "unclosed branch";
    default:
      BFK_UNREACHABLE
  };
}

auto format_as(const ParseError& error) -> std::string {
  return fmt::format("ParseError{{{}, .position={}, .tokens={}}}", error.kind(),
                     error.token_position(), error.tokens());
}

Result<InstructionParser::ValueType, ParseError> Parse(
    InstructionParser& parser, TokenStream& token_stream) {
  struct InstructionParserState {
    bool matching_branch;
  };

  if (!parser.buf_.empty()) {
    const InstructionParser::TransientValue value = parser.buf_.front();
    parser.buf_.pop_front();
    token_stream.Advance(value.token_count);
    return value.value;
  }

  std::vector<Token> tokens{};
  size_t token_position = token_stream.position();
  size_t token_end = token_position + 1;
  size_t cursor = token_position;

  InstructionParserState prev_state{.matching_branch = false};
  InstructionParserState state = prev_state;
  std::stack<size_t> branch_stack{};

  for (;;) {
    if (cursor >= token_stream.position() + token_stream.size()) {
      return ParseError{ParseErrorKind::kNoMatch, token_position, tokens};
    }

    Token token = token_stream.At(cursor - token_stream.position());
    tokens.push_back(token);
    Result<InstructionParser::ValueType, ParseError> result{
        ParseError{ParseErrorKind::kNoMatch, token_position, tokens}};
    switch (token.kind()) {
      case TokenKind::kPlus:
        result = AnyInstruction{AddInstruction{1}};
        break;
      case TokenKind::kMinus:
        result = AnyInstruction{SubInstruction{1}};
        break;
      case TokenKind::kLAngleBracket:
        result = AnyInstruction{MoveLeftInstruction{1}};
        break;
      case TokenKind::kRAngleBracket:
        result = AnyInstruction{MoveRightInstruction{1}};
        break;
      case TokenKind::kLBracket: {
        if (!state.matching_branch) {
          prev_state = state;
          state.matching_branch = true;
        }
        branch_stack.push(token_position);
        break;
      }
      case TokenKind::kRBracket: {
        if (!state.matching_branch) {
          result = ParseError{ParseErrorKind::kUnclosedBranch, token_position,
                              tokens};
          break;
        }
        if (branch_stack.size() != 1) {
          branch_stack.pop();
        }
        BFK_NOT_IMPLEMENTED
        break;
      }
      case TokenKind::kComma:
        result = AnyInstruction{InputInstruction{}};
        break;
      case TokenKind::kPeriod:
        result = AnyInstruction{OutputInstruction{}};
        break;
      default:
        BFK_UNREACHABLE
    }
    if (result.IsError()) {
      return std::move(result).ToError();
    }

    cursor++;
    token_end = cursor;
    tokens.clear();

    AnyInstruction instruction = std::move(result).ToValue();

    if (state.matching_branch) {
      parser.buf_.push_back(
          {.value = instruction, .token_count = token_end - token_position});
    } else {
      token_stream.Advance(token_end - token_position);
      return instruction;
    }
  }
  return ParseError{ParseErrorKind::kNoMatch, token_position, tokens};
}

}  // namespace bfk