/// @file
/// @author Joe Sweeney
/// @date 12/13/26
#include "brainfk/parser/tokenize.h"

namespace bfk {

bool Tokenizer::Iterator::operator==(const Iterator& other) const {
  if (tokenizer != nullptr && other.tokenizer != nullptr) {
    return tokenizer == other.tokenizer && next == other.next;
  }
  if (tokenizer != nullptr && other.tokenizer == nullptr) {
    return !next.has_value() && tokenizer->Empty();
  }
  if (tokenizer == nullptr && other.tokenizer != nullptr) {
    return other == *this;
  }
  return true;
}

void Tokenizer::Iterator::operator++() {
  if (tokenizer == nullptr) {
    return;
  }
  const Result<Token, TokenizeError> read_result = tokenizer->Read();
  next = (read_result.IsError() &&
          (read_result.error().kind() == TokenizeErrorKind::kEOF))
             ? std::nullopt
             : std::make_optional(read_result);
}

Result<Token, TokenizeError> Tokenizer::Read() {
  auto peek_result = Peek();
  if (peek_result.IsError()) {
    const TokenizeError error = std::move(peek_result).ToError();
    Seek(error.span().end());
  } else {
    const Token token = peek_result.value();
    Seek(token.span().end());
  }
  return peek_result;
}

Result<Token, TokenizeError> Tokenizer::Peek() const {
  const UBytePosition start_position = byte_position();
  ByteSpan span{start_position, start_position};

  std::basic_istream<CharType> temp_input{input()->rdbuf()};
  temp_input.setstate(input()->rdstate());
  temp_input.seekg(start_position);

  TokenKind token_kind;
  for (;;) {
    if (temp_input.eof() ||
        (temp_input.peek() ==
         std::basic_istream<CharType>::traits_type::eof())) {
      return TokenizeError{TokenizeErrorKind::kEOF, span};
    }

    // todo: handle multi-byte chars
    const auto next_char = static_cast<CharType>(temp_input.get());
    const size_t next_char_size = 1;
    UBytePosition new_position = span.end();
    span = ByteSpan{new_position,
                    new_position + static_cast<UBytePosition>(next_char_size)};

    if (IsIgnored(next_char)) {
      continue;
    }

    switch (next_char) {
      case '+':
        token_kind = TokenKind::kPlus;
        break;
      case '-':
        token_kind = TokenKind::kMinus;
        break;
      case '<':
        token_kind = TokenKind::kLAngleBracket;
        break;
      case '>':
        token_kind = TokenKind::kRAngleBracket;
        break;
      case '[':
        token_kind = TokenKind::kLBracket;
        break;
      case ']':
        token_kind = TokenKind::kRBracket;
        break;
      case ',':
        token_kind = TokenKind::kComma;
        break;
      case '.':
        token_kind = TokenKind::kPeriod;
        break;
      default:
        return TokenizeError{TokenizeErrorKind::kUnexpectedSymbol, span,
                             fmt::format("{:x}", next_char)};
    }

    const Token token{token_kind, span};
    return token;
  }
}

void Tokenizer::Advance(UBytePosition n) { return Seek(byte_position() + n); }

void Tokenizer::Seek(UBytePosition position) {
  byte_position_ = position;
  input_->seekg(position);
}

}  // namespace bfk