/// @file
/// @author Joe Sweeney
/// @date 12/13/26
#include "brainfk/parser/token.h"

#include <fmt/format.h>

namespace bfk {

auto format_as(TokenKind token_kind) -> std::string_view {
  switch (token_kind) {
    case TokenKind::kPlus:
      return "+";
    case TokenKind::kMinus:
      return "-";
    case TokenKind::kLAngleBracket:
      return "<";
    case TokenKind::kRAngleBracket:
      return ">";
    case TokenKind::kLBracket:
      return "[";
    case TokenKind::kRBracket:
      return "]";
    case TokenKind::kComma:
      return ",";
    case TokenKind::kPeriod:
      return ".";
    default:
      BFK_UNREACHABLE;
  }
}

auto format_as(const Token& token) -> std::string {
  return fmt::format("Token{{'{}', byte_span={}}}", token.kind(),
                     token.span());
}

}  // namespace bfk