/// @file
/// @author Joe Sweeney
/// @date 12/13/26
#ifndef BRAINFK_TOKEN_H
#define BRAINFK_TOKEN_H

#include "brainfk/common.h"
#include "brainfk/parser/span.h"

namespace bfk {

enum class TokenKind {
  kPlus,
  kMinus,
  kLAngleBracket,
  kRAngleBracket,
  kLBracket,
  kRBracket,
  kComma,
  kPeriod,
};

auto format_as(TokenKind token_kind) -> std::string_view;

class Token {
 public:
  constexpr Token() : Token(static_cast<TokenKind>(0), ByteSpan{}) {}

  constexpr Token(TokenKind kind, ByteSpan byte_span)
      : kind_(kind), span_(byte_span) {}

  constexpr bool operator==(const Token& other) const = default;

  constexpr TokenKind kind() const { return kind_; }

  constexpr void set_kind(TokenKind kind) { kind_ = kind; }

  constexpr ByteSpan span() const { return span_; }

  constexpr void set_span(ByteSpan value) { span_ = value; }

 private:
  TokenKind kind_;
  ByteSpan span_;
};

auto format_as(const Token& token) -> std::string;

}  // namespace bfk

#endif  // BRAINFK_TOKEN_H
